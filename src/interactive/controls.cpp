#include "controls.hpp"

#include "layout.hpp"
#include "selected_trajectory.hpp"

#include "imgui.h"

#include <limits>

namespace {

void help_marker(const char* description) {
    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 24.0f);
        ImGui::TextUnformatted(description);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
}

// The trajectory drawn in blue in the fan view and marked "selected" in
// the plot: whatever the angle slider above is currently set to.
void draw_selected_readout(const SelectedTrajectory& selected) {
    ImGui::SeparatorText("Selected trajectory (blue, at the angle above)");

    ImGui::Text("drag coefficient k = %.4f 1/m", selected.drag_parameter_k);
    if (selected.terminal_velocity < std::numeric_limits<double>::infinity()) {
        ImGui::Text("terminal velocity = %.2f m/s", selected.terminal_velocity);
    } else {
        ImGui::Text("terminal velocity = infinite (no drag)");
    }

    const projectile::TrajectoryOutcome& outcome = selected.simulation.outcome;

    if (outcome.ground_crossing_test.range.has_value()) {
        ImGui::Text("range, height test:   %.2f m", outcome.ground_crossing_test.range.value());
    }

    if (outcome.velocity_symmetry_test.range.has_value()) {
        const double height_range = outcome.ground_crossing_test.range.value_or(0.0);
        const double velocity_range = outcome.velocity_symmetry_test.range.value();
        const double percent_difference =
            height_range != 0.0 ? 100.0 * (velocity_range - height_range) / height_range : 0.0;
        ImGui::Text("range, velocity test: %.2f m (%+.1f%% vs height test)", velocity_range, percent_difference);
    } else {
        ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.2f, 1.0f), "range, velocity test: never fired (strong drag)");
    }
}

} // namespace

Controls default_controls() {
    return Controls{0.3f, 20.0f, 0.003f, 45.0f, false};
}

void draw_controls_panel(Controls& controls, const SelectedTrajectory& selected) {
    ImGui::SetNextWindowPos(ImVec2(10, panel_top(Panel::Controls)), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(left_panel_width() - 20.0f, panel_height(Panel::Controls)), ImGuiCond_Always);
    ImGui::Begin("Controls");

    ImGui::TextDisabled("Ctrl+click or double-click a slider to type an exact value.");

    ImGui::SliderFloat("beta", &controls.beta, 0.0f, 5.0f, "%.3f");
    help_marker("Dimensionless drag strength: beta = k v0^2 / g. 0 means no drag.");

    ImGui::SliderFloat("v0 (m/s)", &controls.launch_speed, 5.0f, 50.0f, "%.1f");

    ImGui::SliderFloat("dt (s)", &controls.time_step_seconds, 0.0002f, 0.02f, "%.5f", ImGuiSliderFlags_Logarithmic);
    help_marker("Euler step size. Too large relative to the flight time makes the simulation inaccurate.");

    ImGui::SliderFloat("angle (deg)", &controls.angle_degrees, 1.0f, 89.0f, "%.1f");

    ImGui::Checkbox("stop on velocity test", &controls.use_velocity_symmetry);
    help_marker(
        "Chooses which stopping test decides where the drawn trajectories land: the direct height test, "
        "or the velocity-based test, which can overshoot or never fire under drag."
    );

    draw_selected_readout(selected);

    ImGui::End();
}
