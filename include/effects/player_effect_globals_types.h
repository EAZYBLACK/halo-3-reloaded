#ifndef EFFECTS_PLAYER_EFFECT_GLOBALS_TYPES_H
#define EFFECTS_PLAYER_EFFECT_GLOBALS_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "effects/player_effect_types.h"

// bits of player_effect_datum::flags
enum
{
    _screen_flash_just_started_bit = 0,
    _motion_blur_just_started_bit,
    _camera_impulse_just_started_bit,
    _camera_shake_just_started_bit
};

struct player_effect_datum {
    real_vector3d direction;
    real_vector3d jitter;
    s_damage_response_screen_flash_definition screen_flash;     // 24
    s_damage_response_motion_blur_definition motion_blur;       // 56
    s_damage_response_camera_impulse_definition camera_impulse;  // 76
    s_damage_response_camera_shake_definition camera_shake;     // 100
    short screen_flash_time_left;                                   // 128
    short motion_blur_time_left;                                    // 130
    short camera_impulse_time_left;
    short camera_shake_time_left;                                   // 134
    unsigned char damage_indicator_ticks[4];
    unsigned char flags;                                 // 140
    unsigned char damage_ticks;
    real_vector3d damage_direction_in_viewspace;
    float camera_shake_scale;                                   // 156
    float camera_impulse_scale;                                 // 160
};
struct scripted_player_effect_definition
{
    float max_translation[3];
    float max_rotation[3];
    float max_intensity;
    short timer;
    short total_time;
};
// bits of s_player_effect_globals::global_flags
enum
{
    _scripted_effect_running_bit = 0,
    _scripted_effect_ending_bit
};

struct s_player_effect_globals {
    long screen_fade_start_time;
    short screen_fade_ticks;
    bool screen_fading_out;
    scripted_player_effect_definition scripted_effect;
    unsigned long global_flags;
    long reference_time;
    float render_time_available;
    player_effect_datum player_effects[4];                      // 52
};
typedef char player_effect_datum_size[(sizeof(player_effect_datum) == 164) ? 1 : -1];
typedef char player_effect_damage_indicator_ticks_offset[(offsetof(player_effect_datum, damage_indicator_ticks) == 136) ? 1 : -1];
typedef char player_effect_damage_direction_in_viewspace_offset[(offsetof(player_effect_datum, damage_direction_in_viewspace) == 144) ? 1 : -1];
typedef char player_effect_globals_player_effects_offset[(offsetof(s_player_effect_globals, player_effects) == 52) ? 1 : -1];

typedef char player_effect_globals_scripted_offset[(offsetof(s_player_effect_globals, scripted_effect) == 8) ? 1 : -1];
typedef char player_effect_globals_flags_offset[(offsetof(s_player_effect_globals, global_flags) == 0x28) ? 1 : -1];

#endif
