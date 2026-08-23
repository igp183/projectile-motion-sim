#pragma once

#include "constants.hpp"
#include "launch_conditions.hpp"
#include "state.hpp"
#include "step.hpp"
#include "stopping_test.hpp"
#include "time_step.hpp"

#include <vector>

namespace projectile {

struct TrajectoryOutcome {
    StoppingTestOutcome velocity_test;
    StoppingTestOutcome height_test;
};

inline bool both_tests_have_fired(const TrajectoryOutcome& outcome) {
    return has_fired(outcome.velocity_test) && has_fired(outcome.height_test);
}

inline double range_of(const TrajectoryOutcome& outcome, bool use_velocity_test = false) {
    const StoppingTestOutcome& test = use_velocity_test ? outcome.velocity_test : outcome.height_test;
    return test.range.value_or(0.0);
}

namespace detail {

inline TrajectoryOutcome simulate_trajectory(
    const LaunchConditions& launch,
    TimeStep dt,
    int max_steps,
    std::vector<State>* path
) {
    State previous = initial_state(launch);
    if (path) {
        path->push_back(previous);
    }
    const double initial_vertical_speed = previous.vy;

    TrajectoryOutcome outcome{};

    for (int step_index = 0; step_index < max_steps; ++step_index) {
        const State current = step(previous, dt, launch.drag);
        if (path) {
            path->push_back(current);
        }

        if (!has_fired(outcome.height_test) && is_below_ground(current)) {
            outcome.height_test = make_height_test_outcome(previous, current, step_index);
        }

        if (!has_fired(outcome.velocity_test)
            && has_crossed_velocity_threshold(current, initial_vertical_speed)) {
            outcome.velocity_test =
                make_velocity_test_outcome(previous, current, initial_vertical_speed, step_index);
        }

        if (both_tests_have_fired(outcome)) {
            return outcome;
        }

        previous = current;
    }

    return outcome;
}

} // namespace detail

// The velocity test can fail to fire for strong drag.
inline TrajectoryOutcome simulate_trajectory(
    const LaunchConditions& launch,
    TimeStep dt,
    int max_steps = DEFAULT_MAX_STEPS
) {
    return detail::simulate_trajectory(launch, dt, max_steps, nullptr);
}

struct TrajectoryWithPath {
    TrajectoryOutcome outcome;
    std::vector<State> path;
};

inline TrajectoryWithPath simulate_trajectory_with_path(
    const LaunchConditions& launch,
    TimeStep dt,
    int max_steps = DEFAULT_MAX_STEPS
) {
    std::vector<State> path;
    TrajectoryOutcome outcome = detail::simulate_trajectory(launch, dt, max_steps, &path);
    return TrajectoryWithPath{outcome, std::move(path)};
}

}
