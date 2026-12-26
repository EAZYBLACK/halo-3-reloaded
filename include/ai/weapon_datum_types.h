#ifndef AI_WEAPON_DATUM_TYPES_H
#define AI_WEAPON_DATUM_TYPES_H

#include "items/item_types.h"
#include <stddef.h>
#include "animations/animation_id.h"

// values of weapon_magazine::state
enum
{
    _magazine_idle = 0,
    _magazine_reloading_single,
    _magazine_reloading_continuous_starting,
    _magazine_reloading_continuous_underway,
    _magazine_reloading_continuous_ending,
    _magazine_unchambered,
    _magazine_chambering,
    _magazine_busy,
    NUMBER_OF_WEAPON_MAGAZINE_STATES
};

struct weapon_magazine
{
    short state;
    short state_timer;
    short original_time;
    short rounds_inventory;
    short rounds_inventory_delayed;
    short rounds_loaded;
    short rounds_loaded_delayed;
    short rounds_fractional_recharged;
    short reload_timer;
    short reload_duration;
    short reload_weapon_disable_duration;
    short shotgun_chambered_timer;
};

// bits of weapon_barrel::flags
enum
{
    _weapon_barrel_fire_bit = 0,
    _weapon_barrel_create_projectiles_bit,
    _weapon_barrel_destroyed_bit,
    _weapon_barrel_blurred_bit,
    _weapon_barrel_fired_before_charging_bit,
    _weapon_barrel_damaged_bit,
    _weapon_barrel_did_empty_click_bit,
    _weapon_barrel_did_firing_effect_this_burst_bit
};

// values of weapon_barrel::state
enum
{
    _barrel_state_idle = 0,
    _barrel_state_firing,
    _barrel_state_locked_recovering,
    _barrel_state_locked_recovering_empty,
    _barrel_state_recovering,
    k_barrel_state_count
};

struct weapon_barrel {
    char firing_idle_ticks;
    char state;
    short state_timer;
    unsigned short flags;
    unsigned short fire_count;
    unsigned short firing_effects_used_flags;
    short firing_effect_index;
    short firing_effect_shots_remaining;
    short sequential_non_tracer_rounds;
    float rate_of_fire;
    float ejection_port_position;
    float illumination;
    float current_error;
    float angle_change_scale;
    float bonus_shot_fraction;

    float recovery_overflow;
    short bonus_shot_count;
    unsigned char staggered_marker_offset;
    unsigned char predicted_recovery_timer;
    long effect_index;
};
// bits of weapon_trigger::flags
enum
{
    _weapon_trigger_released_since_last_shot_bit = 0,
    _weapon_trigger_destroyed_bit,
    _weapon_trigger_fired_before_charging_bit,
    _weapon_trigger_did_primary_autofire_action_bit,
    _weapon_trigger_did_secondary_autofire_action_bit,
    _weapon_trigger_spewing_bit,
    _weapon_trigger_charge_from_predicted_trigger,
    _weapon_trigger_held_from_script_bit,
    _weapon_trigger_trying_to_track,
    _weapon_trigger_began_tracking_cycle
};

// values of weapon_trigger::state
enum
{
    _trigger_state_idle = 0,
    _trigger_state_charging,
    _trigger_state_charged,
    _trigger_state_tracking,
    _trigger_state_spewing,
    _trigger_state_locking,
    _trigger_state_locked,
    _trigger_state_safe_tracking,
    k_trigger_state_count
};

struct weapon_trigger {
    char state;
    unsigned char utility_timer;
    unsigned char recent_spew_timer;
    short state_timer;
    unsigned short flags;
    long charging_effect_index;
};
struct weapon_first_person_emulation
{
    long graph_index;
    c_animation_id animation_id;
    float animation_time;
    long state_name;
    long weapon_slot;
};
// bits of weapon_datum::weapon_flags, weapon_datum::flags, weapon_datum::flags_bytes
enum e_weapon_flags
{
    _weapon_create_projectiles_bit = 0,
    _weapon_overheated_bit,
    _weapon_overheated_exit_bit,
    _weapon_overheat_recoil_bit,
    _weapon_power_changing_bit,
    _weapon_turned_on_bit,
    _weapon_multiplayer_tracking_bit,
    _weapon_multiplayer_inventory_flag,
    _weapon_ready_for_use_bit,
    _weapon_game_engine_first_bit,
    _weapon_game_engine_last_bit = 12
};

