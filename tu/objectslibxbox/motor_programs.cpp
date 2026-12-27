// objectslibxbox/motor_programs.obj: from the records 0xdc038 0x110ca0 0x36d448 0x36d508 0x36d598
// @flags /TP /O2 /Oc
#include "tag_files/tag_types.h"
#include "objects/object_datum.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "units/motor_enums.h"
#include "units/motor_request.h"
#include "units/motor_program_state.h"
#include "motor/motor_programs.h"
#include "objects/mover_datum.h"
#include "motor/motor_programs.h"
#include "motor/action_system.h"
// @address 0x383330 ?generic_motor_program_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3833f0 ?set_program@c_motor_program_state@@QAA_NJW4e_motor_program@@@Z

#include "motor/motor_program_definition.h"
#include "units/biped_definitions.h"


#if !defined(_XBOX) || defined(__clang__)
#include "motor/motor_tasks_common.h"

struct s_animation_control_data;
struct s_animation_state_change_settings;
struct real_matrix4x3;
struct real_orientation;
union real_point3d;
struct action_request;
template<long k_maximum_count> class c_static_flags;

e_motor_result generic_motor_program_submit(long mover_index, const c_motor_request *request);

bool action_custom_animation_submit(long object_index, const action_request *request);
bool action_draw_submit(long object_index, const action_request *request);
void action_flurry_event(long object_index, e_action action_type, long event);
bool action_get_infected_submit(long mover_index, const action_request *request);
bool action_hoist_submit(long mover_index, const action_request *request);
bool action_infect_submit(long mover_index, const action_request *request);
bool action_phase_submit(long mover_index, const action_request *request);
bool action_posture_exit_submit(long unit_index, const action_request *request);
bool action_posture_submit(long unit_index, const action_request *request);
bool action_stop_custom_animation_submit(long object_index, const action_request *request);
bool action_stow_submit(long object_index, const action_request *request);
void action_surge_finished(long mover_index, e_action action_type);
bool action_surge_submit(long mover_index, const action_request *request);
bool action_vault_submit(long mover_index, const action_request *request);
e_motor_result biped_accelerate_submit(long object_index, const c_motor_request *request);
bool biped_airborne_activate(long biped_index);
e_motor_program biped_airborne_move(long object_index, c_motor_request *new_program_motor_request);
void biped_airborne_deactivate(long object_index);
bool biped_airborne_update(long biped_index, s_animation_control_data *animation_control_data);
bool biped_bunker_activate(long biped_index);
e_motor_program biped_posture_move(long biped_index, c_motor_request *new_program_motor_request);
bool biped_bunker_update(long object_index, s_animation_control_data *animation_control);
bool biped_climb_activate(long biped_index);
bool biped_climb_default_event(long biped_index, c_motor_task *task, enum e_motor_event event_type);
e_motor_program biped_climb_move(long biped_index, c_motor_request *new_program_motor_request);
extern "C" e_motor_result climbing_ping_task_submit(long biped_index, const c_motor_request *request);
bool biped_climb_update(long object_index, s_animation_control_data *animation_control);
void biped_dead_delete(long biped_index);
e_motor_result biped_dead_force_airborne_submit(long object_index, const c_motor_request *request);
e_motor_result biped_dead_force_relaxation_state_submit(long biped_index, const c_motor_request *request);
e_motor_result biped_dead_handle_simulation_warp(long object_index, const c_motor_request *request);
bool biped_dead_in_airborne_state(long biped_index);
bool biped_dead_activate(long biped_index);
void biped_dead_motor_program_early_mover_localize_callback(long biped_index);
e_motor_program biped_dead_move(long biped_index, c_motor_request *new_program_motor_request);
short biped_dead_relaxation_state(long object_index);
e_motor_result biped_dead_resurrect_submit(long object_index, const c_motor_request *request);
bool biped_dead_resurrect_finished(long object_index, c_motor_task *task);
bool biped_dead_is_super_collidable_ragdoll(long biped_index);
bool biped_dead_update(long object_index, s_animation_control_data *animation_control);
bool biped_flying_activate(long biped_index);
bool biped_flying_land_finished(long unit_index, c_motor_task *task);
e_motor_result biped_flying_land_submit(long unit_index, const c_motor_request *request);
e_motor_program biped_flying_move(long biped_index, c_motor_request *new_program_motor_request);
bool biped_flying_update(long object_index, s_animation_control_data *animation_control);
e_motor_result biped_force_airborne_submit(long biped_index, const c_motor_request *request);
e_motor_result biped_force_heavy_submit(long biped_index, const c_motor_request *request);
bool biped_ground_activate(long biped_index);
e_motor_result biped_ground_dash_submit(long object_index, const c_motor_request *request);
bool biped_ground_default_event(long biped_index, c_motor_task *task, enum e_motor_event event_type);
bool biped_ground_default_finished(long biped_index, c_motor_task *task);
bool biped_ground_jump_finished(long biped_index, c_motor_task *task);
e_motor_result biped_ground_jump_submit(long biped_index, const c_motor_request *request);
e_motor_result biped_ground_land_submit(long object_index, const c_motor_request *request);
e_motor_program biped_ground_move(long biped_index, c_motor_request *new_program_motor_request);
void biped_ground_plane_fix_transform_from_physics(long biped_index, real_matrix4x3 *world_matrix);
void biped_ground_plane_fix_transform_to_physics(long object_index, real_matrix4x3 *world_matrix);
bool biped_ground_jump_interrupted(long biped_index, c_motor_task *task);
void biped_ground_deactivate(long biped_index);
bool biped_ground_takeoff_interrupted(long biped_index, c_motor_task *task);
e_motor_result biped_ground_takeoff_submit(long unit_index, const c_motor_request *request);
bool biped_ground_takeoff_update(long biped_index, c_motor_task *task);
bool biped_ground_update(long object_index, s_animation_control_data *animation_control);
bool biped_leap_activate(long object_index);
e_motor_program biped_leap_move(long biped_index, c_motor_request *request);
e_motor_result biped_leap_submit(long biped_index, const c_motor_request *request);
bool biped_leap_update(long object_index, s_animation_control_data *animation_control_data);
bool biped_perch_activate(long biped_index);
bool biped_perch_attach_finished(long unit_index, c_motor_task *task);
e_motor_result biped_perch_attach_submit(long unit_index, const c_motor_request *request);
bool biped_perch_default_finished(long biped_index, c_motor_task *task);
bool biped_perch_detach_finished(long unit_index, c_motor_task *task);
e_motor_result biped_perch_detach_submit(long unit_index, const c_motor_request *request);
e_motor_program biped_bunker_move(long biped_index, c_motor_request *new_program_motor_request);
e_motor_result biped_perch_submit(long unit_index, const c_motor_request *request);
bool biped_ground_takeoff_finished(long unit_index, c_motor_task *task);
e_motor_result biped_perch_takeoff_submit(long unit_index, const c_motor_request *request);
e_motor_program biped_perch_move(long biped_index, c_motor_request *request);
bool biped_perch_update(long object_index, s_animation_control_data *animation_control);
bool biped_posture_activate(long biped_index);
void biped_posture_deactivate(long biped_index);
bool biped_posture_update(long object_index, s_animation_control_data *animation_control_data);
e_motor_result biped_relaxation_pose_rebuild(long object_index, const c_motor_request *request);
e_motor_result biped_stun_submit(long biped_index, const c_motor_request *request);
bool biped_vehicle_activate(long biped_index);
bool biped_vehicle_board_interrupted(long unit_index, c_motor_task *task);
e_motor_result biped_vehicle_board_submit(long unit_index, const c_motor_request *request);
bool biped_vehicle_ejection_finished(long unit_index, c_motor_task *task);
bool vehicle_throw_grenade_finished(long unit_index, c_motor_task *task);
e_motor_result biped_vehicle_ejection_submit(long unit_index, const c_motor_request *request);
e_motor_program biped_vehicle_move(long biped_index, c_motor_request *new_program_motor_request);
bool biped_vehicle_update(long object_index, s_animation_control_data *animation_control_data);
bool creature_flying_activate(long creature_index);
e_motor_program creature_flying_move(long creature_index, c_motor_request *request_ref);
bool creature_flying_update(long creature_index, s_animation_control_data *animation_control);
bool creature_ground_activate(long creature_index);
bool creature_ground_default_finished(long object_index, c_motor_task *task);
bool creature_ground_in_airborne_state(long creature_index);
e_motor_program creature_ground_move(long creature_index, c_motor_request *request_ref);
bool creature_ground_update(long creature_index, s_animation_control_data *animation_control);
e_motor_result external_biped_posture_submit(long unit_index, const c_motor_request *request);
e_motor_result get_infected_task_submit(long mover_index, const c_motor_request *request);
bool giant_scarab_activate(long giant_index);
bool giant_scarab_update(long giant_index, s_animation_control_data *animation_control_data);
e_motor_result hoist_task_submit(long biped_index, const c_motor_request *request);
bool hoist_task_update(long biped_index, c_motor_task *task);
bool infect_task_interrupted(long mover_index, c_motor_task *task);
e_motor_result infect_task_submit(long creature_index, const c_motor_request *request);
bool infect_task_update(long object_index, c_motor_task *task);
void leap_anticipation_finished(long object_index, e_action action_type);
bool leap_anticipation_submit(long object_index, const action_request *request);
e_motor_result leap_anticipation_task_submit(long biped_index, const c_motor_request *request);
bool leap_anticipation_update(long mover_index, e_action action_type);
e_motor_result leap_recovery_task_submit(long biped_index, const c_motor_request *request);
void leaping_biped_ground_plane_fix_transform_from_physics(long biped_index, real_matrix4x3 *world_matrix);
void leaping_biped_ground_plane_fix_transform_to_physics(long biped_index, real_matrix4x3 *world_matrix);
void leaping_preprocess_node_orientations(long biped_index, const c_static_flags<255> *node_mask, long node_orientation_count, real_orientation *node_orientations);
void melee_ai_event(long object_index, e_action action_type, long event);
void melee_ai_finished(long mover_index, e_action action_type);
e_motor_result melee_task_submit(long mover_index, const c_motor_request *request);
void throw_equipment_interrupt(long unit_index, e_action action);
bool throw_equipment_update(long unit_index, e_action action);
bool throw_equipment_submit(long object_index, const action_request *request);
e_motor_result posture_animation_task_submit(long biped_index, const c_motor_request *request);
bool posture_exit_finished(long unit_index, c_motor_task *task);
bool posture_exit_interrupted(long unit_index, c_motor_task *task);
e_motor_result posture_exit_submit(long unit_index, const c_motor_request *request);
e_motor_result posture_ping_task_submit(long biped_index, const c_motor_request *request);
e_motor_result animation_task_submit(long biped_index, const c_motor_request *request);
e_motor_result biped_ground_animation_task_submit(long object_index, const c_motor_request *request);
e_motor_result biped_ground_bunker_close_submit(long object_index, const c_motor_request *request);
e_motor_result biped_ground_bunker_open_submit(long object_index, const c_motor_request *request);
e_motor_result biped_bunker_close_submit(long unit_index, const c_motor_request *request);
e_motor_result biped_bunker_open_submit(long unit_index, const c_motor_request *request);
bool biped_bunker_transition_update(long object_index, c_motor_task *task);
e_motor_result throw_equipment_submit(long unit_index, const c_motor_request *request);
e_motor_result throw_grenade_submit(long unit_index, const c_motor_request *request);
bool transient_posture_task_interrupted(long mover_index, c_motor_task *task);
e_motor_result transient_posture_task_submit(long biped_index, const c_motor_request *request);
bool transient_posture_task_update(long biped_index, c_motor_task *task);
bool unit_action_ai_impulse_submit(long unit_index, const action_request *request);
void unit_action_berserk_event(long mover_index, e_action action_type, long event);
void unit_action_berserk_finished(long object_index, e_action action_type);
void unit_action_berserk_interrupt(long object_index, e_action action_type);
bool unit_action_berserk_submit(long object_index, const action_request *request);
void action_vault_finished(long mover_index, e_action action);
bool unit_action_climb_attach_submit(long unit_index, const action_request *request);
bool unit_action_climb_detach_submit(long unit_index, const action_request *request);
bool unit_action_close_submit(long unit_index, const action_request *request);
void unit_action_deploy_turret_finished(long object_index, e_action action_type);
bool unit_action_deploy_turret_submit(long object_index, const action_request *request);
bool unit_action_deploy_turret_update(long object_index, e_action action_type);
void unit_action_emit_ai_finished(long vehicle_index, e_action action_type);
extern "C" bool unit_action_emit_ai_submit(long vehicle_index, const action_request *request);
bool unit_action_emit_ai_update(long object_index, e_action action_type);
bool unit_action_equipment_drop_submit(long object_index, const action_request *request);
bool unit_action_equipment_pickup_submit(long object_index, const action_request *request);
void unit_action_infection_spew_event(long object_index, e_action action, long event_flags);
bool unit_action_flurry_submit(long mover_index, const action_request *request);
void unit_action_infection_spew_finished(long unit_index, e_action action);
void unit_action_infection_spew_interrupt(long object_index, e_action action_type);
bool unit_action_infection_spew_submit(long object_index, const action_request *request);
bool unit_action_jump_submit(long object_index, const action_request *request);
void unit_action_kamikaze_event(long object_index, e_action action_type, long event_flags);
bool unit_action_kamikaze_submit(long object_index, const action_request *request);
bool unit_action_land_submit(long object_index, const action_request *request);
bool unit_action_leap_recovery_submit(long object_index, const action_request *request);
bool unit_action_leap_submit(long unit_index, const action_request *request);
bool unit_action_melee_ai_submit(long object_index, const action_request *request);
void unit_action_melee_player_interrupt(long object_index, e_action action_type);
bool unit_action_melee_player_submit(long object_index, const action_request *request);
bool unit_action_melee_player_update(long unit_index, e_action action_type);
bool unit_action_morph_arrival_submit(long object_index, const action_request *request);
void unit_action_morph_finished(long object_index, e_action action_type);
bool unit_action_morph_submit(long object_index, const action_request *request);
bool unit_action_open_submit(long unit_index, const action_request *request);
bool unit_action_perch_submit(long unit_index, const action_request *request);
bool unit_action_ping_submit(long object_index, const action_request *request);
void unit_action_morph_interrupt(long unit_index, e_action action);
void action_vault_interrupt(long mover_index, e_action action_type);
bool unit_action_resurrect_submit(long unit_index, const action_request *request);
bool unit_action_smash_submit(long object_index, const action_request *request);
bool unit_action_smash_update(long object_index, e_action action_type);
bool unit_action_takeoff_submit(long unit_index, const action_request *request);
void throw_grenade_interrupt(long object_index, e_action action_type);
bool throw_grenade_submit(long object_index, const action_request *request);
bool throw_grenade_update(long object_index, e_action action_type);
bool unit_action_vehicle_board_submit(long object_index, const action_request *request);
bool unit_action_vehicle_board_update(long object_index, e_action action_type);
void unit_action_vehicle_ejection_finished(long object_index, e_action action_type);
bool unit_action_vehicle_ejection_submit(long object_index, const action_request *request);
bool unit_action_vehicle_ejection_update(long object_index, e_action action_type);
bool unit_action_vehicle_entry_submit(long unit_index, const action_request *request);
bool unit_action_vehicle_entry_update(long object_index, e_action action_type);
bool unit_action_vehicle_exit_and_detach_submit(long object_index, const action_request *request);
bool unit_action_vehicle_exit_submit(long object_index, const action_request *request);
bool unit_action_vehicle_exit_update(long object_index, e_action action_type);
bool unit_action_vehicle_flip_submit(long unit_index, const action_request *request);
bool unit_action_wall_lean_open_submit(long unit_index, const action_request *request);
bool unit_action_wall_lean_submit(long unit_index, const action_request *request);
bool unit_action_weapon_reaction_submit_helper(long unit_index, const action_request *request);
bool unit_action_weapon_drop_submit(long object_index, const action_request *request);
bool unit_action_weapon_pickup_submit(long object_index, const action_request *request);
void unit_action_weapon_reaction_finished(long unit_index, e_action action_type);
void unit_action_weapon_reload_interrupt_helper(long object_index, e_action action_type);
bool unit_action_weapon_reload_submit_helper(long object_index, const action_request *request);
bool unit_action_weapon_reload_update_helper(long unit_index, e_action action_type);
void unit_action_weapon_switch_finished(long object_index, e_action action_type);
void unit_action_weapon_switch_interrupt(long object_index, e_action action_type);
bool unit_action_weapon_switch_submit(long object_index, const action_request *request);
bool unit_action_weapon_trade_submit(long object_index, const action_request *request);
bool unit_custom_animation_activate(long unit_index);
void unit_custom_animation_deactivate(long unit_index);
e_motor_result unit_custom_animation_death_ping_submit(long unit_index, const c_motor_request *request);
e_motor_program unit_custom_animation_move(long unit_index, c_motor_request *new_program_motor_request);
extern "C" bool unit_custom_animation_play_animation_finished(long unit_index, c_motor_task *task);
bool unit_custom_animation_play_animation_interrupted(long unit_index, c_motor_task *task);
e_motor_result unit_custom_animation_play_animation_submit(long unit_index, const c_motor_request *request);
e_motor_result unit_custom_animation_stop_animation_submit(long unit_index, const c_motor_request *request);
bool unit_custom_animation_update(long unit_index, s_animation_control_data *animation_control);
e_motor_result unit_die_submit(long unit_index, const c_motor_request *request);
bool unit_enter_finished(long unit_index, c_motor_task *task);
e_motor_result unit_enter_submit(long unit_index, const c_motor_request *request);
bool unit_exit_finished(long unit_index, c_motor_task *task);
e_motor_result unit_exit_submit(long unit_index, const c_motor_request *request);
bool unit_phase_activate(long unit_index);
void unit_phase_deactivate(long unit_index);
e_motor_program unit_phase_move(long unit_index, c_motor_request *request);
e_motor_result unit_phase_submit(long unit_index, const c_motor_request *request);
bool unit_phase_update(long unit_index, c_motor_task *task);
bool unit_phase_update(long unit_index, s_animation_control_data *animation_control_data);
bool vehicle_animation_finished(long vehicle_index, c_motor_task *task);
e_motor_result vehicle_animation_task_submit(long vehicle_index, const c_motor_request *request);
bool vehicle_close_finished(long vehicle_index, c_motor_task *task);
e_motor_result vehicle_close_submit(long vehicle_index, const c_motor_request *request);
e_motor_result vehicle_flip_submit(long unit_index, const c_motor_request *request);
bool vehicle_open_finished(long vehicle_index, c_motor_task *task);
e_motor_result vehicle_open_submit(long vehicle_index, const c_motor_request *request);
bool vehicle_program_activate(long vehicle_index);
bool vehicle_program_default_finished(long vehicle_index, c_motor_task *task);
bool vehicle_program_update(long object_index, s_animation_control_data *animation_control_data);
bool vehicle_surge_finished(long vehicle_index, c_motor_task *task);
e_motor_result vehicle_surge_submit(long vehicle_index, const c_motor_request *request);
bool vehicle_surge_update(long vehicle_index, c_motor_task *task);
e_motor_result weapon_animation_submit(long mover_index, const c_motor_request *request);
bool weapon_draw_event(long unit_index, c_motor_task *task, enum e_motor_event event_type);
e_motor_result weapon_draw_submit(long unit_index, const c_motor_request *request);
e_motor_result weapon_stow_submit(long unit_index, const c_motor_request *request);

