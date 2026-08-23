cmake_minimum_required(VERSION 3.10.0)
project(projectile-motion-sim VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# This is a performance-oriented project (millions of Euler steps per sweep);
# default to an optimised build so a plain `cmake -S . -B build` isn't -O0.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(raylib REQUIRED)
find_package(OpenMP REQUIRED)

include(FetchContent)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.92.9
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(
    implot
    GIT_REPOSITORY https://github.com/epezent/implot.git
    GIT_TAG        v1.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(implot)

FetchContent_Declare(
    rlimgui
    GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
    # No tagged release supports both raylib 5.5 (installed here) and
    # ImGui 1.92.x (pinned above): the Raylib_5_5 tag predates ImGui's
    # 1.92 texture-handling rework, and Raylib_6_0 is built against
    # raylib 6.0's API. Pinning to a commit on main, which the
    # maintainer keeps in sync with latest ImGui, instead of either tag.
    GIT_TAG        db8239140a68bf9a07f4499d2875d7cefa8fa7e6
)
FetchContent_MakeAvailable(rlimgui)

add_library(imgui_lib STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)
target_include_directories(imgui_lib PUBLIC
    ${imgui_SOURCE_DIR}
    ${rlimgui_SOURCE_DIR}
)
target_link_libraries(imgui_lib PUBLIC raylib)

add_library(implot_lib STATIC
    ${implot_SOURCE_DIR}/implot.cpp
    ${implot_SOURCE_DIR}/implot_items.cpp
)
target_include_directories(implot_lib PUBLIC ${implot_SOURCE_DIR})
target_link_libraries(implot_lib PUBLIC imgui_lib)

add_executable(projectile-motion-sim
    src/main.cpp
    src/validation/low_drag_limit.cpp
    src/validation/convergence.cpp
    src/validation/report.cpp
    src/sweep/grid.cpp
    src/sweep/run_sweep.cpp
    src/sweep/theta_optimal.cpp
    src/sweep/csv.cpp
    src/sweep/sweep_phase.cpp
    src/interactive/controls.cpp
    src/interactive/layout.cpp
    src/interactive/selected_trajectory.cpp
    src/interactive/theta_range.cpp
    src/interactive/theta_plot.cpp
    src/interactive/fan_view.cpp
    src/interactive/reports_panel.cpp
    src/interactive/window.cpp
    src/interactive/interactive_phase.cpp
)

target_include_directories(projectile-motion-sim PRIVATE include src)

# Warnings on our own code only; the vendored ImGui/ImPlot/rlImGui targets
# are compiled separately above and are intentionally left untouched.
target_compile_options(projectile-motion-sim PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
)

target_link_libraries(projectile-motion-sim PRIVATE
    raylib
    OpenMP::OpenMP_CXX
    imgui_lib
    implot_lib
)

# --- Tests ---------------------------------------------------------------

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG        v2.4.11
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(doctest)

enable_testing()

# The tests link only the headless back-end sources (the physics core is
# header-only); nothing here pulls in raylib or ImGui.
add_executable(tests
    tests/physics_core_test.cpp
    tests/sweep_test.cpp
    tests/validation_test.cpp
    src/validation/low_drag_limit.cpp
    src/validation/convergence.cpp
    src/sweep/grid.cpp
    src/sweep/run_sweep.cpp
    src/sweep/theta_optimal.cpp
)
target_include_directories(tests PRIVATE include src)
target_link_libraries(tests PRIVATE doctest::doctest OpenMP::OpenMP_CXX)
target_compile_options(tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
)

add_test(NAME tests COMMAND tests)
