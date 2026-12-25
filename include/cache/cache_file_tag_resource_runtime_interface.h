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

class c_cache_file_tag_resource_runtime_listener_storage : public c_allocation_base
{
public:
    __forceinline c_cache_file_tag_resource_runtime_listener_storage() {}

    // 0x1aefe0: takes an aligned block off the top of the descending m_second cursor
    virtual void *allocate(unsigned int size, const char *name);
    virtual void deallocate(void *allocation) {}

    __forceinline void reset();
    __forceinline void initialize(c_basic_buffer<void> buffer);

    // m_first keeps the original allocation; m_second is the descending cursor and its used size.
    c_cache_file_tag_resource_runtime_buffer m_first;
    c_cache_file_tag_resource_runtime_buffer m_second;
};

struct tag_header;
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
    virtual void initialize(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *user_memory_configurations);
    virtual void dispose();
    virtual void *try_to_allocate(long slot_index, long load_mode, long token, c_optional_cache_user_callback *listener);
    void *try_to_steal_memory(int slot_index, int load_mode, int token, c_optional_cache_user_callback *listener);
    void try_to_steal_memory_blocking(int slot_index);
    virtual void deallocate(long slot_index, void *resource);
    bool m_active;
    c_tag_resource_cache_stoler m_cache_stoler;
    unsigned int m_pending_free_users[1];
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



class c_cache_file_tag_resource_runtime_manager_storage;
class c_cache_file_resource_stoler
{
public:
    virtual void *try_to_steal_memory(unsigned long size) = 0;
    virtual void *allocate(unsigned long size) = 0;
    virtual void reclaim_stolen_memory(int unused, long size) = 0;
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
struct s_cache_file_runtime_definition;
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
        c_cache_file_decompressor_registry *decompressor_registry,
        c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> streaming_sublocation_tables);
    __forceinline void dispose_from_old_map(c_cache_file_tag_resource_runtime_listener_storage *allocator);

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
    bool initiate_decompression_task(c_cache_file_tag_resource_codec_service *codec_service, const s_cache_file_runtime_definition *shared_file,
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

// The legacy interface view has a four-byte vptr and four-byte member packing.
#ifndef HALO3_64BIT
#pragma pack(push, 4)
#endif
class c_cache_file_tag_resource_runtime_manager :
    public c_tag_resource_runtime_listener,
    public c_tag_resource_runtime_active_set,
    public c_tag_resource_cache_file_prefetch_set,
    public c_tag_resource_page_range_allocator
{
public:
    class c_cache_file_tag_resource_datum_handler : public c_tag_resource_cache_file_datum_handler
    {
    public:
        c_basic_buffer<void> get_control_data(long resource_handle, bool page) override;
        c_tag_resource_fixup get_root_address_fixup(long resource_handle) override;
        bool is_streamed(long resource_handle) override;
        long get_resource_definition(long resource_handle) override;
        long get_resource_owner(long resource_handle) override;
        c_wrapped_array<const s_tag_resource_fixup_location> get_control_fixups(long resource_handle) override;
        c_basic_buffer<void> get_interop_buffer(long resource_handle, bool optional) override;
        c_wrapped_array<const s_tag_resource_interop_location> get_interop_locations(long resource_handle) override;
        bool any_pageable_data(long resource_handle) override;
        bool any_optional_data(long resource_handle) override;
        long get_required_page_index(long resource_handle) override;
        long get_optional_page_index(long resource_handle) override;
        unsigned long get_pageable_offset(long resource_handle) override;
        unsigned long get_optional_offset(long resource_handle) override;
#if !defined(_XBOX) || defined(__clang__)
        bool is_optional(long resource_handle) override { return false; }
#endif

        __forceinline void initialize_for_new_map(tag_header *header, long zone_tag_index, c_wrapped_array<s_cache_file_resource_runtime_data_new> runtime_data,
            bool streaming, c_cache_file_resource_uber_location_table *element_set)
        {
            m_tags_header = header;
            m_cache_file_resource_gestalt_index = zone_tag_index;
            m_resource_runtime_data = runtime_data;
            m_cache_streaming_data = streaming;
            m_file_location_table = element_set;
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

    void initialize_for_new_map(tag_header *header, long game_mode, long gestalt_index,
        c_wrapped_array<const s_cache_file_tag_resource_vtable *> vtables, c_cache_file_decompressor_registry *resolver);
    __forceinline s_resource_access_cookie *unlock_for_render_access();
    void commit_active_zones();
    __forceinline c_tag_resource_cache_new *get_resource_cache() { return &m_threaded_tag_resource_cache.m_geometry_storage; }
    void *m_runtime_interfaces[5];
    tag_header *m_active_tags_header;
    long m_cache_file_resource_gestalt_index;
    s_cache_file_resource_runtime_active_zone_state m_active_zone_state;
    s_cache_file_tag_resource_zone_names m_zone_names;
    bool m_loaded_any_resources;
    bool m_dirty_active_resource_mask;
    bool m_dirty_pending_resource_mask;
    bool m_dirty_prefetch_map_state;
    s_cache_file_tag_resource_buffer m_dynamic_resource_predictor;
    c_tag_resource_cache_precompiled_predictor m_precomputed_resource_predictor;
    unsigned long m_required_resource_flags[1024];
    unsigned char m_active_resource_flags[4096];
    unsigned long m_active_tag_flags[625];
    const s_cache_file_tag_resource_vtable *m_vtable_mapping[16];
    c_wrapped_array<s_cache_file_resource_runtime_data_new> m_resource_runtime_data;
    c_basic_buffer<void> m_resource_interop_buffer;
    c_cache_file_tag_resource_datum_handler m_resource_datum_handler;
    c_cache_file_tag_resource_location_handler m_resource_location_handler;
    c_basic_buffer<void> m_resource_storage_range;
    union {
        struct {
            c_basic_buffer<void> m_requested_buffer;
            c_basic_buffer<void> m_result_buffer;
        };
        struct {
            s_cache_file_tag_resource_window m_requested_window;
            s_cache_file_tag_resource_window m_result_window;
        };
    };
    c_basic_buffer<void> m_window;
    bool m_map_initialized;
    c_cache_file_tag_resource_runtime_buffer m_locked_window;
    struct __declspec(align(32)) {
        union {
            struct {
                c_tag_resource_cache_new m_cache;
                __declspec(align(32)) c_tag_resource_thread_access m_render_access;
            };
            struct { s_geometry_storage_member m_geometry_storage; };
        };
    } m_threaded_tag_resource_cache;
    c_cache_file_tag_resource_runtime_listener_storage m_listener_storage;
    c_basic_buffer<void> m_cache_file_resource_allocation_region;
    s_cache_file_runtime_handle_stack m_shared_file_datum_indices;
    s_data_array *m_shared_file_handles;
    c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> m_file_location_table;
    c_wrapped_array<const long> m_shared_pages;
    c_wrapped_array<const long> m_shared_requests;
    s_data_array *m_runtime_locations;
    s_data_array *m_pending_locations;
    c_cache_file_resource_uber_location_table m_uber_location_table;
    long m_last_game_mode;
    s_cache_file_resource_prefetch_map_state m_last_ui_prefetch_state;
    s_cache_file_resource_prefetch_map_state m_last_game_prefetch_state;
    c_cache_file_resource_rollover_table m_rollover_table;
    c_cache_file_tag_resource_codec_service m_codec_service;
    c_cache_file_async_decompression_task m_decompression_task;
    c_cache_file_resource_optional_cache_backend m_file_slots;
    long m_active_game_mode;
    bool m_cache_streaming_data;
    bool m_cache_pages_for_next_map;
};

#ifndef HALO3_64BIT
#pragma pack(pop)
#endif
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_precomputed_resource_predictor) == 0x270, runtime_external_access_offset);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_cache_precompiled_predictor) == 0x28024, runtime_external_access_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_required_resource_flags) == 0x28294, runtime_required_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_gestalt_index) == 0x28, runtime_manager_gestalt_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_threaded_tag_resource_cache.m_cache) == 0x2ad00, runtime_manager_cache_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_runtime_data) == 0x2ac98, runtime_manager_runtime_data_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_interop_buffer) == 0x2aca0, runtime_manager_interop_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_datum_handler) == 0x2aca8, runtime_manager_datum_handler_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_location_handler) == 0x2acc4,
    runtime_manager_window_allocator_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_resource_storage_range) == 0x2accc, runtime_manager_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_threaded_tag_resource_cache.m_render_access) == 0x2b020, runtime_manager_render_access_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_listener_storage) == 0x2b0a0, runtime_manager_listener_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_allocation_region) == 0x2b0b4, runtime_manager_region_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_rollover_table) == 0x2b30c, runtime_manager_relocations_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_codec_service) == 0x8b31c, runtime_manager_page_storage_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_map_initialized) == 0x2acec, runtime_map_initialized_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_locked_window) == 0x2acf0, runtime_locked_window_offset);
