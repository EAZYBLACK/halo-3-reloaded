#ifndef INTERFACE_GUI_WIDGET_KEYFRAMES_H
#define INTERFACE_GUI_WIDGET_KEYFRAMES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

class c_function_definition;

// Keyframe blocks of the widget animation components. Each block starts with
// its time; transition_type 1 selects custom_function over the component's
// own function.
struct s_color_keyframe_block
{
    long time_offset_milliseconds;
    real_argb_color color;
    long transition_type;
    TAG_POINTER(const c_function_definition) transition_function;
};

struct s_position_keyframe_block
{
    long time_offset_milliseconds;
    real_point3d position;
    long transition_type;
    TAG_POINTER(const c_function_definition) transition_function;
};

struct s_scale_keyframe_block
{
    long time_offset_milliseconds;
    short coordinate_system_positioning;
    real_point2d local_scale_origin;
    real_vector2d scale;
    long transition_type;
    TAG_POINTER(const c_function_definition) transition_function;
};

struct s_rotation_keyframe_block
{
    long time_offset_milliseconds;
    short coordinate_system_positioning;
    real_point2d local_rotation_origin;
    float screenspace_rotation_degrees;
    long transition_type;
    TAG_POINTER(const c_function_definition) transition_function;
};

struct s_texture_coordinate_keyframe_block
{
    long time_offset_milliseconds;
    real_point2d texture_uv;
    long transition_type;
    TAG_POINTER(const c_function_definition) transition_function;
};

struct s_sprite_keyframe_block
{
    long time_offset_milliseconds;
    short sequence;
    short frame;
    long transition_type;
    TAG_POINTER(const c_function_definition) transition_function;
};

typedef char gui_texture_offset_keyframe_size[(sizeof(s_texture_coordinate_keyframe_block) == 0x14) ? 1 : -1];
typedef char gui_texture_offset_keyframe_function_offset[(offsetof(s_texture_coordinate_keyframe_block, transition_function) == 0x10) ? 1 : -1];
typedef char gui_bitmap_keyframe_size[(sizeof(s_sprite_keyframe_block) == 0x10) ? 1 : -1];
typedef char gui_bitmap_keyframe_function_offset[(offsetof(s_sprite_keyframe_block, transition_function) == 0xc) ? 1 : -1];

#endif // INTERFACE_GUI_WIDGET_KEYFRAMES_H
