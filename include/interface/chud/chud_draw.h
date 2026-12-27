#ifndef INTERFACE_CHUD_CHUD_DRAW_H
#define INTERFACE_CHUD_CHUD_DRAW_H

#include "main/main_screenshot.h"

struct s_chud_runtime_widget_datum;
extern "C" void chud_draw_widget(long user_index, s_chud_runtime_widget_datum *widget, long chud_definition_index, bool is_draw_turbulence);

// Functions defined in tu/interfacelibxbox/chud_draw.cpp.

union real_rectangle2d;
struct s_widget_geometry;

void chud_widget_geometry_add_character(s_widget_geometry *geometry, const real_rectangle2d *src_rectangle, const real_rectangle2d *dest_rectangle, float character_scale);
bool chud_should_draw_screen_normal(long user_index);

class c_chud_point_tracker;
union real_point2d;

extern "C" float chud_get_string_width(long, const wchar_t *string);
extern "C" void chud_get_crosshair_screen_position(long user_index, real_point2d *screen_point);
extern "C" void chud_point_tracker_prepare_for_draw(c_chud_point_tracker *tracker, float circular_clamp);

union real_point3d;
union real_vector3d;
union real_vector4d;
struct real_matrix4x3;
struct s_chud_draw_widget_data;
struct s_chud_render_data;
struct s_chud_widget_render_data;

extern "C" void cortana_effect_draw_quad(real_rectangle2d *origin_relative_bounds, const real_point3d *in_origin, const real_vector3d *in_up,
    const real_vector3d *in_left, real_rectangle2d *texture_bounds, void (*set_texture_proc)(), long chud_global_shader_index);
float chud_build_geometry_from_navpoint(long user_index, long sequence_index, long sprite_index, float origin_offset,
    float scale, struct s_widget_geometry * widget_geometry);
void chud_draw_widget_geometry(s_widget_geometry *widget_geometry, real_matrix4x3 *anchor_basis, bool p2, bool p3);
extern "C" bool chud_compute_render_data(s_chud_draw_widget_data *draw_widget_data, s_chud_render_data *out_render_data, bool is_draw_turbulence);
extern "C" void chud_render_data_fetch_color_output(long user_index, short color_output_type, s_chud_widget_render_data *render_data, real_vector4d *result);
extern "C" unsigned char chud_compute_anchor_basis(long user_index, s_chud_draw_widget_data *draw_widget_data, long anchor_type, real_matrix4x3 *basis);

struct s_chud_animation_definition;
struct s_chud_aux_animation_data;

extern const wchar_t k_minus_sign_string[];
extern "C" bool g_chud_default_widget_init_needed;
extern "C" s_chud_widget_render_data g_chud_default_widget_render_data;
extern "C" const float k_widescreen_aspect_ratio;
extern "C" const wchar_t k_two_string_format[];
void chud_apply_widget_animation_definition(float time, s_chud_animation_definition *animation_definition, real_matrix4x3 *anchor_basis,
    s_widget_geometry *geometry, s_chud_aux_animation_data *aux_animation_data);

extern "C" bool chud_generate_damage_flash_texture(long user_index);
extern "C" void chud_draw_screen_saved_film(int user_index);
#if !defined(_XBOX) || defined(__clang__)
void chud_draw_text_chat(long user_index); // networking/text_chat.h
#endif

#endif // INTERFACE_CHUD_CHUD_DRAW_H
