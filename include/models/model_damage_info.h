#ifndef MODELS_MODEL_DAMAGE_INFO_H
#define MODELS_MODEL_DAMAGE_INFO_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "game/materials.h"

struct s_region_transition {
    long region_name;
    short new_state;
    short runtime_region_index;
};
// bits of s_instantaneous_damage_response::response_flags
enum e_damage_response_flag
{
    _damage_response_forces_object_to_die_bit = 0,
    _damage_response_inhibits_melee_attack_bit,
    _damage_response_inhibits_ranged_attack_bit,
    _damage_response_inhibits_walking_bit,
    _damage_response_forces_drop_weapon_bit,
    _damage_response_destroys_weapon_primary_trigger_bit,
    _damage_response_destroys_weapon_secondary_trigger_bit,
    _damage_response_destroys_object_bit,
    _damage_response_damages_weapon_primary_trigger_bit,
    _damage_response_damages_weapon_secondary_trigger_bit,
    _damage_response_light_damage_left_turn_bit,
    _damage_response_major_damage_left_turn_bit,
    _damage_response_light_damage_right_turn_bit,
    _damage_response_major_damage_right_turn_bit,
    _damage_response_light_damage_engine_bit,
    _damage_response_major_damage_engine_bit,
    _damage_response_forces_object_to_die_no_player_solo_bit,
    _damage_response_causes_detonation_bit,
    _damage_response_fires_on_creation_bit,
    _damage_response_variant_objects_die_bit,
    _damage_response_force_unattached_effects_bit,
    _damage_response_fire_only_under_threshold_bit,
    _damage_response_triggers_special_death_bit,
    _damage_response_fires_on_special_death_bit,
    _damage_response_fires_on_non_special_death_bit,
    _damage_response_causes_giants_to_buckle,
    _damage_response_causes_campaign_detonation_bit,
    _damage_response_skip_sounds_on_generic_effect_bit,
    _damage_response_causes_giants_to_die
};

// values of s_instantaneous_damage_response::custom_response_behavior
enum e_damage_response_custom_response_behavior
{
    _damage_response_custom_response_behavior_plays_always = 0,
    _damage_response_custom_response_behavior_plays_on_match,
    _damage_response_custom_response_behavior_plays_on_no_match,
    _damage_response_custom_response_behavior_plays_on_match_or_empty_string,
    k_damage_response_custom_response_behavior_count
};

// values of s_instantaneous_damage_response::constraint_damage_type
enum e_damage_response_constraint_damage_type
{
    _damage_response_constraint_damage_type_none = 0,
    _damage_response_constraint_damage_type_destroy_one,
    _damage_response_constraint_damage_type_destroy_all,
    _damage_response_constraint_damage_type_loosen_one,
    _damage_response_constraint_damage_type_loosen_all,
    k_damage_response_constraint_damage_type_count
};

struct s_instantaneous_damage_response {
    short damage_response_type;
    unsigned short constraint_damage_type;
    long constraint_name_or_group_name;
    long response_flags;
    float damage_threshold;
    s_tag_reference transition_effect_generic;
    s_tag_reference transition_effect_specific;
    s_tag_reference transition_damage_effect;
    union {
        s_region_transition region_states[2];
        struct {
            long region_name_a;
            short transition_region_new_state;
            short region_a;
            long region_name_b;
            short secondary_region_new_state;
            short secondary_region_runtime_index;
        };
    };
    short destroy_instance_group_index;
    short custom_response_behavior;
    long custom_response_label;
    long transition_effect_marker_name;
    long transition_damage_effect_marker_name;
    float response_delay_seconds;
    s_tag_reference response_delay_effect;
    long response_delay_effect_effect_marker_name;
    long ejecting_seat_name;
    float skip_fraction;
    long destroyed_child_object_marker_name;
    float total_damage_threshold;
};
// bits of s_model_damage_section::flags
enum
{
    _damage_section_cosmetic_damage_bit = 0,
    _damage_section_takes_full_damage_when_parent_dies_bit,
    _damage_section_cannot_die_with_riders_bit,
    _damage_section_takes_full_damage_when_parent_destroyed_bit,
    _damage_section_restored_on_resurrection,
    _damage_section_unused5_bit,
    _damage_section_unused6_bit,
    _damage_section_headshottable_bit,
    _damage_section_ignores_shield_bit,
    _damage_section_takes_full_damage_when_parent_shield_depleted_bit
};

