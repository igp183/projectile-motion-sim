#pragma once

#include "constants.hpp"
#include "launch_conditions.hpp"
#include "state.hpp"
#include "step.hpp"
#include "stopping_test.hpp"
#include "time_step.hpp"

#include <algorithm>
#include <cstddef>
#include <vector>

namespace projectile {

struct TrajectoryOutcome {
    StoppingTestOutcome velocity_symmetry_test;
    StoppingTestOutcome ground_crossing_test;
};

inline bool both_tests_have_fired(const TrajectoryOutcome& outcome) {
    return has_fired(outcome.velocity_symmetry_test) && has_fired(outcome.ground_crossing_test);
}

inline double range_of(const TrajectoryOutcome& outcome, bool use_velocity_symmetry = false) {
    const StoppingTestOutcome& test = use_velocity_symmetry ? outcome.velocity_symmetry_test : outcome.ground_crossing_test;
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
    const double launch_vertical_speed = previous.vy;

    TrajectoryOutcome outcome{};

    for (int step_index = 0; step_index < max_steps; ++step_index) {
        const State current = step(previous, dt, launch.drag);
        if (path) {
            path->push_back(current);
        }

        if (!has_fired(outcome.ground_crossing_test) && is_below_ground(current)) {
            outcome.ground_crossing_test = landing_from_ground_crossing(previous, current, step_index);
        }

        if (!has_fired(outcome.velocity_symmetry_test)
            && has_reached_launch_descent_speed(current, launch_vertical_speed)) {
            outcome.velocity_symmetry_test =
                landing_from_velocity_symmetry(previous, current, launch_vertical_speed, step_index);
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

// The path up to where the chosen test lands, with the last point snapped to
// the interpolated landing position.
inline std::vector<State> path_until_landing(const TrajectoryWithPath& result, bool use_velocity_symmetry = false) {
    const StoppingTestOutcome& test =
        use_velocity_symmetry ? result.outcome.velocity_symmetry_test : result.outcome.ground_crossing_test;

    if (!has_fired(test)) {
        return result.path;
    }

    // path[0] is the launch state, so the state after step i is path[i + 1].
    const std::size_t landing = static_cast<std::size_t>(test.step_index.value()) + 1;
    const std::size_t end = std::min(landing + 1, result.path.size());

    std::vector<State> path(result.path.begin(), result.path.begin() + static_cast<long>(end));
    if (test.range.has_value() && !path.empty()) {
        path.back().x = test.range.value();
        path.back().y = GROUND_HEIGHT;
    }
    return path;
}

}
