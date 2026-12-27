#ifndef INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_ITEM_H
#define INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_ITEM_H

#include "bitmaps/bitmap_data.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include <stddef.h>
#include <stdlib.h>

class c_gui_custom_bitmap_storage_item
{
public:
    __forceinline c_gui_custom_bitmap_storage_item()
    {
        m_width = 0;
        m_height = 0;
        m_use_compressed_format = false;
        m_bitmap_initialized = false;
        m_bitmap_ready = false;
        m_bitmap_pixel_buffer_allocation = 0;
        m_bitmap_pixel_buffer = 0;
        m_bitmap_pixel_buffer_length = 0;
        m_bitmap_data.internal_hardware_format = -1;
        m_hardware_format_bitmap.clear();
    }

    bool initialize(long width, long height, bool use_compressed_format);
    bool load_from_file_or_buffer(const char *filename, const void *buffer, long buffer_length, void *d3dx_scratch_buffer,
        long d3dx_scratch_buffer_length, long aspect_ratio);
    bool save_to_file_or_buffer(long, long, void *output_destination, unsigned long output_size, void *d3dx_scratch_buffer,
        long d3dx_scratch_buffer_length, unsigned long *out_size);
    void clear();
    void unload_rendered_bitmap();
    void initialize_pointers(long width, long height, uintptr_t buffer, long buffer_length);

    long m_width;
    long m_height;
    bool m_use_compressed_format;
    bitmap_data m_bitmap_data;
    bool m_bitmap_initialized;
    c_rasterizer_texture_ref m_hardware_format_bitmap;
    bool m_bitmap_ready;
#ifdef HALO3_64BIT
    // The UI pool lives below 4 GiB, as required by the Xenos texture addresses.
    // Keep the allocation pointer in its four-byte slot in the datum.
    TAG_POINTER(void) m_bitmap_pixel_buffer_allocation;
#else
    uintptr_t m_bitmap_pixel_buffer_allocation;
#endif
    unsigned long m_bitmap_pixel_buffer;
    long m_bitmap_pixel_buffer_length;
    char m_texture_header[0x34];               // the D3D texture that shows the pixel buffer
};

typedef char gui_bitmap_storage_state_offset[(sizeof(void *) != 4 || offsetof(c_gui_custom_bitmap_storage_item, m_bitmap_pixel_buffer_allocation) == 0x48) ? 1 : -1];
typedef char gui_bitmap_storage_size[(sizeof(void *) != 4 || sizeof(c_gui_custom_bitmap_storage_item) == 0x88) ? 1 : -1];

#endif
