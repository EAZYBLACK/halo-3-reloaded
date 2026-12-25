#ifndef EFFECTS_PLAYER_EFFECT_TYPES_H
#define EFFECTS_PLAYER_EFFECT_TYPES_H

#include <stddef.h>

#include "math/real_math_types.h"

struct s_damage_response_camera_shake_definition
{
    float duration;
    short falloff_transition_function;
    short pad6;
    float random_translation_magnitude;
    float random_rotation_magnitude;
    short periodic_function;
    short pad18;
    float periodic_period;
    float periodic_weight;
};
struct s_damage_response_camera_impulse_definition {
    float temporary_duration;
    short temporary_transition;
    short pad6;
    float temporary_rotation;
    float temporary_translation;
    real_bounds temporary_jitter;
};
struct s_damage_response_screen_flash_definition
{
    short type, priority;
    float duration;
    unsigned short fade_function;
    short pad10;
    float max_intensity;
    real_argb_color screen_flash_color;
};
struct s_damage_response_motion_blur_definition { float duration; short priority; unsigned short fade_function; float amount[3]; };

typedef char damage_response_impulse_size[(sizeof(s_damage_response_camera_impulse_definition) == 24) ? 1 : -1];
typedef char damage_response_shake_size[(sizeof(s_damage_response_camera_shake_definition) == 28) ? 1 : -1];
typedef char damage_response_shake_random_translation_magnitude_offset[(offsetof(s_damage_response_camera_shake_definition, random_translation_magnitude) == 8) ? 1 : -1];
typedef char damage_response_shake_periodic_period_offset[(offsetof(s_damage_response_camera_shake_definition, periodic_period) == 20) ? 1 : -1];
typedef char damage_response_flash_size[(sizeof(s_damage_response_screen_flash_definition) == 32) ? 1 : -1];

#endif
