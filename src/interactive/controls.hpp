#pragma once

struct SelectedTrajectory;

struct Controls {
    float beta;
    float launch_speed;
    float time_step_seconds;
    float angle_degrees;
    bool use_velocity_symmetry;
};

Controls default_controls();

void draw_controls_panel(Controls& controls, const SelectedTrajectory& selected);
