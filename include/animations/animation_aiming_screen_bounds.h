#ifndef ANIMATIONS_ANIMATION_AIMING_SCREEN_BOUNDS_H
#define ANIMATIONS_ANIMATION_AIMING_SCREEN_BOUNDS_H

struct s_animation_compute_orientations_aiming_screen_bounds
{
    float negative_yaw_delta;
    float positive_yaw_delta;
    short negative_yaw_frame_count;
    short positive_yaw_frame_count;
    float negative_pitch_delta;
    float positive_pitch_delta;
    short negative_pitch_frame_count;
    short positive_pitch_frame_count;
};

typedef char animation_aiming_screen_bounds_size[(sizeof(s_animation_compute_orientations_aiming_screen_bounds) == 0x18) ? 1 : -1];

#endif // ANIMATIONS_ANIMATION_AIMING_SCREEN_BOUNDS_H
