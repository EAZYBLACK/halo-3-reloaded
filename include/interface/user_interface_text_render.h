#ifndef INTERFACE_USER_INTERFACE_TEXT_RENDER_H
#define INTERFACE_USER_INTERFACE_TEXT_RENDER_H

#include "interface/gui_widget.h"
// values of s_user_interface_text_render_data::drop_shadow_style
enum e_text_drop_shadow_style
{
    _shadow_none = 0,
    _shadow_drop,
    _shadow_outline,
    k_number_of_text_drop_shadow_styles
};

struct s_user_interface_text_render_data : s_gui_widget_render_data
{
    long font;
    long style;
    long justification;
    long drop_shadow_style;
    unsigned long color;
    unsigned long shadow_color;
    bool wrap_horizontally;
    bool align_vertically;
    short tab_stop_count;
    short tab_stops[16];
    real_point2d rotation_origin;
    float rotation_angle_radians;
    float glyph_scale;
    real_rectangle2d bounds_rect;
    real_rectangle2d clip_rect;
};

struct s_gui_text_widget_small_render_data : s_user_interface_text_render_data
{
    wchar_t text[48];
};

struct s_gui_text_widget_large_render_data : s_user_interface_text_render_data
{
    wchar_t text[256];
};

struct s_gui_text_widget_extra_large_render_data : s_user_interface_text_render_data
{
    wchar_t text[1024];
};

typedef char user_interface_text_render_data_size[(sizeof(s_user_interface_text_render_data) == 0x98) ? 1 : -1];
typedef char gui_text_widget_small_render_data_text_offset[(offsetof(s_gui_text_widget_small_render_data, text) == 0x98) ? 1 : -1];
typedef char gui_text_widget_large_render_data_text_offset[(offsetof(s_gui_text_widget_large_render_data, text) == 0x98) ? 1 : -1];
typedef char gui_text_widget_extra_large_render_data_text_offset[(offsetof(s_gui_text_widget_extra_large_render_data, text) == 0x98) ? 1 : -1];

#if defined(HALO3_64BIT)
void user_interface_text_fit_single_line(s_user_interface_text_render_data *data, const wchar_t *text, float panel_left, float panel_right);
#endif

union rectangle2d;

#if !defined(_XBOX) || defined(__clang__)
extern "C" void port_overlay_text_render(const s_user_interface_text_render_data *data, const rectangle2d *viewport);
#endif

extern "C" void user_interface_text_render(const s_user_interface_text_render_data *render_data, const rectangle2d *window_bounds);

#endif // INTERFACE_USER_INTERFACE_TEXT_RENDER_H
