#pragma once

namespace projectile {

struct TimeStep {
    double seconds;
};

inline TimeStep half(TimeStep dt) {
    return TimeStep{dt.seconds / 2.0};
}

}
