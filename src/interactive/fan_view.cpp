#include "fan_view.hpp"

#include "layout.hpp"
#include "projectile.hpp"

#include "raylib.h"

#include <algorithm>
#include <cstddef>

using namespace projectile;

namespace {

constexpr double CONTEXT_ANGLES_DEGREES[] = {20.0, 50.0, 80.0};
constexpr float AXIS_MARGIN = 0.85f;
constexpr int GRID_LINE_COUNT = 5;
constexpr int BASE_GRID_LABEL_SIZE = 16;
constexpr int BASE_LANDING_LABEL_SIZE = 18;
constexpr int BASE_LEGEND_SIZE = 18;
constexpr int BASE_TITLE_SIZE = 22;

TrajectoryWithPath simulate_for(const Controls& controls, double theta_degrees) {
    const DragParameter drag = drag_parameter_from_beta(controls.beta, controls.launch_speed);
    const LaunchConditions launch{controls.launch_speed, angle_from_degrees(theta_degrees), drag};
    const TimeStep dt{controls.time_step_seconds};
    return simulate_trajectory_with_path(launch, dt);
}

// Cuts the path at the chosen stopping test's crossing and snaps the
// last point to the interpolated landing position.
std::vector<State> truncate_to_landing(const TrajectoryWithPath& result, bool use_velocity_test) {
    const StoppingTestOutcome& chosen =
        use_velocity_test ? result.outcome.velocity_test : result.outcome.height_test;

    if (!chosen.step_index.has_value()) {
        return result.path;
    }

    const std::size_t landing_index = static_cast<std::size_t>(chosen.step_index.value()) + 1;
    const std::size_t end = std::min(landing_index + 1, result.path.size());

    std::vector<State> truncated(result.path.begin(), result.path.begin() + static_cast<long>(end));

    if (chosen.range.has_value() && !truncated.empty()) {
        truncated.back().x = chosen.range.value();
        truncated.back().y = 0.0;
    }

    return truncated;
}

double max_coordinate(const std::vector<std::vector<State>>& paths, bool horizontal) {
    double extent = 1.0;
    for (const std::vector<State>& path : paths) {
        for (const State& state : path) {
            extent = std::max(extent, horizontal ? state.x : state.y);
        }
    }
    return extent;
}

Vector2 to_screen(const State& state, const PlotArea& area, double scale) {
    return Vector2{
        area.x + static_cast<float>(state.x * scale),
        area.y + area.height - static_cast<float>(state.y * scale),
    };
}

void draw_path(const std::vector<State>& path, const PlotArea& area, double scale, Color color, float thickness) {
    for (std::size_t i = 1; i < path.size(); ++i) {
        DrawLineEx(to_screen(path[i - 1], area, scale), to_screen(path[i], area, scale), thickness, color);
    }
    if (!path.empty()) {
        DrawCircleV(to_screen(path.back(), area, scale), 4.0f, color);
    }
}

void draw_landing_label(const std::vector<State>& path, const PlotArea& area, double scale, Color color, float text_scale) {
    if (path.empty()) {
        return;
    }
    const int font_size = static_cast<int>(BASE_LANDING_LABEL_SIZE * text_scale);
    const Vector2 point = to_screen(path.back(), area, scale);
    DrawText(TextFormat("%.1f m", path.back().x), static_cast<int>(point.x) + 6, static_cast<int>(point.y) - font_size - 2, font_size, color);
}

void draw_frame(const PlotArea& area) {
    DrawRectangleLines(
        static_cast<int>(area.x),
        static_cast<int>(area.y),
        static_cast<int>(area.width),
        static_cast<int>(area.height),
        GRAY
    );
    DrawLineEx(
        Vector2{area.x, area.y + area.height},
        Vector2{area.x + area.width, area.y + area.height},
        2.0f,
        DARKGRAY
    );
}

void draw_grid(const PlotArea& area, double max_x, double max_y, double scale, float text_scale) {
    const int font_size = static_cast<int>(BASE_GRID_LABEL_SIZE * text_scale);

    for (int i = 1; i <= GRID_LINE_COUNT; ++i) {
        const double fraction = static_cast<double>(i) / GRID_LINE_COUNT;

        const int grid_x = static_cast<int>(area.x + max_x * fraction * scale);
        DrawLine(grid_x, static_cast<int>(area.y), grid_x, static_cast<int>(area.y + area.height), Fade(GRAY, 0.3f));
        DrawText(TextFormat("%.0f", max_x * fraction), grid_x - font_size, static_cast<int>(area.y + area.height) + 6, font_size, DARKGRAY);

        const int grid_y = static_cast<int>(area.y + area.height - max_y * fraction * scale);
        DrawLine(static_cast<int>(area.x), grid_y, static_cast<int>(area.x + area.width), grid_y, Fade(GRAY, 0.3f));
        DrawText(TextFormat("%.0f", max_y * fraction), static_cast<int>(area.x) - font_size * 3, grid_y - font_size / 2, font_size, DARKGRAY);
    }
}

void draw_legend(const PlotArea& area, float text_scale) {
    const int font_size = static_cast<int>(BASE_LEGEND_SIZE * text_scale);
    const int swatch = static_cast<int>(font_size * 0.8f);
    const int row_height = font_size + 6;

    int x = static_cast<int>(area.x + area.width) - static_cast<int>(220 * text_scale);
    int y = static_cast<int>(area.y) + 8;

    auto legend_item = [&](Color color, const char* label) {
        DrawRectangle(x, y, swatch, swatch, color);
        DrawText(label, x + swatch + 8, y - 2, font_size, DARKGRAY);
        y += row_height;
    };

    legend_item(LIGHTGRAY, "context angle");
    legend_item(GOLD, "optimal angle");
    legend_item(BLUE, "selected angle");
}

} // namespace

