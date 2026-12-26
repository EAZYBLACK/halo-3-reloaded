// interfacelibxbox/gui_custom_bitmap_widget.obj: from the records 0x1aaf98 0x491eb0 0x491f30 0x491f68 0x492028 0x492078 0x4920c8 0x492118 0x4923b0 0x492410 0x492460 0x492550 0x492608 0x4926a8 0x4927d8 0x4efff8
// @flags /TP /O2
// @address 0x4a9ab8 ?set_map_image@c_gui_custom_bitmap_widget@@QAAXW4e_custom_map_image_type@@W4e_map_id@@_N@Z
// @address 0x509e00 ?unload_rendered_bitmap@c_gui_custom_bitmap_storage_item@@QAAXXZ

#include <stddef.h>
#include "interface/custom_map_image_types.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/custom_map_image_formats.h"
#include "shell/shell.h"
#include "game/game_types.h"
#include "memory/static_arrays.h"
#include <string.h>
#include <ppcintrinsics.h>
#include "multithreading/synchronization.h"
#include "interface/user_interface_memory.h"
#include "tag_files/files.h"
#include "text/font_cache.h"
#include "interface/gui_custom_bitmap_storage.h"
#include "networking/logic/storage/network_storage_cache.h"
#include "cseries/async.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "cseries/async_helpers.h"
#include "multithreading/synchronized_value.h"
#include "networking/logic/storage/network_storage_bitmap_load_task_types.h"
#include "interface/gui_custom_bitmap_storage_manager.h"
#include "bitmaps/bitmap_data.h"
#include "main/levels_globals.h"
#include "main/levels.h"
#include "interface/core_widget_definition.h"
#include "tag_files/file_reference.h"
#include "cseries/async_block.h"
#include "cseries/compiler_intrinsics.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "interface/gui_custom_bitmap_storage_item.h"
#include "cseries/cseries.h"
#include "interface/list_widget_definition.h"
#include "cache/critical_sections_types.h"

union s_gui_custom_bitmap_widget_load_task
{
    s_async_task storage;
    s_load_image_from_buffer_task load;
};

struct s_load_image_from_file_task
{
    long state;
    s_file_reference *file;
    long file_size;
    void *load_buffer;
    unsigned long load_buffer_length;
    long storage_item_index;
    long desired_aspect_ratio;
    c_synchronized_long *cancelled;
    c_synchronized_long *success;
    bool image_source_was_dlc;
};


template<long k_maximum_count> long c_static_string<k_maximum_count>::length() const
{
    const char *string = m_string;
    unsigned long count;
    for (count = 0; count < (unsigned long)k_maximum_count; count++) {
        if (*string++ == '\0')
            break;
    }
    return count;
}
template long c_static_string<256>::length() const;

// @address 0x4a9128 ??0c_gui_custom_bitmap_widget@@QAA@XZ
c_gui_custom_bitmap_widget::c_gui_custom_bitmap_widget() :
    c_gui_bitmap_widget(),
    m_storage_item_index(-1),
    m_async_load_buffer(0),
    m_async_load_buffer_count(0),
    m_async_task_id(-1),
    m_async_task_signal(0),
    m_async_task_cancelled(0),
    m_async_task_success(0)
{
    memset(m_desired_async_file_to_display, 0, sizeof(m_desired_async_file_to_display));
    memset(m_current_async_file_to_display, 0, sizeof(m_current_async_file_to_display));
}

static __forceinline const bitmap_data *gui_custom_bitmap_widget_ready_bitmap(c_gui_custom_bitmap_storage_item *item);

// @address 0x4a9308 ?get_current_bitmap@c_gui_custom_bitmap_widget@@UBAPBUbitmap_data@@XZ
const bitmap_data *c_gui_custom_bitmap_widget::get_current_bitmap() const
{
    c_gui_custom_bitmap_storage_item *item = g_gui_custom_bitmap_storage_manager.get_bitmap(m_storage_item_index);
    if (item != 0)
        return gui_custom_bitmap_widget_ready_bitmap(item);
    return 0;
}

// @address 0x4a9358 ?get_current_buffer@c_gui_custom_bitmap_widget@@QAAJXZ
long c_gui_custom_bitmap_widget::get_current_buffer()
{
    c_gui_custom_bitmap_storage_item *item = g_gui_custom_bitmap_storage_manager.get_bitmap(m_storage_item_index);
    if (item != 0)
        return item->m_bitmap_pixel_buffer;
    return 0;
}

