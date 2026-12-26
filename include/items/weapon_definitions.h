#ifndef ITEMS_WEAPON_DEFINITIONS_H
#define ITEMS_WEAPON_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"
#include "items/weapon_definition_flags.h"
#include "items/weapon_fire_types.h"
#include "cseries/cseries_wrapped.h"
#include "items/item_definitions.h"

struct s_melee_damage_effects
{
    s_tag_reference damage_effect;
    s_tag_reference response_effect;
};

struct s_magazine_ammunition {
    short rounds;
    unsigned long equipment_group_tag;
    TAG_POINTER(const char) equipment_name;
    long equipment_name_length;
    long definition_index;
};
// bits of weapon_magazine_definition::flags
enum
{
    _weapon_magazine_wastes_rounds_when_reloaded_bit = 0,
    _weapon_magazine_must_be_chambered_every_shot_bit
};

struct weapon_magazine_definition {
    unsigned long flags;
    short rounds_recharged_per_second;
    short rounds_total_initial;
    short rounds_total_maximum;
    short rounds_loaded_maximum;
    short rounds_inventory_maximum;         /* (rounds_total_maximum) */
    float reload_time;
    short rounds_reloaded;
    float chamber_time;
    // Reserved bytes in the serialized magazine definition.
    char interface_definition[0x34 - 0x1c];
    unsigned long reloading_effect_group_tag;
    TAG_POINTER(const char) reloading_effect_name;
    long reloading_effect_name_length;
    long reloading_effect_index;
    s_tag_reference reloading_damage_effect;
    unsigned long chambering_effect_group_tag;
    TAG_POINTER(const char) chambering_effect_name;
    long chambering_effect_name_length;
    long chambering_effect_index;
    s_tag_reference chambering_damage_effect;
    long ammunition_objects_count;
    TAG_POINTER(s_magazine_ammunition) ammunition_objects;
    long ammunition_objects_definition;
};
// bits of weapon_trigger_definition::flags
enum e_weapon_trigger_definition_flags
{
    _weapon_trigger_autofire_single_action_bit = 0,
    k_weapon_trigger_flags_count
};

// values of weapon_trigger_definition::trigger_prediction_type
enum
{
    _trigger_prediction_type_none = 0,
    _trigger_prediction_type_spew,
    _trigger_prediction_type_charge,
    k_trigger_prediction_type_count
};

// values of weapon_trigger_definition::behavior
enum
{
    _weapon_trigger_behavior_spew = 0,
    _weapon_trigger_behavior_latch,
    _weapon_trigger_behavior_latch_autofire,
    _weapon_trigger_behavior_charge,
    _weapon_trigger_behavior_latch_zoom,
    _weapon_trigger_behavior_latch_rocket_launcher,
    _weapon_trigger_behavior_spew_charge,
    _weapon_trigger_behavior_sword_charge,
    k_weapon_trigger_behavior_count
};

// values of weapon_trigger_definition::secondary_action, weapon_trigger_definition::primary_action
enum
{
    _weapon_trigger_autofire_action_fire = 0,
    _weapon_trigger_autofire_action_charge,
    _weapon_trigger_autofire_action_track,
    _weapon_trigger_autofire_action_fire_other,
    k_weapon_trigger_autofire_action_count
};

// values of weapon_trigger_definition::overcharged_action
enum
{
    _weapon_trigger_overcharged_action_none = 0,
    _weapon_trigger_overcharged_action_explodes,
    _weapon_trigger_overcharged_action_fire,
    k_weapon_trigger_overcharged_action_count
};

