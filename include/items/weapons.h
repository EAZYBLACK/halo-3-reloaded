#ifndef ITEMS_WEAPONS_H
#define ITEMS_WEAPONS_H

// Functions defined in tu/objectslibxbox/weapons.cpp.

union real_point3d;
union real_vector3d;
struct s_aim_assist_targeting_result;
struct s_predicted_weapon_fire_data;
struct s_scenario_weapon;

float weapon_get_pitch_throttling(long weapon_index);
float weapon_compute_movement_penalty(long weapon_index, bool forward, bool zoomed);
bool weapon_is_melee_only(long weapon_index);
float weapon_get_zoom_magnification(long weapon_index, short zoom_level);
bool weapon_is_tracking(long weapon_index);
bool weapon_reloading(long weapon_index, long magazine_index, short *out_reload_timer);
float weapon_estimate_time_to_target(long weapon_index, short barrel_index, float target_distance);
bool weapon_is_support_weapon_or_must_be_readied(long weapon_index);
void weapon_barrel_recover(long weapon_index, short barrel_index, bool recovering_empty);
long weapon_get_owner_unit_inventory_index(long weapon_index);
short weapon_rotate_zoom_level(long weapon_index, short zoom_level);
bool weapons_aim_assist_targeting_is_valid_for_plasma_pistol_lock(const s_aim_assist_targeting_result *aim_assist_targeting);
long weapon_get_rounds_inventory(long weapon_index, long magazine_index, bool this_weapon_only);
bool weapon_destroy_barrel(long weapon_index, long barrel_index);
bool weapon_damage_barrel(long weapon_index, long barrel_index);
bool weapon_is_zoomable(long weapon_index);
bool weapon_counts_towards_inventory_limit(long weapon_index);
bool weapon_uses_charging_melee(long weapon_index);
bool weapon_can_be_dual_wielded(long weapon_index);
void weapon_set_initial_rounds(long weapon_index, short magazine_index, short rounds_loaded, short rounds_total);
bool weapon_get_trigger_position(long weapon_index, short barrel_index, real_point3d *gun_position);
bool weapon_is_age_based(long weapon_index);
void weapon_age(long weapon_index, float delta_age);
long weapon_effect_new(long weapon_index, long old_effect_index, long effect_definition_index, float effect_scale, float effect_error);
bool weapon_can_be_stowed(long weapon_index, long parent_unit_index);
void weapon_stow(long weapon_index, long parent_unit_index);
bool weapon_is_depleted(long weapon_index);
bool weapon_setup_first_person_emulation(long weapon_index, long state_name);
void weapon_place(long weapon_index, const s_scenario_weapon *scenario_weapon);
void weapon_set_initial_rounds_from_scenario_weapon(long weapon_index, const s_scenario_weapon *scenario_weapon);
void weapons_fire_barrels();
void weapon_fire_barrels(long weapon_index, const s_predicted_weapon_fire_data *predicted_weapon_fire_data, long predicted_weapon_fire_data_count,
    bool fired_from_networking, long force_fire_barrel_index);
void weapon_barrel_add_fire_error(long weapon_index, long barrel_index);
void weapon_ready(long weapon_index, bool silent, bool immediate);
#if !defined(_XBOX) || defined(__clang__)
void weapon_redraw_lowered_sword(long weapon_index);
#endif
bool weapon_put_away(long weapon_index, bool silent, bool immediate);
bool weapon_can_be_fired(long weapon_index);
bool weapon_reload(long weapon_index, long magazine_index);
void weapon_steal_goodies(long weapon_index, long victim_weapon_index);
void weapon_set_total_rounds(long weapon_index, short *rounds_array);
void weapon_set_current_amount(long weapon_index, float current_amount);
void weapon_report_kill(long weapon_index, long object_index);
void weapon_reset(long weapon_index);
bool weapon_set_state(long weapon_index, long new_state, bool immediate);
bool weapon_aim(long weapon_index, short barrel_index, const real_point3d *origin, const real_point3d *target_point, float *ballistic_arcing_fraction, bool lob,
    real_vector3d *result_aim_vector, float *result_ticks, float *result_distance, float *result_velocity, bool *result_linear);
