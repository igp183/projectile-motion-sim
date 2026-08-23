#include "layout.hpp"

#include "raylib.h"

namespace {

constexpr float LEFT_PANEL_FRACTION = 0.30f;
constexpr float MARGIN = 10.0f;
constexpr float PANEL_HEIGHT_FRACTIONS[] = {0.36f, 0.28f, 0.32f};
constexpr float UI_SCALE_REFERENCE_HEIGHT = 900.0f;

int panel_index(Panel panel) {
    return static_cast<int>(panel);
}

} // namespace

float left_panel_width() {
    return static_cast<float>(GetScreenWidth()) * LEFT_PANEL_FRACTION;
}

float panel_height(Panel panel) {
    return static_cast<float>(GetScreenHeight()) * PANEL_HEIGHT_FRACTIONS[panel_index(panel)];
}

float panel_top(Panel panel) {
    float top = MARGIN;
    for (int i = 0; i < panel_index(panel); ++i) {
        top += static_cast<float>(GetScreenHeight()) * PANEL_HEIGHT_FRACTIONS[i] + MARGIN;
    }
    return top;
}

float ui_scale() {
    return static_cast<float>(GetScreenHeight()) / UI_SCALE_REFERENCE_HEIGHT;
}
