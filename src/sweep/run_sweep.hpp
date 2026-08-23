#pragma once

#include "grid.hpp"

#include <vector>

struct GridPointResult {
    std::size_t beta_index;
    double beta;
    double theta_degrees;
    double range_height_test;
    double range_velocity_test;
    bool velocity_test_fired;
};

// Parallelised over grid cells.
std::vector<GridPointResult> run_sweep(const std::vector<GridPoint>& grid, double launch_speed);
