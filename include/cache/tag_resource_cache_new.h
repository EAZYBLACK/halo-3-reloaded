#ifndef CACHE_TAG_RESOURCE_CACHE_NEW_H
#define CACHE_TAG_RESOURCE_CACHE_NEW_H

#include "cache/tag_resource_cache_address_cache.h"
#include "memory/data_types.h"
#include "memory/data.h"
#include "memory/wrapped_arrays.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "tag_files/tag_resource_control_datum.h"


// Include after the owning page-table declaration (embedded by value below).
class c_allocation_base;
class c_tag_resource_runtime_listener;
class c_tag_resource_address_cache_control_interface;
static __forceinline void tag_resource_cache_external_access_data_make_invalid(s_data_array *data)
{
    data->valid = 0;
}
struct s_tag_resource_cache_external_access_wrapped_array {
    void *m_elements;
    long m_count;
    __forceinline void set_elements(void *elements, long count)
    {
        m_count = count;
        m_elements = elements;
    }
};
struct c_tag_resource_cache_controller_flags : public c_wrapped_flags {
    __forceinline c_tag_resource_cache_controller_flags() {}
};


struct s_page_resource_reference_range {
    short identifier;
    unsigned short first_resource_handle_index;
    unsigned short used_resource_handle_count;
    unsigned short resource_handle_count;
};
typedef char external_access_slot_resource_handle_count_offset[(offsetof(s_page_resource_reference_range, resource_handle_count) == 6) ? 1 : -1];
struct c_tag_resource_inverse_page_table {
    __forceinline c_tag_resource_inverse_page_table() : m_flags(0) {}
    __forceinline void dispose_from_old_map()
    {
        tag_resource_cache_external_access_data_make_invalid(page_resource_references);
        page_resource_references = 0;
        m_resource_handle_storage.set_elements(0, 0);
        m_tracking_data_allocator->deallocate(m_allocation_base);
    }
    c_allocation_base *m_tracking_data_allocator;
    void *m_allocation_base;
    c_wrapped_array<long> m_resource_handle_storage;
    s_data_array *page_resource_references;
    unsigned short m_flags;
    unsigned short m_next_resource_handle_index;
};
class c_tag_resource_cache_file_datum_handler;
struct c_tag_resource_cache_external_access_page_data;
struct s_data_array;
class c_tag_resource_address_cache_control_interface;
class c_tag_resource_cache_new;

#include "cache/tag_resource_cache_external_access_dependencies.h"

