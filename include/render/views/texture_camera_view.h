#ifndef RENDER_VIEWS_TEXTURE_CAMERA_VIEW_H
#define RENDER_VIEWS_TEXTURE_CAMERA_VIEW_H

#include "render/views/player_view_types.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "render/render_texture_camera.h"

class c_texture_camera_view : public c_player_view
{
    friend class c_player_view;
private:
    __forceinline c_texture_camera_view() : c_player_view()
    {
        initialize();
    }
public:
    // bits of c_texture_camera_view::m_flags
    enum e_flags
    {
        _render_clear_albedo_buffer_bit = 0,
        _render_clear_lighting_buffer_bit,
        _render_structure_bit,
        _render_objects_bit,
        _render_sky_bit,
        _render_static_lighting_bit,
        _render_shadow_generate_bit,
        _render_transparents_bit,
        _render_lightmap_shadows_bit,
        _render_dynamic_lights_bit,
        _render_cluster_only_bit,
        _render_callback_bit,
        _render_tron_effect_bit
    };

    static unsigned char m_is_rendering_texture_camera;
    c_rasterizer_texture_ref m_texture;
    c_rasterizer_texture_ref m_albedo_texture;
    c_rasterizer_texture_ref m_normal_texture;
    // March set_render_target overloads store the index between textures and surfaces.
    long m_cubemap_face;
    union { D3DSurface *m_render_surface; D3DSurface *m_accumulation_surface; };
    D3DSurface *m_albedo_surface;
    D3DSurface *m_normal_surface;
    D3DSurface *m_depth_surface;
    union { c_rasterizer::e_surface m_depth_surface_index; c_rasterizer::e_surface m_surface; };
    unsigned long m_flags;
    long m_user_index;
    void (*m_render_callback)(void *context);
    void *m_callback_user_data;
public:
    virtual void render();
    virtual void render_submit_visibility();
    virtual void compute_visibility(long player_window_index);
public:
  virtual void render_setup();
    void setup_camera(const s_observer_result *observer, long user_index);
    __forceinline void initialize()
    {
        m_cubemap_face = -1;
        m_accumulation_surface = 0;
        m_albedo_surface = 0;
        m_normal_surface = 0;
        m_depth_surface = 0;
        m_surface = c_rasterizer::_surface_depth_stencil;
        m_flags = 0;
        m_user_index = -1;
        m_render_callback = 0;
        m_callback_user_data = 0;
    }
    __forceinline void set_render_flags(unsigned long flags) { m_flags = flags; }
    __forceinline void set_render_target(c_rasterizer_texture_ref render_target, c_rasterizer_texture_ref albedo_target,
        c_rasterizer_texture_ref normal_target, long cubemap_face, c_rasterizer::e_surface depth_target)
    {
        m_texture = render_target;
        m_albedo_texture = albedo_target;
        m_normal_texture = normal_target;
        m_cubemap_face = cubemap_face;
        m_surface = depth_target;
    }
    __forceinline void set_render_target(D3DSurface *accumulation_surface, D3DSurface *albedo_surface, D3DSurface *normal_surface,
        long render_target_index, D3DSurface *depth_surface)
    {
        m_accumulation_surface = accumulation_surface;
        m_albedo_surface = albedo_surface;
        m_normal_surface = normal_surface;
        m_cubemap_face = render_target_index;
        m_depth_surface = depth_surface;
    }
    __forceinline void render_texture_camera(long player_window_index) { texture_camera_view_render_texture_camera(this, player_window_index); }
};

#endif
