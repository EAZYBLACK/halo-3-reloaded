// blamlibxbox/async_xoverlapped_memory.obj: from the records 0x2859d0 0x2859e0 0x2859e8 0x285aa0 0x285b20 0x285bb8 0x285bf0 0x285c58 0x2f77d8
// @flags /TP /O2
// @address 0x296f68 ?overlapped_free@@YAXPBX@Z
// @address 0x30d650 optional_cache_calculate_priority_sizes
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "multithreading/synchronization.h"
#include "multithreading/synchronization_types.h"
#include "memory/memory_pool_types.h"
// @address 0x723574 RtlLeaveCriticalSection
// @address 0x8e62cc g_overlapped_memory_pool
#include "cseries/async_xoverlapped_memory.h"
#include "memory/memory_pool.h"
#include "multithreading/synchronized_value.h"
#include "interface/user_interface_memory_globals.h"
#include "cache/critical_sections_types.h"

struct s_memory_pool;


struct s_synchronization_globals;


struct s_optional_cache_priority_sizes
{
    unsigned int minimum_no_fail_size;
    unsigned int desired_no_fail_size;
    unsigned int minimum_can_fail_size;
    unsigned int desired_can_fail_size;
};



// @address 0x7b39a4 ?g_overlapped_allocation@@3Vc_overlapped_allocation@@A
c_overlapped_allocation g_overlapped_allocation;

// @address 0x296e98 ?allocate@c_overlapped_allocation@@UAAPAXIPBD@Z
void *c_overlapped_allocation::allocate(unsigned int size, const char *name)
{
    return overlapped_malloc_tracked(size, 0, 0);
}

// @address 0x296ea8 ?deallocate@c_overlapped_allocation@@UAAXPAX@Z
void c_overlapped_allocation::deallocate(void *allocation)
{
    overlapped_free(allocation);
    return;
}

void *overlapped_malloc_tracked(unsigned int allocation_size, const char *file_name, long line_number)
{
    s_memory_pool *overlapped_memory_pool;
    int block_handle;
    unsigned char allocation_succeeded;
    void *allocated_block;
    void *allocation_address_storage[2];
    internal_critical_section_enter(k_crit_section_async_xoverlapped_memory);
    overlapped_memory_pool = g_overlapped_memory_pool;
    allocation_succeeded = 0;
    block_handle = memory_pool_block_allocate_handle(g_overlapped_memory_pool, 0, allocation_size, 0, 0);
    if (!((block_handle == 0))) {
        allocation_succeeded = 1;
        allocated_block = (char *)overlapped_memory_pool + block_handle;
    } else {
        allocated_block = allocation_address_storage[0];
    }
    if (!((((unsigned char)allocation_succeeded) != 0))) {
        allocated_block = 0;
    }
    _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_async_xoverlapped_memory].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_async_xoverlapped_memory].critical_section);
    return allocated_block;
}

void overlapped_free(const void *block_address)
{
    s_memory_pool *overlapped_pool;
    int block_offset;
    internal_critical_section_enter(k_crit_section_async_xoverlapped_memory);
    overlapped_pool = g_overlapped_memory_pool;
    block_offset = (int)((const char *)block_address - (const char *)overlapped_pool);
    if (block_address == 0)
    {
        block_offset = 0;
    }
    memory_pool_block_free(overlapped_pool, block_offset);
    _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_async_xoverlapped_memory].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_async_xoverlapped_memory].critical_section);
    return;
}

// @address 0x41370 ??_7c_fallback_optional_cache_backend@@6B@

// @address 0x297080 ?dispose@c_fallback_optional_cache_backend@@UAAXXZ
void c_fallback_optional_cache_backend::dispose()
{
    ::memory_pool_dispose(m_memory_pool);
    m_memory_pool = NULL;
}

// @address 0x2970b8 ?try_to_allocate@c_fallback_optional_cache_backend@@UAAPAXJJJPAVc_optional_cache_user_callback@@@Z
void *c_fallback_optional_cache_backend::try_to_allocate(
    long index, long priority, long allocation_size, c_optional_cache_user_callback *listener)
{
    void *result = NULL;
    s_memory_pool *memory_pool = m_memory_pool;

    if (memory_pool != NULL)
    {
        int handle = memory_pool_block_allocate_handle(memory_pool, 0, allocation_size, 0, 0);
        if (handle != 0)
        {
            result = (char *)memory_pool + handle;
        }
    }
    return result;
}

// @address 0x297120 ?deallocate@c_fallback_optional_cache_backend@@UAAXJPAX@Z
void c_fallback_optional_cache_backend::deallocate(long index, void *pointer)
{
    s_memory_pool *memory_pool = m_memory_pool;
    long offset = (long)((const char *)pointer - (const char *)memory_pool);

    if (pointer == NULL)
    {
        offset = 0;
    }
    memory_pool_block_free(memory_pool, offset);
}

// 0x2f77d8
extern "C" void optional_cache_calculate_priority_sizes(
    const s_optional_cache_user_memory_configuration *user_memory_configurations, s_optional_cache_priority_sizes *out_priority_sizes)
{
    unsigned int maximums[3];
    unsigned int totals[3];

    for (int i = 0; i < 3; i++)
    {
        maximums[i] = 0;
        totals[i] = 0;
    }
    for (int i = 0; i < 6; i++)
    {
        const s_optional_cache_user_memory_configuration *entry = &user_memory_configurations[i];
        maximums[entry->maximum_priority] = maximums[entry->maximum_priority] > entry->maximum_size ? maximums[entry->maximum_priority] : entry->maximum_size;
        totals[entry->maximum_priority] = entry->maximum_size + totals[entry->maximum_priority];
    }

    out_priority_sizes->minimum_no_fail_size = maximums[2] > maximums[1] ? maximums[2] : maximums[1];
    out_priority_sizes->desired_no_fail_size = totals[2] + totals[1];
    out_priority_sizes->minimum_can_fail_size = maximums[0];
    out_priority_sizes->desired_can_fail_size = totals[0];
}

// @address 0x296fe8 ?initialize@c_fallback_optional_cache_backend@@UAAXW4e_map_memory_configuration@@PAUs_optional_cache_user_memory_configuration@@@Z
void c_fallback_optional_cache_backend::initialize(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *user_memory_configurations)
{
    s_optional_cache_priority_sizes requirements;
    unsigned int size;

    optional_cache_calculate_priority_sizes(user_memory_configurations, &requirements);
    if (map_configuration == _map_memory_configuration_main_menu || map_configuration == _map_memory_configuration_campaign_epilogue)
    {
        size = requirements.desired_no_fail_size + requirements.desired_can_fail_size;
    }
    else
    {
        size = requirements.minimum_no_fail_size;
        if (requirements.minimum_no_fail_size <= requirements.minimum_can_fail_size)
        {
            size = requirements.minimum_can_fail_size;
        }
    }
    m_memory_pool = memory_pool_new(
        "fallback optional cache memory pool", size + 0x400, 0, (unsigned int *)&m_allocation);
    m_memory_pool->can_allocate_from_anywhere_in_the_pool = true;
}
