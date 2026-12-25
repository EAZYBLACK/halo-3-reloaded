#ifndef INTERFACE_GUI_ANIMATION_TRANSFORM_H
#define INTERFACE_GUI_ANIMATION_TRANSFORM_H

#include <stddef.h>
#include "math/real_math_types.h"

// Widget animation transform.
struct s_animation_transform {
    s_animation_transform();
    unsigned long timer_ambient_start;
    long timer_screen_transition_start;
    long timer_widget_transition_start;
    long timer_focus_transfer_start;
    long timer_list_item_indicator_activated_start;
    unsigned __int64 state_flags;
    real_argb_color color;
    real_point3d position;
    real_vector2d scale;
    real_point2d local_scale_origin;
    float rotation_angle_radians;
    float sine_rotation_angle;
    float cosine_rotation_angle;
    real_point2d local_rotation_origin;
    real_point2d texture_uv;
    short bitmap_sprite_sequence;
    short bitmap_sprite_frame;
    long font;
};

typedef char gui_anim_xform_size[(sizeof(s_animation_transform) == 0x70) ? 1 : -1];
typedef char gui_anim_xform_flags_offset[(offsetof(s_animation_transform, state_flags) == 0x18) ? 1 : -1];
typedef char gui_anim_xform_sine_offset[(offsetof(s_animation_transform, sine_rotation_angle) == 0x50) ? 1 : -1];
typedef char gui_anim_xform_cosine_offset[(offsetof(s_animation_transform, cosine_rotation_angle) == 0x54) ? 1 : -1];
typedef char gui_anim_xform_pivot_offset[(offsetof(s_animation_transform, local_rotation_origin) == 0x58) ? 1 : -1];
typedef char gui_anim_xform_texture_uv[(offsetof(s_animation_transform, texture_uv) == 0x60) ? 1 : -1];
typedef char gui_anim_xform_font_offset[(offsetof(s_animation_transform, font) == 0x6c) ? 1 : -1];

#endif // INTERFACE_GUI_ANIMATION_TRANSFORM_H
