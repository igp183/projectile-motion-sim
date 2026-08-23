#pragma once

namespace projectile {

constexpr double GRAVITATIONAL_ACCELERATION = 9.81; // m/s^2

constexpr double PI = 3.14159265358979323846;

constexpr double GROUND_HEIGHT = 0.0; // m

constexpr double MAX_TIME_STEP_TO_FLIGHT_TIME_RATIO = 1.0e-3;

// Caps the simulation loop; trajectories land within about 1000 steps.
constexpr int DEFAULT_MAX_STEPS = 5'000;

}
