#include "run_sweep.hpp"

#include "projectile.hpp"

using namespace projectile;

namespace {

GridPointResult evaluate_grid_point(const GridPoint& point, double launch_speed) {
    const DragParameter drag = drag_parameter_from_beta(point.beta, launch_speed);
    const LaunchConditions launch{launch_speed, point.theta, drag};
    const TimeStep dt = derive_time_step(launch);
    const TrajectoryOutcome outcome = simulate_trajectory(launch, dt);

    return GridPointResult{
        point.beta_index,
        point.beta,
        to_degrees(point.theta),
        outcome.height_test.range.value_or(0.0),
        outcome.velocity_test.range.value_or(0.0),
        has_fired(outcome.velocity_test),
    };
}

}

std::vector<GridPointResult> run_sweep(const std::vector<GridPoint>& grid, double launch_speed) {
    std::vector<GridPointResult> results(grid.size());

    #pragma omp parallel for
    for (std::size_t i = 0; i < grid.size(); ++i) {
        results[i] = evaluate_grid_point(grid[i], launch_speed);
    }

    return results;
}
