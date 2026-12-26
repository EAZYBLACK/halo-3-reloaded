#ifndef AI_CHARACTER_BEHAVIOR_PROPERTIES_H
#define AI_CHARACTER_BEHAVIOR_PROPERTIES_H
#include <stddef.h>
#include "tag_files/tag_types.h"
// Character tag blocks shared by actor behaviors.
struct character_retreat_properties
{
    long flags;
    float shield_threshold;
    float scary_target_threshold;
    float danger_threshold;
    float proximity_threshold;
    float min_forced_cower_time;
    float max_forced_cower_time;
    float min_timeout_cower_time;
    float max_timeout_cower_time;
    float proximity_ambush_threshold;
    float awareness_ambush_threshold;
    float leader_dead_retreat_chance;
    float peer_dead_retreat_chance;
    float two_peers_dead_retreat_chance;
    float flee_timeout;
    float zig_zag_angle;
    float zig_zag_period;
    float retreat_throw_grenade_chance;
    s_tag_reference backup_weapon_reference;
};

// bits of character_search_properties::flags
enum
{
    _character_search_crouch_on_investigate_bit = 0,
    _character_search_walk_on_pursuit_bit
};

struct character_search_properties
{
    long flags;
    float search_time_lower_bound, search_time_upper_bound;
    float search_distance;
    float uncover_distance_min;
    float uncover_distance_max;
    float investigate_orphan_offset;
    float investigate_min_offset;
};

struct character_cover_properties
{
    long flags;
    float hide_time_lower_bound, hide_time_upper_bound;
    float shield_fraction_hide;
    float cover_vitality_threshold;
    float disallow_cover_distance_from_visible_enemy;
    float cover_danger_threshold;
    float cover_danger_upper_threshold;
    float cover_chance_lower_bound, cover_chance_upper_bound;
    float shielded_cover_chance_lower_bound, shielded_cover_chance_upper_bound;
    float cover_check_delay;
    float shield_fraction_emerge_attack;
    float proximity_self_preserve;
    float proximity_melee_distance;
    float unreachable_enemy_cover_danger;
    float scary_target_threshold;
    float shield_depleted_cover_chance;
    float vitality_fraction_shield_equipment;
    float recent_damage_shield_equipment;
};

// bits of character_engage_properties::flags
enum
{
    _character_engage_perch_bit = 0,
    _character_engage_fight_constant_movement_bit,
    _character_engage_flight_fight_constant_movement_bit,
    _character_engage_disallow_combat_crouching_bit,
    _character_engage_crouch_shooting_disallowed_bit
};

struct character_engage_properties
{
    long flags;
    float reposition_upper_bound, reposition_lower_bound;
    float crouch_danger_threshold;
    float stand_danger_threshold;
    float fight_move_danger_threshold;
    s_tag_reference override_grenade_reference;
};
typedef char character_engage_projectile_offset[(offsetof(character_engage_properties, override_grenade_reference.index) == 0x24) ? 1 : -1];
typedef char character_engage_size[(sizeof(character_engage_properties) == 0x28) ? 1 : -1];

struct character_ready_properties { float ready_time_lower_bounds; float ready_time_upper_bounds; };

// bits of character_vitality_properties::flags
enum
{
    _character_vitality_auto_resurrect_bit = 0
};

struct character_vitality_properties
{
    long flags;
    float body_vitality;
    float shield_vitality;
    float body_vitality_legendary;
    float shield_vitality_legendary;
    float body_recharge_fraction;
    float soft_ping_with_shields_threshold;
    float soft_ping_no_shields_threshold;
    float soft_ping_minimum_interrupt_time;
    float hard_ping_with_shields_threshold;
    float hard_ping_no_shields_threshold;
    float hard_ping_minimum_interrupt_time;
    float current_damage_decay_delay;
    float current_damage_decay_time;
    float recent_damage_decay_delay;
    float recent_damage_decay_time;
    float body_stun_time;
    float body_recharge_time;
    float shield_stun_time;
    float shield_recharge_time;
    float ai_stun_threshold;
    float ai_stun_time_min;
    float ai_stun_time_max;
    float extended_shield_damage_threshold;
    float extended_body_damage_threshold;
    float suicide_radius;
    float runtime_body_recharge_velocity;
    float runtime_shield_recharge_velocity;
    s_tag_reference resurrect_weapon_reference;
};

