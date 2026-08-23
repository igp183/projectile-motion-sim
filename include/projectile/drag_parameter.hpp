#pragma once

#include "constants.hpp"

namespace projectile {

// k = C/m, the combined drag coefficient.
struct DragParameter {
    double value;
};

// beta = k * v0^2 / g: the dimensionless ratio of drag to gravity.
inline DragParameter drag_parameter_from_beta(double beta, double launch_speed) {
    return DragParameter{beta * GRAVITATIONAL_ACCELERATION / (launch_speed * launch_speed)};
}

}