struct weapon_trigger_definition {
    long flags;
    short input;
    short behavior;
    short primary_barrel_index;
    short secondary_barrel_index;
    short trigger_prediction_type; // simulation_game_build_predicted_weapon: +0x0c
    float autofire_time;
    float autofire_throw;
    short secondary_action;
    short primary_action;
    float charging_time;
    float charged_time;
    short overcharged_action;
    unsigned short cancel_trigger_throw_cutoff;
    float charged_illumination;
    float spew_time;
    unsigned long charging_effect_group_tag;
    TAG_POINTER(const char) charging_effect_name;
    long charging_effect_name_length;
    long charging_effect_index; // tag-reference index
    unsigned long charging_damage_effect_group_tag;
    TAG_POINTER(const char) charging_damage_effect_name;
    long charging_damage_effect_name_length;
    long charging_damage_effect_index; // tag-reference index
    unsigned long charging_continuous_damage_effect_group_tag;
    TAG_POINTER(const char) charging_continuous_damage_effect_name;
    long charging_continuous_damage_effect_name_length;
    long charging_continuous_damage_effect_index; // tag-reference index
    float charged_drain_rate;
    unsigned long discharge_effect_group_tag;
    TAG_POINTER(const char) discharge_effect_name;
    long discharge_effect_name_length;
    long discharge_effect_index; // tag-reference index
    unsigned long discharge_damage_effect_group_tag;
    TAG_POINTER(const char) discharge_damage_effect_name;
    long discharge_damage_effect_name_length;
    long discharge_damage_effect_index; // tag-reference index
    float lock_on_hold_time;
    float lock_on_acquire_time;
    float lock_on_grace_period;
};
/* one barrel firing effect: its shot count range and the effect/damage/rider damage per firing kind (fire, misfire, empty, secondary) */
struct barrel_firing_effect {
    short shots_lower_bound;
    short shots_upper_bound;
    s_tag_reference effects[4];
    s_tag_reference damage_effects[4];
    s_tag_reference rider_damage_effects[4]; /* (0xc4 bytes) */
};
enum e_weapon_barrel_definition_flags
{
    _weapon_barrel_tracks_projectile_bit = 0,
    _weapon_barrel_random_firing_effects_bit,
    _weapon_barrel_can_fire_with_partial_ammunition_bit,
    _weapon_barrel_uses_weapon_origin_bit,
    _weapon_barrel_ejection_port_during_chamber_animation_bit,
    _weapon_barrel_use_error_when_unzoomed_bit,
    _weapon_barrel_projectiles_cannot_be_aimed_bit,
    _weapon_barrel_projectiles_have_identical_error_bit,
    _weapon_barrel_projectiles_fire_parallel_bit,
    _weapon_barrel_cannot_fire_while_others_firing_bit,
    _weapon_barrel_cannot_fire_while_others_recovering_bit,
    _weapon_barrel_dont_clear_fire_after_recovering_bit,
    _weapon_barrel_stagger_across_multiple_markers_bit,
    _weapon_barrel_fires_locked_projectiles_bit,
    _weapon_barrel_can_fire_at_maximum_age_bit,
    _weapon_barrel_use_one_firing_effect_per_burst_bit,
    _weapon_barrel_ignore_tracked_object_bit,
    _weapon_barrel_has_beam_attachments_bit = 18
};

