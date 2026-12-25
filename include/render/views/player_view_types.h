#ifndef RENDER_VIEWS_PLAYER_VIEW_TYPES_H
#define RENDER_VIEWS_PLAYER_VIEW_TYPES_H

#include "render/views/world_view_types.h"
#include "render/views/simple_view_types.h"
#include "render/ui_view.h"
#include "render/views/occlusion_view.h"

extern "C" void render_prepare_for_window(long player_window_index, long user_index);

class c_player_view : public c_world_view
{
    friend void render_prepare_for_window(long view_index, long user_index);
protected:
    static c_player_view *x_current_player_view;
public:
    virtual void render();
    static c_player_view x_global_player_views[4];
#if defined(_XBOX) && !defined(__clang__)
    static void (*get_patchy_fog_callback())(const void *, long)
    {
        union
        {
            void (c_player_view::*member)();
            void (*callback)(const void *, long);
        } address;
        address.member = &c_player_view::render_patchy_fog;
        return address.callback;
    }
#else
    // The transparent list calls a cdecl (render data, user data) function; an x86 member is thiscall.
    static void render_patchy_fog_callback(const void *view, long)
    {
        const_cast<c_player_view *>(static_cast<const c_player_view *>(view))->render_patchy_fog();
    }
    static void (*get_patchy_fog_callback())(const void *, long) { return &render_patchy_fog_callback; }
#endif
    static __forceinline c_player_view *get_global_player_view() { return x_current_player_view; }
    static __forceinline void set_global_player_view(c_player_view *view) { x_current_player_view = view; }
    c_player_view();
    void create_frame_textures(long player_window_index);
    void setup_camera(long player_window_index, long player_window_count, long player_window_arrangement, long controller_index,
        const struct s_observer_result *observer, bool freeze_render_camera);
    s_render_game_state::s_player_window *m_window_game_state;
    float m_render_exposure, m_illum_render_scale;
    s_observer_depth_of_field m_observer_depth_of_field;
    c_patchy_fog m_patchy_fog;
    real_point3d m_last_eye_position;
    real_vector3d last_forward;
    real_vector3d last_up;
    unsigned long : 32;
    real_matrix4x3 last_view_matrix;
    float last_projection_matrix[4][4];
    c_first_person_view m_first_person_view;
    c_ui_view m_ui_view;
    c_lights_view m_lights_view;
    c_lightmap_shadows_view m_lightmap_shadows_view;
    c_reflection_view m_reflection_view;
    c_occlusion_view m_occlusion_view;
    __forceinline render_projection &get_occlusion_projection() { return m_occlusion_view.m_render_projection; }
    __declspec(property(get=get_occlusion_projection)) render_projection occlusion_projection;
    long player_window_index;
    long player_window_count, player_window_arrangement;
    long user_index;
    long controller_index;
    long splitscreen_res_index;
    long splitscreen_resolve_surface;

    bool m_stall_cpu_to_wait_for_gpu;
    void setup_camera_fx_parameters(float exposure_boost);
    long get_player_view_user_index();
    static void get_player_render_camera_orientation(real_matrix4x3 *camera);
    virtual void compute_visibility();
    virtual void render_submit_visibility();
protected:
    void render_weather_occlusion();
    void render_static_lighting();
    void submit_occlusion_tests(bool occlusion, bool conditional);
protected:
  void render_patchy_fog();
protected:
  void render_first_person();
  bool render_albedo();
  void render_lens_flares();
protected:
  void submit_attachments();
public:
  virtual void render_setup();
  static void render_albedo_decals(bool render_object_decals, bool render_structure_decals);
};

typedef char player_view_occlusion_projection_offset[
    (sizeof(void *) != 4 || ((offsetof(c_player_view, m_occlusion_view) + offsetof(c_occlusion_view, m_render_projection) == 0x28b0))) ? 1 : -1];

typedef char player_view_m_stall_cpu_to_wait_for_gpu_offset[(sizeof(void *) != 4 || ((offsetof(c_player_view, m_stall_cpu_to_wait_for_gpu) == 0x29d0))) ? 1 : -1];
typedef char player_view_size[(sizeof(void *) != 4 || ((sizeof(c_player_view) == 0x29e0))) ? 1 : -1];

typedef char verified_exposure_range[
    (sizeof(void *) != 4 || ((offsetof(c_player_view, m_lights_view) + offsetof(c_lights_view, exposure) == 0x2168))) ? 1 : -1];

typedef char verified_m_window_game_state[(sizeof(void *) != 4 || ((offsetof(c_player_view, m_window_game_state) == 0x298))) ? 1 : -1];
typedef char verified_m_last_eye_position[(sizeof(void *) != 4 || ((offsetof(c_player_view, m_last_eye_position) == 0x60c))) ? 1 : -1];
typedef char verified_view_matrix[(sizeof(void *) != 4 || ((offsetof(c_player_view, last_view_matrix) == 0x634))) ? 1 : -1];
typedef char verified_last_projection[(sizeof(void *) != 4 || ((offsetof(c_player_view, last_projection_matrix) == 0x668))) ? 1 : -1];

typedef char verified_m_render_exposure[(sizeof(void *) != 4 || ((offsetof(c_player_view, m_render_exposure) == 0x29c))) ? 1 : -1];

#endif // RENDER_VIEWS_PLAYER_VIEW_TYPES_H
