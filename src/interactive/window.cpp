#include "window.hpp"

#include "layout.hpp"

#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "implot.h"

#include <algorithm>

namespace {

constexpr float WINDOW_SCREEN_FRACTION = 0.75f;
constexpr int TARGET_FPS = 60;
constexpr float MIN_FONT_SCALE = 1.2f;
constexpr float MAX_FONT_SCALE = 1.8f;
const char* const WINDOW_TITLE = "Projectile Motion with Drag";

void size_and_center_window() {
    const int monitor = GetCurrentMonitor();
    const int monitor_width = GetMonitorWidth(monitor);
    const int monitor_height = GetMonitorHeight(monitor);

    const int window_width = static_cast<int>(monitor_width * WINDOW_SCREEN_FRACTION);
    const int window_height = static_cast<int>(monitor_height * WINDOW_SCREEN_FRACTION);

    SetWindowSize(window_width, window_height);
    SetWindowPosition((monitor_width - window_width) / 2, (monitor_height - window_height) / 2);
}

} // namespace

void open_interactive_window() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1, 1, WINDOW_TITLE);
    size_and_center_window();
    SetTargetFPS(TARGET_FPS);
    rlImGuiSetup(true);
    ImPlot::CreateContext();

    ImGui::GetIO().FontGlobalScale = std::clamp(ui_scale(), MIN_FONT_SCALE, MAX_FONT_SCALE);
}

bool interactive_window_should_close() {
    return WindowShouldClose();
}

void begin_interactive_frame() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    rlImGuiBegin();
}

void end_interactive_frame() {
    rlImGuiEnd();
    EndDrawing();
}

void close_interactive_window() {
    ImPlot::DestroyContext();
    rlImGuiShutdown();
    CloseWindow();
}