STATIC_ASSERT(sizeof(s_cache_file_resource_runtime_active_zone_state) == 0x24, runtime_zone_state_size);
STATIC_ASSERT(sizeof(s_cache_file_tag_resource_zone_names) == 0x20c, runtime_zone_names_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_zone_state) == 0x2c, runtime_zone_state_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_zone_names) == 0x50, runtime_zone_names_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_loaded_any_resources) == 0x25c, runtime_zone_valid_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_active_resource_mask) == 0x25d,
    runtime_required_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_pending_resource_mask) == 0x25e,
    runtime_active_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_prefetch_map_state) == 0x25f,
    runtime_active_zone_changed_offset);
STATIC_ASSERT_ABI32(
    offsetof(c_cache_file_tag_resource_runtime_manager, m_threaded_tag_resource_cache.m_geometry_storage) == 0x2ad00, runtime_manager_geometry_storage_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_listener_storage.m_second) == 0x2b0ac,
    runtime_manager_remaining_geometry_buffer_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_zone_names, m_first) == 4, runtime_zone_names_first_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_last_ui_prefetch_state) == 0x2b104, runtime_manager_first_cursor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_last_game_prefetch_state) == 0x2b208, runtime_manager_second_cursor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_result_buffer) == 0x2acdc, runtime_manager_result_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_file_slots) == 0x8b58c, runtime_manager_file_slots_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_game_mode) == 0x8b618, runtime_manager_game_mode_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_pages_for_next_map) == 0x8b61d, runtime_manager_locked_offset);



#endif
