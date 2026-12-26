// interfacelibxbox/gui_custom_bitmap_storage.obj: from the records 0x19ec48 0x21b940 0x221b68 0x221d70 0x221ec0 0x222c78 0x4a6450 0x4a65e0 0x4a6678
// @flags /TP /O2 /Oc /noGL
#include "memory/data_types.h"
#include "interface/gui_custom_bitmap_storage_dependencies.h"
#include <string.h>
#include <stddef.h>
#include "cseries/placement_new.h"
#include "multithreading/synchronization.h"
#include "interface/user_interface_memory.h"
#include "cseries/async.h"
#include "saved_games/game_state_procs.h"
#include "text/font_cache.h"
#include "main/main.h"
#include "cache/cache_file_bulk_reader.h"
#include "interface/gui_custom_bitmap_storage.h"
#include "memory/data.h"
#include "cseries/async_helpers.h"
#include "cseries/async_queue.h"
#include "networking/tools/network_blf.h"
#include "interface/gui_custom_bitmap_storage_manager.h"
#include "cseries/cseries.h"
#include "interface/gui_custom_bitmap_storage_item.h"
#include "networking/online/online_cached_user.h"
#include "interface/gui_custom_bitmap_storage_queue.h"
#include <ppcintrinsics.h>
#include "multithreading/synchronized_value.h"
#include "cseries/async_globals.h"
#include "multithreading/synchronization_types.h"
#include "memory/basic_buffer.h"
#include "memory/lruv_cache_internal.h"
#include "cseries/byte_swapping.h"
#include "networking/tools/blf_authentication_types.h"
#include "cache/cache_file_codec_work.h"
#include "cache/critical_sections_types.h"

struct s_gui_custom_bitmap_storage_callback_task
{
    long (*callback)(long, long);
#ifdef HALO3_64BIT
    char data[500];
#else
    char data[282];
#endif
    short data_size;
};

struct s_custom_bitmap_chunk
{
    long size;
    char data[1];
};

static c_screenshots_handler *g_screenshots_handler;

static __forceinline s_network_http_request_hash hash_or_empty(const s_network_http_request_hash *&hash)
{
    s_network_http_request_hash empty_hash;
    if (!hash)
    {
        memset(&empty_hash, 0, sizeof(empty_hash));
        hash = &empty_hash;
    }
    return *hash;
}

__forceinline s_async_decompress_file_section_task::s_async_decompress_file_section_task(
    c_basic_buffer<void> uncompressed_output_buffer, void *file_handle, unsigned long offset,
    unsigned long size, const s_network_http_request_hash *&verify_decompression_hash, bool valid_hash,
    c_basic_buffer<void> decompression_scratch_buffer, c_cache_file_decompressor *decompressor, bool *out_decompression_success,
    c_synchronized_long *in_abort_signal, c_synchronized_long *out_bytes_read) :
    uncompressed_output_buffer(uncompressed_output_buffer), verify_decompression_hash(hash_or_empty(verify_decompression_hash)),
    abort_signal(in_abort_signal), out_bytes_read(out_bytes_read), out_decompression_success(out_decompression_success),
    valid_hash(valid_hash), initialized_decompression(false), async_task_read_stream(file_handle, offset, size),
    decompression_job(size, decompression_scratch_buffer, decompressor, valid_hash)
{
}

// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z
// @address 0x947d0 ?internal_critical_section_leave@@YAXJ@Z
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z

// @address 0xbac50 ?datum_new@@YAJPAUs_data_array@@@Z
// @address 0x509640 ?initialize@c_gui_custom_bitmap_storage_item@@QAA_NJJ_N@Z

#ifdef HALO3_64BIT
static_assert(offsetof(c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum, storage_item) == 0xc,
    "the storage item must start at byte 12 of the UI's 148-byte datum");
#endif

// @address 0x4bdd30 ?allocate_bitmap@c_gui_custom_bitmap_storage_manager@@QAAJJJ_N@Z
long c_gui_custom_bitmap_storage_manager::allocate_bitmap(long width, long height, bool use_compressed_format)
{
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    unsigned long index = datum_new(m_bitmap_storage_items);
    if (index != 0xffffffff)
    {
#ifdef HALO3_64BIT
        s_bitmap_storage_handle_datum *slot = (s_bitmap_storage_handle_datum *)(
            m_bitmap_storage_items->data + (index & 0xffff) * m_bitmap_storage_items->size);
#else
        s_bitmap_storage_handle_datum *slot = (s_bitmap_storage_handle_datum *)((m_bitmap_storage_items)->data + (index & 0xffff) * 0x94);
#endif
        slot->reference_count = 1;
        c_gui_custom_bitmap_storage_item *item = &slot->storage_item;
        if (!item->initialize(width, height, use_compressed_format))
        {
            release_bitmap(index);
            index = 0xffffffff;
        }
    }
    internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
    return index;
}

