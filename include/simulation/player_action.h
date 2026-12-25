#ifndef SIMULATION_PLAYER_ACTION_H
#define SIMULATION_PLAYER_ACTION_H

#include "units/unit_control.h"
#include "game/player_interaction.h"
#include "game/player_types.h"

struct player_action
{
    long control_context;
    unsigned char control_context_identifier;
    unsigned long control_flags;
    real_euler_angles2d desired_facing_angles;
    union { real_vector2d throttle; s_player_input_pair target; };
    struct {
        bool rotation_valid;
        union { real_vector2d rotation_yaw_pitch; s_player_input_pair rotation_input; };
        unsigned short flags;
    } map_editor_data;
    float primary_trigger, secondary_trigger;
    unsigned short action_flags;
    s_unit_weapon_set desired_weapon_set;
    short desired_grenade_index;
    short desired_zoom_level;
    s_player_action_context action_context;
    s_aim_assist_targeting_result aim_assist_data;
    bool player_velocity_exceeds_motion_sensor_threshold;
};

typedef char player_action_size[(sizeof(player_action) == 0x74) ? 1 : -1];
typedef char player_action_flags_offset[(offsetof(player_action, action_flags) == 0x34) ? 1 : -1];
typedef char player_action_desired_zoom_level_offset[(offsetof(player_action, desired_zoom_level) == 0x3c) ? 1 : -1];
typedef char player_action_context_offset[(offsetof(player_action, action_context) == 0x40) ? 1 : -1];
typedef char player_action_aim_assist_data_offset[(offsetof(player_action, aim_assist_data) == 0x4c) ? 1 : -1];
typedef char player_action_velocity_offset[(offsetof(player_action, player_velocity_exceeds_motion_sensor_threshold) == 0x70) ? 1 : -1];

typedef char player_action_target_offset[(offsetof(player_action, target) == 0x14) ? 1 : -1];
typedef char player_action_throttle_offset[(offsetof(player_action, throttle) == 0x14) ? 1 : -1];
typedef char player_action_map_editor_rotation_offset[(offsetof(player_action, map_editor_data.rotation_yaw_pitch) == 0x20) ? 1 : -1];

#endif // SIMULATION_PLAYER_ACTION_H
