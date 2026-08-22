#pragma once

// Validation (b) from Section 5.6: refining dt -> dt/2 -> dt/4 should
// show first-order convergence, i.e. the change between successive
// refinements should roughly halve each time.

struct ConvergenceResult {
    double range_coarse; // range at dt
    double range_medium; // range at dt/2
    double range_fine;   // range at dt/4
};

ConvergenceResult run_convergence_validation();

double first_refinement_change(const ConvergenceResult& result);
double second_refinement_change(const ConvergenceResult& result);

// Ratio of successive refinement changes; should be close to 2 for a
// first-order method like Euler's.
double halving_ratio(const ConvergenceResult& result);