struct weapon_barrel_definition {
    union
    {
        unsigned long flags;
        c_flags_no_init<e_weapon_barrel_definition_flags, unsigned long, 15> barrel_flags;
    };
    float initial_rate_of_fire;
    float final_rate_of_fire;
    float rate_of_fire_acceleration_time;
    float rate_of_fire_deceleration_time;
    float barrel_spin_scale;
    float blurred_rate_of_fire;
    short minimum_shots_per_fire;
    short maximum_shots_per_fire;
    float fire_recovery_time;
    float soft_recovery_fraction;
    short magazine_index;
    short rounds_per_shot;
    short minimum_rounds_loaded_per_shot;
    short rounds_between_tracers;
    long barrel_marker_name;
    short barrel_prediction_type;
    short firing_noise;
    float error_acceleration_time;
    float error_deceleration_time;
    float damage_error_lower_bound;
    float damage_error_upper_bound;
    float min_error_pitch_rate;
    float full_error_pitch_rate;
    float pitch_error_power;
    float dual_error_acceleration_time;
    float dual_error_deceleration_time;
    float runtime_dual_error_acceleration_rate;
    float runtime_dual_error_deceleration_rate;
    float projectile_dual_error_inner_cone_angle;
    float projectile_dual_error_angle_lower_bound;
    float projectile_dual_error_angle_upper_bound;
    float dual_weapon_damage_scale;
    short projectile_distribution_function;
    short projectiles_per_shot;
    float projectile_distribution_angle;
    float projectile_error_inner_cone_angle;
    float projectile_error_angle_lower_bound;
    float projectile_error_angle_upper_bound;
    long first_person_weapon_offset_block_count;
    TAG_POINTER(real_point3d) first_person_weapon_offset_block;
    long first_person_weapon_offset_block_definition;
    unsigned char damage_effect_reporting_type;
    unsigned long projectile_group_tag;
    TAG_POINTER(const char) projectile_name;
    long projectile_name_length;
    long projectile_index;
    unsigned long optional_secondary_projectile_group_tag;
    TAG_POINTER(const char) optional_secondary_projectile_name;
    long optional_secondary_projectile_name_length;
    long optional_secondary_projectile_index; // tag-reference index
    unsigned long damage_effect_group_tag;
    TAG_POINTER(const char) damage_effect_name;
    long damage_effect_name_length;
    long damage_effect_index; // tag-reference index
    unsigned long crate_projectile_group_tag;
    TAG_POINTER(const char) crate_projectile_name;
    long crate_projectile_name_length;
    long crate_projectile_index; // tag-reference index
    float crate_projectile_speed;
    float ejection_port_recovery_time;
    float illumination_recovery_time;
    float heat_generated_per_round;          /* (heat generated per round) */
    float age_generated_per_round;
    float age_generated_per_round_campaign;
    float overloading_time;
    float initial_angle_change_per_shot;
    float final_angle_change_per_shot;
    float angle_change_acceleration_time;
    float angle_change_deceleration_time;
    short angle_change_function;
    float runtime_angle_change_acceleration_rate;
    float runtime_angle_change_deceleration_rate;
    float runtime_illumination_recovery_rate;
    float runtime_ejection_port_recovery_rate;
    float runtime_rate_of_fire_acceleration_rate;
    float runtime_rate_of_fire_deceleration_rate;
    float runtime_error_acceleration_rate;
    float runtime_error_deceleration_rate;
    long firing_effects_count;
    TAG_POINTER(barrel_firing_effect) firing_effects;
    long firing_effects_definition;          /* (0x134 bytes) */
};
typedef char weapon_item_definition_size[(sizeof(_item_definition) == 0x1ac) ? 1 : -1];
// bits of weapon_definition::secondary_flags
enum e_weapon_definition_secondary_flags
{
    _weapon_magnetizes_only_when_zoomed_bit = 0,
    _weapon_force_allow_equipment_throwing_bit,
    _weapon_non_lunge_melee_dash_disabled_bit
};

// values of weapon_definition::weapon_type
enum
{
    _weapon_type_undefined = 0,
    _weapon_type_shotgun,
    _weapon_type_needler,
    _weapon_type_plasma_pistol,
    _weapon_type_plasma_rifle,
    _weapon_type_rocket_launcher,
    _weapon_type_energy_blade,
    _weapon_type_spartan_laser,
    NUMBER_OF_WEAPON_TYPES
};

// values of weapon_definition::weapon_tracking_type
enum
{
    _weapon_tracking_type_none = 0,
    _weapon_tracking_type_human,
    _weapon_tracking_type_plasma,
    NUMBER_OF_WEAPON_TRACKING_TYPES
};

// values of weapon_definition::multiplayer_weapon_type
enum
{
    _weapon_multiplayer_type_none = 0,
    _weapon_multiplayer_type_ctf_flag,
    _weapon_multiplayer_type_oddball_ball,
    _weapon_multiplayer_type_headhunter_head,
    _weapon_multiplayer_type_juggernaut_powerup_UNUSED,
    NUMBER_OF_MULTIPLAYER_WEAPON_TYPES
};

