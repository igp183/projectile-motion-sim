#pragma once

enum class Panel {
    Controls,
    RangeVsAngle,
    Reports,
};

// Width, in pixels, of the left column holding the ImGui panels. Scales
// with the current window size so the layout adapts on resize.
float left_panel_width();

// Top y-coordinate, in pixels, of the given panel in the stacked left column.
float panel_top(Panel panel);

// Height, in pixels, of the given panel.
float panel_height(Panel panel);

// Scale factor for text and UI elements, relative to a 900px-tall
// reference window, so text stays legible on large monitors.
float ui_scale();
