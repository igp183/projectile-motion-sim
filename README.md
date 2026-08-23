# projectile-motion-sim

Projectile motion with quadratic air drag: derivation, numerical scheme,
and a C++ simulation of it.

- `projectile-motion.tex` / `projectile-motion.pdf` — the write-up. Derives
  the physical model, the Euler integration scheme, the stopping-condition
  analysis, and the architecture the simulation follows (Section 5).
- `include/`, `src/` — the simulation itself, built to that architecture.

## Building and running

Requires CMake, a C++17 compiler, raylib, and OpenMP (all available via
GCC on Fedora). Dear ImGui, ImPlot, and rlImGui are fetched automatically
by CMake on first configure, so the first build needs network access.

```sh
./run.sh
```

or manually:

```sh
cmake -S . -B build
cmake --build build
./build/projectile-motion-sim
```

With no arguments this opens the **interactive GUI**: live sliders for
beta, v0, dt and launch angle, a fan of trajectories with the optimal
angle highlighted, a live plot of range vs angle, and a Reports panel
that runs the validations and the full sweep (with CSV export) without
leaving the window.

`./build/projectile-motion-sim --headless` instead runs everything
non-interactively and exits — useful for scripting or regenerating the
report's CSVs without a display. It runs, in order:

- **Validation (a)**: as `beta -> 0`, the optimal launch angle should
  approach 45 degrees.
- **Validation (b)**: refining the time step `dt -> dt/2 -> dt/4` should
  show first-order convergence (the change between successive refinements
  roughly halves each time).
- **Sweep**: the full `(beta, theta)` grid, parallelised with OpenMP,
  written to `output/sweep_grid.csv` and `output/theta_optimal.csv`.

## Structure

- `include/projectile/` — the physics core. Header-only, pure functions,
  no dependency on raylib, ImGui, or iostream. Layered per the write-up:
  state -> acceleration -> step -> trajectory.
- `include/projectile.hpp` — umbrella header pulling in the whole core.
- `src/validation/` — the two validations, split into pure computation
  and stdout reporting.
- `src/sweep/` — the theta/beta sweep: grid generation, the OpenMP-parallel
  evaluation, theta_opt(beta) post-processing, and CSV export.
- `src/interactive/` — the raylib + ImGui + ImPlot GUI.
- `src/main.cpp` — picks headless or interactive based on the CLI flag.
- `tests/` — a doctest suite (fetched by CMake) covering the core helpers,
  the sweep grouping logic, and the two physical/numerical guarantees.

## Tests

```sh
cmake --build build --target tests
ctest --test-dir build --output-on-failure
```

The suite asserts what the write-up claims rather than just printing it:
the optimal angle approaches 45 degrees as `beta -> 0`, refining `dt` gives
a first-order (ratio near 2) convergence, and under strong drag the
velocity-symmetry stopping test never fires while the height test still
lands. The core interpolation and drag-parameter helpers are unit-tested
directly.
