#ifndef AI_CHARACTER_WEAPON_PROPERTIES_H
#define AI_CHARACTER_WEAPON_PROPERTIES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

struct character_firing_pattern;

// bits of character_weapon_properties::flags
enum
{
    _weapon_properties_burst_inhibits_movement = 0,
    _weapon_properties_crouch_to_shoot,
    _weapon_properties_use_extended_safe_to_save_range,
    _weapon_properties_fixed_aiming_vector,
    _weapon_properties_aim_at_feet
};

// bits of character_weapon_properties::flags
enum
{
    _character_weapon_burst_inhibits_movement_bit = 0,
    _character_weapon_crouch_to_shoot_bit,
    _character_weapon_use_extended_safe_to_save_range_bit
};

// values of character_weapon_properties::special_fire_situation
enum
{
    _actor_special_fire_situation_never = 0,
    _actor_special_fire_situation_enemy_visible,
    _actor_special_fire_situation_enemy_out_of_sight,
    _actor_special_fire_situation_strafing,
    NUMBER_OF_ACTOR_SPECIAL_FIRE_SITUATIONS
};

// values of character_weapon_properties::special_fire_mode
enum
{
    _actor_special_fire_mode_none = 0,
    _actor_special_fire_mode_overcharge,
    _actor_special_fire_mode_secondary,
    NUMBER_OF_ACTOR_SPECIAL_FIRE_MODES
};

struct character_weapon_properties
{
    unsigned long flags;
    union
    {
        s_tag_reference weapon;
        struct
        {
            unsigned long weapon_group_tag;
            TAG_POINTER(const char) weapon_name;
            long weapon_name_length;
            long weapon_definition_index;
        };
    };
    float maximum_firing_range;
    float minimum_firing_range;
    float normal_combat_range_lower_bound;
    float normal_combat_range_upper_bound;
    float weapon_bombardment_range;
    float max_special_target_distance;
    float timid_combat_range_lower_bound;
    float timid_combat_range_upper_bound;
    float aggressive_combat_range_lower_bound;
    float aggressive_combat_range_upper_bound;
    float weapon_super_ballistic_range;
    real_bounds ballistic_range_bounds;
    real_bounds ballistic_fraction_bounds;
    float first_burst_delay_lower_bound;
    float first_burst_delay_upper_bound;
    float surprise_delay_time;
    float surprise_wildfire_time;
    float death_wildfire_chance;
    float death_wildfire_time;
    real_vector3d gun_offset_stand;
    real_vector3d gun_offset_crouch;
    short special_fire_mode;
    short special_fire_situation;
    float special_fire_chance;
    float special_fire_delay;
    float special_damage_modifier;
    float special_projectile_error;
    float weapon_loaded_lower_bound, weapon_loaded_upper_bound;
    short weapon_ammo_lower_bound, weapon_ammo_upper_bound;
    float accuracy[3][3];
    c_typed_tag_block<character_firing_pattern> firing_patterns_v2;
    s_tag_reference melee_damage;
};

typedef char character_weapon_properties_size[(sizeof(character_weapon_properties) == 0xe0) ? 1 : -1];
typedef char character_weapon_melee_damage_offset[(offsetof(character_weapon_properties, melee_damage.index) == 0xdc) ? 1 : -1];
typedef char character_weapon_maximum_range_offset[(offsetof(character_weapon_properties, minimum_firing_range) == 0x18) ? 1 : -1];
typedef char character_weapon_flags_offset[(offsetof(character_weapon_properties, flags) == 0) ? 1 : -1];
typedef char character_weapon_special_fire_situation_offset[(offsetof(character_weapon_properties, special_fire_situation) == 0x82) ? 1 : -1];
typedef char character_weapon_accuracy_offset[(offsetof(character_weapon_properties, accuracy) == 0xa0) ? 1 : -1];
typedef char character_weapon_range_offset[(offsetof(character_weapon_properties, maximum_firing_range) == 0x14) ? 1 : -1];
typedef char character_weapon_bombardment_offset[(offsetof(character_weapon_properties, weapon_bombardment_range) == 0x24) ? 1 : -1];
typedef char character_weapon_estimate_offset[(offsetof(character_weapon_properties, gun_offset_stand) == 0x68) ? 1 : -1];
typedef char character_weapon_reference_offset[(offsetof(character_weapon_properties, weapon) == 4) ? 1 : -1];
typedef char character_weapon_surprise_delay_offset[(offsetof(character_weapon_properties, surprise_delay_time) == 0x58) ? 1 : -1];
typedef char character_weapon_surprise_fire_offset[(offsetof(character_weapon_properties, surprise_wildfire_time) == 0x5c) ? 1 : -1];
typedef char character_weapon_crouch_offset[(offsetof(character_weapon_properties, gun_offset_crouch) == 0x74) ? 1 : -1];
typedef char character_weapon_patterns_offset[(offsetof(character_weapon_properties, firing_patterns_v2) == 0xc4) ? 1 : -1];
typedef char character_weapon_melee_reference_offset[(offsetof(character_weapon_properties, melee_damage) == 0xd0) ? 1 : -1];

#endif
