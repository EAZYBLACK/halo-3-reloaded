#ifndef PHYSICS_COLLISIONS_BREAKABLE_SURFACE_TYPES_H
#define PHYSICS_COLLISIONS_BREAKABLE_SURFACE_TYPES_H
#include "physics/breakable_surface_types.h"
#include "math/real_math_types.h"

// Full cache prefix, corroborated by breakable_surfaces.cpp's s_cache_globals.
struct collisions_breakable_surface_slot
{
    long creation_time;
    short surface_b;
    short set_index;
    short structure_bsp_index;
    short instance_geometry_index;
    short surface_index;
    real_point3d position;
};
struct collisions_breakable_surface_globals
{
    char enabled;
    char reset_everything_on_bsp_dispose;
    char dirty;
    char pad3;
    long next_set_index;
    unsigned long initialized_bsp_indices;
    long impact_decal_next_index;
    long impact_decal_last_index;
    collisions_breakable_surface_slot impact_decals[127];
    c_static_array<s_breakable_surface_set, 2048> breakable_surface_sets;
    short structure_first_breakable_surface_set_index[16];
    short instance_first_breakable_surface_set_index[16][4096];
};
typedef char collisions_breakable_slot_size[(sizeof(collisions_breakable_surface_slot) == 28) ? 1 : -1];
typedef char collisions_breakable_breakable_surface_sets_offset[(offsetof(collisions_breakable_surface_globals, breakable_surface_sets) == 0xdf8) ? 1 : -1];
#endif
