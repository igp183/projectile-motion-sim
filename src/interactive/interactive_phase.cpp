#include "interactive_phase.hpp"

#include "controls.hpp"
#include "fan_view.hpp"
#include "layout.hpp"
#include "reports_panel.hpp"
#include "selected_trajectory.hpp"
#include "theta_plot.hpp"
#include "theta_range.hpp"
#include "window.hpp"

#include "raylib.h"

namespace {

constexpr float SIDE_MARGIN = 20.0f;

// Fan view draws its title above the plot area and axis labels below it,
// both sized by ui_scale(); these margins must grow with it or that text
// gets clipped by the window edge.
constexpr float TITLE_SPACE = 40.0f;
constexpr float AXIS_LABEL_SPACE = 40.0f;

PlotArea current_fan_area() {
    const float scale = ui_scale();
    const float top = SIDE_MARGIN + TITLE_SPACE * scale;
    const float bottom = SIDE_MARGIN + AXIS_LABEL_SPACE * scale;
    const float left = left_panel_width() + SIDE_MARGIN;

    return PlotArea{
        left,
        top,
        static_cast<float>(GetScreenWidth()) - left - SIDE_MARGIN,
        static_cast<float>(GetScreenHeight()) - top - bottom,
    };
}

} // namespace

void run_interactive_phase() {
    open_interactive_window();

    Controls controls = default_controls();

    while (!interactive_window_should_close()) {
        begin_interactive_frame();

        const SelectedTrajectory selected = compute_selected_trajectory(controls);
        draw_controls_panel(controls, selected);

        const ThetaRangeCurve curve = compute_theta_range_curve(controls, selected);
        draw_theta_range_plot(curve);

        draw_trajectory_fan(controls, selected, curve.optimal_theta_degrees, current_fan_area());

        draw_reports_panel();

        end_interactive_frame();
    }

    close_interactive_window();
}
