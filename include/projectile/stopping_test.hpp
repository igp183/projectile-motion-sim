#pragma once

#include "constants.hpp"
#include "state.hpp"

#include <optional>

namespace projectile {

struct StoppingTestOutcome {
    std::optional<int> step_index;
    std::optional<double> range;
};

inline bool has_fired(const StoppingTestOutcome& outcome) {
    return outcome.step_index.has_value();
}

inline double interpolation_fraction(double value_before, double value_after, double threshold) {
    return (threshold - value_before) / (value_after - value_before);
}

inline double lerp(double start, double end, double fraction) {
    return start + fraction * (end - start);
}

// Evaluated only on the state after a step is taken.
inline StoppingTestOutcome landing_from_ground_crossing(const State& previous, const State& current, int step_index) {
    const double crossing_fraction = interpolation_fraction(previous.y, current.y, GROUND_HEIGHT);
    const double range = lerp(previous.x, current.x, crossing_fraction);
    return StoppingTestOutcome{step_index, range};
}

inline bool has_reached_launch_descent_speed(const State& current, double launch_vertical_speed) {
    return current.vy <= -launch_vertical_speed;
}

inline StoppingTestOutcome landing_from_velocity_symmetry(
    const State& previous,
    const State& current,
    double launch_vertical_speed,
    int step_index
) {
    const double crossing_fraction =
        interpolation_fraction(previous.vy, current.vy, -launch_vertical_speed);
    const double range = lerp(previous.x, current.x, crossing_fraction);
    return StoppingTestOutcome{step_index, range};
}

}
