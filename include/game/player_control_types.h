#ifndef GAME_PLAYER_CONTROL_TYPES_H
#define GAME_PLAYER_CONTROL_TYPES_H
#include "game/player_control_globals.h"

#include <stddef.h>
#include "cseries/cseries.h"
#include "math/matrix_math_types.h"
#include "game/player_interaction.h"
#include "units/unit_control.h"

// What a player is asking for: collected from the controller, then handed on as the player's action.
struct s_player_control_state {
    long control_flags;
    unsigned short action_flags;
    real_euler_angles2d desired_angles;
    real_vector2d throttle;
    float primary_trigger, secondary_trigger;
    s_unit_weapon_set desired_weapon_set;
    short desired_grenade_index, desired_zoom_level;
    s_player_action_context action_context;
    s_aim_assist_targeting_result aim_assist_targeting;
    struct {
        bool rotation_valid;
        real_vector2d rotation_yaw_pitch;
        unsigned short flags;
    } map_editor_data;
};
struct s_player_control_input_state
{
    long unit_index;
    s_player_control_state state;
    bool use_autolevel;
    float autolevel_time;
    real_matrix4x3 last_local_physics_transform;
    long last_local_physics_object_index;
    bool magnetism_active;
    float look_yaw_acceleration_time;
    float look_pitch_acceleration_time;
    float pitch_minimum;
    float pitch_maximum;
    bool crouching;
    short tracking_crouch_ticks;
    bool tracking_temporary_zoom;
    short saved_zoom_level;
    short tracking_temporary_zoom_ticks;
    bool rotate_weapons_in_progress;
    bool rotate_weapons_suppress;
    bool switch_grenade_button_was_down;
    bool weapon_is_lowered;
    float scripted_set_pitch_velocity;
    long scripted_set_pitch_ticks;
    unsigned char gaze_at_point;
    real_point3d gaze_target;
    float gaze_max_velocity;
};
struct s_player_control_output_state
{
    long unit_index;
    s_player_control_state output;
};
// bits of s_player_control_globals::action_test_flags, s_player_control_globals_deterministic::deterministic_action_test_flags
enum e_player_control_action_test_bit
{
    _player_control_action_test_action_bit = 0,
    _player_control_action_test_jump_bit,
    _player_control_action_test_accept_bit,
    _player_control_action_test_cancel_bit,
    _player_control_action_test_primary_trigger_bit,
    _player_control_action_test_grenade_trigger_bit,
    _player_control_action_test_melee_bit,
    _player_control_action_test_rotate_weapons_bit,
    _player_control_action_test_rotate_grenades_bit,
    _player_control_action_test_zoom_bit,
    _player_control_action_test_look_positive_pitch_bit,
    _player_control_action_test_look_negative_pitch_bit,
    _player_control_action_test_look_positive_yaw_bit,
    _player_control_action_test_look_negative_yaw_bit,
    _player_control_action_test_move_forward_bit,
    _player_control_action_test_move_backward_bit,
    _player_control_action_test_move_right_bit,
    _player_control_action_test_move_left_bit,
    _player_control_action_test_start_bit,
    _player_control_action_test_back_bit,
    _player_control_action_test_vision_trigger_bit,
    _player_control_action_test_look_up_training_bit,
    _player_control_action_test_look_down_training_bit,
    _player_control_action_test_lookstick_forward_bit,
    _player_control_action_test_lookstick_backward_bit,
    _player_control_action_test_cinematic_skip_bit,
    _player_control_action_test_dismiss_ui_bit
};

// bits of s_player_control_globals::control_flags
enum e_player_control_bit
{
    _player_control_camera_off_bit = 0
};

struct s_player_control_globals {
    unsigned long action_test_flags;
    unsigned long testing_for_action_flags;
    unsigned long inhibit_button_flags;
    unsigned long control_flags;
    s_player_control_input_state input_state[4];
    s_player_control_output_state output_state[4];
    bool player_input_scale_in_progress;
    float current_input_scale, current_input_scale_target, current_input_scale_time_remaining, maximum_down_pitch_allowed, maximum_up_pitch_allowed;
    bool machinima_camera_enabled;
    bool machinima_camera_old_controls;
    bool machinima_camera_debug;
    bool initialized;
};
typedef char player_control_control_size[(sizeof(s_player_control_state) == 0x68) ? 1 : -1];
typedef char player_control_user_state_size[(sizeof(s_player_control_input_state) == 0xec) ? 1 : -1];
typedef char player_control_state_size[(sizeof(s_player_control_output_state) == 0x6c) ? 1 : -1];
typedef char player_control_user_last_local_physics_transform_offset[(offsetof(s_player_control_input_state, last_local_physics_transform) == 0x74) ? 1 : -1];
typedef char player_control_user_early_mover_object_offset[(offsetof(s_player_control_input_state, last_local_physics_object_index) == 0xa8) ? 1 : -1];
typedef char player_control_user_pitch_minimum_offset[(offsetof(s_player_control_input_state, pitch_minimum) == 0xb8) ? 1 : -1];
typedef char player_control_user_scripted_set_pitch_velocity_offset[(offsetof(s_player_control_input_state, scripted_set_pitch_velocity) == 0xd0) ? 1 : -1];
typedef char player_control_user_target_gaze_at_point_offset[(offsetof(s_player_control_input_state, gaze_at_point) == 0xd8) ? 1 : -1];
typedef char player_control_globals_size[(sizeof(s_player_control_globals) == 0x58c) ? 1 : -1];


// bits of s_player_control_input::player_control_flags
enum
{
    _player_control_rotate_weapons_bit = 0,
    _player_control_rotate_grenades_bit,
    _player_control_zoom_bit,
    _player_control_zoom_down_bit,
    _player_control_accept_bit,
    _player_control_cancel_bit,
    _player_control_lift_bit,
    _player_control_drop_bit,
    _player_control_machinima_weapon_down_toggle_bit,
    _player_control_machinima_camera_enable_toggle_bit,
    _player_control_pc_lower_weapon_bit
};

struct s_player_control_input {
    real_vector2d throttle;
    float primary_trigger;
    float secondary_trigger;
    real_euler_angles2d facing_delta;
    unsigned long unit_control_flags;
    unsigned long player_control_flags;
    unsigned short player_action_flags;
    float lookstick_pitch;
    union {
        long suppressed_actions[9];
        s_aim_assist_targeting_result aim_assist_targeting;
    };
};

typedef char player_control_input_size[(sizeof(s_player_control_input) == 0x4c) ? 1 : -1];

#endif
