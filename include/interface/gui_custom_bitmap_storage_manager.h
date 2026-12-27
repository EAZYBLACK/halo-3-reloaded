#ifndef INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_MANAGER_H
#define INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_MANAGER_H

#include "interface/gui_custom_bitmap_storage_item.h"
#include "memory/data_types.h"

class c_gui_custom_bitmap_storage_manager
{
public:
    enum e_bitmap_storage_state
    {
        _bitmap_storage_state_none = 0,
        _bitmap_storage_state_loading,
        _bitmap_storage_state_ready
    };
    struct s_bitmap_storage_handle_datum : s_datum_header
    {
        long reference_count;
        long state;                            // e_bitmap_storage_state
        c_gui_custom_bitmap_storage_item storage_item;
    };

    void dispose_from_old_map();
    void update_render();
    long allocate_bitmap(long width, long height, bool use_compressed_format);
    bool load_bitmap_from_buffer(long bitmap_storage_index, const void *buffer, unsigned long buffer_length, long aspect_ratio);
    void release_bitmap(unsigned long bitmap_storage_index);
    c_gui_custom_bitmap_storage_item *get_bitmap(unsigned long bitmap_storage_index);

    s_data_array *m_bitmap_storage_items;
    void *m_d3dx_scratch_buffer;
    long m_d3dx_scratch_buffer_length;
};

typedef char gui_custom_bitmap_storage_manager_size[(sizeof(void *) != 4 || sizeof(c_gui_custom_bitmap_storage_manager) == 12) ? 1 : -1];
typedef char gui_custom_bitmap_storage_handle_item_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum, storage_item) == 12) ? 1 : -1];
typedef char gui_custom_bitmap_storage_handle_size[(sizeof(void *) != 4 || sizeof(c_gui_custom_bitmap_storage_manager::s_bitmap_storage_handle_datum) == 0x94) ? 1 : -1];

struct s_screenshot_capture_storage;
extern "C" void saved_film_take_screenshot_start_screenshot(s_screenshot_capture_storage *storage);

#endif // INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_MANAGER_H