// @address 0x4bdec0 ?release_bitmap@c_gui_custom_bitmap_storage_manager@@QAAXK@Z
void c_gui_custom_bitmap_storage_manager::release_bitmap(unsigned long bitmap_storage_index)
{
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    s_data_array *array = m_bitmap_storage_items;
    if (bitmap_storage_index != 0xffffffff && (long)(bitmap_storage_index & 0xffff) < array->count) {
        s_bitmap_storage_handle_datum *slot = (s_bitmap_storage_handle_datum *)(array->data + array->size * (bitmap_storage_index & 0xffff));
        if (slot->identifier != 0 && (int)slot->identifier == (int)bitmap_storage_index >> 16)
            slot->reference_count = slot->reference_count - 1;
    }
    internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
}

// @address 0x4bdf58 ?get_bitmap@c_gui_custom_bitmap_storage_manager@@QAAPAVc_gui_custom_bitmap_storage_item@@K@Z
c_gui_custom_bitmap_storage_item *c_gui_custom_bitmap_storage_manager::get_bitmap(unsigned long bitmap_storage_index)
{
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    s_data_array *array = m_bitmap_storage_items;
    c_gui_custom_bitmap_storage_item *result = 0;
    if (bitmap_storage_index != 0xffffffff && (long)(bitmap_storage_index & 0xffff) < array->count) {
        s_bitmap_storage_handle_datum *slot = (s_bitmap_storage_handle_datum *)(array->data + array->size * (bitmap_storage_index & 0xffff));
        if (slot->identifier != 0 &&
            (int)slot->identifier == (int)bitmap_storage_index >> 16 &&
            slot->reference_count > 0 &&
            slot->state == _bitmap_storage_state_ready)
        {
            result = &slot->storage_item;
        }
    }
    internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
    return result;
}

// @address 0x2328b8 screenshots_handler_acquire
extern "C" c_screenshots_handler *screenshots_handler_acquire(long controller_index)
{
    c_screenshots_handler * result = 0;
    if (online_cached_user_can_use_file_share(controller_index))
    {
        result = g_screenshots_handler;
        if (!result)
        {
            result = new (user_interface_malloc_tracked(sizeof(c_screenshots_handler), 0, 0)) c_screenshots_handler;
            if (result)
            {
                g_screenshots_handler = result;
                volatile c_screenshots_handler *queue = result;
                queue->m_saved_screenshot_count = 0;
                queue->m_screenshots_handler_task = _screenshots_handler_task_none;
                queue->m_screenshot_async_task = -1;
                queue->m_task_success.value = 0;
                queue->m_task_done.value = 1;
                queue->m_controller_index = controller_index;
                queue->m_enumeration_complete = false;
                queue->m_screenshot_load_content_item_index = -1;
                queue->m_reference_count++;
            }
        }
        else if (result->m_controller_index == controller_index)
        {
            result->m_reference_count++;
        }
    }
    return result;
}

static __forceinline s_async_queue_element *gui_custom_bitmap_storage_free_list_get_and_remove(bool block)
{
    s_async_queue_element *element = 0;
    while (!element)
    {
        internal_mutex_take(k_mutex_async_free_list);
        if (async_globals.free_list)
        {
            element = async_globals.free_list;
            async_globals.free_list = async_globals.free_list->next;
        }
        if (element)
            element->next = 0;
        _InterlockedDecrement(&g_synch_globals.mutex[k_mutex_async_free_list].lock_count.value);
        ReleaseMutex(g_synch_globals.mutex[k_mutex_async_free_list].handle);
        if (!element)
        {
            if (!block)
                break;
            main_loop_pregame();
            SwitchToThread();
        }
    }
    return element;
}

// @address 0x1aebb8 ?async_task_add_ex@@YAJW4e_async_priority@@PAUs_async_task@@W4e_async_category@@P6A?AW4e_async_completion@@1@ZPAVc_synchronized_long@@_N@Z
long async_task_add_ex(e_async_priority priority, s_async_task *task, e_async_category category,
    e_async_completion (*work_callback)(s_async_task *), c_synchronized_long *done, bool block_if_task_list_is_full)
{
    async_globals.cached_tasks_in_queue++;
    done->set(0);

    long task_id = NONE;
    s_async_queue_element *element = gui_custom_bitmap_storage_free_list_get_and_remove(block_if_task_list_is_full);
    if (element)
    {
        memcpy(&element->work, task, sizeof(s_async_task));
        element->done = done;
        element->priority = priority;
        element->callback = work_callback;
        element->category = category;
        task_id = work_list_add(element);
    }
    return task_id;
}


// match: 0x22c488: keeps memcpy out-of-line (bl + EXTRN memcpy:PROC); removal inlines the 280B copy and flips li/addi order
#pragma function(memcpy)