// @address 0x4a93a8 ?get_current_buffer_length@c_gui_custom_bitmap_widget@@QAAJXZ
long c_gui_custom_bitmap_widget::get_current_buffer_length()
{
    c_gui_custom_bitmap_storage_item *item = g_gui_custom_bitmap_storage_manager.get_bitmap(m_storage_item_index);
    if (item != 0)
        return item->m_bitmap_pixel_buffer_length;
    return 0;
}

// @address 0x4a98e8 ?get_dimensions@c_gui_custom_bitmap_widget@@AAA_NPAJ0@Z
// match: 0x4a98e8: __restrict on height keeps li r3,1 ahead of the width/height stores
bool c_gui_custom_bitmap_widget::get_dimensions(long *out_width, long *__restrict out_height)
{
    bool result = false;
    s_runtime_core_widget_definition *bounds = get_core_definition();
    if ((bounds->flags & FLAG(s_list_widget_definition::_submenu_list_bit)) == 0)
    {
        int width_value = (int)(bounds->authored_bounds.x1 - bounds->authored_bounds.x0);
        int height_value = (int)(bounds->authored_bounds.y1 - bounds->authored_bounds.y0);
        if (width_value > 0 && height_value > 0)
        {
            *out_width = width_value;
            *out_height = height_value;
            result = true;
        }
    }
    return result;
}

// @address 0x4a9690 ?should_render@c_gui_custom_bitmap_widget@@UAA_NPA_N@Z
bool c_gui_custom_bitmap_widget::should_render(bool *add_to_render_list)
{
    int state = m_type;
    unsigned char visible = m_visible;
    if (add_to_render_list)
    {
        bool is_loading = state == _gui_text || state == _gui_bitmap || state == _gui_model;
        *add_to_render_list = is_loading;
    }
    return visible && m_async_task_id == -1;
}

// match: 0x4a9830: signed handle preserves the separate invalid-handle check.
static __forceinline void gui_custom_bitmap_widget_add_reference(int handle)
{
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    if (handle != -1)
    {
        s_data_array *array = g_gui_custom_bitmap_storage_manager.m_bitmap_storage_items;
        if ((handle & 0xffff) < array->count)
        {
            c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum *datum =
                (c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum *)(array->data + array->size * (handle & 0xffff));
            if (datum->identifier != 0 && datum->identifier == handle >> 16)
                datum->reference_count = datum->reference_count + 1;
        }
    }
    internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
}

// @address 0x4a9210 ?dispose@c_gui_custom_bitmap_widget@@UAAXXZ
void c_gui_custom_bitmap_widget::dispose()
{
    c_gui_widget::dispose();
    reset();
}

// @address 0x4a9248 ?reset@c_gui_custom_bitmap_widget@@AAAXXZ
void c_gui_custom_bitmap_widget::reset()
{
    if (m_async_task_id != -1)
    {
        m_async_task_cancelled.set(1);
        internal_async_yield_until_done(&m_async_task_signal, simple_yield_function, true, false, 0, 0);
        m_async_task_id = -1;
    }
    if (m_storage_item_index != -1)
    {
        g_gui_custom_bitmap_storage_manager.release_bitmap(m_storage_item_index);
        m_storage_item_index = -1;
    }
    if (m_async_load_buffer)
    {
        user_interface_free(m_async_load_buffer);
        m_async_load_buffer = 0;
    }
}

// @address 0x4a9740 gui_custom_bitmap_widget_load_from_buffer
extern "C" unsigned char gui_custom_bitmap_widget_load_from_buffer(
    c_gui_custom_bitmap_widget *widget, bool use_compressed_format, const char *buffer, long buffer_length, long aspect_ratio)
{
    bool success = false;
    widget->reset();
    long width;
    long height;
    if (widget->get_dimensions(&width, &height))
    {
        widget->m_storage_item_index =
            g_gui_custom_bitmap_storage_manager.allocate_bitmap(
                width, height, use_compressed_format);
        if (widget->m_storage_item_index != -1)
        {
            s_gui_custom_bitmap_widget_load_task task;
            task.load.buffer = buffer;
            task.load.buffer_length = buffer_length;
            task.load.storage_item_index = widget->m_storage_item_index;
            task.load.desired_aspect_ratio = aspect_ratio;
            task.load.success = &widget->m_async_task_success;
            widget->m_async_task_success.set(0);
            widget->m_async_task_id = async_task_add_ex(_async_priority_important_non_blocking, &task.storage, _async_category_online_files,
                reinterpret_cast<e_async_completion (*)(s_async_task *)>(load_image_from_buffer_callback), &widget->m_async_task_signal, true);
            success = widget->m_async_task_id != -1;
        }
    }
    if (!success)
        widget->reset();
    return success;
}

