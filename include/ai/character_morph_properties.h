#ifndef AI_CHARACTER_MORPH_PROPERTIES_H
#define AI_CHARACTER_MORPH_PROPERTIES_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// Character forms, morph triggers, infection spewing and stalking behavior.
struct character_morph_properties
{
    s_tag_reference morph_reference[3];
    union
    {
        s_tag_reference morph_muffins_reference;
        struct
        {
            unsigned long morph_muffins_group_tag;
            TAG_POINTER(const char) morph_muffins_name;
            long morph_muffins_name_length;
            long morph_time;
        };
    };
    s_tag_reference weapon_reference[3];
    float distance_damage_radius_outer;
    float distance_damage_radius_inner;
    float distance_damage_time;
    float distance_damage_reset_time;
    float throttle_control_distance_outer;
    float throttle_control_distance_inner;
    float tank_protect_damage;
    float tank_protect_time;
    union
    {
        s_tag_reference spew_spawn_character;
        struct
        {
            unsigned long spew_infection_character_group_tag;
            TAG_POINTER(const char) spew_infection_character_name;
            long spew_infection_character_name_length;
            long infection_definition_index;
        };
    };
    float tank_spew_chance;
    long tank_spew_marker;
    real_bounds tank_time_between;
    float stealth_damage_morph_distance_threshold;
    float stealth_damage_morph_damage_threshold;
    float stalk_range_min;
    float stalk_range_max;
    float stalk_range_hard_max;
    float stalk_charge_chance;
    float ranged_proximity_distance;
    float ranged_turtle_damage_threshold;
    float ranged_turtle_time_min;
    float ranged_turtle_time_max;
    float ranged_turtle_distance;
    float ranged_turtle_abort_distance;
    float group_morph_distance;
};

typedef char character_morph_properties_size[(sizeof(character_morph_properties) == 0xe4) ? 1 : -1];
typedef char character_morph_muffins_reference_offset[(offsetof(character_morph_properties, morph_muffins_reference) == 0x30) ? 1 : -1];
typedef char character_morph_infection_offset[(offsetof(character_morph_properties, spew_spawn_character) == 0x90) ? 1 : -1];
typedef char character_morph_tank_time_between_offset[(offsetof(character_morph_properties, tank_time_between) == 0xa8) ? 1 : -1];
typedef char character_morph_stalk_charge_offset[(offsetof(character_morph_properties, stalk_charge_chance) == 0xc4) ? 1 : -1];
typedef char character_morph_time_offset[(offsetof(character_morph_properties, morph_time) == 0x3c) ? 1 : -1];
typedef char character_morph_weapon_reference_offset[(offsetof(character_morph_properties, weapon_reference) == 0x40) ? 1 : -1];
typedef char character_morph_damage_offset[(offsetof(character_morph_properties, distance_damage_radius_outer) == 0x70) ? 1 : -1];
typedef char character_morph_stalker_offset[(offsetof(character_morph_properties, stealth_damage_morph_distance_threshold) == 0xb0) ? 1 : -1];
typedef char character_morph_proximity_offset[(offsetof(character_morph_properties, ranged_proximity_distance) == 0xc8) ? 1 : -1];
typedef char character_morph_ranged_radius_offset[(offsetof(character_morph_properties, ranged_turtle_abort_distance) == 0xdc) ? 1 : -1];
typedef char character_morph_group_radius_offset[(offsetof(character_morph_properties, group_morph_distance) == 0xe0) ? 1 : -1];

#endif // AI_CHARACTER_MORPH_PROPERTIES_H