struct weapon_definition {
    _item_definition item;
    union {
        unsigned long flags;
        c_flags_no_init<e_weapon_definition_flags, unsigned long, 30> m_flags;
    };
    unsigned long secondary_flags;          // actions.cpp melee dash suppression
    long old_label;
    short secondary_trigger_mode;
    short maximum_alternate_shots_loaded;
    float turn_on_time;
    float ready_time;
    unsigned long ready_effect_group_tag;
    TAG_POINTER(const char) ready_effect_name;
    long ready_effect_name_length;
    long ready_effect;
    unsigned long ready_damage_effect_group_tag;
    TAG_POINTER(const char) ready_damage_effect_name;
    long ready_damage_effect_name_length;
    long ready_damage_effect; // tag-reference index
    float heat_recovery_threshold;
    float heat_overheated_threshold;
    float heat_detonation_threshold;
    float overheated_explosion_fraction;
    float heat_loss_per_second;
    float heat_illumination;
    float overheated_heat_loss_per_second;
    unsigned long overheated_effect_group_tag;
    TAG_POINTER(const char) overheated_effect_name;
    long overheated_effect_name_length;
    long overheated_effect; // tag-reference index
    unsigned long overheated_damage_effect_group_tag;
    TAG_POINTER(const char) overheated_damage_effect_name;
    long overheated_damage_effect_name_length;
    long overheated_damage_effect; // tag-reference index
    s_tag_reference detonation_effect;
    s_tag_reference detonation_damage_effect;
    unsigned long melee_attack_damage_group_tag;
    TAG_POINTER(const char) melee_attack_damage_name;
    long melee_attack_damage_name_length;
    long melee_attack_damage;
    unsigned long melee_attack_response_group_tag;
    TAG_POINTER(const char) melee_attack_response_name;
    long melee_attack_response_name_length;
    long melee_attack_response;
    real_vector3d melee_bounds;
    s_melee_damage_effects melee_damage_parameters[6];
    unsigned long melee_clang_effect_group_tag;
    TAG_POINTER(const char) melee_clang_effect_name;
    long melee_clang_effect_name_length;
    long melee_clang_effect;
    unsigned char melee_damage_reporting_type;
    short zoom_level_count;
    float zoom_magnification_minimum;
    float zoom_magnification_maximum;
    float primary_autoaim_angle;
    float primary_autoaim_distance;
    float primary_autoaim_falloff_distance;
    float magnetism_angle;
    float magnetism_distance;
    float magnetism_falloff_distance;
    float deviation_angle;
    // Reserved bytes in the serialized aim-assist parameters.
    char spare_after_deviation_angle[0x378 - 0x364];
    short movement_penalty_mode;
    float forward_movement_penalty;
    float sideways_movement_penalty;
    float scariness;
    float weapon_power_on_time;
    float weapon_power_off_time;
    unsigned long weapon_power_on_effect_group_tag;
    TAG_POINTER(const char) weapon_power_on_effect_name;
    long weapon_power_on_effect_name_length;
    long weapon_power_on_effect;
    unsigned long weapon_power_off_effect_group_tag;
    TAG_POINTER(const char) weapon_power_off_effect_name;
    long weapon_power_off_effect_name_length;
    long weapon_power_off_effect; // tag-reference index
    float age_heat_recovery_penalty;
    float age_rate_of_fire_penalty;
    float age_misfire_start;
    float age_misfire_chance;
    unsigned long pickup_sound_group_tag;
    TAG_POINTER(const char) pickup_sound_name;
    long pickup_sound_name_length;
    long pickup_sound; // tag-reference index
    unsigned long zoom_in_sound_group_tag;
    TAG_POINTER(const char) zoom_in_sound_name;
    long zoom_in_sound_name_length;
    long zoom_in_sound;
    unsigned long zoom_out_sound_group_tag;
    TAG_POINTER(const char) zoom_out_sound_name;
    long zoom_out_sound_name_length;
    long zoom_out_sound;
    float active_camo_ding;
    float active_camo_regrowth_rate;
    long weapon_handle_node;
    long weapon_class_name;
    long weapon_name;
    short multiplayer_weapon_type;
    short weapon_type;
    short weapon_tracking_type;
    s_tag_reference interface_definition;
    s_tag_block first_person;
    s_tag_reference chud_interface;
    s_tag_block predicted_resources;
    c_typed_tag_block<weapon_magazine_definition> magazines;
    union {
        struct {
            long trigger_count;
            TAG_POINTER(weapon_trigger_definition) triggers;
            long trigger_definition;
        };
        c_typed_tag_block<weapon_trigger_definition> trigger_definitions;
    };
    long barrel_count;
    TAG_POINTER(weapon_barrel_definition) barrels;
    long barrel_definition;
    float runtime_weapon_power_on_velocity;
    float runtime_weapon_power_off_velocity;
    float first_person_movement_max_acceleration;
    float first_person_movement_max_velocity;
    float first_person_turning_max_acceleration;
    float first_person_turning_max_velocity;
    unsigned long deployed_vehicle_group_tag;
    TAG_POINTER(const char) deployed_vehicle_name;
    long deployed_vehicle_name_length;
    long deployed_vehicle;                  // actions.cpp deploy_turret
    unsigned long tossed_weapon_group_tag;
    TAG_POINTER(const char) tossed_weapon_name;
    long tossed_weapon_name_length;
    long tossed_weapon_index;
    unsigned long aged_effect_group_tag;
    TAG_POINTER(const char) aged_effect_name;
    long aged_effect_name_length;
    long aged_effect; // tag-reference index
    unsigned long aged_weapon_group_tag;
    TAG_POINTER(const char) aged_weapon_name;
    long aged_weapon_name_length;
    long aged_weapon_index;
    unsigned long aged_material_effects_group_tag;
    TAG_POINTER(const char) aged_material_effects_name;
    long aged_material_effects_name_length;
    long aged_material_effects;
    float external_aging_amount;
    float external_aging_amount_campaign;
    real_point3d first_person_weapon_offset;
    real_vector2d first_person_scope_size;
    real_bounds support_third_person_camera_bounds;
    float weapon_zoom_time_seconds;
    float weapon_ready_for_use_time_seconds;
    long unit_stow_anchor_name;
};