// values of weapon_datum::state
enum e_weapon_state
{
    _weapon_state_idle = 0,
    _weapon_state_primary_recoil,
    _weapon_state_secondary_recoil,
    _weapon_state_primary_chamber,
    _weapon_state_secondary_chamber,
    _weapon_state_primary_reload,
    _weapon_state_secondary_reload,
    _weapon_state_primary_charged,
    _weapon_state_secondary_charged,
    _weapon_state_ready,
    _weapon_state_put_away,
    NUMBER_OF_WEAPON_STATES
};

struct weapon_datum
{
    union { item_datum item; long definition_index; };
    union { unsigned short flags; unsigned char flags_bytes[2]; c_flags_no_init<long, unsigned short, 16> weapon_flags; };
    unsigned short control_flags;
    unsigned char primary_trigger;
    unsigned char last_primary_trigger;
    unsigned char last_hill_or_valley;
    signed char primary_trigger_direction;
    signed char primary_trigger_down_ticks;
    unsigned char barrel_spin;
    signed char tracked_model_target_index;
    // PC port: predicted_delay_timer holds multi-tick counts (>1); bool triggers Clang !range !{0, 2} truncation on even ticks.
    union { unsigned char predicted; unsigned char predicted_delay_timer; };
    union { unsigned short state_value; short state; };
    short state_timer;
    short weapon_disabled_by_reload_timer;
    short multiplayer_weapon_identifier;
    short simulation_weapon_identifier;
    unsigned char turn_on_timer;
    unsigned char ready_for_use_timer;
    float heat;
    float age;
    float delayed_age;
    float overcharged;
    float current_power;
    float desired_power;
    long tracked_object_index;
    long recoil_angular_velocity; // unreferenced bytes between tracked_object_index and alternate_shots_loaded; no readers in tree
    long pad1ac;
    short alternate_shots_loaded;
    weapon_barrel barrels[2];
    weapon_trigger triggers[2];
    weapon_magazine magazines[2];
    long overheated_effect_index;
    long game_time_last_fired;
    long tracked_object_last_target_acquisition_time;
    weapon_first_person_emulation first_person_emulation;
    long current_sound_index;
    long current_sound_state;
};

typedef char weapon_multiplayer_identifier_offset[(offsetof(weapon_datum, multiplayer_weapon_identifier) == 0x186) ? 1 : -1];

typedef char weapon_magazine_size[(sizeof(weapon_magazine) == 0x18) ? 1 : -1];
typedef char weapon_desired_power_offset[(offsetof(weapon_datum, desired_power) == 0x1a0) ? 1 : -1];
typedef char weapon_age_offset[(offsetof(weapon_datum, age) == 0x190) ? 1 : -1];
typedef char weapon_overcharged_offset[(offsetof(weapon_datum, overcharged) == 0x198) ? 1 : -1];
typedef char weapon_magazine_original_time_offset[(offsetof(weapon_magazine, original_time) == 4) ? 1 : -1];
typedef char weapon_tracked_model_target_offset[(offsetof(weapon_datum, tracked_model_target_index) == 0x17e) ? 1 : -1];
typedef char weapon_predicted_offset[(offsetof(weapon_datum, predicted) == 0x17f) ? 1 : -1];
typedef char weapon_magazines_offset[(offsetof(weapon_datum, magazines) == 0x234) ? 1 : -1];

typedef char weapon_barrel_size[(sizeof(weapon_barrel) == 0x34) ? 1 : -1];
typedef char weapon_trigger_size[(sizeof(weapon_trigger) == 0xc) ? 1 : -1];
typedef char weapon_trigger_state_timer_offset[(offsetof(weapon_trigger, state_timer) == 4) ? 1 : -1];
typedef char weapon_alternate_shots_loaded_offset[(offsetof(weapon_datum, alternate_shots_loaded) == 0x1b0) ? 1 : -1];
typedef char weapon_barrels_offset[(offsetof(weapon_datum, barrels) == 0x1b4) ? 1 : -1];
typedef char weapon_triggers_offset[(offsetof(weapon_datum, triggers) == 0x21c) ? 1 : -1];
typedef char weapon_first_person_offset[(offsetof(weapon_datum, first_person_emulation) == 0x270) ? 1 : -1];
typedef char weapon_datum_size[(sizeof(weapon_datum) == 0x28c) ? 1 : -1];

typedef char state_offset[(offsetof(weapon_datum, state) == 0x180) ? 1 : -1];
typedef char weapon_flags_bytes_offset[(offsetof(weapon_datum, flags_bytes) == 0x174) ? 1 : -1];

#endif // AI_WEAPON_DATUM_TYPES_H
