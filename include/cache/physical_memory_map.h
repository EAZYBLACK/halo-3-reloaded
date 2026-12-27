#ifndef CACHE_PHYSICAL_MEMORY_MAP_H
#define CACHE_PHYSICAL_MEMORY_MAP_H

enum e_physical_memory_flags
{
    _physical_memory_minidump_bit = 0,
    _physical_memory_allocation_tracked_externally_bit,
    _physical_memory_internal_fixed_address_bit,
    _physical_memory_internal_lock_entire_resize_region_bit,
    k_physical_memory_flags_count
};

enum memory_stage;
void *_physical_memory_malloc(memory_stage stage, const char *name, long size, unsigned long flags, const char *file, long line);

// Functions defined in tu/blamlibxbox/physical_memory_map.cpp.

extern "C" void physical_memory_resize_region_initialize(void);
extern "C" void physical_memory_stage_pop(long stage);
extern "C" void physical_memory_system_malloc(unsigned long size, void *expected_address, unsigned long memory_protection);

#endif // CACHE_PHYSICAL_MEMORY_MAP_H
