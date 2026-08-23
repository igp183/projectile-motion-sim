#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "projectile.hpp"

using namespace projectile;

// The crossing interpolation: a sign or off-by-one error here would bias
// every reported range, and would never be visible by eye.

TEST_CASE("lerp interpolates linearly between endpoints") {
    CHECK(lerp(0.0, 10.0, 0.0) == doctest::Approx(0.0));
    CHECK(lerp(0.0, 10.0, 1.0) == doctest::Approx(10.0));
    CHECK(lerp(0.0, 10.0, 0.5) == doctest::Approx(5.0));
    CHECK(lerp(2.0, 4.0, 0.25) == doctest::Approx(2.5));
}

TEST_CASE("interpolation_fraction locates where a threshold is crossed") {
    // halfway between -1 and 1 is where 0 is crossed
    CHECK(interpolation_fraction(-1.0, 1.0, 0.0) == doctest::Approx(0.5));
    // a quarter of the way from 0 up to 10 reaches 2.5
    CHECK(interpolation_fraction(0.0, 10.0, 2.5) == doctest::Approx(0.25));
    // lerp is its inverse: the fraction recovers the threshold
    const double fraction = interpolation_fraction(3.0, 7.0, 6.0);
    CHECK(lerp(3.0, 7.0, fraction) == doctest::Approx(6.0));
}

TEST_CASE("speed is the Euclidean norm of the velocity") {
    CHECK(speed(State{0.0, 0.0, 3.0, 4.0}) == doctest::Approx(5.0));
    CHECK(speed(State{0.0, 0.0, 0.0, 0.0}) == doctest::Approx(0.0));
}

TEST_CASE("drag_parameter_from_beta inverts beta = k v0^2 / g") {
    const double beta = 0.5;
    const double v0 = 20.0;
    const DragParameter k = drag_parameter_from_beta(beta, v0);

    // k = beta g / v0^2
    CHECK(k.value == doctest::Approx(beta * GRAVITATIONAL_ACCELERATION / (v0 * v0)));
    // round-trip: beta recovered from k
    CHECK(k.value * v0 * v0 / GRAVITATIONAL_ACCELERATION == doctest::Approx(beta));
    // no drag maps to no k
    CHECK(drag_parameter_from_beta(0.0, v0).value == doctest::Approx(0.0));
}
