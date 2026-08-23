#pragma once

#include "projectile.hpp"

#include <vector>

struct GridPointResult {
    double beta;
    double theta_degrees;
    double range_height_test;
    double range_velocity_test;
    bool velocity_test_fired;
};

// results[b] holds every theta for beta_values[b].
std::vector<std::vector<GridPointResult>> run_sweep(
    const std::vector<double>& beta_values,
    const std::vector<projectile::Angle>& theta_values,
    double launch_speed
);