namespace {
void motor_program_noop_object(long) {}
void motor_program_noop_handle_deleted(long, long) {}
bool motor_program_return_true(long) { return true; }
bool motor_program_state_change_true(long, s_animation_state_change_settings *) { return true; }
e_motor_program motor_program_move_none(long, c_motor_request *) { return _motor_program_none; }

e_motor_result motor_task_submit_pending(long, const c_motor_request *) { return _motor_immediate; }
bool motor_task_return_true(long, c_motor_task *) { return true; }
bool motor_task_return_false(long, c_motor_task *) { return false; }
// giant_scarab_default_finished: retail puts it in the "interrupted" slot, so it never decides that the task is finished.
bool giant_scarab_default_finished(long, c_motor_task *) { return true; }

bool action_submit_false(long, const action_request *) { return false; }
void action_noop(long, e_action) {}
} // namespace

// Task definitions:
static s_motor_task_definition g_motor_task_unit_die = { _motor_task_die, "unit_die", unit_die_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_weapon_animation = { _motor_task_weapon_animation, "weapon_animation", weapon_animation_submit, 0, 0, 0, 0, motor_task_return_true };
static s_motor_task_definition g_motor_task_grenade = { _motor_task_grenade, "grenade", throw_grenade_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_equipment = { _motor_task_equipment, "equipment", throw_equipment_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_melee = { _motor_task_melee, "melee", melee_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_stun = { _motor_task_stun, "biped_stun", biped_stun_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_accelerate = { _motor_task_accelerate, "biped_accelerate", biped_accelerate_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_unit_enter = { _motor_task_unit_enter, "unit_enter", unit_enter_submit, 0, 0, 0, 0, unit_enter_finished };
static s_motor_task_definition g_motor_task_biped_force_airborne = { _motor_task_force_airborne, "biped_force_airborne", biped_force_airborne_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_force_heavy = { _motor_task_force_heavy, "biped_force_heavy", biped_force_heavy_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_weapon_draw = { _motor_task_weapon_draw, "weapon_draw", weapon_draw_submit, 0, 0, weapon_draw_event, 0, 0 };
static s_motor_task_definition g_motor_task_weapon_stow = { _motor_task_weapon_stow, "weapon_stow", weapon_stow_submit, 0, 0, 0, 0, motor_task_return_true };
static s_motor_task_definition g_motor_task_biped_leap_anticipation = { _motor_task_leap_anticipation, "biped_leap_anticipation", leap_anticipation_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_leap_landing = { _motor_task_leap_recovery, "biped_leap_landing", leap_recovery_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_vehicle_exit = { _motor_task_exit, "biped_vehicle_exit", unit_exit_submit, 0, 0, 0, 0, unit_exit_finished };
static s_motor_task_definition g_motor_task_posture_exit = { _motor_task_exit, "posture_exit", posture_exit_submit, 0, 0, 0, posture_exit_interrupted, posture_exit_finished };
static s_motor_task_definition g_motor_task_biped_posture_ping = { _motor_task_ping, "biped_posture_ping", posture_ping_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_posture_animation = { _motor_task_animation, "biped_posture_animation", posture_animation_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_animation = { _motor_task_animation, "biped_animation", animation_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_creature_default = { _motor_task_default, "creature_default", 0, 0, 0, 0, 0, creature_ground_default_finished };
static s_motor_task_definition g_motor_task_giant_scarab_default = { _motor_task_default, 0, 0, 0, 0, 0, giant_scarab_default_finished, 0 };
static s_motor_task_definition g_motor_task_giant_fake_ping = { _motor_task_ping, "giant_fake_ping", motor_task_submit_pending, 0, motor_task_return_false, 0, 0, motor_task_return_true };
static s_motor_task_definition g_motor_task_creature_ground_infect = { _motor_task_infect, "creature_ground_infect", infect_task_submit, 0, infect_task_update, 0, infect_task_interrupted, motor_task_return_false };
static s_motor_task_definition g_motor_task_unit_custom_animation_default = { _motor_task_default, "unit_custom_animation_default", 0, 0, 0, 0, 0, motor_task_return_true };
static s_motor_task_definition g_motor_task_unit_custom_animation_play_animation = { _motor_task_play_animation, "unit_custom_animation_play_animation", unit_custom_animation_play_animation_submit, 0, 0, 0, unit_custom_animation_play_animation_interrupted, unit_custom_animation_play_animation_finished };
static s_motor_task_definition g_motor_task_unit_custom_animation_stop_animation = { _motor_task_stop_animation, "unit_custom_animation_stop_animation", unit_custom_animation_stop_animation_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_unit_custom_animation_death_ping = { _motor_task_ping, "unit_custom_animation_death_ping", unit_custom_animation_death_ping_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_vehicle_default = { _motor_task_default, "vehicle_default", 0, 0, 0, 0, 0, vehicle_program_default_finished };
static s_motor_task_definition g_motor_task_vehicle_surge = { _motor_task_surge, "vehicle_surge", vehicle_surge_submit, 0, vehicle_surge_update, 0, 0, vehicle_surge_finished };
static s_motor_task_definition g_motor_task_unit_phase = { _motor_task_phase, "unit_phase", unit_phase_submit, 0, unit_phase_update, 0, 0, 0 };
static s_motor_task_definition g_motor_task_vehicle_open = { _motor_task_open, "vehicle_open", vehicle_open_submit, 0, 0, 0, 0, vehicle_open_finished };
static s_motor_task_definition g_motor_task_vehicle_close = { _motor_task_close, "vehicle_close", vehicle_close_submit, 0, 0, 0, 0, vehicle_close_finished };
static s_motor_task_definition g_motor_task_vehicle_flip = { _motor_task_flip, "vehicle_flip", vehicle_flip_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_vehicle_animation = { _motor_task_animation, "vehicle_animation", vehicle_animation_task_submit, 0, 0, 0, 0, vehicle_animation_finished };
static s_motor_task_definition g_motor_task_external_biped_posture = { _motor_task_posture, "external_biped_posture", external_biped_posture_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_leap = { _motor_task_leap, "biped_leap", biped_leap_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_climb_default = { _motor_task_default, "biped_climb_default", 0, 0, 0, biped_climb_default_event, 0, 0 };
static s_motor_task_definition g_motor_task_biped_climbing_ping = { _motor_task_ping, "biped_climbing_ping", climbing_ping_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_bunker_close = { _motor_task_bunker_close, "biped_bunker_close", biped_bunker_close_submit, 0, biped_bunker_transition_update, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_bunker_open = { _motor_task_bunker_open, "biped_bunker_open", biped_bunker_open_submit, 0, biped_bunker_transition_update, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_perch_attach = { _motor_task_attach, "biped_perch_attach", biped_perch_attach_submit, 0, 0, 0, 0, biped_perch_attach_finished };
static s_motor_task_definition g_motor_task_biped_perch = { _motor_task_perch, "biped_perch", biped_perch_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_perch_default = { _motor_task_default, "biped_perch_default", 0, 0, 0, 0, 0, biped_perch_default_finished };
static s_motor_task_definition g_motor_task_biped_perch_detach = { _motor_task_detach, "biped_perch_detach", biped_perch_detach_submit, 0, 0, 0, 0, biped_perch_detach_finished };
static s_motor_task_definition g_motor_task_biped_perch_takeoff = { _motor_task_takeoff, "biped_perch_takeoff", biped_perch_takeoff_submit, 0, 0, 0, 0, biped_ground_takeoff_finished };
static s_motor_task_definition g_motor_task_biped_flying_land = { _motor_task_land, "biped_flying_land", biped_flying_land_submit, 0, 0, 0, 0, biped_flying_land_finished };
static s_motor_task_definition g_motor_task_biped_vehicle_board = { _motor_task_board, "biped_vehicle_board", biped_vehicle_board_submit, 0, 0, 0, biped_vehicle_board_interrupted, biped_vehicle_board_interrupted };
static s_motor_task_definition g_motor_task_biped_vehicle_ejection = { _motor_task_ejection, "biped_vehicle_ejection", biped_vehicle_ejection_submit, 0, 0, 0, 0, biped_vehicle_ejection_finished };
static s_motor_task_definition g_motor_task_vehicle_grenade = { _motor_task_grenade, "vehicle_grenade", throw_grenade_submit, 0, 0, 0, 0, vehicle_throw_grenade_finished };
static s_motor_task_definition g_motor_task_biped_relaxation_pose_rebuild = { _motor_task_notify_physics_built, "biped_relaxation_pose_rebuild", biped_relaxation_pose_rebuild, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_handle_simulation_warp = { _motor_task_handle_simulation_warp, "biped_handle_simulation_warp", biped_dead_handle_simulation_warp, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_dead_force_airborne = { _motor_task_force_airborne, "biped_dead_force_airborne", biped_dead_force_airborne_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_dead_force_relaxation_state = { _motor_task_force_relaxation_state, "biped_dead_force_relaxation_state", biped_dead_force_relaxation_state_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_dead_resurrect = { _motor_task_resurrect, "biped_dead_resurrect", biped_dead_resurrect_submit, 0, 0, 0, 0, biped_dead_resurrect_finished };
static s_motor_task_definition g_motor_task_biped_airborne_default = { _motor_task_default, "biped_airborne_default", 0, 0, 0, 0, 0, motor_task_return_false };
static s_motor_task_definition g_motor_task_biped_airborne_dash = { _motor_task_dash, "biped_airborne_dash", biped_ground_dash_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_ground_default = { _motor_task_default, "biped_ground_default", 0, 0, 0, biped_ground_default_event, 0, biped_ground_default_finished };
static s_motor_task_definition g_motor_task_biped_ground_jump = { _motor_task_jump, "biped_ground_jump", biped_ground_jump_submit, 0, 0, 0, biped_ground_jump_interrupted, biped_ground_jump_finished };
static s_motor_task_definition g_motor_task_biped_ground_dash = { _motor_task_dash, "biped_ground_dash", biped_ground_dash_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_ground_land = { _motor_task_land, "biped_ground_land", biped_ground_land_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_ground_takeoff_submit = { _motor_task_takeoff, "biped_ground_takeoff_submit", biped_ground_takeoff_submit, 0, biped_ground_takeoff_update, 0, biped_ground_takeoff_interrupted, biped_ground_takeoff_finished };
static s_motor_task_definition g_motor_task_biped_ground_bunker_close = { _motor_task_bunker_close, "biped_bunker_close_submit", biped_ground_bunker_close_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_ground_bunker_open = { _motor_task_bunker_open, "biped_bunker_open", biped_ground_bunker_open_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_ground_animation = { _motor_task_animation, "biped_ground_animation", biped_ground_animation_task_submit, 0, 0, 0, 0, 0 };
static s_motor_task_definition g_motor_task_biped_ground_transient_posture = { _motor_task_transient_posture, "biped_ground_transient_posture", transient_posture_task_submit, 0, transient_posture_task_update, 0, transient_posture_task_interrupted, transient_posture_task_interrupted };
static s_motor_task_definition g_motor_task_biped_ground_hoist = { _motor_task_hoist, "biped_ground_hoist", hoist_task_submit, 0, hoist_task_update, 0, transient_posture_task_interrupted, transient_posture_task_interrupted };
static s_motor_task_definition g_motor_task_biped_ground_get_infected = { _motor_task_get_infected, "biped_ground_get_infected", get_infected_task_submit, 0, 0, 0, transient_posture_task_interrupted, motor_task_return_false };

// Task pointer arrays:
static s_motor_task_definition *g_motor_program_ground_tasks[29] = {
    &g_motor_task_unit_die, &g_motor_task_biped_ground_default, &g_motor_task_biped_ground_jump, &g_motor_task_weapon_animation, &g_motor_task_grenade, &g_motor_task_equipment, &g_motor_task_melee, &g_ping_task, &g_motor_task_biped_leap, &g_motor_task_external_biped_posture, &g_motor_task_biped_ground_animation, &g_motor_task_biped_stun, &g_motor_task_biped_accelerate, &g_motor_task_biped_ground_dash, &g_motor_task_biped_ground_land, &g_motor_task_unit_enter, &g_motor_task_biped_ground_takeoff_submit, &g_motor_task_biped_perch_attach, &g_motor_task_biped_ground_bunker_open, &g_motor_task_biped_ground_bunker_close, &g_motor_task_biped_ground_transient_posture, &g_motor_task_biped_ground_hoist, &g_motor_task_biped_force_airborne, &g_motor_task_biped_force_heavy, &g_motor_task_weapon_draw, &g_motor_task_weapon_stow, &g_motor_task_biped_ground_get_infected, &g_motor_task_biped_leap_anticipation, &g_motor_task_biped_leap_landing
};
static s_motor_task_definition *g_motor_program_airborne_tasks[12] = {
    &g_motor_task_biped_airborne_default, &g_motor_task_weapon_animation, &g_motor_task_melee, &g_motor_task_grenade, &g_motor_task_equipment, &g_motor_task_unit_enter, &g_ping_task, &g_motor_task_biped_stun, &g_motor_task_biped_accelerate, &g_motor_task_biped_airborne_dash, &g_motor_task_biped_perch, &g_motor_task_unit_die
};
static s_motor_task_definition *g_motor_program_dead_tasks[6] = {
    &g_motor_task_biped_accelerate, &g_motor_task_biped_relaxation_pose_rebuild, &g_motor_task_biped_dead_force_airborne, &g_motor_task_biped_dead_force_relaxation_state, &g_motor_task_biped_dead_resurrect, &g_motor_task_biped_handle_simulation_warp
};
static s_motor_task_definition *g_motor_program_biped_vehicle_tasks[10] = {
    &g_motor_task_weapon_animation, &g_motor_task_vehicle_grenade, &g_motor_task_equipment, &g_motor_task_melee, &g_motor_task_biped_vehicle_exit, &g_ping_task, &g_motor_task_biped_stun, &g_motor_task_unit_die, &g_motor_task_biped_vehicle_board, &g_motor_task_biped_vehicle_ejection
};
static s_motor_task_definition *g_motor_program_flying_tasks[12] = {
    &g_motor_task_weapon_animation, &g_motor_task_melee, &g_ping_task, &g_motor_task_biped_stun, &g_motor_task_biped_accelerate, &g_motor_task_unit_die, &g_motor_task_biped_perch, &g_motor_task_biped_flying_land, &g_motor_task_external_biped_posture, &g_motor_task_unit_enter, &g_motor_task_grenade, &g_motor_task_equipment
};
static s_motor_task_definition *g_motor_program_perch_tasks[10] = {
    &g_motor_task_biped_perch_default, &g_ping_task, &g_motor_task_biped_perch_detach, &g_motor_task_biped_stun, &g_motor_task_biped_perch_takeoff, &g_motor_task_posture_exit, &g_motor_task_grenade, &g_motor_task_equipment, &g_motor_task_unit_die, &g_motor_task_biped_force_airborne
};
static s_motor_task_definition *g_motor_program_bunker_tasks[9] = {
    &g_motor_task_biped_posture_ping, &g_motor_task_posture_exit, &g_motor_task_biped_bunker_close, &g_motor_task_biped_bunker_open, &g_motor_task_biped_posture_animation, &g_motor_task_grenade, &g_motor_task_equipment, &g_motor_task_biped_force_airborne, &g_motor_task_unit_die
};
static s_motor_task_definition *g_motor_program_climb_tasks[12] = {
    &g_motor_task_biped_climb_default, &g_motor_task_biped_climbing_ping, &g_motor_task_biped_accelerate, &g_motor_task_biped_force_airborne, &g_motor_task_unit_die, &g_motor_task_biped_leap, &g_motor_task_biped_animation, &g_motor_task_grenade, &g_motor_task_equipment, &g_motor_task_external_biped_posture, &g_motor_task_biped_leap_anticipation, &g_motor_task_biped_leap_landing
};
static s_motor_task_definition *g_motor_program_leap_tasks[3] = {
    &g_ping_task, &g_motor_task_unit_die, &g_motor_task_biped_leap_landing
};
static s_motor_task_definition *g_motor_program_posture_tasks[8] = {
    &g_motor_task_posture_exit, &g_motor_task_biped_force_airborne, &g_motor_task_unit_die, &g_motor_task_biped_posture_ping, &g_motor_task_biped_posture_animation, &g_motor_task_external_biped_posture, &g_motor_task_weapon_draw, &g_motor_task_weapon_stow
};
static s_motor_task_definition *g_motor_program_vehicle_tasks[12] = {
    &g_motor_task_vehicle_default, &g_motor_task_weapon_animation, &g_motor_task_vehicle_open, &g_motor_task_vehicle_close, &g_motor_task_vehicle_flip, &g_ping_task, &g_motor_task_unit_enter, &g_motor_task_biped_vehicle_exit, &g_motor_task_melee, &g_motor_task_vehicle_surge, &g_motor_task_unit_phase, &g_motor_task_vehicle_animation
};
static s_motor_task_definition *g_motor_program_custom_animation_tasks[5] = {
    &g_motor_task_unit_die, &g_motor_task_unit_custom_animation_death_ping, &g_motor_task_unit_custom_animation_default, &g_motor_task_unit_custom_animation_play_animation, &g_motor_task_unit_custom_animation_stop_animation
};
static s_motor_task_definition *g_motor_program_creature_ground_tasks[2] = {
    &g_motor_task_creature_default, &g_motor_task_creature_ground_infect
};
static s_motor_task_definition *g_motor_program_creature_flying_tasks[1] = {
    &g_motor_task_creature_default
};
static s_motor_task_definition *g_motor_program_effect_scenery_tasks[2] = {
    &g_motor_task_giant_scarab_default, &g_motor_task_giant_fake_ping
};

// Program definitions:
static c_motor_program_definition g_motor_program_ground = {
    biped_ground_activate, biped_ground_deactivate, 0, generic_motor_program_submit, biped_ground_update, biped_ground_move,
    0, 0, 0, 0, 0,
    0, 0, 0, motor_program_state_change_true, motor_program_noop_object,
    g_motor_program_ground_tasks, 29
};
static c_motor_program_definition g_motor_program_airborne = {
    biped_airborne_activate, biped_airborne_deactivate, 0, generic_motor_program_submit, biped_airborne_update, biped_airborne_move,
    0, motor_program_return_true, 0, 0, 0,
    0, 0, 0, 0, motor_program_noop_object,
    g_motor_program_airborne_tasks, 12
};
static c_motor_program_definition g_motor_program_dead = {
    // The localize callback is also this program's "deactivate": the same code at the same address.
    biped_dead_activate, biped_dead_motor_program_early_mover_localize_callback, biped_dead_delete, generic_motor_program_submit, biped_dead_update, biped_dead_move,
    0, biped_dead_in_airborne_state, biped_dead_relaxation_state, biped_dead_is_super_collidable_ragdoll, 0,
    0, 0, 0, 0, 0,
    g_motor_program_dead_tasks, 6
};
static c_motor_program_definition g_motor_program_biped_vehicle = {
    biped_vehicle_activate, 0, 0, generic_motor_program_submit, biped_vehicle_update, biped_vehicle_move,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_biped_vehicle_tasks, 10
};
static c_motor_program_definition g_motor_program_flying = {
    biped_flying_activate, 0, 0, generic_motor_program_submit, biped_flying_update, biped_flying_move,
    0, motor_program_return_true, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_flying_tasks, 12
};
static c_motor_program_definition g_motor_program_perch = {
    biped_perch_activate, 0, 0, generic_motor_program_submit, biped_perch_update, biped_perch_move,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_perch_tasks, 10
};
static c_motor_program_definition g_motor_program_bunker = {
    biped_bunker_activate, 0, 0, generic_motor_program_submit, biped_bunker_update, biped_bunker_move,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_bunker_tasks, 9
};
static c_motor_program_definition g_motor_program_climb = {
    biped_climb_activate, 0, 0, generic_motor_program_submit, biped_climb_update, biped_climb_move,
    0, 0, 0, 0, biped_ground_plane_fix_transform_to_physics,
    biped_ground_plane_fix_transform_from_physics, 0, 0, 0, 0,
    g_motor_program_climb_tasks, 12
};
static c_motor_program_definition g_motor_program_leap = {
    biped_leap_activate, 0, 0, generic_motor_program_submit, biped_leap_update, biped_leap_move,
    0, motor_program_return_true, 0, 0, leaping_biped_ground_plane_fix_transform_to_physics,
    leaping_biped_ground_plane_fix_transform_from_physics, leaping_preprocess_node_orientations, 0, 0, motor_program_noop_object,
    g_motor_program_leap_tasks, 3
};
static c_motor_program_definition g_motor_program_posture = {
    biped_posture_activate, biped_posture_deactivate, 0, generic_motor_program_submit, biped_posture_update, biped_posture_move,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_posture_tasks, 8
};
static c_motor_program_definition g_motor_program_vehicle = {
    vehicle_program_activate, 0, 0, generic_motor_program_submit, vehicle_program_update, motor_program_move_none,
    motor_program_noop_handle_deleted, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_vehicle_tasks, 12
};
static c_motor_program_definition g_motor_program_custom_animation = {
    unit_custom_animation_activate, unit_custom_animation_deactivate, 0, generic_motor_program_submit, unit_custom_animation_update, unit_custom_animation_move,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_custom_animation_tasks, 5
};
static c_motor_program_definition g_motor_program_phase = {
    unit_phase_activate, unit_phase_deactivate, 0, generic_motor_program_submit, unit_phase_update, unit_phase_move,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    0, 0
};
static c_motor_program_definition g_motor_program_creature_ground = {
    creature_ground_activate, 0, motor_program_noop_object, generic_motor_program_submit, creature_ground_update, creature_ground_move,
    0, creature_ground_in_airborne_state, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_creature_ground_tasks, 2
};
static c_motor_program_definition g_motor_program_creature_flying = {
    creature_flying_activate, 0, motor_program_noop_object, generic_motor_program_submit, creature_flying_update, creature_flying_move,
    0, motor_program_return_true, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_creature_flying_tasks, 1
};
static c_motor_program_definition g_motor_program_effect_scenery = {
    giant_scarab_activate, 0, 0, generic_motor_program_submit, giant_scarab_update, motor_program_move_none,
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
    g_motor_program_effect_scenery_tasks, 2
};

// g_program_definition:
c_motor_program_definition *g_program_definition[] = {
    &g_motor_program_ground,
    &g_motor_program_airborne,
    &g_motor_program_dead,
    &g_motor_program_biped_vehicle,
    &g_motor_program_flying,
    &g_motor_program_perch,
    &g_motor_program_bunker,
    &g_motor_program_climb,
    &g_motor_program_leap,
    &g_motor_program_posture,
    &g_motor_program_vehicle,
    &g_motor_program_custom_animation,
    &g_motor_program_phase,
    &g_motor_program_creature_ground,
    &g_motor_program_creature_flying,
    &g_motor_program_effect_scenery
};

// Action definitions:
static s_action_definition g_unit_action_weapon_pickup = { unit_action_weapon_pickup_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_weapon_trade = { unit_action_weapon_trade_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_weapon_drop = { unit_action_weapon_drop_submit, 0, 0, 0, 0 };
static s_action_definition g_action_stow = { action_stow_submit, 0, 0, 0, 0 };
static s_action_definition g_action_draw = { action_draw_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_kamikaze = { unit_action_kamikaze_submit, 0, unit_action_kamikaze_event, 0, 0 };
static s_action_definition g_unit_action_weapon_switch = { unit_action_weapon_switch_submit, 0, 0, unit_action_weapon_switch_finished, unit_action_weapon_switch_interrupt };
static s_action_definition g_throw_grenade = { throw_grenade_submit, throw_grenade_update, 0, 0, throw_grenade_interrupt };
static s_action_definition g_throw_equipment = { throw_equipment_submit, throw_equipment_update, 0, 0, throw_equipment_interrupt };
static s_action_definition g_unit_action_weapon_reload = { unit_action_weapon_reload_submit_helper, unit_action_weapon_reload_update_helper, 0, 0, unit_action_weapon_reload_interrupt_helper };
static s_action_definition g_unit_action_weapon_reaction = { unit_action_weapon_reaction_submit_helper, 0, 0, unit_action_weapon_reaction_finished, 0 };
static s_action_definition g_unit_action_ping = { unit_action_ping_submit, 0, 0, 0, 0 };
static s_action_definition g_action_custom_animation = { action_custom_animation_submit, 0, 0, 0, 0 };
static s_action_definition g_action_stop_custom_animation = { action_stop_custom_animation_submit, 0, 0, 0, 0 };
static s_action_definition g_action_get_infected = { action_get_infected_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_morph = { unit_action_morph_submit, 0, 0, unit_action_morph_finished, unit_action_morph_interrupt };
static s_action_definition g_unit_action_resurrect = { unit_action_resurrect_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_morph_arrival = { unit_action_morph_arrival_submit, 0, 0, 0, 0 };
static s_action_definition g_action_infect = { action_infect_submit, 0, 0, 0, 0 };
static s_action_definition g_action_posture = { action_posture_submit, 0, 0, 0, 0 };
static s_action_definition g_action_posture_exit = { action_posture_exit_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_vehicle_exit = { unit_action_vehicle_exit_submit, unit_action_vehicle_exit_update, 0, 0, 0 };
static s_action_definition g_unit_action_vehicle_exit_and_detach = { unit_action_vehicle_exit_and_detach_submit, unit_action_vehicle_exit_update, 0, action_noop, 0 };
static s_action_definition g_unit_action_vehicle_ejection = { unit_action_vehicle_ejection_submit, unit_action_vehicle_ejection_update, 0, unit_action_vehicle_ejection_finished, action_noop };
static s_action_definition g_unit_action_vehicle_board = { unit_action_vehicle_board_submit, unit_action_vehicle_board_update, 0, action_noop, 0 };
static s_action_definition g_unit_action_vehicle_entry = { unit_action_vehicle_entry_submit, unit_action_vehicle_entry_update, 0, 0, 0 };
static s_action_definition g_unit_action_open = { unit_action_open_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_close = { unit_action_close_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_vehicle_exit_immediate = { unit_action_vehicle_exit_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_vehicle_flip = { unit_action_vehicle_flip_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_climb_attach = { unit_action_climb_attach_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_climb_detach = { unit_action_climb_detach_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_wall_lean = { unit_action_wall_lean_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_wall_lean_open = { unit_action_wall_lean_open_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_takeoff = { unit_action_takeoff_submit, 0, 0, action_noop, 0 };
static s_action_definition g_unit_action_perch = { unit_action_perch_submit, 0, 0, 0, 0 };
// unit_action_perch_jump_submit: always refuses.
static s_action_definition g_unit_action_perch_jump = { action_submit_false, 0, 0, 0, 0 };
static s_action_definition g_unit_action_land = { unit_action_land_submit, 0, 0, action_noop, 0 };
static s_action_definition g_unit_action_jump = { unit_action_jump_submit, 0, 0, 0, 0 };
static s_action_definition g_leap_anticipation = { leap_anticipation_submit, leap_anticipation_update, 0, leap_anticipation_finished, 0 };
static s_action_definition g_unit_action_leap = { unit_action_leap_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_leap_recovery = { unit_action_leap_recovery_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_emit_ai = { unit_action_emit_ai_submit, unit_action_emit_ai_update, 0, unit_action_emit_ai_finished, 0 };
static s_action_definition g_unit_action_berserk = { unit_action_berserk_submit, 0, unit_action_berserk_event, unit_action_berserk_finished, unit_action_berserk_interrupt };
static s_action_definition g_unit_action_flurry = { unit_action_flurry_submit, 0, action_flurry_event, 0, 0 };
static s_action_definition g_unit_action_deploy_turret = { unit_action_deploy_turret_submit, unit_action_deploy_turret_update, 0, unit_action_deploy_turret_finished, 0 };
static s_action_definition g_unit_action_smash = { unit_action_smash_submit, unit_action_smash_update, 0, 0, 0 };
static s_action_definition g_action_vault = { action_vault_submit, 0, 0, action_vault_finished, action_vault_interrupt };
static s_action_definition g_action_hoist = { action_hoist_submit, 0, 0, action_vault_finished, action_vault_interrupt };
static s_action_definition g_unit_action_ai_impulse = { unit_action_ai_impulse_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_melee_ai = { unit_action_melee_ai_submit, 0, melee_ai_event, melee_ai_finished, 0 };
static s_action_definition g_action_surge = { action_surge_submit, 0, 0, action_surge_finished, 0 };
static s_action_definition g_action_phase = { action_phase_submit, 0, 0, action_noop, 0 };
static s_action_definition g_unit_action_infection_spew = { unit_action_infection_spew_submit, 0, unit_action_infection_spew_event, unit_action_infection_spew_finished, unit_action_infection_spew_interrupt };
static s_action_definition g_unit_action_equipment_pickup = { unit_action_equipment_pickup_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_equipment_drop = { unit_action_equipment_drop_submit, 0, 0, 0, 0 };
static s_action_definition g_unit_action_melee_player = { unit_action_melee_player_submit, unit_action_melee_player_update, 0, 0, unit_action_melee_player_interrupt };

extern "C" s_action_definition *g_action_definitions[k_action_count] = {
    &g_unit_action_ping,
    &g_action_custom_animation,
    &g_action_stop_custom_animation,
    &g_action_get_infected,
    &g_unit_action_morph,
    &g_unit_action_resurrect,
    &g_unit_action_ping,
    &g_unit_action_ping,
    &g_unit_action_morph,
    &g_unit_action_morph_arrival,
    &g_action_infect,
    &g_action_posture,
    &g_action_posture_exit,
    &g_unit_action_vehicle_exit,
    &g_unit_action_vehicle_exit_and_detach,
    &g_unit_action_vehicle_ejection,
    &g_unit_action_vehicle_board,
    &g_unit_action_vehicle_entry,
    &g_unit_action_open,
    &g_unit_action_close,
    &g_unit_action_vehicle_exit_immediate,
    &g_unit_action_vehicle_flip,
    &g_unit_action_climb_attach,
    &g_unit_action_climb_detach,
    &g_unit_action_wall_lean,
    &g_unit_action_wall_lean_open,
    0,
    &g_unit_action_takeoff,
    &g_unit_action_perch,
    &g_unit_action_perch_jump,
    &g_unit_action_land,
    &g_unit_action_jump,
    &g_leap_anticipation,
    &g_unit_action_leap,
    &g_unit_action_leap_recovery,
    &g_unit_action_emit_ai,
    &g_unit_action_berserk,
    &g_unit_action_flurry,
    &g_unit_action_deploy_turret,
    &g_unit_action_smash,
    &g_action_vault,
    &g_action_hoist,
    &g_unit_action_ai_impulse,
    &g_unit_action_melee_ai,
    &g_unit_action_weapon_pickup,
    &g_unit_action_weapon_trade,
    &g_unit_action_weapon_drop,
    &g_unit_action_weapon_drop,
    &g_action_surge,
    &g_action_phase,
    &g_action_stow,
    &g_action_draw,
    &g_unit_action_infection_spew,
    &g_unit_action_kamikaze,
    &g_unit_action_weapon_switch,
    &g_unit_action_weapon_switch,
    &g_throw_grenade,
    &g_throw_equipment,
    &g_unit_action_equipment_pickup,
    &g_unit_action_equipment_drop,
    &g_unit_action_melee_player,
    &g_unit_action_weapon_reload,
    &g_unit_action_weapon_reload,
    &g_unit_action_weapon_reload,
    &g_unit_action_weapon_reload,
    &g_unit_action_ping,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction,
    &g_unit_action_weapon_reaction
};
#else
// Program updates notify the object without a deleted-object argument.
// tmp/probe: the retail objects these tables point at, filled from the retail image (tmp/probe/fill/motor.spec; GAME-CHANGES F6).
extern "C" char retail_79dd18[], retail_79dd68[], retail_79ddc0[], retail_79de08[], retail_79de50[], retail_79dea8[], retail_79df00[], retail_79df48[], retail_79dfa0[], retail_79dff8[], retail_79e040[], retail_79e098[], retail_79e0e0[], retail_79e128[], retail_79e170[], retail_79e1b8[], retail_73bb68[];
c_motor_program_definition *g_program_definition[] = {
    (c_motor_program_definition *)retail_79dd18,
    (c_motor_program_definition *)retail_79dd68,
    (c_motor_program_definition *)retail_79ddc0,
    (c_motor_program_definition *)retail_79de08,
    (c_motor_program_definition *)retail_79de50,
    (c_motor_program_definition *)retail_79dea8,
    (c_motor_program_definition *)retail_79df00,
    (c_motor_program_definition *)retail_79df48,
    (c_motor_program_definition *)retail_79dfa0,
    (c_motor_program_definition *)retail_79dff8,
    (c_motor_program_definition *)retail_79e040,
    (c_motor_program_definition *)retail_79e098,
    (c_motor_program_definition *)retail_79e0e0,
    (c_motor_program_definition *)retail_79e128,
    (c_motor_program_definition *)retail_79e170,
    (c_motor_program_definition *)retail_79e1b8
};

// The per-action callback table indexed by the inlined action_get_definition
// (84 entries; index 26, _action_token, has no definition). Entries point at the
// s_action_definition structs packed at 0x8273c654..0x8273cac8.
// @address 0x75cc50 g_action_definitions
#ifdef HALO3_64BIT
extern "C" s_action_definition *g_action_definitions[k_action_count];
#else
extern "C" s_action_definition *g_action_definitions[k_action_count] = {
    (s_action_definition *)(retail_73bb68 + (0x73c730 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c744 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c758 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c76c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c780 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c794 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c730 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c730 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c780 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c7a8 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c7bc - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c7d0 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c7e4 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c7f8 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c80c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c820 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c834 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c848 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c85c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c870 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c884 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c898 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c8ac - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c8c0 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c8d4 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c8e8 - 0x73bb68)),
    0,
    (s_action_definition *)(retail_73bb68 + (0x73c8fc - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c910 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c924 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c938 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c94c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c960 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c974 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c988 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c99c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c9b0 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c9c4 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c9d8 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c9ec - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca00 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca14 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca28 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca3c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c654 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c668 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c67c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c67c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca50 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca64 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c690 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c6a4 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca78 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c6b8 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c6cc - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c6cc - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c6e0 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c6f4 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73ca8c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73caa0 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73cab4 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c708 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c708 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c708 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c708 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c730 - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
    (s_action_definition *)(retail_73bb68 + (0x73c71c - 0x73bb68)),
};
#endif
#endif

c_motor_program_definition *c_motor_program_state::definition_get()
{
    if (m_program_type != _motor_program_none)
        return g_program_definition[m_program_type];
    else
        return 0;
}

// @address 0xebe88 ?find_task_definition@c_motor_program_definition@@QAAPAUs_motor_task_definition@@W4e_motor_task@@@Z
s_motor_task_definition *c_motor_program_definition::find_task_definition(e_motor_task task)
{
    s_motor_task_definition *result = 0;
    for (short task_index = 0; task_index < m_num_tasks; task_index++) {
        s_motor_task_definition *definition = m_task_definition_list[task_index];
        if (definition->type == task) {
            result = definition;
            break;
        }
    }
    return result;
}



// 0x36d448
e_motor_result generic_motor_program_submit(long mover_index, const c_motor_request *request)
{
    mover_datum *object = (mover_datum *)object_get_and_verify_type(mover_index, _object_mask_mover);
    e_motor_result result = _motor_failed;
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object, &object->motor_state);
    c_motor_program_definition *definition = state->definition_get();
    s_motor_task_definition *task_definition = definition->find_task_definition(request->m_task);
    if (task_definition && task_definition->submit)
        result = task_definition->submit(mover_index, request);
    return result;
}

bool c_motor_program_state::set_program(long object_index, e_motor_program new_program)
{
    bool result = true;
#ifdef HALO3_64BIT
    const unsigned long k_program_count = sizeof(g_program_definition) / sizeof(g_program_definition[0]);
    if (m_program_type != _motor_program_none && (unsigned long)m_program_type < k_program_count) {
        c_motor_program_definition *definition = g_program_definition[m_program_type];
        if (definition && definition->deactivate)
            definition->deactivate(object_index);
    }
    // deactivate() may relocate or delete the object in g_object_memory_pool; re-fetch state.
    mover_datum *object = (mover_datum *)object_try_and_get_and_verify_type(object_index, ~0UL);
    if (object == 0 || object->motor_state.size <= 0)
        return false;
    c_motor_program_state *target = (c_motor_program_state *)object_header_block_get(object, &object->motor_state);
    target->m_program_type = new_program;
    if (new_program != _motor_program_none && (unsigned long)new_program < k_program_count) {
        c_motor_program_definition *definition = g_program_definition[new_program];
        if (definition && definition->activate)
            result = definition->activate(object_index);
    }
#else
    if (m_program_type != _motor_program_none) {
        c_motor_program_definition *definition = g_program_definition[m_program_type];
        if (definition->deactivate)
            definition->deactivate(object_index);
    }
    m_program_type = new_program;
    if (new_program != _motor_program_none) {
        c_motor_program_definition *definition = g_program_definition[new_program];
        if (definition->activate)
            result = definition->activate(object_index);
    }
#endif
    return result;
}

// @address 0x383480 ?mover_default_program@@YA?AW4e_motor_program@@J@Z
e_motor_program mover_default_program(long mover_index)
{
    mover_datum *object = (mover_datum *)object_get_and_verify_type(mover_index, _object_mask_mover);
    e_motor_program program = _motor_program_none;
    switch (object->object.object_identifier.get_type()) {
    case _object_type_biped: {
        biped_definition *definition = (biped_definition *)tag_get('bipd', object->object.definition_index);
        if ((definition->physics.flags & (1UL << s_character_physics_definition::_flying_bit)) != 0)
            program = _motor_program_biped_flying;
        else
            program = _motor_program_biped_ground;
        break;
    }
    case _object_type_vehicle:
        program = _motor_program_vehicle;
        break;
    case _object_type_giant:
    case _object_type_effect_scenery:
        program = _motor_program_giant_scarab;
        break;
    default:
        // match: 0x383480: unreachable hint omits dead branch check
        __assume(0);
    }
    return program;
}