bool weapon_compute_function_value(long weapon_index, long function_name, long function_owner_definition_index, float *value, bool *active, bool *deterministic);
void weapon_barrel_fire(long weapon_index, short barrel_index, bool simulated);
extern "C" void weapon_stop_reload(long weapon_index, bool force_complete_reload);
extern "C" void simulation_weapon_prepare_for_interruption(long weapon_index, long prepare_to_interrupt_reload, bool prepare_to_fire);
extern "C" long weapon_respond_to_drop(long weapon_index);
bool weapon_is_dual_wielded(long weapon_index);
extern "C" void weapon_delay_predicted_state(long weapon_index);
long weapon_get_owner_unit_index(long weapon_index);
long weapon_get_effect_object_index(long weapon_index);
void weapon_barrel_clear_empty_click_bit(long weapon_index, short barrel_index);
long weapon_get_projectile_owner_unit_index(long weapon_index);
float weapon_trigger_get_charged_fraction(long weapon_index, short trigger_index);
// match: 0x724728: __restrict keeps the shipped callee mangling (PIA_N) and 0xa8 body; plain prototype emits PA_N with an 848B body and shifts .text +0x400
bool weapon_barrel_can_fire_this_tick(long weapon_index, short barrel_index, bool *__restrict can_start_recovering, bool *__restrict must_start_recovering, bool *__restrict recovering_empty);
void weapon_magazine_finish_reload(long weapon_index, short magazine_index, bool interrupted);
extern "C" bool weapon_magazine_is_reloading(long object_index, short slot_index, short *value);
bool weapon_is_charged_plasma_pistol(long weapon_index, bool ignore_state);
float weapon_get_age(long weapon_index);
bool weapon_trigger_can_begin_charging(long weapon_index, short trigger_index);
void weapon_barrel_idle(long weapon_index, short barrel_index);
void weapon_barrel_finish_recover(long weapon_index, short barrel_index);
void weapon_barrel_start_ejection_port(long weapon_index, short barrel_index, bool chamber);
void weapon_magazine_execute_reload(long weapon_index, short magazine_index);
extern "C" void emulated_first_person_handle_sound_interruptions(long weapon_index, long new_state, bool force_interruption);
bool weapon_update_first_person_emulation(long weapon_index);
bool weapon_barrel_check_for_reload(long weapon_index, long barrel_index);
bool weapon_magazine_start_or_continue_reload(long weapon_index, short magazine_index);
void weapon_magazine_start_chamber(long weapon_index, short magazine_index);
void weapon_trigger_fully_charged(long weapon_index, short trigger_index);
void weapon_trigger_release_charge(long weapon_index, short trigger_index);
void weapon_trigger_recover(long weapon_index, short trigger_index, bool clear_firing_flags);
void weapon_trigger_begin_tracking(long weapon_index, short trigger_index);
void weapon_trigger_begin_locked(long weapon_index, short trigger_index);
void weapon_trigger_begin_locking(long weapon_index, short trigger_index);
void weapon_trigger_begin_charging(long weapon_index, short trigger_index);
void weapon_magazine_set_state(long weapon_index, short magazine_index, short magazine_state);
extern "C" bool weapon_owner_submit_reload_action(long weapon_index, short magazine_index, bool continuation);
bool weapon_magazine_update(long weapon_index, long magazine_index);
void weapon_detonate(long weapon_index);
bool weapon_barrel_can_fire(long weapon_index, short barrel_index, bool fire_during_reloading);
void weapon_barrel_create_projectiles(long weapon_index, short barrel_index, const s_predicted_weapon_fire_data *predicted_weapon_fire_data,
    long predicted_weapon_fire_data_count, bool fired_from_networking);

struct weapon_interface_state;

void weapon_build_weapon_interface_state(long weapon_index, weapon_interface_state *state);
bool weapon_handle_potential_inventory_item(long weapon_index, long item_index, long unit_index, long player_index, short *rounds_picked_up);
extern "C" bool weapon_barrel_can_fire_this_tick_predicted(long weapon_index, short barrel_index, long *out_fire_count, long *out_recovery_timer,
    long *out_recovery_ticks, long *out_firing_idle_timer, long *out_firing_idle_per_round);
void weapon_barrel_set_fire_bit(long weapon_index, short barrel_index, bool fire);

enum e_unit_messages;

void weapon_send_message_to_unit(long weapon_index, e_unit_messages unit_message);
void weapon_trigger_determine_analog_autofire_behavior(long weapon_index, long trigger_index, bool *fire, bool *alt, bool *clear);
bool weapon_tracked_on_something_trackable(long weapon_index, long *target_index, char *model_target_index);
bool weapon_owner_autoaimed_on_lockable_target(long weapon_index, long *target_index, char *model_target_index);

#include "cseries/cseries_wrapped.h"

enum
{
    _weapon_movement_penalty_always = 0,
    _weapon_movement_penalty_when_zoomed,
    _weapon_movement_penalty_when_zoomed_or_reloading,
    NUMBER_OF_WEAPON_MOVEMENT_PENALTY_MODES
};

enum
{
    _weapon_barrel_effect_firing_effect = 0,
    _weapon_barrel_effect_overheated_effect,
    _weapon_barrel_effect_empty_effect,
    _weapon_barrel_effect_optional_secondary_firing_effect,
    k_weapon_barrel_effect_count
};
enum e_weapon_control_flags;
void weapon_owner_update(long weapon_index, c_flags<e_weapon_control_flags, unsigned short, 8> flags, float primary_trigger);

#endif // ITEMS_WEAPONS_H
