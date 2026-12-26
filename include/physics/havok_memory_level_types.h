#ifndef PHYSICS_HAVOK_MEMORY_LEVEL_TYPES_H
#define PHYSICS_HAVOK_MEMORY_LEVEL_TYPES_H

enum e_havok_reclaim_memory_level
{
    _havok_reclaim_memory_level_critical = 0,
    _havok_reclaim_memory_level_garbage,
    _havok_reclaim_memory_level_crates,
    _havok_reclaim_memory_level_items,
    _havok_reclaim_memory_level_creatures,
    _havok_reclaim_memory_level_multiplayer_objects,
    _havok_reclaim_memory_level_units,
    k_havok_reclaim_memory_level_count
};

#endif // PHYSICS_HAVOK_MEMORY_LEVEL_TYPES_H
