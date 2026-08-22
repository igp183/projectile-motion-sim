// Phase 1: physics core validation. Runs the two checks from Section 5.6
// of the write-up before anything else gets built on top of the core.

#include "validation/convergence.hpp"
#include "validation/low_drag_limit.hpp"
#include "validation/report.hpp"

int main() {
    print_low_drag_limit_report(run_low_drag_limit_validation());
    print_convergence_report(run_convergence_validation());
    return 0;
}
