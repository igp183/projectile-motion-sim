#pragma once

#include "constants.hpp"

namespace projectile {

struct Angle {
    double radians;
};

inline Angle angle_from_degrees(double degrees) {
    return Angle{degrees * PI / 180.0};
}

inline Angle angle_from_radians(double radians) {
    return Angle{radians};
}

inline double to_degrees(Angle angle) {
    return angle.radians * 180.0 / PI;
}

}
