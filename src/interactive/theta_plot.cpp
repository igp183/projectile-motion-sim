#include "theta_plot.hpp"

#include "layout.hpp"

#include "imgui.h"
#include "implot.h"

namespace {

// Matches raylib's GOLD and BLUE, used for the same trajectories in the
// fan view, so the two panels agree on what each color means.
const ImVec4 OPTIMAL_COLOR(1.0f, 0.796f, 0.0f, 1.0f);
const ImVec4 SELECTED_COLOR(0.0f, 0.475f, 0.945f, 1.0f);

ImPlotSpec marker_spec(const ImVec4& color) {
    ImPlotSpec spec;
    spec.Marker = ImPlotMarker_Circle;
    spec.MarkerSize = 6;
    spec.MarkerFillColor = color;
    spec.MarkerLineColor = color;
    return spec;
}

} // namespace

void draw_theta_range_plot(const ThetaRangeCurve& curve) {
    ImGui::SetNextWindowPos(ImVec2(10, panel_top(Panel::RangeVsAngle)), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(left_panel_width() - 20.0f, panel_height(Panel::RangeVsAngle)), ImGuiCond_Always);
    ImGui::Begin("Range vs angle");

    if (curve.dt_criterion_violated) {
        ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.2f, 1.0f), "dt/tau exceeds 1e-3 for some angles");
    }

    if (ImPlot::BeginPlot("d(theta)", ImVec2(-1, -1))) {
        ImPlot::SetupAxes("theta (deg)", "range (m)");
        ImPlot::PlotLine("range", curve.theta_degrees.data(), curve.range.data(), static_cast<int>(curve.theta_degrees.size()));

        const double optimal_theta[1] = {curve.optimal_theta_degrees};
        const double optimal_range[1] = {curve.optimal_range};
        ImPlot::PlotScatter("optimal", optimal_theta, optimal_range, 1, marker_spec(OPTIMAL_COLOR));

        const double selected_theta[1] = {curve.selected_theta_degrees};
        const double selected_range[1] = {curve.selected_range};
        ImPlot::PlotScatter("selected", selected_theta, selected_range, 1, marker_spec(SELECTED_COLOR));

        ImPlot::EndPlot();
    }

    ImGui::End();
}
