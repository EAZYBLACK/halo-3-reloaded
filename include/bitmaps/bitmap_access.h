#ifndef BITMAPS_BITMAP_ACCESS_H
#define BITMAPS_BITMAP_ACCESS_H

struct bitmap_data;
class c_rasterizer_texture_ref;

bitmap_data *get_bitmap_and_hardware_format(long bitmap_reference_index, long bitmap_sprite_sequence, long bitmap_sprite_frame, c_rasterizer_texture_ref *bitmap_hardware_format);

#endif // BITMAPS_BITMAP_ACCESS_H
