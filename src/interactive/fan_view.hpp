#pragma once

#include "controls.hpp"
#include "selected_trajectory.hpp"

struct PlotArea {
    float x;
    float y;
    float width;
    float height;
};

void draw_trajectory_fan(
    const Controls& controls,
    const SelectedTrajectory& selected,
    double optimal_theta_degrees,
    const PlotArea& area
);
