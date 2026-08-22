#include "report.hpp"

#include <iomanip>
#include <iostream>

void print_low_drag_limit_report(const std::vector<LowDragLimitCase>& cases) {
    std::cout << "=== Validation (a): beta -> 0 should give optimal angle -> 45 deg ===\n";

    for (const LowDragLimitCase& validation_case : cases) {
        std::cout << "  beta = " << std::setw(10) << std::defaultfloat << validation_case.beta
                  << "   optimal angle = " << std::fixed << std::setprecision(2)
                  << validation_case.optimal_angle_degrees << " deg\n";
    }
    std::cout << '\n';
}

void print_convergence_report(const ConvergenceResult& result) {
    std::cout << "=== Validation (b): refining dt should show first-order convergence ===\n";
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "  range(dt)     = " << result.range_coarse << " m\n";
    std::cout << "  range(dt/2)   = " << result.range_medium << " m\n";
    std::cout << "  range(dt/4)   = " << result.range_fine << " m\n";
    std::cout << "  |change 1->2| = " << first_refinement_change(result) << " m\n";
    std::cout << "  |change 2->3| = " << second_refinement_change(result) << " m\n";
    std::cout << "  ratio (expect ~2 for first-order convergence) = "
              << halving_ratio(result) << '\n';
}
