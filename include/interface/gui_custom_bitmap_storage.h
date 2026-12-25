#ifndef INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_H
#define INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_H

// Functions defined in tu/interfacelibxbox/gui_custom_bitmap_storage.cpp that other units call.

#include "interface/gui_custom_bitmap_storage_item.h"
#include "interface/gui_custom_bitmap_storage_manager.h"
#include "memory/data_types.h"

// The same memory as c_gui_custom_bitmap_storage_manager (interface/gui_custom_bitmap_storage_manager.h), seen the way the code here uses it.
struct s_gui_custom_bitmap_storage_globals
{
    // The array pointer doubles as the storage manager: the manager's only
    // field is that pointer, so bitmap calls go through the manager object.
    union
    {
        s_data_array *m_bitmap_storage_items;
        c_gui_custom_bitmap_storage_manager manager;
    };
    void *m_d3dx_scratch_buffer;
    long m_d3dx_scratch_buffer_length;
};

struct gui_custom_bitmap_storage_slot : s_datum_header
{
    long reference_count;
    long state;
    c_gui_custom_bitmap_storage_item item;
};

typedef char gui_custom_bitmap_globals_d3dx_scratch_buffer_offset[(sizeof(void *) != 4 || offsetof(s_gui_custom_bitmap_storage_globals, m_d3dx_scratch_buffer) == 4) ? 1 : -1];
typedef char gui_custom_bitmap_globals_size_offset[(sizeof(void *) != 4 || offsetof(s_gui_custom_bitmap_storage_globals, m_d3dx_scratch_buffer_length) == 8) ? 1 : -1];
typedef char gui_custom_bitmap_slot_item_offset[(sizeof(void *) != 4 || offsetof(gui_custom_bitmap_storage_slot, item) == 12) ? 1 : -1];
typedef char gui_custom_bitmap_item_initialized_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_storage_item, m_initialized) == 60) ? 1 : -1];
struct c_screenshots_handler;
struct c_gui_custom_bitmap_widget;

extern "C" { extern s_gui_custom_bitmap_storage_globals g_gui_custom_bitmap_storage_manager; }

extern "C" c_screenshots_handler *g_screenshots_handler;

extern "C" void gui_custom_bitmap_storage_manager_release_bitmap(s_data_array **array_reference, unsigned long index);
extern "C" c_gui_custom_bitmap_storage_item *gui_custom_bitmap_storage_manager_get_bitmap(s_data_array **array_reference, unsigned long index);
extern "C" c_screenshots_handler *screenshots_handler_acquire(long controller_index);
extern "C" bool screenshots_handler_build_image(
    c_screenshots_handler *queue, c_gui_custom_bitmap_widget *widget, bool use_compressed_format, long aspect_index);
extern "C" void screenshots_handler_release(void);
extern "C" void screenshots_handler_terminate_with_extreme_prejudice(void);

extern "C" void gui_custom_bitmap_storage_release_texture(c_gui_custom_bitmap_storage_item *storage);

#endif // INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_H
