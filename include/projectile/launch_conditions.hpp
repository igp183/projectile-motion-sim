#pragma once

#include "angle.hpp"
#include "constants.hpp"
#include "drag_parameter.hpp"
#include "state.hpp"
#include "time_step.hpp"

#include <cmath>

namespace projectile {

struct LaunchConditions {
    double launch_speed;
    Angle launch_angle;
    DragParameter drag;
};

inline State initial_state(const LaunchConditions& launch) {
    return State{
        0.0,
        0.0,
        launch.launch_speed * std::cos(launch.launch_angle.radians),
        launch.launch_speed * std::sin(launch.launch_angle.radians),
    };
}

// tau ~= 2 v0 sin(theta) / g, the drag-free flight time.
inline double estimate_drag_free_flight_time(const LaunchConditions& launch) {
    return 2.0 * launch.launch_speed * std::sin(launch.launch_angle.radians)
        / GRAVITATIONAL_ACCELERATION;
}

inline TimeStep derive_time_step(const LaunchConditions& launch) {
    return TimeStep{estimate_drag_free_flight_time(launch) * MAX_TIME_STEP_TO_FLIGHT_TIME_RATIO};
}

inline bool violates_time_step_criterion(TimeStep dt, double flight_time_estimate) {
    return dt.seconds > flight_time_estimate * MAX_TIME_STEP_TO_FLIGHT_TIME_RATIO;
}

}
