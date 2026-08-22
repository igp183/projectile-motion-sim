#include "low_drag_limit.hpp"

#include "projectile.hpp"

using namespace projectile;

namespace {

constexpr double LAUNCH_SPEED = 20.0; // m/s

constexpr double ANGLE_SEARCH_MIN_DEGREES = 1.0;
constexpr double ANGLE_SEARCH_MAX_DEGREES = 89.0;
constexpr double ANGLE_SEARCH_STEP_DEGREES = 0.1;

const std::vector<double> BETA_VALUES = {1.0, 0.1, 0.01, 0.001, 0.0001};

// The height test always fires (gravity eventually wins), so it is the
// one used as "the range" here; the velocity test is exercised inside
// simulate_trajectory but is not needed for this validation.
double range_at_angle(double angle_degrees, DragParameter drag) {
    const LaunchConditions launch{LAUNCH_SPEED, angle_from_degrees(angle_degrees), drag};
    const TimeStep dt = derive_time_step(launch);
    return simulate_trajectory(launch, dt).height_test.range.value_or(0.0);
}

double find_optimal_angle_degrees(DragParameter drag) {
    double best_angle_degrees = ANGLE_SEARCH_MIN_DEGREES;
    double best_range = range_at_angle(best_angle_degrees, drag);

    for (double angle_degrees = ANGLE_SEARCH_MIN_DEGREES;
         angle_degrees <= ANGLE_SEARCH_MAX_DEGREES;
         angle_degrees += ANGLE_SEARCH_STEP_DEGREES) {
        const double range = range_at_angle(angle_degrees, drag);
        if (range > best_range) {
            best_range = range;
            best_angle_degrees = angle_degrees;
        }
    }

    return best_angle_degrees;
}

} // namespace

std::vector<LowDragLimitCase> run_low_drag_limit_validation() {
    std::vector<LowDragLimitCase> cases;

    for (double beta : BETA_VALUES) {
        const DragParameter drag = drag_parameter_from_beta(beta, LAUNCH_SPEED);
        cases.push_back(LowDragLimitCase{beta, find_optimal_angle_degrees(drag)});
    }

    return cases;
}
