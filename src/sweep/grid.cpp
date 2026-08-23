#include "grid.hpp"

#include <cmath>

std::vector<double> linspace(double min_value, double max_value, std::size_t count) {
    std::vector<double> values;
    values.reserve(count);

    if (count == 1) {
        values.push_back(min_value);
        return values;
    }

    const double step = (max_value - min_value) / static_cast<double>(count - 1);
    for (std::size_t i = 0; i < count; ++i) {
        values.push_back(min_value + step * static_cast<double>(i));
    }

    return values;
}

std::vector<double> logspace(double min_value, double max_value, std::size_t count) {
    const std::vector<double> exponents = linspace(std::log10(min_value), std::log10(max_value), count);

    std::vector<double> values;
    values.reserve(exponents.size());
    for (double exponent : exponents) {
        values.push_back(std::pow(10.0, exponent));
    }

    return values;
}

std::vector<projectile::Angle> angle_grid_degrees(double min_degrees, double max_degrees, std::size_t count) {
    const std::vector<double> degrees = linspace(min_degrees, max_degrees, count);

    std::vector<projectile::Angle> angles;
    angles.reserve(degrees.size());
    for (double degrees_value : degrees) {
        angles.push_back(projectile::angle_from_degrees(degrees_value));
    }

    return angles;
}

std::vector<GridPoint> build_grid(
    const std::vector<double>& beta_values,
    const std::vector<projectile::Angle>& theta_values
) {
    std::vector<GridPoint> grid;
    grid.reserve(beta_values.size() * theta_values.size());

    for (std::size_t beta_index = 0; beta_index < beta_values.size(); ++beta_index) {
        for (const projectile::Angle& theta : theta_values) {
            grid.push_back(GridPoint{beta_index, beta_values[beta_index], theta});
        }
    }

    return grid;
}