struct character_presearch_properties
{
    long flags;
    float min_presearch_time_min, min_presearch_time_max, max_presearch_time_min, max_presearch_time_max;
    float min_certainty_radius;
    float deprecated_max_uncover_distance;
    float suppressing_fire_time_min, suppressing_fire_time_max;
    short max_suppressing_count;
};

struct character_grenade_properties
{
    long flags;
    short grenade_type;
    short trajectory_type;
    short pad8;
    short minimum_enemy_count;
    float enemy_radius;
    float grenade_ideal_velocity;
    float grenade_maximum_velocity;
    float grenade_range_lower_bound;
    float grenade_range_upper_bound;
    float collateral_damage_radius;
    float throw_grenade_chance;
    float throw_grenade_delay;
    float grenade_uncover_chance;
    float anti_vehicle_grenade_chance;
    short grenades_lower_bound;
    short grenades_upper_bound;
    float dont_drop_grenades_chance;
};
typedef char character_retreat_properties_size[(sizeof(character_retreat_properties) == 88) ? 1 : -1];
typedef char character_search_properties_size[(sizeof(character_search_properties) == 32) ? 1 : -1];
typedef char character_cover_properties_size[(sizeof(character_cover_properties) == 84) ? 1 : -1];
typedef char character_engage_properties_size[(sizeof(character_engage_properties) == 40) ? 1 : -1];
typedef char character_ready_properties_size[(sizeof(character_ready_properties) == 8) ? 1 : -1];
typedef char character_vitality_properties_size[(sizeof(character_vitality_properties) == 0x80) ? 1 : -1];
typedef char character_presearch_properties_size[(sizeof(character_presearch_properties) == 40) ? 1 : -1];
typedef char character_grenade_properties_size[(sizeof(character_grenade_properties) == 60) ? 1 : -1];
typedef char character_grenade_grenade_type_offset[(offsetof(character_grenade_properties, grenade_type) == 4) ? 1 : -1];
typedef char character_grenade_grenades_lower_bound_offset[(offsetof(character_grenade_properties, grenades_lower_bound) == 0x34) ? 1 : -1];
typedef char character_grenade_grenades_upper_bound_offset[(offsetof(character_grenade_properties, grenades_upper_bound) == 0x36) ? 1 : -1];
typedef char character_vitality_damage_offset[(offsetof(character_vitality_properties, extended_shield_damage_threshold) == 0x5c) ? 1 : -1];
typedef char character_vitality_recharge_offset[(offsetof(character_vitality_properties, runtime_body_recharge_velocity) == 0x68) ? 1 : -1];
typedef char character_vitality_surge_offset[(offsetof(character_vitality_properties, shield_stun_time) == 0x48) ? 1 : -1];
typedef char character_retreat_zigzag_offset[(offsetof(character_retreat_properties, zig_zag_angle) == 0x3c) ? 1 : -1];
typedef char character_retreat_backup_weapon_reference_offset[(offsetof(character_retreat_properties, backup_weapon_reference.index) == 0x54) ? 1 : -1];
typedef char character_cover_check_delay_offset[(offsetof(character_cover_properties, cover_check_delay) == 0x30) ? 1 : -1];
typedef char character_vitality_hard_ping_minimum_interrupt_time_offset[(offsetof(character_vitality_properties, hard_ping_minimum_interrupt_time) == 0x2c) ? 1 : -1];
typedef char character_vitality_ai_stun_threshold_offset[(offsetof(character_vitality_properties, ai_stun_threshold) == 0x50) ? 1 : -1];
typedef char character_vitality_suicide_radius_offset[(offsetof(character_vitality_properties, suicide_radius) == 0x64) ? 1 : -1];
typedef char character_grenade_velocity_offset[(offsetof(character_grenade_properties, enemy_radius) == 0xc) ? 1 : -1];
typedef char character_grenade_collateral_damage_radius_offset[(offsetof(character_grenade_properties, collateral_damage_radius) == 0x20) ? 1 : -1];
typedef char character_grenade_dont_drop_grenades_chance_offset[(offsetof(character_grenade_properties, dont_drop_grenades_chance) == 0x38) ? 1 : -1];
typedef char character_cover_melee_offset[(offsetof(character_cover_properties, proximity_melee_distance) == 0x3c) ? 1 : -1];

#endif
