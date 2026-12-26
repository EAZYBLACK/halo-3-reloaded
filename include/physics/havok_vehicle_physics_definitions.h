#ifndef PHYSICS_HAVOK_VEHICLE_PHYSICS_DEFINITIONS_H
#define PHYSICS_HAVOK_VEHICLE_PHYSICS_DEFINITIONS_H

#include "phys/phys_multi_sphere_shape.h"
#include "math/real_math_types.h"
#include <stddef.h>

// bits of s_vehicle_phantom_shape_definition::flags
enum
{
    _vehicle_phantom_shape_has_aabb_phantom_bit = 0,
    _vehicle_phantom_shape_has_suspension_bit
};

struct s_vehicle_phantom_shape_definition
{
    phys_list_shape list_shape;
    long multisphere_count;
    long flags;
    real_rectangle3d aabb_phantom_rectangle;
    phys_multi_sphere_shape multisphere_shapes[4];
    phys_list_shape::child_shape_entry list_shape_children[4];
};
typedef char havok_vehicle_physics_shapes_size[(sizeof(void *) != 4 || ((sizeof(s_vehicle_phantom_shape_definition) == 816))) ? 1 : -1];
typedef char havok_vehicle_physics_shapes_multisphere_shapes_offset[(sizeof(void *) != 4 || ((offsetof(s_vehicle_phantom_shape_definition, multisphere_shapes) == 0x70))) ? 1 : -1];

// Functions defined in tu/blamlibxbox/havok_vehicle_physics_definitions.cpp that other units call.

union real_rectangle3d;
struct s_havok_vehicle_physics_definition;

bool havok_vehicle_physics_get_phantom_aabb(const s_havok_vehicle_physics_definition *physics, real_rectangle3d *aabb);
void havok_vehicle_physics_definition_fixup(s_havok_vehicle_physics_definition *physics);

#endif // PHYSICS_HAVOK_VEHICLE_PHYSICS_DEFINITIONS_H
