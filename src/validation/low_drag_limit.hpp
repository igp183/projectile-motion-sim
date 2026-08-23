#pragma once

#include <vector>

struct LowDragLimitCase {
    double beta;
    double optimal_angle_degrees;
};

std::vector<LowDragLimitCase> run_low_drag_limit_validation();
