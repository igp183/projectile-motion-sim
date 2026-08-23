#pragma once

#include "controls.hpp"
#include "projectile.hpp"

struct SelectedTrajectory {
    projectile::TrajectoryWithPath simulation;
    double drag_parameter_k;
    double terminal_velocity;
};

SelectedTrajectory compute_selected_trajectory(const Controls& controls);
