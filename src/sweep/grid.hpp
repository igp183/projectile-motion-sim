#pragma once

#include "projectile.hpp"

#include <cstddef>
#include <vector>

// beta_index groups results back by beta.
struct GridPoint {
    std::size_t beta_index;
    double beta;
    projectile::Angle theta;
};

std::vector<double> linspace(double min_value, double max_value, std::size_t count);
std::vector<double> logspace(double min_value, double max_value, std::size_t count);

std::vector<projectile::Angle> angle_grid_degrees(double min_degrees, double max_degrees, std::size_t count);

std::vector<GridPoint> build_grid(
    const std::vector<double>& beta_values,
    const std::vector<projectile::Angle>& theta_values
);
