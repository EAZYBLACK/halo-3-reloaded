// interfacelibxbox/user_interface_memory.obj: from the records 0x484d90 0x484da0 0x484da8 0x484e50 0x484e90 0x484f88
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include <xtl.h>
#include "multithreading/synchronization.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_memory_allocation.h"
#include "memory/memory_pool.h"
#include "memory/memory_pool_types.h"
#include "memory/physical_memory_allocation.h"
#include "multithreading/synchronization_types.h"
#include "interface/user_interface_memory_globals.h"
#include "memory/memory_pool_inline.h"
#include "cseries/crt_xdk.h"
#include "cache/map_memory_configuration.h"
#include "memory/physical_memory_map.h"
#include "cache/critical_sections_types.h"
extern "C" {

// @address 0x11bccd5 g_user_interface_memory_allocation_failed
bool g_user_interface_memory_allocation_failed;
// @rdata 0x8204ee20..0x8204ee30
// @address 0x4ee20 k_user_interface_memory_pool_name
const char k_user_interface_memory_pool_name[] = "ui memory pool";
// @rdata-end
// @address 0x8e6988 g_ui_memory_pool
s_memory_pool *g_ui_memory_pool;
// @address 0x8e698c g_ui_memory_pool_size
unsigned int g_ui_memory_pool_size;
// @address 0x723574 RtlLeaveCriticalSection
}

// @address 0x7e25e0 ?g_physical_memory_allocation@@3Vc_physical_memory_allocation@@A
c_physical_memory_allocation g_physical_memory_allocation = c_physical_memory_allocation(_memory_stage_map_configuration);
namespace {
class c_ui_memory_scope_lock
{
public:
    __forceinline c_ui_memory_scope_lock() { internal_critical_section_enter(k_crit_section_ui_memory_lock); }
    __forceinline ~c_ui_memory_scope_lock()
    {
        c_critical_section_data *section = &g_synch_globals.critical_section[k_crit_section_ui_memory_lock];
        _InterlockedDecrement(&section->lock_count.value);
        RtlLeaveCriticalSection(&section->critical_section);
    }
};
static __forceinline void user_interface_memory_allocation_failed(unsigned int size, const char *file, long line)
{
    if (!g_user_interface_memory_allocation_failed)
        g_user_interface_memory_allocation_failed = true;
}
}
void *c_user_interface_allocation::allocate(unsigned int size, const char *name)
{
    return user_interface_malloc_tracked(size, 0, 0);
}
void c_user_interface_allocation::deallocate(void *ptr)
{
    user_interface_free(ptr);
}
// @address 0x49c058 user_interface_memory_initialize
extern "C" void user_interface_memory_initialize(e_map_memory_configuration memory_configuration)
{
    bool use_small_pool;
    int pool_size;
    s_memory_pool *pool;
    pool_size = 0xd00000;
    use_small_pool = (memory_configuration == _map_memory_configuration_campaign) || (memory_configuration == _map_memory_configuration_campaign_saved_film) || (memory_configuration == _map_memory_configuration_campaign_epilogue);
    if (use_small_pool) {
#ifdef HALO3_64BIT
        pool_size = 0x100000;
#else
        pool_size = 0x80000;
#endif
    }
    pool = memory_pool_new(k_user_interface_memory_pool_name, pool_size, 0, (unsigned int *)&g_physical_memory_allocation);
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x49c058: shared base register with g_ui_memory_pool_size (one lis/addi, stw -4 and 0 off it)
    ((s_memory_pool **)&g_ui_memory_pool_size)[-1] = pool;
#else
    g_ui_memory_pool = pool;
#endif
    g_ui_memory_pool_size = pool_size + sizeof(s_memory_pool);
    if (pool != 0) {
        pool->doesnt_track_references = true;
        pool->can_allocate_from_anywhere_in_the_pool = true;
    }
}
void user_interface_memory_dispose()
{
    if (g_ui_memory_pool) {
        memory_pool_dispose(g_ui_memory_pool);
        g_ui_memory_pool = 0;
    }
}
void *user_interface_malloc_tracked(unsigned int size, const char *file, long line)
{
    c_ui_memory_scope_lock lock;
    void *pointer;
    if (!memory_pool_block_allocate(g_ui_memory_pool, &pointer, size, file, line) &&
        !memory_pool_block_allocate(g_ui_memory_pool, &pointer, size, file, line)) {
        user_interface_memory_allocation_failed(size, file, line);
        pointer = 0;
    }
    return pointer;
}
void user_interface_free(const void *ptr)
{
    c_ui_memory_scope_lock lock;
    void **reference = (void **)&ptr;
    memory_pool_block_free(g_ui_memory_pool, reference);
}
