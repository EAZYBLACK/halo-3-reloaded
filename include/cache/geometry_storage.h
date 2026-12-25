#ifndef CACHE_GEOMETRY_STORAGE_H
#define CACHE_GEOMETRY_STORAGE_H

#include <stddef.h>
#include "memory/static_arrays.h"
#include "memory/wrapped_arrays.h"
#include "memory/physical_memory_map_types.h"
#include "cache/tag_resource_external_access_state.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_cache_new.h"
#include "multithreading/read_write_lock.h"
#include "cache/cache_file_resource_element_set.h"
#include "cache/cache_file_tag_resource_relocation.h"
#include "scenario/scenario_zone_state.h"

class c_tag_resource_cache_file_access_cache;
struct s_data_array;
class c_tag_resource_cache_thread_lock_lock_freeish;
struct s_resource_access_cookie;
// Which published set of resource addresses each thread is reading at the moment.
class __declspec(align(32)) c_tag_resource_thread_access
{
public:
    long m_per_thread_acquired_access_cache_storage[9];
    c_tag_resource_cache_file_access_cache *m_per_thread_access_cache_storage[9];
    c_wrapped_array<long> m_per_thread_acquired_access_cache;
    c_wrapped_array<c_tag_resource_cache_file_access_cache *> m_per_thread_access_cache;
    c_read_write_lock m_resource_access_state_read_write_lock;
    c_tag_resource_cache_thread_lock_lock_freeish *m_resource_thread_access_lock;
private:
    friend class c_cache_file_tag_resource_runtime_manager;
    friend void tag_resources_unlock_game(long &);
    s_resource_access_cookie *unlock_access_for_current_thread_internal(bool allocate_dpc_event);
};

struct s_cache_file_tag_resource_vtable;
struct s_cache_file_resource_runtime_data_new;

class c_tag_resource_runtime_listener;
class c_cache_file_tag_resource_runtime_manager;
class c_tag_resource_runtime_active_set;
class c_cache_file_tag_resource_location_handler;
// The resource cache together with the per-thread access that keeps it safe to read while it is being updated.
class __declspec(align(32)) c_thread_safeish_tag_resource_cache : public c_tag_resource_cache_new, public c_tag_resource_thread_access
{
public:
    __forceinline c_tag_resource_cache_new *get_resource_cache() { return this; }
    __forceinline c_tag_resource_thread_access *get_thread_access() { return this; }
#if defined(_XBOX) && !defined(__clang__)
    __forceinline void initialize_for_new_map(long resource_count, long maximum_page_count,
        c_tag_resource_runtime_listener *runtime_listener, c_tag_resource_cache_file_reader *file_reader,
        c_tag_resource_cache_file_datum_handler *datum_handler, c_cache_file_tag_resource_location_handler *page_allocator,
        c_tag_resource_runtime_active_set *first_interface, c_tag_resource_cache_file_prefetch_set *second_interface,
        c_allocation_base *allocator, c_tag_resource_page_range_allocator *range_allocator);
#else
    void initialize_for_new_map(long resource_count, long maximum_page_count,
        c_cache_file_tag_resource_runtime_manager *manager, c_allocation_base *allocator);
#endif
};

struct xenon_minidump_geometry_buffer
{
    void *address;
    long size;
};

struct s_geometry_path_string
{
    long file_index;
    char file_name[256];
};

struct c_shared_file_datum_index_list
{
    c_shared_file_datum_index_list() {}
    explicit c_shared_file_datum_index_list(long count) : m_count(count) {}

    __forceinline unsigned long *begin() { return m_elements; }
    __forceinline unsigned long *end() { return &m_elements[m_count]; }
    __forceinline unsigned long &operator[](long index) { return m_elements[index]; }

    unsigned long m_elements[4];
    long m_count;
};

struct s_cache_file_resource_prefetch_map_state
{
    long insertion_point_index;
    c_static_string<256> map_name;
};
struct s_cache_file_resource_runtime_active_zone_state
{
        __forceinline void reset()
        {
            for (long index = 0; index < NUMBEROF(m_zone_state); index++)
                m_zone_state[index] = 0;
            prefetching_shared_file_index = NONE;
        }

        union { long m_zone_state[8]; s_scenario_zone_state zone_state; };
        long prefetching_shared_file_index;
};
struct s_cache_file_resource_runtime_prefetching_state
{
        __forceinline void reset()
        {
            prefetching_shared_file_index = NONE;
            reset_name(&active_prefetch);
            reset_name(&requested_prefetch);
        }
        static __forceinline void reset_name(s_cache_file_resource_prefetch_map_state *name)
        {
            name->insertion_point_index = NONE;
            name->map_name.clear();
        }

        long prefetching_shared_file_index;
        s_cache_file_resource_prefetch_map_state active_prefetch;
        s_cache_file_resource_prefetch_map_state requested_prefetch;
};


#if defined(_M_PPC) || defined(_M_PPCBE) || defined(_XBOX)
typedef char geometry_storage_path_size[(sizeof(s_geometry_path_string) == 0x104) ? 1 : -1];
typedef char geometry_storage_path_name_offset[(offsetof(s_geometry_path_string, file_name) == 4) ? 1 : -1];
typedef char geometry_storage_cache_base_size[(sizeof(void *) != 4 || ((sizeof(c_tag_resource_cache_new) == 0x320))) ? 1 : -1];
typedef char geometry_storage_secondary_lock_offset[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_thread_access, m_resource_access_state_read_write_lock) == 0x58))) ? 1 : -1];
typedef char geometry_storage_thread_access_size[(sizeof(void *) != 4 || ((sizeof(c_tag_resource_thread_access) == 0x80))) ? 1 : -1];
typedef char geometry_storage_size[(sizeof(void *) != 4 || ((sizeof(c_thread_safeish_tag_resource_cache) == 0x3a0))) ? 1 : -1];
typedef char geometry_storage_acquired_access_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_thread_access, m_per_thread_acquired_access_cache) == 0x48))) ? 1 : -1];
#endif

#include "cache/geometry_globals.h"
extern "C" s_resource_runtime_manager_allocation g_resource_runtime_manager;

#endif
