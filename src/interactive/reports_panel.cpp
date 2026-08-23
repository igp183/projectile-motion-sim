#include "reports_panel.hpp"

#include "layout.hpp"

#include "sweep/csv.hpp"
#include "sweep/grid.hpp"
#include "sweep/run_sweep.hpp"
#include "sweep/theta_optimal.hpp"
#include "validation/convergence.hpp"
#include "validation/low_drag_limit.hpp"

#include "imgui.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <optional>
#include <string>

namespace {

constexpr double LAUNCH_SPEED = 20.0;
constexpr double BETA_GRID_MIN = 1.0e-3;
constexpr double BETA_GRID_MAX = 5.0;
constexpr std::size_t BETA_GRID_COUNT = 50;
constexpr double THETA_GRID_MIN_DEGREES = 1.0;
constexpr double THETA_GRID_MAX_DEGREES = 89.0;
constexpr std::size_t THETA_GRID_COUNT = 881;
const char* const GRID_CSV_PATH = "output/sweep_grid.csv";
const char* const THETA_OPTIMAL_CSV_PATH = "output/theta_optimal.csv";

void draw_low_drag_limit_results(const std::vector<LowDragLimitCase>& cases) {
    if (ImGui::BeginTable("low_drag_limit", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableSetupColumn("beta");
        ImGui::TableSetupColumn("optimal angle (deg)");
        ImGui::TableHeadersRow();

        for (const LowDragLimitCase& validation_case : cases) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%.4f", validation_case.beta);
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%.2f", validation_case.optimal_angle_degrees);
        }

        ImGui::EndTable();
    }
}

void draw_convergence_results(const ConvergenceResult& result) {
    ImGui::Text("range(dt)   = %.4f m", result.range_coarse);
    ImGui::Text("range(dt/2) = %.4f m", result.range_medium);
    ImGui::Text("range(dt/4) = %.4f m", result.range_fine);
    ImGui::Text("halving ratio (want ~2): %.4f", halving_ratio(result));
}

std::string run_sweep_and_export() {
    const std::vector<double> beta_values = logspace(BETA_GRID_MIN, BETA_GRID_MAX, BETA_GRID_COUNT);
    const std::vector<projectile::Angle> theta_values =
        angle_grid_degrees(THETA_GRID_MIN_DEGREES, THETA_GRID_MAX_DEGREES, THETA_GRID_COUNT);
    const std::size_t trajectory_count = beta_values.size() * theta_values.size();

    const auto start = std::chrono::steady_clock::now();
    const std::vector<std::vector<GridPointResult>> results = run_sweep(beta_values, theta_values, LAUNCH_SPEED);
    const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

    const std::vector<ThetaOptimalCase> theta_optimal = find_theta_optimal_per_beta(results);

    std::filesystem::create_directories("output");
    write_grid_csv(GRID_CSV_PATH, results);
    write_theta_optimal_csv(THETA_OPTIMAL_CSV_PATH, theta_optimal);

    char message[256];
    std::snprintf(
        message,
        sizeof(message),
        "%zu trajectories in %.3f s.\nWrote %s\nand %s.",
        trajectory_count,
        elapsed,
        GRID_CSV_PATH,
        THETA_OPTIMAL_CSV_PATH
    );
    return std::string(message);
}

} // namespace

void draw_reports_panel() {
    static std::optional<std::vector<LowDragLimitCase>> low_drag_limit_results;
    static std::optional<ConvergenceResult> convergence_result;
    static std::optional<std::string> sweep_status;

    ImGui::SetNextWindowPos(ImVec2(10, panel_top(Panel::Reports)), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(left_panel_width() - 20.0f, panel_height(Panel::Reports)), ImGuiCond_Always);
    ImGui::Begin("Reports");
    ImGui::TextWrapped("Runs the same checks and export as ./build/projectile-motion-sim --headless.");

    ImGui::SeparatorText("Validations");
    ImGui::TextWrapped("(a) optimal angle should approach 45 deg as beta shrinks. (b) refining dt should roughly halve the range's error each time.");
    if (ImGui::Button("Run validations")) {
        low_drag_limit_results = run_low_drag_limit_validation();
        convergence_result = run_convergence_validation();
    }
    if (low_drag_limit_results.has_value() && convergence_result.has_value()) {
        draw_low_drag_limit_results(low_drag_limit_results.value());
        ImGui::Spacing();
        draw_convergence_results(convergence_result.value());
    }

    ImGui::SeparatorText("Sweep");
    ImGui::TextWrapped("Runs the full (beta, theta) grid in parallel and exports it to CSV for the report.");
    if (ImGui::Button("Run sweep + export CSV")) {
        sweep_status = run_sweep_and_export();
    }
    if (sweep_status.has_value()) {
        ImGui::TextWrapped("%s", sweep_status.value().c_str());
    }

    ImGui::End();
}
