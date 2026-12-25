#include "rasterizer/rasterizer.h"
#include "render/render_transparents.h"
#ifndef RENDER_VIEWS_RENDER_PLAYER_VIEW_H
#define RENDER_VIEWS_RENDER_PLAYER_VIEW_H

// Functions defined in tu/graphicslibxbox/render_player_view.cpp.

class c_lightmap_shadows_view;
class c_player_view;
union rectangle2d;
union real_point3d;
union real_vector3d;

extern "C" void particle_system_begin_view(int user_index);
void render_texture_camera_set_object_marker(long object_index, long marker_id, float vertical_field_of_view_degrees);
extern "C" void render_player_view_sort_transparents();
extern "C" void render_player_view_find_transparent_boundary(void *buffer, unsigned short first, unsigned short last, unsigned short *boundary);
extern "C" void atmosphere_fog_interface_set_atmosphere_constants_by_index(long custom_index);
extern "C" void main_render_view(c_player_view *frame, long player_window_index);
extern "C" void render_prepare_for_window(long player_window_index, long user_index);
void render_objects_prepare_for_window(long user_index);
void lights_prepare_for_window(long player_window_index);
extern "C" void object_renderer_submit_and_render_sky(unsigned int entry_point_type, unsigned int player_window_index);
extern "C" void player_view_submit_distortions(c_player_view *player_view);
extern "C" void player_view_render_first_person_effects(c_player_view *view, unsigned char render_effects);
extern "C" void render_texture_camera_attach_to_object(long object_index, long marker_id);

class c_camera_fx_values;

extern "C" float rasterizer_camera_get_fov_scale(void);
extern "C" void rasterizer_setup_render_target_globals_with_exposure(float view_exposure, float illum_scale, float HDR_target_stops, bool alpha_blend);
extern "C" float camera_fx_values_get_render_exposure(c_camera_fx_values *camera_fx_values);
extern "C" float render_player_view_compute_exposure_multiplier(c_camera_fx_values *camera_fx_values);
void __tls_set_g_render_texture_camera_globals_allocator(void *new_address);
extern "C" void render_texture_camera_set_fov(float vertical_field_of_view_degrees);
extern "C" void render_texture_camera_set_position_and_direction(bool enable, const real_point3d *position, const real_vector3d *forward,
    const real_vector3d *up, float vertical_field_of_view_degrees);
extern "C" void lightmap_shadows_view_render_first_person(c_lightmap_shadows_view *view, long object_index, long player_window_index);

extern float k_first_person_far_clip_scale;

extern "C" void player_view_draw_static_lighting_composite(const c_player_view *view);
extern "C" void tron_effect_resolve_and_process_z_camera(long player_window_index, const rectangle2d *resolve_rectangle, bool use_fullsize_depth_texture);

#endif // RENDER_VIEWS_RENDER_PLAYER_VIEW_H
