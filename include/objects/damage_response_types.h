#ifndef OBJECTS_DAMAGE_RESPONSE_TYPES_H
#define OBJECTS_DAMAGE_RESPONSE_TYPES_H

#include <stddef.h>

struct s_damage_model_material;
struct s_model_damage_info;
struct s_damage_owner;
struct s_damage_data;
union real_vector3d;

// The 0x3c-byte object_deplete_body_internal response, as accessed by damage.cpp.
struct s_destroy_routine_response
{
    const s_damage_model_material *material;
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

typedef char destroy_routine_response_size[(sizeof(void *) != 4 || ((sizeof(s_destroy_routine_response) == 0x3c))) ? 1 : -1];
typedef char destroy_routine_response_effect_offset[(sizeof(void *) != 4 || ((offsetof(s_destroy_routine_response, node_index) == 0x10))) ? 1 : -1];
typedef char destroy_routine_response_being_damaged_flags_offset[(sizeof(void *) != 4 || ((offsetof(s_destroy_routine_response, being_damaged_flags) == 0x30))) ? 1 : -1];
typedef char destroy_routine_response_suppress_damage_effects_offset[(sizeof(void *) != 4 || ((offsetof(s_destroy_routine_response, suppress_damage_effects) == 0x38))) ? 1 : -1];

extern "C" void object_deplete_body_internal(long object_index, const s_damage_data *damage_data, const s_damage_owner *owner,
    s_destroy_routine_response *response, bool silent, long argument);

#endif // OBJECTS_DAMAGE_RESPONSE_TYPES_H