// @address 0x22c488 async_decompress_file_section
extern "C" long async_decompress_file_section(e_async_priority priority, void *file_handle, unsigned long offset, unsigned long size,
    const s_network_http_request_hash *verify_decompression_hash, c_basic_buffer<void> decompression_scratch_buffer,
    c_cache_file_decompressor *decompressor, c_basic_buffer<void> uncompressed_output_buffer, bool *out_decompression_success,
    c_synchronized_long *in_abort_signal, c_synchronized_long *out_bytes_read, c_synchronized_long *out_done)
{
    bool valid_hash = verify_decompression_hash != 0;
    s_async_decompress_file_section_task task(uncompressed_output_buffer, file_handle, offset, size, verify_decompression_hash, valid_hash,
        decompression_scratch_buffer, decompressor, out_decompression_success, in_abort_signal, out_bytes_read);

    s_gui_custom_bitmap_storage_callback_task callback_task;
    memset(&callback_task, 0, sizeof(callback_task));
    callback_task.callback = (long (*)(long, long))async_decompress_file_section_callback;
    memcpy(callback_task.data, &task, sizeof(task));
    callback_task.data_size = sizeof(task);
    return async_task_add_ex(priority, (s_async_task *)&callback_task, _async_category_none, async_simple_callback_task_callback, out_done, true);
}

// @address 0x233820 screenshots_handler_build_image
extern "C" bool screenshots_handler_build_image(
    c_screenshots_handler *manager, c_gui_custom_bitmap_widget *image, bool use_compressed_destination, long desired_aspect_ratio)
{
    bool success = false;
    if (image && manager->m_loaded_screenshot_valid)
    {
        if (manager->m_loaded_screenshot_index >= 0 && manager->m_loaded_screenshot_index < NUMBEROF(manager->m_saved_screenshots))
        {
            long chunk_size = 0;
            const s_custom_bitmap_chunk *chunk = (const s_custom_bitmap_chunk *)network_blf_buffer_reader_find_chunk(
                (const char *)manager->m_screenshot_load_buffer, manager->m_screenshot_load_buffer_length, 'scnd', 1, _blf_file_authentication_type_none, (unsigned long *)&chunk_size);
#if !defined(_XBOX) || defined(__clang__)
            // File-share screenshots may still be big-endian. Locally saved and imported images are native.
            long chunk_data_size = chunk && chunk_size > 4 ? chunk->size : 0;
            if (chunk_size > 4 && chunk_size - 4 != chunk_data_size)
                chunk_data_size = (long)byte_swap_long((unsigned long)chunk_data_size);
            if (chunk && chunk_size > 4 && chunk_size - 4 == chunk_data_size &&
                gui_custom_bitmap_widget_load_from_buffer(image, use_compressed_destination, chunk->data, chunk_data_size, desired_aspect_ratio))
#else
            if (chunk && chunk_size - 4 == chunk->size &&
                gui_custom_bitmap_widget_load_from_buffer(image, use_compressed_destination, chunk->data, chunk->size, desired_aspect_ratio))
#endif
                success = true;
            if (!success)
            {
                manager->m_saved_screenshots[manager->m_loaded_screenshot_index].set_corrupt(true);
                manager->m_loaded_screenshot_valid = false;
            }
        }
    }
    return success;
}

// @address 0x94f90 ?simple_yield_function@@YA_NPAVc_synchronized_long@@@Z
// @address 0x232a08 screenshots_handler_release
extern "C" void screenshots_handler_release(void)
{
    if (--g_screenshots_handler->m_reference_count == 0)
    {
        c_screenshots_handler *manager = g_screenshots_handler;
        if (manager->m_screenshot_async_task != NONE)
        {
            internal_async_yield_until_done(&manager->m_task_done, simple_yield_function, 1, 0, 0, 0);
            manager->m_screenshot_async_task = NONE;
        }
        if (manager->m_screenshot_load_buffer)
        {
            _optional_cache_free(_optional_cache_user_screenshots, manager->m_screenshot_load_buffer);
            manager->m_screenshot_load_buffer = 0;
            manager->m_initialized = false;
        }
        user_interface_free(g_screenshots_handler);
        g_screenshots_handler = 0;
    }
}

// @address 0x2326b0 screenshots_handler_terminate_with_extreme_prejudice
extern "C" void screenshots_handler_terminate_with_extreme_prejudice(void)
{
    c_screenshots_handler *manager = g_screenshots_handler;
    internal_async_yield_until_done(&manager->m_task_done, simple_yield_function, 1, 0, 0, 0);
    screenshots_handler_end_screenshot_load(manager);
    manager->m_loaded_screenshot_index = manager->m_screenshot_load_index;
    manager->m_loaded_screenshot_valid = false;
    if (manager->m_screenshot_load_buffer)
    {
        _optional_cache_free(_optional_cache_user_screenshots, manager->m_screenshot_load_buffer);
        manager->m_screenshot_load_buffer = 0;
    }
    screenshots_handler_reset_screenshot_enumeration(manager);
    manager->m_initialized = false;
}
