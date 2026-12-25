#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_H

// Functions defined in tu/blamlibxbox/cache_file_tag_resource_runtime.cpp.

struct s_cache_file_resource_gestalt;
class c_tag_resource_cache_file_datum_setup_iterator
{
public:
    virtual bool next_tracked_resource_handle(long *out_resource_handle) = 0;
};

class c_cache_file_tag_resource_setup_iterator : public c_tag_resource_cache_file_datum_setup_iterator
{
public:
    __forceinline c_cache_file_tag_resource_setup_iterator(s_cache_file_resource_gestalt *resource_gestalt, bool cache_streaming_data) :
        m_resource_gestalt(resource_gestalt), m_next_index(0), m_cache_streaming_data(cache_streaming_data) {}
    virtual bool next_tracked_resource_handle(long *out_resource_handle);

    s_cache_file_resource_gestalt *m_resource_gestalt;
    unsigned long m_next_index;
    bool m_cache_streaming_data;
};

struct c_cache_file_resource_uber_location_table;
struct c_cache_file_resource_location_setup_iterator
{
    __forceinline c_cache_file_resource_location_setup_iterator(c_cache_file_resource_uber_location_table *resource_location_table, bool cache_streaming_data) :
        m_resource_location_table(resource_location_table), m_cache_streaming_data(cache_streaming_data), m_next_index(0) {}
    virtual bool next_tracked_page_handle(long *out_resource_handle, long *out_resource_reference_count);

    c_cache_file_resource_uber_location_table *m_resource_location_table;
    bool m_cache_streaming_data;
    long m_next_index;
};

struct s_tag_resource;

bool scenario_active_zone_is_tag_available(long tag_index);
void *tag_resource_available(const s_tag_resource *resource);
long tag_resources_lock_game(void);
void tag_resources_unlock_game(long &locked);

class c_asynchronous_io_arena;
class c_cache_file_tag_resource_runtime_manager;
class c_cache_file_tag_resource_runtime_manager;
class c_allocation_base;
class c_tag_resource_cache_file_access_cache;
class c_tag_resource_cache_thread_lock_lock_freeish;
struct c_cache_file_resource_uber_location_table;

extern "C" void cache_file_tag_resource_runtime_manager_collect_active_resources(
    c_cache_file_tag_resource_runtime_manager *runtime, void *out_active_resources, void *out_active_resource_owners);
extern "C" void cache_file_tag_resource_runtime_manager_collect_pending_resources(
    c_cache_file_tag_resource_runtime_manager *runtime, void *out_pending_resources);
extern "C" void cache_file_tag_resource_runtime_manager_mark_available_tags(
    c_cache_file_tag_resource_runtime_manager *runtime, unsigned long active_bsp_zone_mask, unsigned long touched_bsp_zone_mask,
    unsigned long active_designer_zone_mask, unsigned long active_cinematic_zone_mask, void *out_active_tags_flags);
extern "C" void tag_resources_lock_render(void);
extern "C" void cache_file_tag_resource_runtime_manager_initialize(c_cache_file_tag_resource_runtime_manager *storage, c_allocation_base *initialization_allocator);
struct s_resource_runtime_manager_allocation;
extern "C" int cache_file_tag_resources_dispose(s_resource_runtime_manager_allocation *globals);
extern "C" long cache_file_resource_uber_location_table_get_pageable_location_handle(const c_cache_file_resource_uber_location_table *set, long resource_sections_index);
extern "C" c_tag_resource_cache_file_access_cache *tag_resource_cache_thread_lock_lock_freeish_acquire_access_cache(c_tag_resource_cache_thread_lock_lock_freeish *lock);
extern "C" long cache_file_resource_uber_location_table_get_optional_location_handle(const c_cache_file_resource_uber_location_table *set, long resource_sections_index);
extern "C" bool asynchronous_io_arena_open_file(c_asynchronous_io_arena *arena, long file_index, long flags, const char *file_name);

struct c_cache_file_zone_resource_collector;
struct c_cache_file_resource_optional_cache_backend;

void scenario_handle_tag_resource_lock(long thread_index);
extern "C" void cache_file_resource_optional_cache_backend_try_to_steal_memory_internal(c_cache_file_resource_optional_cache_backend *slots, int request_index);
extern "C" c_cache_file_zone_resource_collector *cache_file_zone_resource_collector_initialize(
    c_cache_file_zone_resource_collector *scratch, long resource_count, void *resource_bits,
    long tag_count, void *tag_bits, unsigned char include_streamed_resources);

struct s_cache_file_runtime_handle_set;
struct s_cache_file_resource_shared_file;
struct s_tag_block;

