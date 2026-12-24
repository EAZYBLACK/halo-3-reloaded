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
    float proximity;
    float cower_min;
    float cower_max;
    float timeout_min;
    float timeout_max;
    float ambush_proximity;
    float awareness_ambush_threshold;
    float leader_dead_retreat_chance;
    float peer_chance;
    float two_peers_dead_retreat_chance;
    float flee_timeout;
    float zigzag_angle;
    float zigzag_period;
    float retreat_grenade_chance;
    s_tag_reference backup_weapon;
};

struct character_search_properties
{
    long flags;
    float search_time_lower, search_time_upper;
    float search_distance;
    float uncover_distance_lower;
    float uncover_distance_upper;
    float orphan_offset;
    float minimum_offset;
};

struct character_cover_properties
{
    long flags;
    float hide_time_lower_bound, hide_time_upper_bound;
    float shield_fraction_hide;
    float vitality_threshold;
    float disallow_cover_distance_from_visible_enemy;
    float cover_danger_threshold;
    float danger_upper;
    float chance_lower, chance_upper;
    float shield_chance_lower, shield_chance_upper;
    float cover_check_delay;
    float shield_fraction_emerge_attack;
    float proximity;
    float melee_distance;
    float unreachable_danger;
    float scary_target_threshold;
    float shield_depleted_chance;
    float shield_equipment_vitality_fraction;
    float recent_damage_shield_equipment;
};

struct character_engage_properties
{
    long flags;
    float reposition_upper_bound, reposition_lower_bound;
    float crouch_threshold;
    float stand_threshold;
    float fight_danger_move_threshold;
    s_tag_reference override_grenade_reference;
};
typedef char character_engage_projectile_offset[(offsetof(character_engage_properties, override_grenade_reference.index) == 0x24) ? 1 : -1];
typedef char character_engage_size[(sizeof(character_engage_properties) == 0x28) ? 1 : -1];

struct character_ready_properties { float ready_time_lower_bounds; float ready_time_upper_bounds; };

struct character_vitality_properties
{
    long flags;
    float body_vitality;
    float shield_vitality;
    float body_vitality_legendary;
    float shield_vitality_legendary;
    float body_recharge_fraction;
    float soft_ping_shield_threshold;
    float soft_ping_no_shields_threshold;
    float soft_ping_minimum_interrupt_time;
    float hard_ping_shield_threshold;
    float hard_ping_no_shields_threshold;
    float ping_time;
    float current_damage_decay_delay;
    float current_damage_decay_time;
    float recent_damage_decay_delay;
    float recent_damage_decay_time;
    float stun_time;
    float body_recharge_time;
    float shield_stun_time;
    float shield_recharge_time;
    float stun_threshold;
    float ai_stun_time_min;
    float ai_stun_time_max;
    float extended_shield_damage_threshold;
    float extended_body_damage_threshold;
    float suicide_radius;
    float runtime_body_recharge_velocity;
    float runtime_shield_recharge_velocity;
    s_tag_reference resurrection_weapon;
};

struct character_presearch_properties
{
    long flags;
    float min_presearch_time_min, min_presearch_time_max, max_presearch_time_min, max_presearch_time_max;
    float min_certainty_radius;
    float deprecated;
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
    float grenade_velocity;
    float grenade_range_lower_bound;
    float grenade_range_upper_bound;
    float damage_radius;
    float throw_grenade_chance;
    float throw_delay;
    float grenade_uncover_chance;
    float anti_vehicle_grenade_chance;
    short minimum_count;
    short grenades_upper_bound;
    float drop_chance;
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
typedef char character_grenade_minimum_count_offset[(offsetof(character_grenade_properties, minimum_count) == 0x34) ? 1 : -1];
typedef char character_grenade_grenades_upper_bound_offset[(offsetof(character_grenade_properties, grenades_upper_bound) == 0x36) ? 1 : -1];
typedef char character_vitality_damage_offset[(offsetof(character_vitality_properties, extended_shield_damage_threshold) == 0x5c) ? 1 : -1];
typedef char character_vitality_recharge_offset[(offsetof(character_vitality_properties, runtime_body_recharge_velocity) == 0x68) ? 1 : -1];
typedef char character_vitality_surge_offset[(offsetof(character_vitality_properties, shield_stun_time) == 0x48) ? 1 : -1];
typedef char character_retreat_zigzag_offset[(offsetof(character_retreat_properties, zigzag_angle) == 0x3c) ? 1 : -1];
typedef char character_retreat_backup_weapon_offset[(offsetof(character_retreat_properties, backup_weapon.index) == 0x54) ? 1 : -1];
typedef char character_cover_check_delay_offset[(offsetof(character_cover_properties, cover_check_delay) == 0x30) ? 1 : -1];
typedef char character_vitality_ping_time_offset[(offsetof(character_vitality_properties, ping_time) == 0x2c) ? 1 : -1];
typedef char character_vitality_stun_threshold_offset[(offsetof(character_vitality_properties, stun_threshold) == 0x50) ? 1 : -1];
typedef char character_vitality_suicide_radius_offset[(offsetof(character_vitality_properties, suicide_radius) == 0x64) ? 1 : -1];
typedef char character_grenade_velocity_offset[(offsetof(character_grenade_properties, enemy_radius) == 0xc) ? 1 : -1];
typedef char character_grenade_damage_radius_offset[(offsetof(character_grenade_properties, damage_radius) == 0x20) ? 1 : -1];
typedef char character_grenade_drop_chance_offset[(offsetof(character_grenade_properties, drop_chance) == 0x38) ? 1 : -1];
typedef char character_cover_melee_offset[(offsetof(character_cover_properties, melee_distance) == 0x3c) ? 1 : -1];

#endif