class c_tag_resource_control_datum;
struct s_tag_resource_control_datum;
class c_tag_resource_page_table_control_interface;
class c_tag_resource_runtime_active_set;
class c_tag_resource_cache_controller;
class c_tag_resource_cache_controller {
private:
    void release_resource_page_references(long resource_handle, c_tag_resource_address_cache_control_interface *address_cache_control);
    void release_page_reservation(long resource_handle);
    bool all_pages_loaded(long resource_handle);
    void resource_prepare_for_unloading(long resource_handle);
    bool resource_rebuild_references(long resource_handle);
    void resource_update_state_to_valid(long resource_handle);
    void resource_tear_down_references(long resource_handle);
    void resource_decommit(long resource_handle);
public:
    static __forceinline void release_resource_page_references_for_cache(
        c_tag_resource_cache_controller *controller, long handle, c_tag_resource_address_cache_control_interface *address_cache)
    {
        controller->release_resource_page_references(handle, address_cache);
    }
    __forceinline c_tag_resource_control_datum get_resource_control_from_handle(long resource_handle);
    __forceinline void set_bit(long index, bool value);
    __forceinline void record_new_resource_state(long resource_handle, long old_state, long new_state);
public:
    void prepare_for_disposal_from_old_map(c_tag_resource_address_cache_control_interface *address_cache);
    c_allocation_base *m_tracking_data_allocator;
    void *m_tracking_allocation_base;
    c_smart_data_array<s_tag_resource_control_datum> m_resource_control_data;
    c_tag_resource_cache_controller_flags m_optional_resources;
    c_tag_resource_cache_controller_flags m_usable_resources;
    c_tag_resource_cache_controller_flags m_potentially_active_resources;
    c_tag_resource_cache_controller_flags m_pages_ready_resources;
    c_tag_resource_cache_controller_flags m_pending_resources;
    c_tag_resource_cache_controller_flags m_last_published_deferred_resources;
    c_tag_resource_cache_controller_flags m_demanded_deferred_resources;
    c_tag_resource_page_table_control_interface *m_resource_page_table;
    c_tag_resource_runtime_listener *m_resource_listener;
    c_tag_resource_cache_file_datum_handler *m_resource_datum_handler;
    c_tag_resource_cache_control_datum_info m_control_datum_info;
    unsigned long m_usage_frame_index;
    unsigned long m_update_since_demand_frame_counter;
    bool m_any_deferred_demands_pending;
    bool m_optional_caching_enabled;
    bool m_prediction_can_occur;
    bool m_can_load_all_desired_resources;
    bool m_throttle_demand_to_io;
    __forceinline void dispose_from_old_map() {
        m_control_datum_info.dispose_from_old_map();
        m_usable_resources.set_bits((void *)0, 0);
        m_optional_resources.set_bits((void *)0, 0);
        m_demanded_deferred_resources.set_bits((void *)0, 0);
        m_last_published_deferred_resources.set_bits((void *)0, 0);
        m_pending_resources.set_bits((void *)0, 0);
        tag_resource_cache_external_access_data_make_invalid(m_resource_control_data);
        m_tracking_data_allocator->deallocate(m_tracking_allocation_base);
        m_resource_listener = 0;
    }
    void begin_tracking_resource(long cache_resource_handle, bool tracked_externally);
    void end_tracking_resource(long cache_resource_handle);
    void update_required_resources(c_tag_resource_address_cache_control_interface *x);
    void adopt_necessary_resources();
    void orphan_unnecessary_unlocked_resources(c_tag_resource_address_cache_control_interface *x);
    void initialize_for_new_map(unsigned long maximum_tracked_resource_count, class c_tag_resource_page_table_control_interface *resource_page_table,
        class c_tag_resource_runtime_listener *resource_listener, class c_tag_resource_cache_file_datum_handler *resource_datum_handler,
        class c_allocation_base *tracking_data_allocator);

