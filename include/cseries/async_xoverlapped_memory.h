#ifndef CSERIES_ASYNC_XOVERLAPPED_MEMORY_H
#define CSERIES_ASYNC_XOVERLAPPED_MEMORY_H

#include <stddef.h>

#include "memory/physical_memory_allocation.h"
#include "saved_games/game_state_procs_types.h"
#include "memory/data.h"

// Functions defined in tu/blamlibxbox/async_xoverlapped_memory.cpp that other units call.

void *overlapped_malloc_tracked(unsigned int allocation_size, const char *file_name, long line_number);
void overlapped_free(const void *block_address);

extern "C" char k_overlapped_memory_pool_name[];

struct s_memory_pool;

class c_overlapped_allocation : public c_allocation_base
{
public:
    virtual void *allocate(unsigned int size, const char *name);
    virtual void deallocate(void *allocation);
};

// The game-state proc handler that game_state_procs installs as handlers[0] (vftable 0x82040d30).
struct c_fallback_optional_cache_backend : public c_optional_cache_backend
{
    c_fallback_optional_cache_backend(memory_stage stage) : m_allocation(stage), m_memory_pool(NULL) {}
    virtual void initialize(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *user_memory_configurations);
    virtual void dispose();
    virtual void *try_to_allocate(
        long index, long allocation_parameter, long allocation_size, c_optional_cache_user_callback *listener);
    virtual void deallocate(long index, void *buffer);

    c_physical_memory_allocation m_allocation;
    s_memory_pool *m_memory_pool;
};

typedef char async_xoverlapped_memory_allocator_offset[
    (sizeof(void *) != 4 || ((offsetof(c_fallback_optional_cache_backend, m_allocation) == 0x4))) ? 1 : -1];
typedef char async_xoverlapped_memory_pool_offset[(sizeof(void *) != 4 || ((offsetof(c_fallback_optional_cache_backend, m_memory_pool) == 0xc))) ? 1 : -1];
typedef char async_xoverlapped_memory_size[(sizeof(void *) != 4 || ((sizeof(c_fallback_optional_cache_backend) == 0x10))) ? 1 : -1];

extern "C" s_memory_pool *g_overlapped_memory_pool;
extern c_overlapped_allocation g_overlapped_allocation;

#endif // CSERIES_ASYNC_XOVERLAPPED_MEMORY_H
