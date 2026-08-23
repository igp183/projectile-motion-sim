#include "theta_optimal.hpp"

#include <algorithm>

namespace {

const GridPointResult& longest_range(const std::vector<GridPointResult>& row) {
    return *std::max_element(
        row.begin(),
        row.end(),
        [](const GridPointResult& a, const GridPointResult& b) {
            return a.range_height_test < b.range_height_test;
        }
    );
}

} // namespace

std::vector<ThetaOptimalCase> find_theta_optimal_per_beta(const std::vector<std::vector<GridPointResult>>& grid_results) {
    std::vector<ThetaOptimalCase> cases;
    cases.reserve(grid_results.size());

    for (const std::vector<GridPointResult>& row : grid_results) {
        const GridPointResult& best = longest_range(row);
        cases.push_back(ThetaOptimalCase{best.beta, best.theta_degrees, best.range_height_test});
    }

    return cases;
}