typedef char weapon_definition_flags_offset[(offsetof(weapon_definition, flags) == 0x1ac) ? 1 : -1];
typedef char weapon_definition_magazines_offset[(offsetof(weapon_definition, magazines) == 0x444) ? 1 : -1];
typedef char weapon_definition_triggers_offset[(offsetof(weapon_definition, trigger_count) == 0x450) ? 1 : -1];
typedef char weapon_definition_picked_up_message_offset[(offsetof(weapon_definition, item.picked_up_message) == 0x118) ? 1 : -1];
typedef char weapon_definition_reporting_offset[(offsetof(weapon_definition, melee_damage_reporting_type) == 0x33c) ? 1 : -1];
typedef char weapon_definition_zoom_offset[(offsetof(weapon_definition, zoom_level_count) == 0x33e) ? 1 : -1];
typedef char weapon_definition_fov_offset[(offsetof(weapon_definition, weapon_zoom_time_seconds) == 0x4f4) ? 1 : -1];
typedef char weapon_definition_reload_interrupt_offset[(offsetof(weapon_definition, weapon_type) == 0x406) ? 1 : -1];
typedef char weapon_definition_tracking_offset[(offsetof(weapon_definition, weapon_tracking_type) == 0x408) ? 1 : -1];
struct weapon_first_person_interface_definition;

const weapon_first_person_interface_definition *weapon_definition_get_first_person_interface_by_character(
    const weapon_definition *definition, long player_character_type);

typedef char weapon_magazine_definition_size[(sizeof(weapon_magazine_definition) == 0x80) ? 1 : -1];
typedef char weapon_melee_damage_size[(sizeof(s_melee_damage_effects) == 0x20) ? 1 : -1];
typedef char weapon_definition_melee_attack_damage_offset[(offsetof(weapon_definition, melee_attack_damage) == 0x24c) ? 1 : -1];
typedef char weapon_definition_melee_bounds_offset[(offsetof(weapon_definition, melee_bounds) == 0x260) ? 1 : -1];
typedef char weapon_definition_melee_parameters_offset[(offsetof(weapon_definition, melee_damage_parameters) == 0x26c) ? 1 : -1];
typedef char weapon_definition_zoom_levels_offset[(offsetof(weapon_definition, zoom_level_count) == 0x33e) ? 1 : -1];
typedef char weapon_definition_zoom_out_offset[(offsetof(weapon_definition, zoom_out_sound) == 0x3ec) ? 1 : -1];
typedef char weapon_definition_first_person_offset[(offsetof(weapon_definition, first_person) == 0x41c) ? 1 : -1];
typedef char weapon_definition_full_age_effects_offset[(offsetof(weapon_definition, aged_material_effects) == 0x4cc) ? 1 : -1];

typedef char weapon_external_aging_amount_offset[(offsetof(weapon_definition, external_aging_amount) == 0x4d0) ? 1 : -1];
typedef char weapon_external_aging_amount_campaign_offset[(offsetof(weapon_definition, external_aging_amount_campaign) == 0x4d4) ? 1 : -1];
typedef char weapon_fov_change_time_offset[(sizeof(void *) != 4 || (offsetof(weapon_definition, weapon_zoom_time_seconds) == 0x4f4)) ? 1 : -1];

