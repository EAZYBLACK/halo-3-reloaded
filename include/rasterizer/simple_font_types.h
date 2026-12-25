#ifndef RASTERIZER_SIMPLE_FONT_TYPES_H
#define RASTERIZER_SIMPLE_FONT_TYPES_H

#include <stddef.h>

struct bitmap_data;
// March simple_font::s_font_data::install and render_text identify the common
// font descriptor. Its texture reference is a 32-bit handle.
namespace simple_font
{
struct s_font_data
{
    bool installed;
    long char_width;
    long char_height;
    long char_pitch;
    long char_start;
    long char_end;
    float char_scale;
    long texture_width;
    long texture_height;
    bitmap_data *bitmap;
    long handle;
    long pitch;
    long source_width;
    long source_height;
    const char *source_data;
};

// March simple_font::begin_rendering stores its drop-shadow argument in the
// first byte of g_simple_font_globals; render_text reads it back.
struct s_simple_font_globals
{
    bool render_drop_shadow;
};
}

typedef char simple_font_data_size[(sizeof(void *) != 4 || sizeof(simple_font::s_font_data) == 0x3c) ? 1 : -1];
typedef char simple_font_bitmap_offset[(sizeof(void *) != 4 || offsetof(simple_font::s_font_data, bitmap) == 0x24) ? 1 : -1];
typedef char simple_font_texture_offset[(sizeof(void *) != 4 || offsetof(simple_font::s_font_data, handle) == 0x28) ? 1 : -1];
typedef char simple_font_source_data_offset[(sizeof(void *) != 4 || offsetof(simple_font::s_font_data, source_data) == 0x38) ? 1 : -1];

#endif
