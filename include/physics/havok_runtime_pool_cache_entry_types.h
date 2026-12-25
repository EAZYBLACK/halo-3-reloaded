#ifndef PHYSICS_HAVOK_RUNTIME_POOL_CACHE_ENTRY_TYPES_H
#define PHYSICS_HAVOK_RUNTIME_POOL_CACHE_ENTRY_TYPES_H

struct s_havok_shape_cache_header
{
    long shape_key;
    short structure_bsp_index;
    short hash_index;
    short next_index;
    short previous_index;
};

#endif // PHYSICS_HAVOK_RUNTIME_POOL_CACHE_ENTRY_TYPES_H
