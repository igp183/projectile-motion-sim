#pragma once

struct ConvergenceResult {
    double range_coarse; // range at dt
    double range_medium; // range at dt/2
    double range_fine;   // range at dt/4
};

ConvergenceResult run_convergence_validation();

double first_refinement_change(const ConvergenceResult& result);
double second_refinement_change(const ConvergenceResult& result);
double halving_ratio(const ConvergenceResult& result);
