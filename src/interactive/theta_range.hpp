#pragma once

#include "selected_trajectory.hpp"

#include <vector>

struct ThetaRangeCurve {
    std::vector<double> theta_degrees;
    std::vector<double> range;
    double optimal_theta_degrees;
    double optimal_range;
    double selected_theta_degrees;
    double selected_range;
    bool dt_criterion_violated;
};

ThetaRangeCurve compute_theta_range_curve(const Controls& controls, const SelectedTrajectory& selected);