struct s_model_damage_section {
    long name;
    long flags;
    float vitality;
    s_tag_block instantaneous_health_responses;
    char pad18[48 - 24];
    float stun_time;
    float recharge_time;
    float runtime_recharge_velocity;
    long resurrection_restored_region_name;
    short runtime_resurrection_restored_region_index;
};
struct s_damage_node {
    short damage_part;
    char pad2[16 - 2];
};
// bits of s_model_damage_info::flags
enum
{
    _damage_info_takes_shield_damage_for_children_bit = 0,
    _damage_info_takes_body_damage_for_children_bit,
    _damage_info_always_shields_friendly_damage_bit,
    _damage_info_children_take_area_damage_bit,
    _damage_info_parent_never_takes_body_damage_for_us_bit,
    _damage_info_only_hurt_by_explosives_bit,
    _damage_info_parent_never_takes_shield_damage_for_us_bit,
    _damage_info_cannot_die_from_damage_bit,
    _damage_info_passes_attached_damage_to_riders_bit,
    _damage_info_shield_depletion_is_permanent_bit,
    _damage_info_shield_depletion_force_hard_ping_bit,
    _damage_info_no_ai_damage_bit,
    _damage_info_health_regrows_while_dead_bit,
    _damage_info_play_shield_recharge_only_when_empty_bit,
    _damage_info_ignore_force_minimum_transfer_bit
};

struct s_model_damage_info {
    long flags;
    long global_indirect_material_name;
    short indirect_damage_section_index;
    short : 16;
    float damage_transfer_percentage_unused;
    char collision_damage_reporting_type;
    unsigned char response_damage_reporting_type;
    char pad12[40 - 18];
    float maximum_body_vitality;
    float minimum_body_stun_damage;
    float body_stun_time;
    float body_recharge_time;
    float body_recharge_fraction;
    char pad3c[124 - 60];
    float maximum_shield_vitality;
    long global_shield_material_name;
    float minimum_shield_stun_damage;
    float shield_stun_time;
    float shield_recharge_time;
    float shield_damaged_effect_threshold;
    s_tag_reference shield_damaged_effect;
    s_tag_reference shield_depleted_effect;
    s_tag_reference shield_recharging_effect;
    s_tag_block damage_sections;
    s_tag_block runtime_nodes;
    c_global_material_type runtime_global_shield_material_type;
    c_global_material_type runtime_global_indirect_material_type;
    float runtime_shield_recharge_velocity;
    float runtime_body_recharge_velocity;
    s_tag_block damage_seat_infos;
    s_tag_block damage_constraint_infos;
};

struct object_damage_section {
    unsigned short response_flags;
    unsigned char current_damage;
    unsigned char timed_response_damage_info;
    union {
        unsigned short delayed_response;
#if defined(_XBOX) && !defined(__clang__)
        struct { unsigned short delayed_response_flags : 4; unsigned short delayed_response_index : 12; };
#else
        struct { unsigned short delayed_response_index : 12; unsigned short delayed_response_flags : 4; };
#endif
    };
    short damage_section_recharge_ticks;
};

typedef char instantaneous_damage_response_size[(sizeof(s_instantaneous_damage_response) == 0x88) ? 1 : -1];
typedef char instantaneous_damage_response_instance_group_offset[
    (offsetof(s_instantaneous_damage_response, destroy_instance_group_index) == 0x50) ? 1 : -1];
typedef char instantaneous_damage_response_destroyed_marker_offset[
    (offsetof(s_instantaneous_damage_response, destroyed_child_object_marker_name) == 0x80) ? 1 : -1];
typedef char instantaneous_damage_response_response_delay_effect_offset[(offsetof(s_instantaneous_damage_response, response_delay_effect) == 0x64) ? 1 : -1];
typedef char damage_section_size[(sizeof(s_model_damage_section) == 0x44) ? 1 : -1];
typedef char damage_section_recharge_time_offset[(offsetof(s_model_damage_section, recharge_time) == 0x34) ? 1 : -1];
typedef char damage_section_resurrection_region_offset[(offsetof(s_model_damage_section, resurrection_restored_region_name) == 0x3c) ? 1 : -1];
typedef char damage_node_size[(sizeof(s_damage_node) == 0x10) ? 1 : -1];
typedef char model_damage_info_size[(sizeof(s_model_damage_info) == 0x100) ? 1 : -1];
typedef char model_damage_info_indirect_material_offset[(offsetof(s_model_damage_info, global_indirect_material_name) == 4) ? 1 : -1];
typedef char model_damage_info_recharge_time_offset[(offsetof(s_model_damage_info, body_recharge_time) == 0x34) ? 1 : -1];
typedef char model_damage_info_shield_material_offset[(offsetof(s_model_damage_info, global_shield_material_name) == 0x80) ? 1 : -1];
typedef char model_damage_info_shield_recharge_time_offset[(offsetof(s_model_damage_info, shield_recharge_time) == 0x8c) ? 1 : -1];
typedef char model_damage_info_collision_reporting_offset[(offsetof(s_model_damage_info, collision_damage_reporting_type) == 0x10) ? 1 : -1];
typedef char model_damage_info_damage_sections_offset[(offsetof(s_model_damage_info, damage_sections) == 0xc4) ? 1 : -1];
typedef char damage_object_section_state_size[(sizeof(object_damage_section) == 8) ? 1 : -1];
typedef char current_damage_object_section_current_damage_offset[(offsetof(object_damage_section, current_damage) == 2) ? 1 : -1];
typedef char damage_object_section_recharge_delay_offset[
    (offsetof(object_damage_section, damage_section_recharge_ticks) == 6) ? 1 : -1];

#endif // MODELS_MODEL_DAMAGE_INFO_H
