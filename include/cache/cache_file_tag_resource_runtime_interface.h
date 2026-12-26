#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_INTERFACE_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_INTERFACE_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "memory/wrapped_array.h"
#include "memory/basic_buffer.h"
#include "cache/cache_file_decompressor.h"
#include "memory/data.h"
#include "memory/static_arrays.h"
#include "cache/tag_resource_external_access_state.h"
#include "tag_files/tag_resource_cache_external_access.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "cache/tag_resource_page_table.h"
#include "cache/cache_file_tag_resource_runtime_window_allocator_storage.h"
#include "cache/tag_resource_cache_new.h"
#include "cache/geometry_storage.h"
#include "cache/tag_resource_runtime_interfaces.h"
#include "cache/tag_resource_cache_file_datum_handler.h"
#include "cache/optional_cache.h"
#include "saved_games/game_state_procs_types.h"
#include "multithreading/synchronized_value.h"
#include "cache/asynchronous_io_marker_types.h"
#include "cache/indirect_cache_file_reader_types.h"
#include "tag_files/tag_types.h"

class c_cache_file_tag_resource_runtime_control_allocation : public c_allocation_base
{
public:
    __forceinline c_cache_file_tag_resource_runtime_control_allocation() {}

    // 0x1aefe0: takes an aligned block off the top of the descending m_second cursor
    virtual void *allocate(unsigned int size, const char *name);
    virtual void deallocate(void *allocation) {}

    __forceinline void clear_allocation_space();
    __forceinline void set_allocation_space(c_basic_buffer<void> allocation_range);

    // m_first keeps the original allocation; m_second is the descending cursor and its used size.
    c_cache_file_tag_resource_runtime_buffer m_available_region;
    c_cache_file_tag_resource_runtime_buffer m_allocated_region;
};

struct s_cache_file_tag_group;
struct global_tag_index;

// The runtime manager's tag index. The initialize_for_new_map API uses this type.
struct tag_header {
    long group_count;
    TAG_POINTER(s_cache_file_tag_group) groups;
    long instance_count;
    TAG_POINTER(const cache_file_tag_instance) instances;
    long count;
    TAG_POINTER(global_tag_index) tags;
};

struct s_cache_file_resource_gestalt;
struct s_cache_file_tag_resource_data;
struct s_tag_resource_definition;
struct s_cache_file_resource_runtime_data_new;

// Shared runtime interface and resource request storage.
class c_cache_file_resource_stoler;
struct s_stolen_memory_user
{
    int hint_age;
    signed char pinned;
    signed char pending;
    void *pointer;
    int size;
    c_optional_cache_user_callback *callback;
};
struct c_tag_resource_cache_stoler
{
    int m_current_age;
    s_stolen_memory_user m_stolen_blocks[6];
};

struct c_cache_file_resource_optional_cache_backend : public c_optional_cache_backend
{
    __forceinline c_cache_file_resource_optional_cache_backend() {}
    virtual void initialize(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *user_memory_configurations);
    virtual void dispose();
    virtual void *try_to_allocate(long slot_index, long priority, long size, c_optional_cache_user_callback *listener);
    void *try_to_steal_memory(int slot_index, int priority, int size, c_optional_cache_user_callback *listener);
    void try_to_steal_memory_blocking(int slot_index);
    virtual void deallocate(long slot_index, void *resource);
    bool m_active;
    c_tag_resource_cache_stoler m_cache_stoler;
    c_static_flags_no_init<6> m_pending_free_users;
    c_cache_file_resource_stoler *m_memory_stoler;
};
STATIC_ASSERT_ABI32(sizeof(s_stolen_memory_user) == 0x14, resource_request_size);
STATIC_ASSERT(offsetof(s_stolen_memory_user, pointer) == 8, resource_request_address_offset);
STATIC_ASSERT_ABI32(offsetof(s_stolen_memory_user, callback) == 0x10, resource_request_owner_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_resource_optional_cache_backend) == 0x8c, resource_slots_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_active) == 4, resource_slots_reclaim_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_cache_stoler) == 8, resource_slots_requests_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_pending_free_users) == 0x84, resource_slots_bitmap_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_memory_stoler) == 0x88, resource_slots_loader_offset);



class c_cache_file_resource_stoler
{
public:
    virtual void *try_to_steal_memory(unsigned long size) = 0;
    virtual void *steal_memory_shouldnt_fail(unsigned long size) = 0;
    virtual void return_memory(void *pointer, unsigned long size) = 0;
};

