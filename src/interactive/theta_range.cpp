#include "theta_range.hpp"

#include "projectile.hpp"

using namespace projectile;

namespace {

constexpr double THETA_MIN_DEGREES = 1.0;
constexpr double THETA_MAX_DEGREES = 89.0;
constexpr int THETA_POINT_COUNT = 90;

double range_for(const Controls& controls, double theta_degrees, bool& dt_criterion_violated) {
    const DragParameter drag = drag_parameter_from_beta(controls.beta, controls.launch_speed);
    const LaunchConditions launch{controls.launch_speed, angle_from_degrees(theta_degrees), drag};
    const TimeStep dt{controls.time_step_seconds};

    if (violates_time_step_criterion(dt, estimate_drag_free_flight_time(launch))) {
        dt_criterion_violated = true;
    }

    const TrajectoryOutcome outcome = simulate_trajectory(launch, dt);
    const StoppingTestOutcome& chosen = controls.use_velocity_test ? outcome.velocity_test : outcome.height_test;
    return chosen.range.value_or(0.0);
}

double range_of_selected(const Controls& controls, const SelectedTrajectory& selected) {
    const StoppingTestOutcome& chosen = controls.use_velocity_test
        ? selected.simulation.outcome.velocity_test
        : selected.simulation.outcome.height_test;
    return chosen.range.value_or(0.0);
}

} // namespace

ThetaRangeCurve compute_theta_range_curve(const Controls& controls, const SelectedTrajectory& selected) {
    ThetaRangeCurve curve;
    curve.dt_criterion_violated = false;
    curve.optimal_range = -1.0;

    for (int i = 0; i < THETA_POINT_COUNT; ++i) {
        const double fraction = static_cast<double>(i) / (THETA_POINT_COUNT - 1);
        const double theta_degrees = THETA_MIN_DEGREES + fraction * (THETA_MAX_DEGREES - THETA_MIN_DEGREES);
        const double range = range_for(controls, theta_degrees, curve.dt_criterion_violated);

        curve.theta_degrees.push_back(theta_degrees);
        curve.range.push_back(range);

        if (range > curve.optimal_range) {
            curve.optimal_range = range;
            curve.optimal_theta_degrees = theta_degrees;
        }
    }

    curve.selected_theta_degrees = controls.angle_degrees;
    curve.selected_range = range_of_selected(controls, selected);

    return curve;
}
