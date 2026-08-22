#include "convergence.hpp"

#include "projectile.hpp"

#include <cmath>

using namespace projectile;

namespace {

constexpr double LAUNCH_SPEED = 20.0; // m/s
constexpr double DRAG_BETA = 0.5;
constexpr double LAUNCH_ANGLE_DEGREES = 45.0;

double range_at(const LaunchConditions& launch, TimeStep dt) {
    return simulate_trajectory(launch, dt).height_test.range.value_or(0.0);
}

} // namespace

ConvergenceResult run_convergence_validation() {
    const DragParameter drag = drag_parameter_from_beta(DRAG_BETA, LAUNCH_SPEED);
    const LaunchConditions launch{LAUNCH_SPEED, angle_from_degrees(LAUNCH_ANGLE_DEGREES), drag};

    const TimeStep coarse_dt = derive_time_step(launch);
    const TimeStep medium_dt = half(coarse_dt);
    const TimeStep fine_dt = half(medium_dt);

    return ConvergenceResult{
        range_at(launch, coarse_dt),
        range_at(launch, medium_dt),
        range_at(launch, fine_dt),
    };
}

double first_refinement_change(const ConvergenceResult& result) {
    return std::abs(result.range_medium - result.range_coarse);
}

double second_refinement_change(const ConvergenceResult& result) {
    return std::abs(result.range_fine - result.range_medium);
}

double halving_ratio(const ConvergenceResult& result) {
    return first_refinement_change(result) / second_refinement_change(result);
}