class c_cache_file_tag_resource_allocator
{
public:
    virtual void *allocate(unsigned int size, const char *name) = 0;
    virtual int deallocate(void *address) = 0;
};

class c_cache_file_streamed_sublocation_decompressor;
class c_cache_file_uncompressed_decompressor;
struct s_cache_file_resource_streaming_sublocation_table;
struct s_cache_file_resource_file_location;
struct s_cache_file_tag_resource_runtime_shared_file;
struct s_indirect_cache_file_read_request;
#ifdef HALO3_64BIT
enum { k_streaming_sublocation_decompressor_size = 48, k_uncompressed_decompressor_size = 32 };
#else
enum { k_streaming_sublocation_decompressor_size = 24, k_uncompressed_decompressor_size = 16 };
#endif

// Picks how a resource page is unpacked. A decompressor identifier of -1 is a page stored as it is, a set sign
// bit marks a page whose parts are spread out in memory (the rest is its streaming sublocation table), and any
// other value is one of the packing methods the map file lists.
// vtable 0x3bbd4
class c_cache_file_tag_resource_codec_service
{
public:
    __forceinline c_cache_file_tag_resource_codec_service() :
        m_actual_runtime_decompressor_count(0), m_decompression_scratch_buffer(), m_decompression_buffer_locked(false) {}

    void initialize(c_allocation_base *allocator, c_wrapped_array<const s_tag_persistent_identifier> codec_definitions,
        c_cache_file_decompressor_registry *cache_file_decompressor_registry,
        c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> streaming_sublocation_tables);
    __forceinline void dispose(c_cache_file_tag_resource_runtime_control_allocation *allocator);

    virtual c_cache_file_decompressor *begin_decompression(unsigned long long location_identifier, long decompressor_identifier,
        c_basic_buffer<void> output_buffer);
    virtual void dispose_decompressor(unsigned long long location_identifier, long decompressor_identifier,
        c_cache_file_decompressor *decompressor);

    c_cache_file_decompressor *begin_decompression(long decompressor_identifier, c_basic_buffer<void> output_buffer);
    __forceinline c_cache_file_decompressor *create_decompressor(long decompressor_identifier);
    __forceinline bool decompressor_available(long decompressor_identifier) const;
    __forceinline void destruct_decompressors();

    c_cache_file_decompressor_service *m_actual_runtime_decompressors[127];
    long m_actual_runtime_decompressor_count;
    c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> m_sublocation_tables;
    c_typed_opaque_data<c_cache_file_streamed_sublocation_decompressor, k_streaming_sublocation_decompressor_size, 2>
        m_streaming_sublocation_decompressor;
    c_typed_opaque_data<c_cache_file_uncompressed_decompressor, k_uncompressed_decompressor_size, 2> m_uncompressed_decompressor;
    c_basic_buffer<void> m_decompression_scratch_buffer;
    bool m_decompression_buffer_locked;
};
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, m_actual_runtime_decompressor_count) == 0x200, codec_service_decompressor_count_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, m_sublocation_tables) == 0x204, codec_service_sublocation_tables_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, m_streaming_sublocation_decompressor) == 0x20c, codec_service_sublocation_decompressor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, m_uncompressed_decompressor) == 0x228, codec_service_uncompressed_decompressor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, m_decompression_scratch_buffer) == 0x23c, codec_service_buffer_offset);

// The one page being read and unpacked in the background.
class c_cache_file_async_decompression_task
{
public:
    __forceinline c_cache_file_async_decompression_task() : m_task_id(-1) {}

    __forceinline bool can_queue_task() const { return m_task_id == -1; }
    __forceinline bool task_finished() const
    {
        const volatile long &task_id = m_task_id;
        return task_id != -1 && m_task_done;
    }
    __forceinline void update()
    {
        const volatile long &task_id = m_task_id;
        if (!m_task_done && task_id != -1) {
            long task_done = m_task_done_async.peek();
            if (task_done) {
                m_task_done = 1;
            }
        }
    }
    bool initiate_decompression_task(c_cache_file_tag_resource_codec_service *codec_service, const s_cache_file_tag_resource_runtime_shared_file *shared_file,
        const s_cache_file_resource_file_location *file_location, const s_indirect_cache_file_read_request &read_request,
        c_synchronized_long *out_bytes_read_progress, c_asynchronous_io_marker *task_io_marker);
    void cleanup_decompression_task(c_cache_file_tag_resource_codec_service *codec_service);

