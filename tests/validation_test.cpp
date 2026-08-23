#include <doctest/doctest.h>

#include "projectile.hpp"
#include "validation/convergence.hpp"
#include "validation/low_drag_limit.hpp"

#include <cmath>

using namespace projectile;

// These assert the two physical/numerical guarantees the write-up relies on.
// The headless run prints the same numbers as diagnostics; here they gate.

TEST_CASE("low-drag limit: optimal angle approaches 45 deg as beta -> 0") {
    const std::vector<LowDragLimitCase> cases = run_low_drag_limit_validation();
    REQUIRE(cases.size() >= 2);

    // BETA_VALUES descend, so the last case is the weakest drag: it must sit
    // essentially at the drag-free 45 deg.
    CHECK(std::abs(cases.back().optimal_angle_degrees - 45.0) < 0.1);

    // Weaker drag can only raise the optimal angle toward 45, never past it.
    for (std::size_t i = 1; i < cases.size(); ++i) {
        CHECK(cases[i].beta < cases[i - 1].beta);
        CHECK(cases[i].optimal_angle_degrees >= cases[i - 1].optimal_angle_degrees - 1e-9);
        CHECK(cases[i].optimal_angle_degrees <= 45.0 + 1e-9);
    }
}

TEST_CASE("convergence: halving dt shows first-order behaviour (ratio ~ 2)") {
    const ConvergenceResult result = run_convergence_validation();

    // The answer settles: each refinement moves it less than the previous one.
    CHECK(first_refinement_change(result) > 0.0);
    CHECK(second_refinement_change(result) < first_refinement_change(result));

    // First-order Euler: the change should halve, i.e. the ratio is near 2.
    CHECK(halving_ratio(result) > 1.8);
    CHECK(halving_ratio(result) < 2.2);
}

TEST_CASE("strong drag: velocity-symmetry test never fires, height test still lands") {
    const double v0 = 20.0;
    const DragParameter drag = drag_parameter_from_beta(5.0, v0); // strong drag
    const LaunchConditions launch{v0, angle_from_degrees(45.0), drag};
    const TimeStep dt = derive_time_step(launch);

    const TrajectoryOutcome outcome = simulate_trajectory(launch, dt);

    // Under heavy drag the descent is not the mirror of the ascent, so the
    // velocity-symmetry test is expected to never trigger -- the height test
    // is what lands the projectile.
    CHECK(has_fired(outcome.height_test));
    CHECK_FALSE(has_fired(outcome.velocity_test));
    CHECK(outcome.height_test.range.value() > 0.0);
}
