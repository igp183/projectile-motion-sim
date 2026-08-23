#pragma once

#include "constants.hpp"

#include <cmath>

namespace projectile {

struct State {
    double x;
    double y;
    double vx;
    double vy;
};

inline double speed(const State& state) {
    return std::sqrt(state.vx * state.vx + state.vy * state.vy);
}

inline bool is_below_ground(const State& state) {
    return state.y <= GROUND_HEIGHT;
}

}
