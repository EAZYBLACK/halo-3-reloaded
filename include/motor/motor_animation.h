#ifndef MOTOR_MOTOR_ANIMATION_H
#define MOTOR_MOTOR_ANIMATION_H

#include "units/motor_enums.h"

// Functions defined in tu/objectslibxbox/motor_animation.cpp.

struct s_animation_control_data;
struct s_animation_state_change_settings;
struct s_state_changes_requested;
// Analog blending controls.
extern float g_animation_throttle_dampening_scale;
extern bool g_force_unit_walking;

bool motor_animation_test_mode(long mover_index, long mode_name, long weapon_class, long weapon_type);
bool motor_animation_test_mode(long mover_index, long mode_name);
bool motor_animation_running(long mover_index, long animation_name);
float motor_animation_get_animation_time(long mover_index, float *out_animation_duration);
bool motor_animation_get_range(long mover_index, long mode_name, long state_name, short axis,
    bool allow_combat_mode, float *total_range, short *total_ticks, float *keyframe_range, short *keyframe_ticks);
bool motor_animation_test_mode_and_impulse(long mover_index, long mode_name, long weapon_class_name, long weapon_type_name, long impulse_name);
bool motor_animation_validate_animation(long mover_index, long mode_name, long state_name, bool *combat_state_only);
bool motor_animation_busy(long mover_index);
void motor_task_interrupt(long mover_index, short resource_mask, short restrict_resource_mask);
bool motor_animation_set_mode_weapons_and_state(long mover_index, long new_seat, long new_weapon_class, long new_weapon_type,
    long new_state, float minimum_interpolation_time, long flags, long playback_flags, bool force_update);
long motor_animation_default_ground_mode(long mover_index);
void motor_animation_posture_exit_end(long unit_index, long mode_name, long weapon_class, long weapon_type, long state_name);
void motor_animation_unit_entry_finished(long unit_index, long);
bool motor_task_enter_seat_internal(long unit_index, long parent_unit_index, short seat_index, bool immediate,
    long action_type, bool *out_entered_immediate, bool force_entry);
bool motor_animation_build_state_change_settings_from_control_data(long mover_index,
    const s_animation_control_data *control, s_state_changes_requested *state_changes_found,
    s_animation_state_change_settings *state_change_settings);
void motor_animation_update_analog_blending(long object_index);

union real_point3d;
union real_vector3d;

extern "C" bool motor_animation_set_posture(long unit_index, long state_entry_name, long mode_name, bool use_posture_physics,
    const real_point3d *position, const real_vector3d *alignment, bool *immediate_ref);
void motor_animation_exit_seat_immediate(long unit_index, long exit_to_standing, long boarded, bool transfer_velocity, long instant_ready_weapon, long *desired_motor_program);
extern "C" bool motor_animation_exit_seat_internal(long unit_index, long exit_type, bool *exit_completed);

class c_animation_channel;
class c_motor_task;

c_motor_task *motor_task_set_ping(long mover_index, e_motor_task task_type, e_action action_type, e_motor_resource motor_resource, long state_name,
    long mode_name, long damage_impulse_name, short damage_direction, short damage_part, short *actual_direction, short *actual_part);

c_animation_channel *motor_animation_task_get_channel(long mover_index, c_motor_task *task);
extern "C" void motor_interrupability(unsigned int mover_index, bool *weapon_interruptible, bool *animation_interruptible);
bool motor_animation_recommend_state_change_settings(long mover_index, long new_seat, long new_weapon_class, long new_weapon_type,
    long new_state, float minimum_interpolation_time, long flags, long playback_flags, bool force_update,
    s_animation_state_change_settings *state_change_settings);
bool motor_animation_execute_state_change_settings(long mover_index, const s_animation_state_change_settings *state_change_settings, bool force_update);
bool motor_animation_get_mode_and_state(long object_index, long *current_mode, long *current_state);
bool motor_animation_action_loops(long mover_index, e_motor_resource resource);
c_animation_channel *motor_animation_resource_get_channel(long mover_index, e_motor_resource resource);
bool motor_animation_resource_busy(long mover_index, e_motor_resource resource);
bool motor_task_allow(long mover_index, e_action new_action_type, short resource_mask);
c_motor_task *motor_task_new(long mover_index, e_motor_resource resource_type, long protected_resource_mask,
    long resource_mask, e_motor_task task_type, e_action action);
bool motor_animation_task_busy(long mover_index, c_motor_task *task, e_motor_resource resource, bool weapon_interruptible, bool animation_interruptible);
c_motor_task *motor_animation_get_resource_owner(long mover_index, e_motor_resource resource);
c_motor_task *motor_task_find_by_action(long mover_index, e_action action);
c_motor_task *motor_task_set_posture(long mover_index, e_motor_task task_type, e_action action_type, long state_name, long mode_name,
    bool use_posture_physics, const real_point3d *position, const real_vector3d *alignment, short resource_mask, bool force,
    bool *immediate_ref);
c_motor_task *motor_task_set_mode_and_state(long mover_index, e_motor_task task_type, e_action action_type, long new_mode,
    long new_state, float minimum_interpolation_time, short resource_mask, long flags, long playback_flags, bool force);
enum e_unit_weapon_config;
c_motor_task *motor_task_start_animation(long mover_index, e_motor_task task_type, e_action action_type, long animation_name,
    long mode_name, e_unit_weapon_config unit_weapon_config, short reserve_resource_mask, float interpolation_time,
    bool force);
bool motor_task_recursive_start_animation(long mover_index, e_motor_task task_type, e_action action_type, long state_name, bool force);
c_motor_task *motor_task_execute_state_change_settings(long mover_index, e_motor_task task_type, e_action action_type,
    const s_animation_state_change_settings *state_change_settings, short resource_mask, bool force);
extern "C" c_motor_task *motor_task_start_custom_animation(long mover_index, e_motor_task task_type, e_action action_type,
    long animation_graph_index, long animation_name, bool enable_looping, bool hold_on_last_frame);

#endif // MOTOR_MOTOR_ANIMATION_H
