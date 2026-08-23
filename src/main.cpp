#include "interactive/interactive_phase.hpp"
#include "sweep/sweep_phase.hpp"
#include "validation/convergence.hpp"
#include "validation/low_drag_limit.hpp"
#include "validation/report.hpp"

#include <cstring>

namespace {

bool has_headless_flag(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--headless") == 0) {
            return true;
        }
    }
    return false;
}

} // namespace

int main(int argc, char** argv) {
    if (has_headless_flag(argc, argv)) {
        print_low_drag_limit_report(run_low_drag_limit_validation());
        print_convergence_report(run_convergence_validation());
        run_sweep_phase();
        return 0;
    }

    run_interactive_phase();
    return 0;
}
