#include <doctest/doctest.h>

#include "sweep/grid.hpp"
#include "sweep/run_sweep.hpp"
#include "sweep/theta_optimal.hpp"

namespace {

// Only the fields find_theta_optimal_per_beta reads matter here.
GridPointResult point(std::size_t beta_index, double beta, double theta_degrees, double range_height) {
    return GridPointResult{beta_index, beta, theta_degrees, range_height, 0.0, false};
}

} // namespace

TEST_CASE("linspace spans both endpoints inclusively") {
    const std::vector<double> values = linspace(0.0, 1.0, 5);
    REQUIRE(values.size() == 5);
    CHECK(values.front() == doctest::Approx(0.0));
    CHECK(values.back() == doctest::Approx(1.0));
    CHECK(values[2] == doctest::Approx(0.5));
}

TEST_CASE("linspace with a single point returns the minimum") {
    const std::vector<double> values = linspace(3.0, 9.0, 1);
    REQUIRE(values.size() == 1);
    CHECK(values.front() == doctest::Approx(3.0));
}

TEST_CASE("logspace is geometric and hits its endpoints") {
    const std::vector<double> values = logspace(1.0, 1000.0, 4);
    REQUIRE(values.size() == 4);
    CHECK(values.front() == doctest::Approx(1.0));
    CHECK(values.back() == doctest::Approx(1000.0));
    CHECK(values[1] == doctest::Approx(10.0));
    CHECK(values[2] == doctest::Approx(100.0));
}

TEST_CASE("find_theta_optimal_per_beta picks the max-range angle within each beta group") {
    // Two contiguous beta groups. The best angle is deliberately neither the
    // first nor the last in its group, so the argmax and the group boundaries
    // both have to be right.
    const std::vector<GridPointResult> grid = {
        point(0, 0.1, 30.0, 40.0),
        point(0, 0.1, 44.0, 55.0), // best for beta 0.1
        point(0, 0.1, 60.0, 48.0),
        point(1, 2.0, 20.0, 18.0),
        point(1, 2.0, 33.0, 25.0), // best for beta 2.0
        point(1, 2.0, 40.0, 24.0),
    };

    const std::vector<ThetaOptimalCase> best = find_theta_optimal_per_beta(grid);

    REQUIRE(best.size() == 2);
    CHECK(best[0].beta == doctest::Approx(0.1));
    CHECK(best[0].theta_optimal_degrees == doctest::Approx(44.0));
    CHECK(best[0].range_at_optimal == doctest::Approx(55.0));
    CHECK(best[1].beta == doctest::Approx(2.0));
    CHECK(best[1].theta_optimal_degrees == doctest::Approx(33.0));
    CHECK(best[1].range_at_optimal == doctest::Approx(25.0));
}