// @address 0x4a9830 ?acquire_from_custom_bitmap@c_gui_custom_bitmap_widget@@QAAHPAU1@@Z
int c_gui_custom_bitmap_widget::acquire_from_custom_bitmap(c_gui_custom_bitmap_widget *bitmap_from)
{
    reset();
    unsigned long handle = bitmap_from->m_storage_item_index;
    if (handle != 0xffffffff)
    {
        m_storage_item_index = handle;
        gui_custom_bitmap_widget_add_reference((int)handle);
    }
    return 0;
}

// @rdata 0x8203e8bc..0x8203e8c4
// @address 0x3e8bc k_custom_map_image_filename_format
extern "C" {
const char k_custom_map_image_filename_format[8] = "%s.blf";
}
// @rdata-end

// @address 0x4a9988 gui_custom_bitmap_widget_get_map_filename
extern "C" bool gui_custom_bitmap_widget_get_map_filename(
    e_custom_map_image_type type, int map_id, c_static_string<256> *path)
{
    bool result = false;
    if (map_id != -1)
    {
        s_level_datum definition;
        c_static_string<256> name;
        name.m_string[0] = '\0';
        if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &definition) ||
            levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &definition))
        {
            strncpy(name.m_string, definition.image_file_base, sizeof(name.m_string));
            name.m_string[sizeof(name.m_string) - 1] = '\0';
        }
        if (name.length() > 0)
        {
            switch (type)
            {
            case _custom_map_image_type_normal:
                path->print(k_custom_map_image_filename_format, name.m_string);
                break;
            case _custom_map_image_type_small:
                path->print("%s_sm.blf", name.m_string);
                break;
            case _custom_map_image_type_variant:
                path->print("%s_variant.blf", name.m_string);
                break;
            case _custom_map_image_type_film:
                path->print("%s_film.blf", name.m_string);
                break;
            case _custom_map_image_type_film_clip:
                path->print("%s_clip.blf", name.m_string);
                break;
            }
            result = path->length() > 0;
        }
    }
    return result;
}

void c_gui_custom_bitmap_widget::set_map_image(e_custom_map_image_type type, e_map_id map_id, bool loading)
{
    bool loaded = false;
    c_static_string<256> path;
    path.m_string[0] = '\0';
    if (gui_custom_bitmap_widget_get_map_filename(type, map_id, &path))
    {
        strncpy(m_desired_async_file_to_display, path.m_string, sizeof(m_desired_async_file_to_display));
        loaded = true;
        m_use_compressed_format = loading;
        m_desired_aspect_ratio = _custom_bitmap_desired_aspect_ratio_stretch_to_fit;
    }
    if (!loaded)
        memset(m_desired_async_file_to_display, 0, sizeof(m_desired_async_file_to_display));
}

void c_gui_custom_bitmap_storage_item::unload_rendered_bitmap()
{
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    if (m_hardware_format_bitmap.valid())
    {
        c_rasterizer_texture_ref::release(m_hardware_format_bitmap);
        m_bitmap_data.internal_hardware_format = m_hardware_format_bitmap.get_datum_ref();
    }
    m_bitmap_ready = false;
    internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
}

static __forceinline const bitmap_data *gui_custom_bitmap_widget_ready_bitmap(c_gui_custom_bitmap_storage_item *item)
{
    if (item->m_bitmap_ready)
        return &item->m_bitmap_data;
    return 0;
}

