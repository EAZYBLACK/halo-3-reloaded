#ifndef MEMORY_MEMORY_POOL_H
#define MEMORY_MEMORY_POOL_H

// Functions defined in tu/blamlibxbox/memory_pool.cpp, plus the small fixed-pool helpers every caller inlines.

#include "memory/memory_pool_types.h"

typedef void (*pool_relocation_callback)(long reference, long offset);
extern "C" pool_relocation_callback g_memory_pool_callbacks[];

void memory_pool_dispose(s_memory_pool *pool);
void memory_pool_block_free(s_memory_pool *pool, long payload_handle);
void memory_pool_compact(struct s_memory_pool * pool);
extern "C" void memory_pool_initialize(s_memory_pool *pool, const char *pool_name, long pool_size,
    e_memory_pool_callback_list tracking_callback_index, c_allocation_base *allocation);
extern "C" int memory_pool_block_allocate_handle(s_memory_pool *pool, long reference_value, long size, const char *file, long line);
extern "C" int memory_pool_block_reallocate_handle(char *pool, int handle, int new_size, int file, int line);
extern "C" s_memory_pool_block *memory_pool_block_new(s_memory_pool *pool, long actual_size, const char *file, long line);

extern "C" s_memory_pool_block *memory_pool_block_initialize(s_memory_pool *pool, char *base_address, int size, const char *file,
    int line, s_memory_pool_block *next_block, s_memory_pool_block *previous_block);

extern "C" s_memory_pool *memory_pool_new(const char *pool_name, int pool_size, unsigned int tracking_callback_index, unsigned int *allocation_base);

inline long memory_pool_allocation_size(long size)
{
    return size + sizeof(s_memory_pool) + sizeof(s_memory_pool_block);
}

inline s_memory_pool *fixed_memory_pool_new(const char *name, void *scratch_buffer, long scratch_size, e_memory_pool_callback_list tracking_callback_index)
{
    s_memory_pool *pool = NULL;
    long pool_size = scratch_size - memory_pool_allocation_size(0);
    if (scratch_size - memory_pool_allocation_size(0) >= 0)
    {
        pool = (s_memory_pool *)scratch_buffer;
        memory_pool_initialize(pool, name, pool_size, tracking_callback_index, 0);
    }
    return pool;
}

inline void fixed_memory_pool_free(s_memory_pool *pool)
{
}

inline void memory_pool_toggle_reference_tracking(s_memory_pool *pool, bool track_references)
{
    pool->doesnt_track_references = !track_references;
}

inline void memory_pool_toggle_allocation_from_anywhere_in_pool(s_memory_pool *pool, bool can_allocate_from_anywhere)
{
    pool->can_allocate_from_anywhere_in_the_pool = can_allocate_from_anywhere;
}

#endif // MEMORY_MEMORY_POOL_H
