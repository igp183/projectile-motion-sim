#pragma once

#include "convergence.hpp"
#include "low_drag_limit.hpp"

#include <vector>

void print_low_drag_limit_report(const std::vector<LowDragLimitCase>& cases);
void print_convergence_report(const ConvergenceResult& result);
