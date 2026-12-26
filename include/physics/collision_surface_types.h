#ifndef PHYSICS_COLLISION_SURFACE_TYPES_H
#define PHYSICS_COLLISION_SURFACE_TYPES_H

#include "memory/data_types.h"

// bits of c_havok_contact_point::m_surface_flags, s_collision_surface::flags, s_havok_ray_test::surface_flags
enum
{
    _collision_surface_two_sided_bit = 0,
    _collision_surface_invisible_bit,
    _collision_surface_climbable_bit,
    _collision_surface_breakable_bit,
    _collision_surface_invalid_bit,
    _collision_surface_conveyor_bit,
    _collision_surface_slip_bit
};

// Same 12-byte surfaces element as collision_surface; the middle three fields carry runtime seam/breakable indices.
struct s_collision_surface
{
    short plane_designator;
    unsigned short first_edge_index;
    short material_index;
    short breakable_surface_index;
    short breakable_surface_set_index;
    unsigned char flags;
    unsigned char best_plane_calculation_vertex_index;
};

#endif // PHYSICS_COLLISION_SURFACE_TYPES_H
