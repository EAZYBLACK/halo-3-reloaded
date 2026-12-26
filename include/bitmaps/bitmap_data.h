#ifndef BITMAPS_BITMAP_DATA_H
#define BITMAPS_BITMAP_DATA_H

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// values of bitmap_data::type and s_render_texture_format::bitmap_type
enum e_bitmap_type
{
    _bitmap_type_2d = 0,
    _bitmap_type_3d,
    _bitmap_type_cube_map,
    _bitmap_type_array,
    k_bitmap_type_count
};

// bits of bitmap_data::more_flags
enum
{
    _bitmap_delete_from_cache_file_bit = 0,
    _bitmap_xenon_pitch_bit,
    _bitmap_xenon_byte_order_bit,
    _bitmap_xenon_tiled_bit,
    _bitmap_created_correctly_bit,
    _bitmap_high_res_offset_valid_bit,
    _bitmap_use_interleaved_texture_bit
};

// bits of bitmap_data::flags
enum e_bitmap_flags
{
    _bitmap_is_power_of_two_dimensions_bit = 0,
    _bitmap_is_compressed_bit,
    _bitmap_flipped_axes_bit,
    _bitmap_free_on_delete_bit,
    _bitmap_not_tiled_bit,
    _bitmap_hardware_only_bit,
    _bitmap_use_base_address_for_hardware_format_bit,
    _bitmap_hardware_format_is_tracked_externally_bit
};

// values of bitmap_data::curve
enum e_bitmap_curve
{
    _bitmap_curve_unknown = 0,
    _bitmap_curve_xrgb_gamma2,
    _bitmap_curve_gamma2,
    _bitmap_curve_linear,
    _bitmap_curve_offset_log,
    _bitmap_curve_srgb_gamma22,
    k_bitmap_curve_count
};

// 48-byte bitmap descriptor shared by the tag and rasterizer.
struct bitmap_data
{
    unsigned long signature;
    short width, height;
    signed char depth;
    unsigned char more_flags;
    short type, format;
    unsigned short flags;
    point2d registration_point;
    signed char mipmap_count_excluding_highest;
    unsigned char curve;
    signed char interleaved_interop_index;
    signed char interleaved_texture_index;
    int pixels_offset;
    int pixels_size;
    int high_res_pixels_offset;
    int high_res_pixels_size;
    long internal_hardware_format;
    TAG_POINTER(void) base_address;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char bitmap_data_size[(sizeof(void *) != 4 || sizeof(bitmap_data) == 48) ? 1 : -1];
#endif

#endif // BITMAPS_BITMAP_DATA_H
