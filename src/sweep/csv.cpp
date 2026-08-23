#include "csv.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>

namespace {

constexpr int CSV_PRECISION = 6;

bool open_for_writing(std::ofstream& file, const std::string& file_path) {
    file.open(file_path);
    if (!file.is_open()) {
        std::cerr << "error: could not open " << file_path << " for writing\n";
        return false;
    }
    file << std::fixed << std::setprecision(CSV_PRECISION);
    return true;
}

}

void write_grid_csv(const std::string& file_path, const std::vector<std::vector<GridPointResult>>& grid_results) {
    std::ofstream file;
    if (!open_for_writing(file, file_path)) {
        return;
    }

    file << "beta,theta_degrees,range_height_test,range_velocity_test,velocity_test_fired\n";

    for (const std::vector<GridPointResult>& row : grid_results) {
        for (const GridPointResult& result : row) {
            file << result.beta << ','
                 << result.theta_degrees << ','
                 << result.range_height_test << ','
                 << result.range_velocity_test << ','
                 << (result.velocity_test_fired ? 1 : 0) << '\n';
        }
    }
}

void write_theta_optimal_csv(const std::string& file_path, const std::vector<ThetaOptimalCase>& cases) {
    std::ofstream file;
    if (!open_for_writing(file, file_path)) {
        return;
    }

    file << "beta,theta_optimal_degrees,range_at_optimal\n";

    for (const ThetaOptimalCase& validation_case : cases) {
        file << validation_case.beta << ','
             << validation_case.theta_optimal_degrees << ','
             << validation_case.range_at_optimal << '\n';
    }
}
