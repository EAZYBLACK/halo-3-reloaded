#ifndef OBJECTS_DAMAGE_RESPONSE_DATA_H
#define OBJECTS_DAMAGE_RESPONSE_DATA_H

#include <stddef.h>

struct s_damage_model_material;
struct s_model_damage_info;
union real_vector3d;

struct s_damage_response_data {
    union {
        const s_damage_model_material *section_ref;
        const s_damage_model_material *material;
    };
    const s_model_damage_info *damage_info;
    short body_part;
    long region_index;
    union { long aftermath_node_raw; long effect_index; };
    const real_vector3d *object_normal;
    float total_damage;
    float available_damage;
    union { float shield_damage; float shield_response; };
    float section_damage;
    float body_damage;
    union { unsigned short first_constraint; unsigned short broken_constraints; };
    unsigned short loosened_constraints;
    unsigned long flags;
    long special_death_type;
    bool suppress_damage_effects;
};

typedef char damage_response_data_size[(sizeof(void *) != 4 || ((sizeof(s_damage_response_data) == 0x3c))) ? 1 : -1];
typedef char damage_response_data_flags_offset[(sizeof(void *) != 4 || ((offsetof(s_damage_response_data, flags) == 0x30))) ? 1 : -1];
typedef char damage_response_data_suppress_damage_effects_offset[(sizeof(void *) != 4 || ((offsetof(s_damage_response_data, suppress_damage_effects) == 0x38))) ? 1 : -1];

#endif // OBJECTS_DAMAGE_RESPONSE_DATA_H
