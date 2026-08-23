#include "sweep/sweep_phase.hpp"
#include "validation/convergence.hpp"
#include "validation/low_drag_limit.hpp"
#include "validation/report.hpp"

int main() {
    print_low_drag_limit_report(run_low_drag_limit_validation());
    print_convergence_report(run_convergence_validation());
    run_sweep_phase();
    return 0;
}
