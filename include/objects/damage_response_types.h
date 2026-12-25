#ifndef OBJECTS_DAMAGE_RESPONSE_TYPES_H
#define OBJECTS_DAMAGE_RESPONSE_TYPES_H

#include <stddef.h>
#include "objects/damage_response_data.h"

struct s_model_material;
struct s_model_damage_info;
struct s_damage_owner;
struct s_damage_data;
union real_vector3d;


extern "C" void object_deplete_body_internal(long object_index, const s_damage_data *damage_data, const s_damage_owner *depleter,
    s_damage_response_data *response_data, bool can_euthanize_parents, long damage_reporting_info);

#endif // OBJECTS_DAMAGE_RESPONSE_TYPES_H