typedef char weapon_secondary_flags_offset[(offsetof(weapon_definition, secondary_flags) == 0x1b0) ? 1 : -1];
typedef char weapon_deployed_vehicle_offset[(offsetof(weapon_definition, deployed_vehicle) == 0x48c) ? 1 : -1];

typedef char weapon_autoaim_offset[(offsetof(weapon_definition, primary_autoaim_angle) == 0x348) ? 1 : -1];
typedef char weapon_deviation_offset[(offsetof(weapon_definition, deviation_angle) == 0x360) ? 1 : -1];
typedef char weapon_trigger_behavior_offset[(offsetof(weapon_trigger_definition, behavior) == 6) ? 1 : -1];
typedef char weapon_trigger_prediction_offset[(offsetof(weapon_trigger_definition, trigger_prediction_type) == 0xc) ? 1 : -1];
typedef char weapon_detonation_effect_offset[(offsetof(weapon_definition, detonation_effect.index) == 0x22c) ? 1 : -1];
typedef char weapon_detonation_damage_offset[(offsetof(weapon_definition, detonation_damage_effect.index) == 0x23c) ? 1 : -1];
typedef char weapon_definition_size[(sizeof(weapon_definition) == 0x500) ? 1 : -1];
typedef char weapon_trigger_definition_size[(sizeof(weapon_trigger_definition) == 0x90) ? 1 : -1];
typedef char weapon_barrel_definition_size[(sizeof(weapon_barrel_definition) == 0x134) ? 1 : -1];
typedef char weapon_magazine_ammunition_size[(sizeof(s_magazine_ammunition) == 0x14) ? 1 : -1];
typedef char weapon_magazine_reload_time_offset[(offsetof(weapon_magazine_definition, reload_time) == 0x10) ? 1 : -1];
typedef char weapon_magazine_chamber_time_offset[(offsetof(weapon_magazine_definition, chamber_time) == 0x18) ? 1 : -1];
typedef char weapon_magazine_reload_effect_offset[(offsetof(weapon_magazine_definition, reloading_effect_group_tag) == 0x34) ? 1 : -1];
typedef char weapon_movement_penalty_mode_offset[(offsetof(weapon_definition, movement_penalty_mode) == 0x378) ? 1 : -1];
typedef char weapon_magazine_ammunition_group_offset[(offsetof(s_magazine_ammunition, equipment_group_tag) == 4) ? 1 : -1];
typedef char weapon_magazine_reload_damage_offset[(offsetof(weapon_magazine_definition, reloading_damage_effect) == 0x44) ? 1 : -1];
typedef char weapon_magazine_chamber_damage_offset[(offsetof(weapon_magazine_definition, chambering_damage_effect) == 0x64) ? 1 : -1];
typedef char weapon_barrel_acceleration_offset[(offsetof(weapon_barrel_definition, rate_of_fire_acceleration_time) == 0xc) ? 1 : -1];
typedef char weapon_barrel_projectile_group_offset[(offsetof(weapon_barrel_definition, projectile_group_tag) == 0x98) ? 1 : -1];
typedef char weapon_barrel_overload_offset[(offsetof(weapon_barrel_definition, overloading_time) == 0xf0) ? 1 : -1];
typedef char weapon_barrel_runtime_angle_change_acceleration_rate_offset[(offsetof(weapon_barrel_definition, runtime_angle_change_acceleration_rate) == 0x108) ? 1 : -1];
typedef char weapon_movement_penalty_offset[(offsetof(weapon_definition, forward_movement_penalty) == 0x37c) ? 1 : -1];
typedef char weapon_trigger_autofire_offset[(offsetof(weapon_trigger_definition, autofire_time) == 0x10) ? 1 : -1];
typedef char weapon_trigger_secondary_action_offset[(offsetof(weapon_trigger_definition, secondary_action) == 0x18) ? 1 : -1];
typedef char weapon_trigger_illumination_offset[(offsetof(weapon_trigger_definition, charged_illumination) == 0x28) ? 1 : -1];
typedef char weapon_heat_recovery_offset[(offsetof(weapon_definition, heat_recovery_threshold) == 0x1e4) ? 1 : -1];
typedef char weapon_heat_illumination_offset[(offsetof(weapon_definition, heat_illumination) == 0x1f8) ? 1 : -1];

#endif // ITEMS_WEAPON_DEFINITIONS_H
