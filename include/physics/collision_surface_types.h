#ifndef PHYSICS_COLLISION_SURFACE_TYPES_H
#define PHYSICS_COLLISION_SURFACE_TYPES_H

#include "memory/data_types.h"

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
