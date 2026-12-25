#ifndef MOTOR_WEAPON_ACTIONS_H
#define MOTOR_WEAPON_ACTIONS_H

// Functions defined in tu/objectslibxbox/weapon_actions.cpp.

union real_point3d;
union real_vector3d;
enum e_unit_messages;

void unit_action_send_message_to_first_person(long unit_index, e_unit_messages unit_message);

bool unit_weapon_in_overheated_loop(long unit_index, long weapon_slot);
void unit_action_weapon_put_away_end(long unit_index, bool primary_weapon);
void unit_action_weapon_set_unarmed_animation(long unit_index, bool primary_weapon);
bool unit_get_inherited_velocity(long unit_index, bool include_localized_velocity, const real_point3d *position, const real_vector3d *aiming_vector, real_vector3d *initial_velocity);
bool unit_action_weapon_stow_immediate(long unit_index, bool update_animation);
void unit_action_weapon_ready(long unit_index, long desired_mode, bool immediate, bool silent, bool primary_weapon);
extern "C" bool throw_move_to_hand(long unit_index, long object_definition_index, long *object_index_ref);
extern "C" long throw_release(long unit_index, const real_point3d *predicted_aiming_origin, const real_vector3d *predicted_aiming_vector,
    const real_point3d *initial_position, const real_vector3d *initial_forward, const real_vector3d *initial_up, real_vector3d *initial_velocity, bool primary, bool force_creation);
extern "C" bool unit_action_weapon_put_away(long unit_index, long action, bool immediate, bool immediate_interrupt_tasks, bool silent, bool primary_weapon);
void grenade_throw_release(long unit_index, bool premature, const real_point3d *predicted_aiming_origin, const real_vector3d *predicted_aiming_vector);

#endif // MOTOR_WEAPON_ACTIONS_H
