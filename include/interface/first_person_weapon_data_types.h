#ifndef INTERFACE_FIRST_PERSON_WEAPON_DATA_TYPES_H
#define INTERFACE_FIRST_PERSON_WEAPON_DATA_TYPES_H

#include "animations/animation_manager.h"
#include "math/matrix_math_types.h"
#include <stddef.h>

// First-person weapon and per-user state field layouts.
// These complete storage layouts replace effects.cpp's three overlapping views.
struct first_person_weapon_data
{
    unsigned long flags;
    long attachment[10];
    c_animation_manager animation_manager;
    c_animation_channel extra_channels[2];
    c_animation_id ids[3];
    float firing_push_back;
    float firing_push_back_velocity;
    short ticks_idle;
    short ticks_until_pose;
    short ticks_until_predict;
    short ticks_until_automatic_firing_may_stop;
    long weapon_node_remapping_table_count, hands_node_remapping_table_count;
    long weapon_node_remapping_table[64], hands_node_remapping_table[64];
    long hands_matrix_remapping_table[64];
    short weapon_root_node_index, opposite_hand_node_index;
    long node_orientations_count;
    long node_matrices_count;
    real_matrix4x3 node_matrices[64];
    long camera_control_node;
    real_matrix4x3 camera_control_offset_matrix;
    long current_sound_index, current_sound_state, pending_state;
    bool pending_reset_sounds;
};

struct s_first_person_weapon_user_data
{
    long flags;
    long unit_index;
    long attachment[10];
    first_person_weapon_data weapon[2];
    float seconds_elapsed, seconds_total;
    short interpolation_type, control_flags;
    char ik_slider[12];
    float movement_yaw, movement_pitch;
    float movement_yaw_velocity, movement_pitch_velocity;
    float turn_yaw, turn_pitch;
    float turn_yaw_velocity, turn_pitch_velocity;
    real_euler_angles2d facing_angles;
    real_euler_angles2d facing_angles_delta;
    real_matrix4x3 estimated_root_matrix;
    long custom_animation_graph_index, custom_animation_name;
    c_animation_id custom_animation_id;
};

typedef char first_person_weapon_data_size[(sizeof(first_person_weapon_data) == 0x11bc) ? 1 : -1];
typedef char first_person_weapon_object_index_offset[(offsetof(first_person_weapon_data, attachment) + 2 * sizeof(long) == 0xc) ? 1 : -1];
typedef char first_person_weapon_data_nodes_offset[(offsetof(first_person_weapon_data, node_matrices) == 0x474) ? 1 : -1];
typedef char first_person_weapon_user_data_size[(sizeof(s_first_person_weapon_user_data) == 0x2430) ? 1 : -1];
typedef char first_person_weapon_user_weapon_offset[(offsetof(s_first_person_weapon_user_data, weapon) == 0x30) ? 1 : -1];
typedef char first_person_weapon_user_camera_offset[(offsetof(s_first_person_weapon_user_data, estimated_root_matrix) == 0x23f0) ? 1 : -1];

#endif
