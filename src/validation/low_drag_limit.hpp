#pragma once

#include <vector>

// Validation (a) from Section 5.6: as beta -> 0, the optimal launch
// angle should approach 45 degrees.

struct LowDragLimitCase {
    double beta;
    double optimal_angle_degrees;
};

std::vector<LowDragLimitCase> run_low_drag_limit_validation();