extern "C" void cache_file_tag_resource_runtime_manager_open_cache_file(s_cache_file_runtime_handle_set *set, long shared_file_handle_datum_index,
    const char *map_name, const s_cache_file_resource_shared_file *reference_shared_file, bool lock_on_open);
extern "C" void cache_file_zone_resource_collector_add_zone_mask(c_cache_file_zone_resource_collector *target, const s_tag_block *zone_block, unsigned long zone_mask);
extern "C" void cache_file_zone_resource_collector_add_all_zones(c_cache_file_zone_resource_collector *target, const s_tag_block *zone_block);

// Runtime resource allocation, readers, sorting, and shared storage.
class c_allocation_base;
template <typename t_type> class c_basic_buffer;
class c_cache_file_tag_resource_page_demand;
class c_tag_resource_cache_file_datum_handler;
class c_cache_file_tag_resource_location_handler;
class c_indirect_cache_file_bulk_read_iterator;
class c_indirect_cache_file_location_atlas;
class c_physical_memory_allocation;
class c_tag_resource_cache_new;
class c_tag_resource_page_table_io_listener;
class c_tag_resource_page_table;
template <typename t_type> class c_wrapped_array;
struct s_tag_resource_interop_type;
class c_cache_file_tag_resource_codec_service;
struct c_tag_resource_cache_dynamic_predictor;
struct c_prediction_molecule_hash_table;
struct s_cache_file_tag_resource_file_globals;
struct c_cache_file_page_restorer;
struct s_cache_file_tag_resource_physical_globals;
struct c_cache_file_resource_rollover_table;
struct c_rollover_location_ordering;
struct c_rollover_address_ordering;
struct s_resource_runtime_manager_allocation;
struct s_tag_persistent_identifier;

struct s_cache_file_table_of_contents;

#include "cache/cache_file_tag_resource_sort.h"
extern "C" void cache_file_tag_resource_sort_push_heap_by_key(s_rollover_entry_estimated *first, long hole, long top,
    s_rollover_entry_estimated value, c_rollover_location_ordering predicate);
extern "C" void cache_file_tag_resource_sort_rotate(s_rollover_entry_estimated *first, s_rollover_entry_estimated *mid,
    s_rollover_entry_estimated *last, long *distance_type, s_rollover_entry_estimated *value_type);
extern "C" void cache_file_tag_resource_sort_heap_by_key(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_location_ordering predicate);
extern "C" void cache_file_tag_resource_sort_adjust_heap_by_key(s_rollover_entry_estimated *first, long hole, long bottom,
    s_rollover_entry_estimated value, c_rollover_location_ordering predicate);
extern "C" void cache_file_resource_rollover_table_handle_resize(
    c_cache_file_resource_rollover_table *list, c_basic_buffer<void> old_resize_range, c_basic_buffer<void> new_resize_range);
extern "C" void tag_resource_page_table_flush_page_data_no_notification(c_tag_resource_page_table *table, long handle);
extern "C" bool cache_file_is_ready(const char *dvd_path);
extern "C" bool tag_resource_page_table_prefetching_is_idle(c_tag_resource_page_table *page_table);
extern "C" long cache_file_read_single_request_synchronous(c_asynchronous_io_arena *io_arena, c_indirect_cache_file_location_atlas *location_atlas,
    c_indirect_cache_file_bulk_read_iterator *read_iterator, const void *read_request, unsigned long offset,
    unsigned long subrequest_read_size, const c_basic_buffer<void> *optional_storage_buffer, unsigned long *out_used_storage_buffer_size, unsigned long *in_out_total_load_size);
extern "C" void tag_resource_cache_controller_mark_necessary_resources(void *state, void *zone_set_resource_set, void *state2, unsigned char *out_memory_state_change);
extern "C" void main_loop_pregame(void);
extern "C" void tag_resource_cache_new_begin_tracking_resource(c_tag_resource_cache_new *cache, long resource, long unknown);
extern "C" bool tag_resource_page_table_restore_pages(c_tag_resource_page_table *table, c_cache_file_page_restorer *page_restorer,
    c_tag_resource_page_table_io_listener *page_io_listener);
extern "C" { extern const s_tag_resource_interop_type *k_tag_resource_interop_types[]; }
#if defined(_XBOX) && !defined(__clang__)
#endif
#include "memory/shared_resource_allocator.h"
extern "C" { extern c_asynchronous_io_arena g_cache_file_io_arena; }

// Runtime cache construction and shared state.
class c_thread_safeish_tag_resource_cache;
extern "C" void thread_safeish_tag_resource_cache_initialize(c_thread_safeish_tag_resource_cache *storage);

struct s_resource_access_cookie;
s_resource_access_cookie *tag_resources_unlock_render_access(void);

#endif // CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_H
