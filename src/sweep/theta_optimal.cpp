#include "theta_optimal.hpp"

namespace {

bool is_better_than(const GridPointResult& candidate, const GridPointResult& current_best) {
    return candidate.range_height_test > current_best.range_height_test;
}

ThetaOptimalCase to_theta_optimal_case(const GridPointResult& best) {
    return ThetaOptimalCase{best.beta, best.theta_degrees, best.range_height_test};
}

// Finds the end of the contiguous run sharing begin_index's beta.
std::size_t end_of_beta_group(const std::vector<GridPointResult>& grid_results, std::size_t begin_index) {
    std::size_t end_index = begin_index;
    while (end_index < grid_results.size()
           && grid_results[end_index].beta_index == grid_results[begin_index].beta_index) {
        ++end_index;
    }
    return end_index;
}

std::size_t best_index_in_range(const std::vector<GridPointResult>& grid_results, std::size_t begin_index, std::size_t end_index) {
    std::size_t best_index = begin_index;
    for (std::size_t i = begin_index; i < end_index; ++i) {
        if (is_better_than(grid_results[i], grid_results[best_index])) {
            best_index = i;
        }
    }
    return best_index;
}

}

std::vector<ThetaOptimalCase> find_theta_optimal_per_beta(const std::vector<GridPointResult>& grid_results) {
    std::vector<ThetaOptimalCase> cases;

    std::size_t group_begin = 0;
    while (group_begin < grid_results.size()) {
        const std::size_t group_end = end_of_beta_group(grid_results, group_begin);
        const std::size_t best_index = best_index_in_range(grid_results, group_begin, group_end);

        cases.push_back(to_theta_optimal_case(grid_results[best_index]));

        group_begin = group_end;
    }

    return cases;
}
