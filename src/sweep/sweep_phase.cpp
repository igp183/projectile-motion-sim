#include "sweep_phase.hpp"

#include "csv.hpp"
#include "grid.hpp"
#include "run_sweep.hpp"
#include "theta_optimal.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <omp.h>

namespace {

constexpr double LAUNCH_SPEED = 20.0; // m/s

constexpr double BETA_GRID_MIN = 1.0e-3;
constexpr double BETA_GRID_MAX = 5.0;
constexpr std::size_t BETA_GRID_COUNT = 50;

constexpr double THETA_GRID_MIN_DEGREES = 1.0;
constexpr double THETA_GRID_MAX_DEGREES = 89.0;
constexpr std::size_t THETA_GRID_COUNT = 881; // 0.1 deg step

const char* const OUTPUT_DIRECTORY = "output";
const char* const GRID_CSV_PATH = "output/sweep_grid.csv";
const char* const THETA_OPTIMAL_CSV_PATH = "output/theta_optimal.csv";

double elapsed_seconds_since(std::chrono::steady_clock::time_point start) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

}

void run_sweep_phase() {
    std::cout << "=== Phase 2: sweeping theta and beta ===\n";

    const std::vector<double> beta_values = logspace(BETA_GRID_MIN, BETA_GRID_MAX, BETA_GRID_COUNT);
    const std::vector<projectile::Angle> theta_values =
        angle_grid_degrees(THETA_GRID_MIN_DEGREES, THETA_GRID_MAX_DEGREES, THETA_GRID_COUNT);

    std::cout << "  " << beta_values.size() * theta_values.size() << " trajectories ("
              << beta_values.size() << " beta x " << theta_values.size() << " theta), "
              << omp_get_max_threads() << " threads\n";

    const auto start_time = std::chrono::steady_clock::now();
    const std::vector<std::vector<GridPointResult>> grid_results =
        run_sweep(beta_values, theta_values, LAUNCH_SPEED);
    std::cout << "  completed in " << elapsed_seconds_since(start_time) << " s\n";

    const std::vector<ThetaOptimalCase> theta_optimal_cases = find_theta_optimal_per_beta(grid_results);

    std::filesystem::create_directories(OUTPUT_DIRECTORY);
    write_grid_csv(GRID_CSV_PATH, grid_results);
    write_theta_optimal_csv(THETA_OPTIMAL_CSV_PATH, theta_optimal_cases);

    std::cout << "  wrote " << GRID_CSV_PATH << " and " << THETA_OPTIMAL_CSV_PATH << "\n";
}
