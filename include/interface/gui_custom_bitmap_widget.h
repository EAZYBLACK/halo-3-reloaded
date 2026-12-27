#ifndef INTERFACE_GUI_CUSTOM_BITMAP_WIDGET_H
#define INTERFACE_GUI_CUSTOM_BITMAP_WIDGET_H

#include "interface/c_gui_bitmap_widget.h"
#include "interface/custom_map_image_types.h"
#include "game/game_types.h"
#include "multithreading/synchronized_value.h"
#include "tag_files/file_reference.h"
#include <stddef.h>

struct c_gui_custom_bitmap_widget;
struct c_gui_start_menu_hq_screenshots;
class c_gui_list_item_widget;

extern "C" unsigned char gui_custom_bitmap_widget_load_from_buffer(c_gui_custom_bitmap_widget *self,
    bool use_compressed_format, const char *buffer, long buffer_length, long aspect_ratio);
extern "C" void gui_start_menu_hq_screenshots_transfer_big_preview_image(c_gui_start_menu_hq_screenshots *screen,
    c_gui_list_widget *screenshots_list, c_gui_custom_bitmap_widget *big_preview_image);
extern "C" void gui_start_menu_hq_screenshots_clear_preview_image(c_gui_start_menu_hq_screenshots *screen, c_gui_list_item_widget *list_item);

// values of c_gui_custom_bitmap_widget::m_desired_aspect_ratio
enum e_custom_bitmap_desired_aspect_ratio
{
    _custom_bitmap_desired_aspect_ratio_stretch_to_fit = 0,
    _custom_bitmap_desired_aspect_ratio_16x9,
    _custom_bitmap_desired_aspect_ratio_4x3,
    k_custom_bitmap_desired_aspect_ratio_count
};

// This widget holds the bitmap storage handle, the asynchronous file load
// state, and the requested and loaded map image paths.
struct c_gui_custom_bitmap_widget : c_gui_bitmap_widget
{
    c_gui_custom_bitmap_widget();
    int m_storage_item_index;
    void *m_async_load_buffer;
    long m_async_load_buffer_count;
    // The chooser calls this bitmap_index; it holds the async load task ID,
    // while m_storage_item_index identifies the allocated bitmap storage.
    long m_async_task_id;
    c_synchronized_long m_async_task_signal;
    c_synchronized_long m_async_task_cancelled;
    c_synchronized_long m_async_task_success;
    s_file_reference m_async_file;
    bool m_use_compressed_format;
    int m_desired_aspect_ratio;
    char m_desired_async_file_to_display[256];        // requested by set_map_image
    char m_current_async_file_to_display[256]; // the path update() last started loading

    void set_map_image(e_custom_map_image_type type, e_map_id map_id, bool loading);
    long get_current_buffer();
    long get_current_buffer_length();
    // Render only while visible with no load in flight.
    virtual bool should_render(bool *add_to_render_list);
    int acquire_from_custom_bitmap(c_gui_custom_bitmap_widget *bitmap_from);
    virtual void dispose();
    virtual const bitmap_data *get_current_bitmap() const;
    virtual void update(unsigned long current_milliseconds);
    virtual void assemble_render_data(s_gui_widget_render_data *render_data, const rectangle2d *window_bounds,
        e_controller_index local_controller_index, bool apply_translation, bool apply_scale, bool apply_rotation);
private:
    bool get_dimensions(long *width, long *height);
    void reset();
    friend void gui_start_menu_hq_screenshots_transfer_big_preview_image(c_gui_start_menu_hq_screenshots *screen,
        c_gui_list_widget *list, c_gui_custom_bitmap_widget *bitmap);
    friend void gui_start_menu_hq_screenshots_clear_preview_image(c_gui_start_menu_hq_screenshots *screen, c_gui_list_item_widget *list_item);
    friend unsigned char gui_custom_bitmap_widget_load_from_buffer(
        c_gui_custom_bitmap_widget *self, bool use_compressed_format, const char *buffer, long size, long aspect_index);
};

typedef char gui_custom_bitmap_widget_size[(sizeof(void *) != 4 || sizeof(c_gui_custom_bitmap_widget) == 0x458) ? 1 : -1];
typedef char gui_custom_bitmap_widget_storage_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_widget, m_storage_item_index) == 0x120) ? 1 : -1];
typedef char gui_custom_bitmap_widget_task_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_widget, m_async_task_id) == 0x12c) ? 1 : -1];
typedef char gui_custom_bitmap_widget_file_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_widget, m_async_file) == 0x13c) ? 1 : -1];
typedef char gui_custom_bitmap_widget_map_image_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_widget, m_desired_async_file_to_display) == 0x254) ? 1 : -1];
typedef char gui_custom_bitmap_widget_loaded_image_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_widget, m_current_async_file_to_display) == 0x354) ? 1 : -1];

#endif // INTERFACE_GUI_CUSTOM_BITMAP_WIDGET_H