    long m_task_id;
    unsigned char m_task_done;
    c_synchronized_long m_task_done_async;
    c_synchronized_long m_task_abort_signal;
    c_asynchronous_io_marker *m_task_io_marker;
    bool m_task_success;
    long m_active_decompressor_identifier;
    c_cache_file_decompressor *m_active_decompressor;
    c_basic_buffer<void> m_active_decompression_buffer;
};

// values of c_cache_file_tag_resource_runtime_manager::m_active_game_mode, c_cache_file_tag_resource_runtime_manager::m_last_game_mode
enum e_game_mode
{
    _game_mode_none = 0,
    _game_mode_campaign,
    _game_mode_multiplayer,
    _game_mode_ui_shell,
    _game_mode_tool,
    k_game_mode_count
};

// Looks after everything a map loads and unloads while it is played: which resources each zone needs, where their
// data lives (this map, a shared map or the map being loaded ahead), the memory they sit in, and reading and unpacking them.
class c_cache_file_tag_resource_runtime_manager :
    public c_tag_resource_runtime_listener,
    public c_tag_resource_runtime_active_set,
    public c_tag_resource_cache_file_prefetch_set,
    public c_tag_resource_page_range_allocator,
    public c_tag_resource_cache_file_reader,
    public c_indirect_cache_file_location_atlas,
    public c_physical_memory_contiguous_region_listener,
    public c_tag_resource_prediction_atom_generator,
    public c_cache_file_resource_stoler
{
public:
    class c_cache_file_tag_resource_datum_handler : public c_tag_resource_cache_file_datum_handler
    {
    public:
        c_basic_buffer<void> get_control_data(long resource_handle, bool is_optional) override;
        c_tag_resource_fixup get_root_address_fixup(long resource_handle) override;
        bool is_streamed(long resource_handle) override;
        long get_resource_definition(long resource_handle) override;
        long get_resource_owner(long resource_handle) override;
        c_wrapped_array<const s_tag_resource_fixup_location> get_control_fixups(long resource_handle) override;
        c_basic_buffer<void> get_interop_buffer(long resource_handle, bool is_optional) override;
        c_wrapped_array<const s_tag_resource_interop_location> get_interop_locations(long resource_handle) override;
        bool any_pageable_data(long resource_handle) override;
        bool any_optional_data(long resource_handle) override;
        long get_pageable_location_handle(long resource_handle) override;
        long get_optional_location_handle(long resource_handle) override;
        unsigned long get_pageable_location_offset(long resource_handle) override;
        unsigned long get_optional_location_offset(long resource_handle) override;
#if !defined(_XBOX) || defined(__clang__)
        bool is_optional(long resource_handle) override { return false; }
#endif

        __forceinline void initialize_for_new_map(tag_header *tags_header, long cache_file_resource_gestalt_index, c_wrapped_array<s_cache_file_resource_runtime_data_new> resource_runtime_data,
            bool cache_streaming_data, c_cache_file_resource_uber_location_table *resource_file_location_table)
        {
            m_tags_header = tags_header;
            m_cache_file_resource_gestalt_index = cache_file_resource_gestalt_index;
            m_resource_runtime_data = resource_runtime_data;
            m_cache_streaming_data = cache_streaming_data;
            m_file_location_table = resource_file_location_table;
        }
        __forceinline void dispose_from_old_map()
        {
            m_cache_streaming_data = false;
            m_resource_runtime_data.set_elements(NULL, 0);
            m_cache_file_resource_gestalt_index = -1;
        }

    private:
        __forceinline const s_cache_file_tag_resource_data *get_entry(long resource_handle) const;
        tag_header *m_tags_header;
        long m_cache_file_resource_gestalt_index;
        c_wrapped_array<s_cache_file_resource_runtime_data_new> m_resource_runtime_data;
        bool m_cache_streaming_data;
        c_cache_file_resource_uber_location_table *m_file_location_table;
    };

    c_cache_file_tag_resource_runtime_manager();

    void initialize_for_new_map(tag_header *tags_header, long game_mode, long cache_file_resource_gestalt_index,
        c_wrapped_array<const s_cache_file_tag_resource_vtable *> global_resource_vtable_table, c_cache_file_decompressor_registry *cache_file_decompressor_registry);
    template <typename t_layout_table_owner>
    __forceinline void initialize_layout_table(const t_layout_table_owner *owner, c_cache_file_decompressor_registry *codec_resolver);
    __forceinline void initialize_external_access();
    __forceinline void bind_file_slots();
    __forceinline c_indirect_cache_file_location_atlas *get_location_atlas()
    {
        return this;
    }
    __forceinline const s_cache_file_resource_gestalt *get_gestalt() const
    {
        return static_cast<const s_cache_file_resource_gestalt *>(m_active_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition);
    }
    __forceinline s_resource_access_cookie *unlock_for_render_access();
    void commit_zone_state();
    __forceinline c_tag_resource_cache_new *get_resource_cache() { return &m_threaded_tag_resource_cache; }
    void pump_io();
    unsigned char resource_stream_async(long resource_handle, unsigned char allowed_to_stream_unconditionally, long offset, long used_size,
        c_basic_buffer<void> stream_destination, c_asynchronous_io_marker *io_marker);

    bool register_resource(long owner, long resource_type, void *resource) override;
    void unregister_resource(long owner, long resource_type, void *resource) override;
#if defined(_XBOX) && !defined(__clang__)
    bool any_resources_active() const override { return true; }
#else
    bool is_loaded() override { return true; }
#endif
    bool is_resource_required(long resource_owner, long resource_handle) const override;
    bool is_resource_deferred(long resource_owner, long resource_handle) const override { return false; }
    bool is_resource_pending(long resource_owner, long resource_handle) const override;

    bool should_prefetch_location(long handle) override;

    bool try_to_grab_restore_range(c_basic_buffer<void> desired_range, c_basic_buffer<void> *out_range) override;
    bool try_to_resize_contiguous_range(c_basic_buffer<void> *in_out_range, unsigned long minimum_new_size, unsigned long desired_new_size, long minimum_free_size) override;
    void shrink_for_buyback(c_basic_buffer<void> *in_out_range, unsigned long new_size) override;
    void reclaim_stolen_memory(c_basic_buffer<void> *in_out_range) override;
    void release_allocation(c_basic_buffer<void> *in_out_range) override;
    void make_range_writeable(c_basic_buffer<void> range) override;
    void make_range_read_only() override;

    void update_io_state() override;
    void spinning_for_blocking_io() override;
    bool request_data(c_indirect_cache_file_bulk_read_iterator *synchronous_read_iterator) override;
    bool request_data_async(const s_indirect_cache_file_read_request *read_request, c_synchronized_long *bytes_read, c_asynchronous_io_marker *out_async_request_done) override;

    bool get_location(unsigned __int64 location_identifier, s_indirect_cache_file_location *out_location) override;

    void initialize_resize_buffer(c_basic_buffer<void>) override {}
    void resize_no_fail(c_basic_buffer<void> old_contiguous_region, c_basic_buffer<void> new_contiguous_region) override;
    void dispose_resize_buffer(c_basic_buffer<void>) override {}

    bool collect_tag_resources(long tag_index, long prediction_atom, c_tag_resource_prediction_atom_collector *resource_cache_predictor) override;

    void *try_to_steal_memory(unsigned long size) override;
    void *steal_memory_shouldnt_fail(unsigned long size) override;
    void return_memory(void *pointer, unsigned long size) override;

    tag_header *m_active_tags_header;
    long m_cache_file_resource_gestalt_index;
    s_cache_file_resource_runtime_active_zone_state m_active_zone_state;
    s_cache_file_resource_runtime_prefetching_state m_prefetching_state;
    bool m_loaded_any_resources;
    bool m_dirty_active_resource_mask;
    bool m_dirty_pending_resource_mask;
    bool m_dirty_prefetch_map_state;
    // Room for the predictor that learns which resources an object needs while the map is played.
    struct s_dynamic_resource_predictor_allocation
    {
        __forceinline s_dynamic_resource_predictor_allocation(c_cache_file_tag_resource_runtime_control_allocation *allocator) :
            m_opaque_storage(), m_live_object(NULL), m_allocator(allocator)
        {
        }
        void destruct_if_alive();

        c_basic_buffer<void> m_opaque_storage;
        c_tag_resource_cache_dynamic_predictor *m_live_object;
        c_cache_file_tag_resource_runtime_control_allocation *m_allocator;
    };
    s_dynamic_resource_predictor_allocation m_dynamic_resource_predictor;
    c_tag_resource_cache_precompiled_predictor m_precomputed_resource_predictor;
    unsigned long m_active_resources_mask[1024];
    unsigned long m_pending_resources_mask[1024];
    unsigned long m_active_resource_owners_mask[625];
    const s_cache_file_tag_resource_vtable *m_vtable_mapping[16];
    c_wrapped_array<s_cache_file_resource_runtime_data_new> m_resource_runtime_data;
    c_cache_file_tag_resource_runtime_buffer m_resource_interop_buffer;
    c_cache_file_tag_resource_datum_handler m_resource_datum_handler;
    c_cache_file_tag_resource_location_handler m_resource_location_handler;
    c_cache_file_tag_resource_runtime_buffer m_resource_storage_range;
    c_basic_buffer<void> m_desired_resource_storage_range;
    c_basic_buffer<void> m_actual_resource_storage_range;
    c_cache_file_tag_resource_runtime_buffer m_stoler_range;
    bool m_actual_storage_range_read_locked;
    c_cache_file_tag_resource_runtime_buffer m_writeable_range;
    c_thread_safeish_tag_resource_cache m_threaded_tag_resource_cache;
    c_cache_file_tag_resource_runtime_control_allocation m_cache_file_resource_allocation;
    c_cache_file_tag_resource_runtime_buffer m_cache_file_resource_allocation_region;
    c_shared_file_datum_index_list m_shared_file_datum_indices;
    s_data_array *m_shared_file_handles;
    c_cache_file_resource_file_location_table m_file_location_table;
    c_cache_file_resource_runtime_location_table m_shared_location_table;
    c_cache_file_resource_runtime_location_table m_prefetch_location_table;
    c_cache_file_resource_uber_location_table m_uber_location_table;
    long m_last_game_mode;
    s_cache_file_resource_prefetch_map_state m_last_ui_prefetch_state;
    s_cache_file_resource_prefetch_map_state m_last_game_prefetch_state;
    c_cache_file_resource_rollover_table m_rollover_table;
    c_cache_file_tag_resource_codec_service m_codec_service;
    c_cache_file_async_decompression_task m_decompression_task;
    c_cache_file_resource_optional_cache_backend m_optional_cache_backend;
    long m_active_game_mode;
    bool m_cache_streaming_data;
    bool m_cache_pages_for_next_map;
};

STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_precomputed_resource_predictor) == 0x270, runtime_external_access_offset);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_cache_precompiled_predictor) == 0x28024, runtime_external_access_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_resources_mask) == 0x28294, runtime_required_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_gestalt_index) == 0x28, runtime_manager_gestalt_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_threaded_tag_resource_cache) == 0x2ad00, runtime_manager_cache_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_runtime_data) == 0x2ac98, runtime_manager_runtime_data_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_interop_buffer) == 0x2aca0, runtime_manager_interop_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_datum_handler) == 0x2aca8, runtime_manager_datum_handler_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_location_handler) == 0x2acc4,
    runtime_manager_window_allocator_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_storage_range) == 0x2accc, runtime_manager_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_allocation) == 0x2b0a0, runtime_manager_listener_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_allocation_region) == 0x2b0b4, runtime_manager_region_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_rollover_table) == 0x2b30c, runtime_manager_relocations_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_codec_service) == 0x8b31c, runtime_manager_page_storage_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_actual_storage_range_read_locked) == 0x2acec, runtime_map_initialized_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_writeable_range) == 0x2acf0, runtime_locked_window_offset);
STATIC_ASSERT(sizeof(s_cache_file_resource_runtime_active_zone_state) == 0x24, runtime_zone_state_size);
STATIC_ASSERT(sizeof(s_cache_file_resource_runtime_prefetching_state) == 0x20c, runtime_zone_names_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_zone_state) == 0x2c, runtime_zone_state_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_prefetching_state) == 0x50, runtime_zone_names_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_loaded_any_resources) == 0x25c, runtime_zone_valid_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_active_resource_mask) == 0x25d,
    runtime_required_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_pending_resource_mask) == 0x25e,
    runtime_active_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_prefetch_map_state) == 0x25f,
    runtime_active_zone_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_allocation.m_allocated_region) == 0x2b0ac,
    runtime_manager_remaining_geometry_buffer_offset);
STATIC_ASSERT(offsetof(s_cache_file_resource_runtime_prefetching_state, active_prefetch) == 4, runtime_zone_names_first_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_last_ui_prefetch_state) == 0x2b104, runtime_manager_first_cursor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_last_game_prefetch_state) == 0x2b208, runtime_manager_second_cursor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_actual_resource_storage_range) == 0x2acdc, runtime_manager_result_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_optional_cache_backend) == 0x8b58c, runtime_manager_file_slots_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_game_mode) == 0x8b618, runtime_manager_game_mode_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_pages_for_next_map) == 0x8b61d, runtime_manager_locked_offset);

#endif
