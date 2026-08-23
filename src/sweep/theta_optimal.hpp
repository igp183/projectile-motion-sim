#pragma once

#include "run_sweep.hpp"

#include <vector>

struct ThetaOptimalCase {
    double beta;
    double theta_optimal_degrees;
    double range_at_optimal;
};

std::vector<ThetaOptimalCase> find_theta_optimal_per_beta(const std::vector<std::vector<GridPointResult>>& grid_results);