    public:
    static __forceinline bool _symfix_all_pages_loaded(c_tag_resource_cache_controller *self, long handle)
    { return self->all_pages_loaded(handle); }
    static __forceinline void _symfix_resource_update_state_to_valid(c_tag_resource_cache_controller *self, long handle)
    { self->resource_update_state_to_valid(handle); }
    static __forceinline void _symfix_release_page_reservation(c_tag_resource_cache_controller *self, long handle)
    { self->release_page_reservation(handle); }
};
typedef char external_controller_prediction_generation_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_controller, m_usage_frame_index) == 0x54))) ? 1 : -1];
typedef char external_controller_prediction_state_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_controller, m_update_since_demand_frame_counter) == 0x58))) ? 1 : -1];
typedef char external_controller_prediction_pending_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_controller, m_any_deferred_demands_pending) == 0x5c))) ? 1 : -1];
typedef char external_controller_busy_offset[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_controller, m_prediction_can_occur) == 0x5e))) ? 1 : -1];
typedef char external_controller_size[(sizeof(void *) != 4 || ((sizeof(c_tag_resource_cache_controller) == 100))) ? 1 : -1];
typedef char external_controller_required_offset[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_controller, m_optional_resources) == 12))) ? 1 : -1];
typedef char external_controller_prediction_offset[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_controller, m_demanded_deferred_resources) == 60))) ? 1 : -1];
class c_tag_resource_cache_new {
    void publish_necessary_resources(bool do_not_publish_optional, bool must_succeed);
    friend void tag_resource_cache_new_gobble_up_memory(c_tag_resource_cache_new *cache);
    friend void tag_resource_cache_new_load_required_data_blocking_internal(c_tag_resource_cache_new *cache, long unused, bool synchronous,
        c_io_result *flag_receiver);
    friend void tag_resource_cache_new_idle(c_tag_resource_cache_new *cache);
    friend void tag_resource_cache_new_allocate_necessary_space(c_tag_resource_cache_new *cache, bool force);
    friend void tag_resource_cache_new_try_to_buyback_memory_blocking(c_tag_resource_cache_new *cache, unsigned long size);
    void attempt_to_resize(bool try_to_load_optional);
    void revoke_active_access_cache();
    void release_unlocked_resources(bool block);
    void verify_all_required_resources_available();
public:
    c_tag_resource_cache_new();
    __forceinline void prepare_for_disposal_from_old_map();
    __forceinline void unsetup_bulk_tracked_resources(class c_cache_file_tag_resource_setup_iterator *setup_iterator);
    __forceinline void unsetup_bulk_tracked_pages(struct c_cache_file_resource_location_setup_iterator *setup_iterator);
    __forceinline void setup_bulk_tracked_pages(struct c_cache_file_resource_location_setup_iterator *setup_iterator);
    __forceinline void setup_bulk_tracked_resources(class c_cache_file_tag_resource_setup_iterator *setup_iterator);
    __forceinline void enable_optional_resources(bool enable) { m_enable_optional_resources = enable; }
    bool page_is_locked_externally(long resource_handle);
    void demand_optional_resources_internal(struct c_fixed_or_dynamic_resource_predictor *resource_predictor,
        class c_tag_resource_demand_callback *demand_callback);
    void prepare_resource_for_delete_internal(long resource_handle);
    c_tag_resource_cache_new *m_published_resource_interface;
    c_tag_resource_page_table_io_listener m_page_table_io_listener;
    c_tag_resource_page_table m_cache_page_table;
    c_tag_resource_cache_controller m_cache_controller;
    c_tag_resource_address_cache m_cache_address_cache;
    c_tag_resource_inverse_page_table m_cache_inverse_page_table;
    c_tag_resource_cache_file_datum_handler *m_resource_datum_handler;
    class c_tag_resource_cache_new_loaded_query *m_zone_set_resource_set;
    class c_tag_resource_cache_file_prefetch_set *m_zone_set_prefetch_set;
    __declspec(align(32)) c_tag_resource_cache_thread_lock_lock_freeish m_access_cache_thread_lock;
    __declspec(align(32)) bool m_load_optional_resources_in_idle;
    bool m_flush_optional_pages_on_load;
    bool m_can_eat_up_memory;
    bool m_local_resource_state_changed;
    bool m_thread_access_state_locked;
    bool m_enable_optional_resources;
    bool m_last_resize_result;
    bool m_can_load_all_optional_resources;
    bool m_enable_incremental_publish;
    bool m_publish_every_frame;
    bool m_use_fast_prediction;
    bool m_validate_all_pages;
    long m_idle_signal_flags;
    long m_do_not_allocate_beyond_size;
    c_allocation_base *m_tracking_data_allocator;
    void begin_tracking_page(long page_handle, long resource_count);
    void end_tracking_resource(long resource_handle);
private:
  bool update_active_resources();
    public:
    void dispose_from_old_map(void);

};

typedef char external_cache_page_io_listener_owner_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_page_table_io_listener) == 4))) ? 1 : -1];
typedef char external_cache_loaded_query_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_zone_set_resource_set) == 0x130))) ? 1 : -1];
typedef char external_cache_page_filter_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_zone_set_prefetch_set) == 0x134))) ? 1 : -1];
typedef char external_cache_demand_policy_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_use_fast_prediction) == 0x30a))) ? 1 : -1];
typedef char external_cache_published_interface_owner_offset[
    (offsetof(c_tag_resource_cache_new, m_published_resource_interface) == 0) ? 1 : -1];
typedef char external_cache_thread_access_lock_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_access_cache_thread_lock) == 0x140))) ? 1 : -1];
typedef char external_cache_resources_changed_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_load_optional_resources_in_idle) == 0x300))) ? 1 : -1];

#endif
