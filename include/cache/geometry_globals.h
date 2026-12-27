#ifndef CACHE_GEOMETRY_GLOBALS_H
#define CACHE_GEOMETRY_GLOBALS_H

#include <stddef.h>

class c_cache_file_tag_resource_runtime_manager;
class c_cache_file_tag_resource_allocator;

// The allocation the runtime manager is placed in; copied as one 8-byte unit.
struct __declspec(align(8)) s_shell_memory_buffer
{
    void *address;
    unsigned long size;
};

// Room for the one resource runtime manager, which is built once at start-up.
struct s_resource_runtime_manager_allocation
{
    s_shell_memory_buffer m_opaque_storage;
    c_cache_file_tag_resource_runtime_manager *m_live_object;
    c_cache_file_tag_resource_allocator *m_allocator;
};

extern "C" {
extern s_resource_runtime_manager_allocation g_resource_runtime_manager;
}

typedef char geometry_globals_size[(sizeof(void *) != 4 || sizeof(s_resource_runtime_manager_allocation) == 0x10) ? 1 : -1];
typedef char geometry_globals_storage_offset[(sizeof(void *) != 4 || offsetof(s_resource_runtime_manager_allocation, m_live_object) == 8) ? 1 : -1];
typedef char geometry_globals_allocator_offset[(sizeof(void *) != 4 || offsetof(s_resource_runtime_manager_allocation, m_allocator) == 0xc) ? 1 : -1];

#endif // CACHE_GEOMETRY_GLOBALS_H
