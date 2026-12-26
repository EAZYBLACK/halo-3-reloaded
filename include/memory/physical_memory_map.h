#ifndef MEMORY_PHYSICAL_MEMORY_MAP_H
#define MEMORY_PHYSICAL_MEMORY_MAP_H

enum memory_stage
{
    _memory_stage_initial = 0,
    _memory_stage_game_initialize,
    _memory_stage_resize_initialize,
    _memory_stage_resize_available,
    _memory_stage_map_configuration,
    _memory_stage_level_initialize,
    _memory_stage_resize_locked,
    _memory_stage_in_level,
    k_memory_stage_count
};

// Functions defined in physical_memory_map.obj (March 2007 debug map).

enum memory_stage;

void *_physical_memory_malloc(memory_stage stage, const char *name, long size, unsigned long flags, const char *file, long line);

extern "C" void physical_memory_system_malloc(unsigned long size, void *expected_address, unsigned long memory_protection);
extern "C" void physical_memory_stage_pop(long stage);


#endif // MEMORY_PHYSICAL_MEMORY_MAP_H
