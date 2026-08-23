#include "run_sweep.hpp"

#include <cstddef>

using namespace projectile;

namespace {

GridPointResult evaluate_grid_point(double beta, Angle theta, double launch_speed) {
    const DragParameter drag = drag_parameter_from_beta(beta, launch_speed);
    const LaunchConditions launch{launch_speed, theta, drag};
    const TimeStep dt = derive_time_step(launch);
    const TrajectoryOutcome outcome = simulate_trajectory(launch, dt);

    return GridPointResult{
        beta,
        to_degrees(theta),
        range_of(outcome),
        range_of(outcome, true),
        has_fired(outcome.velocity_symmetry_test),
    };
}

} // namespace

std::vector<std::vector<GridPointResult>> run_sweep(
    const std::vector<double>& beta_values,
    const std::vector<projectile::Angle>& theta_values,
    double launch_speed
) {
    const std::size_t beta_count = beta_values.size();
    const std::size_t theta_count = theta_values.size();

    std::vector<std::vector<GridPointResult>> results(beta_count, std::vector<GridPointResult>(theta_count));

    #pragma omp parallel for
    for (std::size_t i = 0; i < beta_count * theta_count; ++i) {
        const std::size_t b = i / theta_count;
        const std::size_t t = i % theta_count;
        results[b][t] = evaluate_grid_point(beta_values[b], theta_values[t], launch_speed);
    }

    return results;
}
