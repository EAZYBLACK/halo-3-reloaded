#ifndef PHYSICS_BREAKABLE_SURFACE_KEY_H
#define PHYSICS_BREAKABLE_SURFACE_KEY_H
#include "math/real_math_types.h"
#include <stddef.h>

// Structure-physics key table; this header names
// the trailing six floats as axis bounds, rather than unused bytes.
struct s_structure_physics_breakable_surface_key_value
{
    short instanced_geometry_index;
    unsigned char breakable_surface_set_index;
    unsigned char breakable_surface_index;
    long seed_surface_index;
    real_rectangle3d bounding_rectangle;
};
typedef char breakable_surface_key_size[(sizeof(s_structure_physics_breakable_surface_key_value) == 0x20) ? 1 : -1];
typedef char breakable_surface_key_bounding_rectangle_offset[(offsetof(s_structure_physics_breakable_surface_key_value, bounding_rectangle) == 8) ? 1 : -1];
#endif
