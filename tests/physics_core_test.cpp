#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "projectile.hpp"

using namespace projectile;

TEST_CASE("lerp interpolates linearly between endpoints") {
    CHECK(lerp(0.0, 10.0, 0.0) == doctest::Approx(0.0));
    CHECK(lerp(0.0, 10.0, 1.0) == doctest::Approx(10.0));
    CHECK(lerp(0.0, 10.0, 0.5) == doctest::Approx(5.0));
    CHECK(lerp(2.0, 4.0, 0.25) == doctest::Approx(2.5));
}

TEST_CASE("interpolation_fraction locates where a threshold is crossed") {
    CHECK(interpolation_fraction(-1.0, 1.0, 0.0) == doctest::Approx(0.5));
    CHECK(interpolation_fraction(0.0, 10.0, 2.5) == doctest::Approx(0.25));

    // lerp inverts it: the fraction recovers the threshold.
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

    CHECK(k.value == doctest::Approx(beta * GRAVITATIONAL_ACCELERATION / (v0 * v0)));
    CHECK(k.value * v0 * v0 / GRAVITATIONAL_ACCELERATION == doctest::Approx(beta));
    CHECK(drag_parameter_from_beta(0.0, v0).value == doctest::Approx(0.0));
}

TEST_CASE("path_until_landing ends exactly at the interpolated landing point") {
    const LaunchConditions launch{20.0, angle_from_degrees(45.0), drag_parameter_from_beta(0.1, 20.0)};
    const TrajectoryWithPath result = simulate_trajectory_with_path(launch, derive_time_step(launch));

    const std::vector<State> path = path_until_landing(result);

    REQUIRE(!path.empty());
    CHECK(path.size() <= result.path.size());
    CHECK(path.back().y == doctest::Approx(GROUND_HEIGHT));
    CHECK(path.back().x == doctest::Approx(range_of(result.outcome)));
}
