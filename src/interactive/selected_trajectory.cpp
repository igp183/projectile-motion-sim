#include "selected_trajectory.hpp"

#include <cmath>
#include <limits>

using namespace projectile;

SelectedTrajectory compute_selected_trajectory(const Controls& controls) {
    const DragParameter drag = drag_parameter_from_beta(controls.beta, controls.launch_speed);
    const LaunchConditions launch{controls.launch_speed, angle_from_degrees(controls.angle_degrees), drag};
    const TimeStep dt{controls.time_step_seconds};

    const double terminal_velocity = drag.value > 0.0
        ? std::sqrt(GRAVITATIONAL_ACCELERATION / drag.value)
        : std::numeric_limits<double>::infinity();

    return SelectedTrajectory{
        simulate_trajectory_with_path(launch, dt),
        drag.value,
        terminal_velocity,
    };
}
