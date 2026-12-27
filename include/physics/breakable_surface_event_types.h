#ifndef PHYSICS_BREAKABLE_SURFACE_EVENT_TYPES_H
#define PHYSICS_BREAKABLE_SURFACE_EVENT_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"

struct s_breakable_surfaces_list {
    long count;
    short indices[512];
};
struct s_breakable_surface_set_broken_event {
    short identifier;
    short pad;
    unsigned long broken_surfaces_flags[8];
    s_breakable_surfaces_list surfaces;
    s_location location;
    real_point3d center;
    real_point3d origin;
    real_vector3d impact_vector;
    long next_broken_event_index;
    long seed_surface_index;
    long game_time;
    long breakable_surface_set_index;
    short instanced_geometry_instance_index;
    char structure_bsp_index;
    char effects_created;
};

typedef char breakable_event_size[(sizeof(s_breakable_surface_set_broken_event) == 0x464) ? 1 : -1];
typedef char breakable_event_location_offset[(offsetof(s_breakable_surface_set_broken_event, location) == 0x428) ? 1 : -1];
typedef char breakable_event_variant_offset[(offsetof(s_breakable_surface_set_broken_event, instanced_geometry_instance_index) == 0x460) ? 1 : -1];

#endif
