#ifndef GAME_PLAYER_CONTROL_CONSTANTS_H
#define GAME_PLAYER_CONTROL_CONSTANTS_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// One element of the globals tag's player control block (game_globals->player_control).
struct s_game_globals_player_control
{
    float magnetism_friction;
    float magnetism_adhesion;
    float magnetism_inconsequential_target_scale;
    char magnetism_unused[0x18 - 0xc];
    real_point2d crosshair_location;
    float sprint_seconds_to_start;
    float sprint_seconds_to_full_speed;
    float sprint_decay_rate;
    float sprint_full_speed_multiplier;
    float sprint_pegged_magnitude;
    float sprint_pegged_angular_threshold;
    float stamina_deplete_restore_time;
    float sprint_cooldown_time;
    float look_default_pitch_rate;
    float look_default_yaw_rate;
    float look_pegging_threshold;
    float look_yaw_acceleration_time;
    float look_yaw_acceleration_scale;
    float look_pitch_acceleration_time;
    float look_pitch_acceleration_scale;
    float look_autolevel_scale;
    char look_unused[8];
    float gravity_scale;
    char control_unused[2];
    short minimum_autolevel_enabled_ticks;
    float minimum_vehicle_flipping_angle;
    s_tag_block look_function;
    float minimum_action_hold_time;
    float pegged_zoom_suppression_threshold;
};

typedef char player_control_constants_crosshair_offset[(offsetof(s_game_globals_player_control, crosshair_location) == 0x18) ? 1 : -1];

typedef char player_control_magnetism_inconsequential_target_scale_offset[(offsetof(s_game_globals_player_control, magnetism_inconsequential_target_scale) == 8) ? 1 : -1];

typedef char player_control_look_autolevel_scale_offset[(offsetof(s_game_globals_player_control, look_autolevel_scale) == 0x5c) ? 1 : -1];

typedef char player_control_vehicle_flip_offset[(offsetof(s_game_globals_player_control, minimum_vehicle_flipping_angle) == 0x70) ? 1 : -1];

typedef char player_control_sprint_ticks_offset[(offsetof(s_game_globals_player_control, sprint_seconds_to_start) == 0x20) ? 1 : -1];
typedef char player_control_sprint_full_speed_multiplier_offset[(offsetof(s_game_globals_player_control, sprint_full_speed_multiplier) == 0x2c) ? 1 : -1];
typedef char player_control_sprint_angle_offset[(offsetof(s_game_globals_player_control, sprint_pegged_angular_threshold) == 0x34) ? 1 : -1];
typedef char player_control_look_function_offset[(offsetof(s_game_globals_player_control, look_function) == 0x74) ? 1 : -1];
typedef char player_control_minimum_action_hold_time_offset[(offsetof(s_game_globals_player_control, minimum_action_hold_time) == 0x80) ? 1 : -1];

// Addressable turn constants shared with biped and HUD angle wrapping.
extern float k_player_control_full_turn;
extern float k_player_control_half_turn;

#endif // GAME_PLAYER_CONTROL_CONSTANTS_H
