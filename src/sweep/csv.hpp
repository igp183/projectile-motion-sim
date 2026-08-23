#pragma once

#include "run_sweep.hpp"
#include "theta_optimal.hpp"

#include <string>
#include <vector>

void write_grid_csv(const std::string& file_path, const std::vector<std::vector<GridPointResult>>& grid_results);
void write_theta_optimal_csv(const std::string& file_path, const std::vector<ThetaOptimalCase>& cases);
