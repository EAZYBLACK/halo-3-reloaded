#ifndef PHYSICS_BREAKABLE_SURFACE_TYPES_H
#define PHYSICS_BREAKABLE_SURFACE_TYPES_H

#include <stddef.h>
#include "memory/static_arrays.h"

// The runtime set returned by breakable_surface_get_first_set.
struct s_breakable_surface_set
{
    long broken_event_index;
    bool support_dirty;
    c_static_flags<256> extant_flags;
    c_static_array<signed char, 16> impact_decal_indices;

    __forceinline s_breakable_surface_set()
    {
        extant_flags.set_all();
        impact_decal_indices.set_all(-1);
        broken_event_index = -1;
        support_dirty = false;
    }
};

typedef char breakable_surface_set_size[(sizeof(s_breakable_surface_set) == 0x38) ? 1 : -1];
typedef char breakable_surface_set_support_dirty_offset[(offsetof(s_breakable_surface_set, support_dirty) == 4) ? 1 : -1];
typedef char breakable_surface_set_flags_offset[(offsetof(s_breakable_surface_set, extant_flags) == 8) ? 1 : -1];
typedef char breakable_surface_set_materials_offset[(offsetof(s_breakable_surface_set, impact_decal_indices) == 0x28) ? 1 : -1];

#endif // PHYSICS_BREAKABLE_SURFACE_TYPES_H