// @address 0x4a96f0 ?assemble_render_data@c_gui_custom_bitmap_widget@@UAAXPAUs_gui_widget_render_data@@PBTrectangle2d@@W4e_controller_index@@_N33@Z
void c_gui_custom_bitmap_widget::assemble_render_data(s_gui_widget_render_data *render_data, const rectangle2d *window_bounds,
    e_controller_index local_controller_index, bool apply_translation, bool apply_scale, bool apply_rotation)
{
    c_gui_bitmap_widget::assemble_render_data(render_data, window_bounds, local_controller_index, apply_translation, apply_scale, apply_rotation);
    render_data->flags |= FLAG(s_gui_widget_render_data::_render_as_custom_storage_bitmap_bit);
    static_cast<s_gui_bitmap_widget_render_data *>(render_data)->custom_storage_index = m_storage_item_index;
}

// @address 0x4a93f8 ?update@c_gui_custom_bitmap_widget@@UAAXK@Z
void c_gui_custom_bitmap_widget::update(unsigned long current_milliseconds)
{
    c_gui_widget::update(current_milliseconds);
    if (m_async_task_id == -1)
    {
        if (strncmp(m_desired_async_file_to_display, m_current_async_file_to_display, sizeof(m_desired_async_file_to_display)) != 0)
        {
            reset();
            strncpy(m_current_async_file_to_display, m_desired_async_file_to_display, sizeof(m_current_async_file_to_display));
            if (m_current_async_file_to_display[0] != '\0')
            {
                long width;
                long height;
                if (get_dimensions(&width, &height))
                {
                    bool started = false;
                    m_storage_item_index =
                        g_gui_custom_bitmap_storage_manager.allocate_bitmap(
                            width, height, m_use_compressed_format);
                    if (m_storage_item_index != -1)
                    {
                        m_async_load_buffer = user_interface_malloc_tracked(0xc000, 0, 0);
                        if (m_async_load_buffer)
                        {
                            union
                            {
                                s_async_task storage;
                                s_load_image_from_file_task file_load;
                            } task;
                            task.file_load.state = 0;
                            task.file_load.file = &m_async_file;
                            file_reference_create_from_path(&m_async_file, m_current_async_file_to_display, false);
                            task.file_load.file_size = 0;
                            task.file_load.storage_item_index = m_storage_item_index;
                            task.file_load.load_buffer_length = 0xc000;
                            task.file_load.load_buffer = m_async_load_buffer;
                            task.file_load.cancelled = &m_async_task_cancelled;
                            task.file_load.success = &m_async_task_success;
                            __lwsync();
                            _InterlockedExchange(&task.file_load.success->value, 0);
                            task.file_load.desired_aspect_ratio = m_desired_aspect_ratio;
                            task.file_load.image_source_was_dlc = false;
                            m_async_task_cancelled.set(0);
                            m_async_task_id = async_task_add_ex(_async_priority_important_non_blocking, &task.storage, _async_category_online_files,
                                reinterpret_cast<e_async_completion (*)(s_async_task *)>(load_image_from_blf_file_callback), &m_async_task_signal, true);
                            started = m_async_task_id != -1;
                        }
                    }
                    else
                    {
                        m_current_async_file_to_display[0] = '\0';
                    }
                    if (!started)
                    {
                        unsigned int handle = m_storage_item_index;
                        if (handle != -1)
                        {
                            internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
                            // match: 0x4a93f8: the int copy keeps the second invalid-handle compare.
                            int storage_handle = (int)handle;
                            if (storage_handle != -1)
                            {
                                s_data_array *array = g_gui_custom_bitmap_storage_manager.m_bitmap_storage_items;
                                if ((storage_handle & 0xffff) < array->count)
                                {
                                    c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum *datum =
                                        (c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum *)(array->data + array->size * (storage_handle & 0xffff));
                                    if (datum->identifier != 0 && datum->identifier == storage_handle >> 16)
                                        datum->storage_item.unload_rendered_bitmap();
                                }
                            }
                            internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
                            m_storage_item_index = -1;
                        }
                        reset();
                    }
                }
            }
        }
    }
    else if (m_async_task_signal.peek())
    {
        if (m_async_task_success.peek())
        {
            if (m_async_load_buffer)
            {
                user_interface_free(m_async_load_buffer);
                m_async_load_buffer = 0;
                m_async_load_buffer_count = 0;
                start_animation_at_time(_custom_animation0, 0xffffffff, true);
            }
        }
        else
        {
            reset();
        }
        m_async_task_id = -1;
    }
}