void draw_trajectory_fan(
    const Controls& controls,
    const SelectedTrajectory& selected,
    double optimal_theta_degrees,
    const PlotArea& area
) {
    std::vector<std::vector<State>> context_paths;
    for (double theta_degrees : CONTEXT_ANGLES_DEGREES) {
        context_paths.push_back(truncate_to_landing(simulate_for(controls, theta_degrees), controls.use_velocity_test));
    }

    const std::vector<State> optimal_path =
        truncate_to_landing(simulate_for(controls, optimal_theta_degrees), controls.use_velocity_test);
    const std::vector<State> selected_path = truncate_to_landing(selected.simulation, controls.use_velocity_test);

    std::vector<std::vector<State>> all_paths = context_paths;
    all_paths.push_back(optimal_path);
    all_paths.push_back(selected_path);

    const double max_x = max_coordinate(all_paths, true);
    const double max_y = max_coordinate(all_paths, false);
    const double scale = AXIS_MARGIN * std::min(area.width / max_x, area.height / max_y);
    const float text_scale = ui_scale();

    draw_frame(area);
    draw_grid(area, max_x, max_y, scale, text_scale);

    for (const std::vector<State>& path : context_paths) {
        draw_path(path, area, scale, LIGHTGRAY, 1.5f);
    }
    draw_path(optimal_path, area, scale, GOLD, 3.0f);
    draw_path(selected_path, area, scale, BLUE, 3.0f);

    draw_landing_label(optimal_path, area, scale, GOLD, text_scale);
    draw_landing_label(selected_path, area, scale, BLUE, text_scale);

    draw_legend(area, text_scale);

    const int title_size = static_cast<int>(BASE_TITLE_SIZE * text_scale);
    DrawText(
        TextFormat("optimal: %.1f deg   selected: %.1f deg", optimal_theta_degrees, controls.angle_degrees),
        static_cast<int>(area.x),
        static_cast<int>(area.y) - title_size - 4,
        title_size,
        DARKGRAY
    );
}
