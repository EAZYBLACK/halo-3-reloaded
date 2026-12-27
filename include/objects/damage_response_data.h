#ifndef OBJECTS_DAMAGE_RESPONSE_DATA_H
#define OBJECTS_DAMAGE_RESPONSE_DATA_H

#include <stddef.h>

struct s_model_material;
struct s_model_damage_info;
union real_vector3d;

// bits of s_damage_response_data::being_damaged_flags
enum
{
    _object_being_damaged_body_depleted_bit = 0,
    _object_being_damaged_region_destroyed_bit,
    _object_being_damaged_body_destroyed_bit,
    _object_being_damaged_shield_depleted_bit,
    _object_being_damaged_by_friendly_bit,
    _object_being_damaged_multiplied_by_difficulty_bit,
    _object_being_damaged_killed_instantly_bit,
    _object_being_damaged_force_hard_ping_bit,
    _object_being_damaged_primary_recipient_bit,
    _object_being_damaged_special_death_bit,
    _object_being_damaged_skip_delayed_effects
};

struct s_damage_response_data {
    const s_model_material *model_material;
    const s_model_damage_info *damage_info;
    short body_part;
    long region_index;
    long node_index;
    const real_vector3d *object_normal;
    float total_damage;
    float available_damage;
    float shield_damage;
    float section_damage;
    float body_damage;
    unsigned short destroyed_constraints;
    unsigned short loosened_constraints;
    unsigned long being_damaged_flags;
    long special_death_type;
    bool suppress_damage_effects;
};

typedef char damage_response_data_size[(sizeof(void *) != 4 || ((sizeof(s_damage_response_data) == 0x3c))) ? 1 : -1];
typedef char damage_response_data_being_damaged_flags_offset[(sizeof(void *) != 4 || ((offsetof(s_damage_response_data, being_damaged_flags) == 0x30))) ? 1 : -1];
typedef char damage_response_data_suppress_damage_effects_offset[(sizeof(void *) != 4 || ((offsetof(s_damage_response_data, suppress_damage_effects) == 0x38))) ? 1 : -1];

#endif // OBJECTS_DAMAGE_RESPONSE_DATA_H
