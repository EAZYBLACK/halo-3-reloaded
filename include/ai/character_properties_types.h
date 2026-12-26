#ifndef AI_CHARACTER_PROPERTIES_TYPES_H
#define AI_CHARACTER_PROPERTIES_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"

// bits of character_movement_properties::flags
enum
{
    _character_movement_allow_movement_danger_crouching_bit = 0,
    _character_movement_disallow_sidestep,
    _character_movement_combat_near_friends,
    _character_movement_path_segment_hop,
    _character_movement_path_end_hop,
    _character_movement_allow_boosted_jump,
    _character_movement_perch,
    _character_movement_climb,
    _character_movement_prefer_wall_movement,
    _character_movement_has_flying_mode,
    _character_movement_disallow_crouch,
    _character_movement_disallow_all_movement,
    _character_movement_always_use_search_points,
    _character_movement_keep_moving,
    _character_movement_cure_isolation_jump
};

// Character movement and melee charge settings.
struct character_movement_properties
{
    unsigned long flags;
    float pathfinding_radius;
    float destination_radius;
    float grenade_dive_chance;
    short obstacle_leap_size_min;
    short obstacle_leap_size_max;
    short obstacle_ignore_size;
    short obstacle_smashable_size;
    short obstacle_vaultable_size_DEPRECATED;
    short jump_height;
    long movement_hint_flags;
    float throttle_scale;
    float throttle_dampening_scale;
    float walk_distance;
};

struct character_charge_difficulty_limits
{
    short kamikaze_max;
    short berserk_max;
    short berserk_min;
};

typedef char character_charge_entry_size[(sizeof(character_charge_difficulty_limits) == 6) ? 1 : -1];
typedef char character_charge_entry_maximum_offset[(offsetof(character_charge_difficulty_limits, berserk_max) == 2) ? 1 : -1];
typedef char character_charge_entry_minimum_offset[(offsetof(character_charge_difficulty_limits, berserk_min) == 4) ? 1 : -1];

typedef char character_movement_throttle_scale_offset[(offsetof(character_movement_properties, throttle_scale) == 0x20) ? 1 : -1];

typedef char character_movement_walk_distance_offset[(offsetof(character_movement_properties, walk_distance) == 0x28) ? 1 : -1];

// bits of character_charge_properties::flags
enum
{
    _character_charge_offhand_melee_bit = 0,
    _character_charge_berserk_when_charge_bit
};

struct character_charge_properties
{
    long flags;
    float melee_consider_range;
    float melee_chance;
    float melee_attack_range;
    float melee_abort_range;
    float melee_attack_timer;
    float melee_attack_delay_timer;
    float melee_leap_range_lower_bound;
    float melee_leap_range_upper_bound;
    float melee_leap_chance;
    float melee_leap_ideal_velocity;
    float melee_leap_max_velocity;
    float melee_leap_ballistic;
    float melee_leap_delay_timer;
    float leader_abandoned_berserk_chance;
    float shield_depleted_berserk_chance_lower_bound;
    float shield_depleted_berserk_chance_upper_bound;
    float shield_depleted_berserk_min_range;
    float shield_depleted_berserk_max_range;
    s_tag_reference berserk_weapon;
    float berserk_cooldown_time;
    float broken_kamikaze_chance;
    float perimeter_range;
    float perimeter_range_close;
    float perimeter_damage_timeout;
    long entry_count;
    TAG_POINTER(character_charge_difficulty_limits) entries;
    TAG_POINTER(void) entries_definition;
};

typedef char character_charge_properties_size[(sizeof(void *) != 4 || sizeof(character_charge_properties) == 0x7c) ? 1 : -1];
typedef char character_charge_ballistic_offset[(offsetof(character_charge_properties, melee_leap_ballistic) == 0x30) ? 1 : -1];
typedef char character_charge_weapon_offset[(offsetof(character_charge_properties, berserk_weapon) == 0x4c) ? 1 : -1];
typedef char character_charge_entries_definition_offset[(offsetof(character_charge_properties, entries_definition) == 0x78) ? 1 : -1];
typedef char character_charge_entry_size[(sizeof(character_charge_difficulty_limits) == 6) ? 1 : -1];
typedef char character_movement_properties_size[(sizeof(character_movement_properties) == 0x2c) ? 1 : -1];
typedef char character_movement_dive_evasion_offset[(offsetof(character_movement_properties, grenade_dive_chance) == 0xc) ? 1 : -1];
typedef char character_movement_animation_throttle_offset[(offsetof(character_movement_properties, throttle_dampening_scale) == 0x24) ? 1 : -1];
typedef char character_movement_radius_offset[(offsetof(character_movement_properties, pathfinding_radius) == 4) ? 1 : -1];
typedef char character_movement_tolerance_offset[(offsetof(character_movement_properties, destination_radius) == 8) ? 1 : -1];
typedef char character_movement_obstacle_leap_offset[(offsetof(character_movement_properties, obstacle_leap_size_min) == 0x10) ? 1 : -1];
typedef char character_movement_jump_height_offset[(offsetof(character_movement_properties, jump_height) == 0x1a) ? 1 : -1];
typedef char character_movement_hoist_offset[(offsetof(character_movement_properties, movement_hint_flags) == 0x1c) ? 1 : -1];
typedef char character_charge_melee_leap_ideal_velocity_offset[(offsetof(character_charge_properties, melee_leap_ideal_velocity) == 0x28) ? 1 : -1];
typedef char character_charge_melee_consider_range_offset[(offsetof(character_charge_properties, melee_consider_range) == 4) ? 1 : -1];
typedef char character_charge_perimeter_range_offset[(offsetof(character_charge_properties, perimeter_range) == 0x64) ? 1 : -1];
typedef char character_charge_kamikaze_max_offset[(offsetof(character_charge_difficulty_limits, kamikaze_max) == 0) ? 1 : -1];

typedef char character_charge_melee_attack_timer_offset[(offsetof(character_charge_properties, melee_attack_timer) == 0x14) ? 1 : -1];

typedef char character_charge_kamikaze_offset[(offsetof(character_charge_properties, broken_kamikaze_chance) == 0x60) ? 1 : -1];

#endif // AI_CHARACTER_PROPERTIES_TYPES_H
