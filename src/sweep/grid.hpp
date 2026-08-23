#pragma once

#include "projectile.hpp"

#include <cstddef>
#include <vector>

std::vector<double> linspace(double min_value, double max_value, std::size_t count);
std::vector<double> logspace(double min_value, double max_value, std::size_t count);

std::vector<projectile::Angle> angle_grid_degrees(double min_degrees, double max_degrees, std::size_t count);
