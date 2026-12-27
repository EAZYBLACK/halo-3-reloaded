#ifndef RASTERIZER_RASTERIZER_GLOBAL_DEFINITIONS_H
#define RASTERIZER_RASTERIZER_GLOBAL_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "rasterizer/rasterizer_textures_cache.h"

struct s_rasterizer_default_texture
{
    unsigned long flags;
    s_tag_reference bitmap;
};

// March's accessor asserts name rasterizer/rasterizer_global_definitions.h.
// The leading blocks hold the texture and shader tables, followed by the GPR limits.
// The two references after active camo are the performance template and
// shield-impact definition; March used those slots for noise-texture references.
class c_rasterizer_globals
{
public:
    enum e_explicit_shader
    {
        _shader_hack_au2_rank_tray = -3,
        _shader_hack_au2_playlist_rating,
        _shader_debug = 0,
        _shader_debug2d,
        _shader_copy_scaled,
        _shader_bloom_spike_vertical,
        _shader_bloom_spike_horizontal,
        _shader_bloom_downsample_4x4_calc_bloom,
        _shader_bloom_downsample_4x4,
        _shader_bloom_rgbe_to_rgb,
        _shader_bloom_update_persistence,
        _shader_bloom_add_downsampled,
        _shader_bloom_add,
        _shader_bloom_blur_kernel_11_horizontal,
        _shader_bloom_blur_kernel_11_vertical,
        _shader_cubemap_blur_phi,
        _shader_cubemap_blur_theta,
        _shader_cubemap_clamp,
        _shader_cubemap_divide,
        _shader_misc_write_depth,
        _shader_postprocess_final_composite,
        _shader_sky_dome_simple,
        _shader_transparent,
        _shader_shield_meter,
        _shader_legacy_meter,
        _shader_overhead_map_geometry,
        _shader_legacy_hud_bitmap,
        _shader_bloom_blend3,
        _shader_particle_update,
        _shader_particle_spawn,
        _shader_screenshot_combine,
        _shader_downsample_2x2,
        _shader_rotate_2d,
        _shader_bspline_resample,
        _shader_bloom_downsample_4x4_bloom_DOF,
        _shader_postprocess_final_composite_DOF,
        _shader_convolve_kernel_5,
        _shader_exposure_downsample,
        _shader_yuv_to_rgb,
        _shader_displacement,
        _shader_screenshot_display,
        _shader_downsample_4x4_block,
        _shader_crop,
        _shader_screenshot_combine_DOF,
        _shader_gamma_correct,
        _shader_contrail_spawn,
        _shader_contrail_update,
        _shader_8x8_dither_pattern,
        _shader_lens_flare_render,
        _shader_decorator_render_default,
        _shader_bloom_downsample_4x4_block_bloom,
        _shader_bloom_downsample_4x4_gaussian,
        _shader_apply_color_matrix,
        _shader_copy,
        _shader_shadow_geometry,
        _shader_shadow_apply,
        _shader_gradient,
        _shader_alpha_test,
        _shader_patchy_fog,
        _shader_light_volume_update,
        _shader_water_ripple,
        _shader_double_gradient,
        _shader_sniper_scope,
        _shader_shield_impact,
        _shader_player_emblem_world,
        _shader_player_emblem_screen,
        _shader_implicit_hill,
        _shader_chud_overlay_blend,
        _shader_bloom_add_alpha1,
        _shader_bloom_downsample_4x4_block_bloom_LDR,
        _shader_ldr_hdr_depth_restore,
        _shader_beam_update,
        _shader_decorator_render_no_wind,
        _shader_decorator_render_static,
        _shader_decorator_render_sun,
        _shader_decorator_render_wavy,
        _shader_postprocess_final_composite_zoom,
        _shader_postprocess_final_composite_debug,
        _shader_shadow_apply_point,
        _shader_shadow_apply_bilinear,
        _shader_shadow_apply_fancy,
        _shader_shadow_apply_faster,
        _shader_shadow_apply_misc,
        _shader_displacement_motion_blur,
        _shader_decorator_render_shaded,
        _shader_screenshot_memexport,
        _shader_bloom_downsample_4x4_gaussian_bloom_LDR,
        _shader_bloom_downsample_4x4_gaussian_bloom,
        _shader_bloom_downsample_4x4_gaussian_bloom_new,
        _shader_bloom_curve,
        _shader_custom_gamma_correct,
        _shader_pixel_copy,
        _shader_decorator_render_edit,
        _shader_hdr_retrieve,
        _shader_smirnov,
        _shader_fxaa,
        _shader_sniper_scope_stencil_pc,
        _shader_ssao,
        _shader_ssao_blur,
        _shader_lightshafts,
        _shader_radial_blur,
        k_explicit_shader_count
    };

    struct s_explicit_shader
    {
        s_tag_reference vertex_shader;
        s_tag_reference pixel_shader;
    };

    const c_rasterizer_texture_ref get_default_texture_rasterizer_texture_ref(long index) const;

    const s_tag_reference *get_default_texture_ref(long index) const
    {
        const s_rasterizer_default_texture *default_texture =
            &m_default_textures_refs[index];
        return &default_texture->bitmap;
    }

    const s_explicit_shader *get_explicit_shaders(long index)
    {
        return &m_explicit_shader_refs[index];
    }

    c_typed_tag_block<s_rasterizer_default_texture> m_default_textures_refs;
    c_typed_tag_block<s_tag_reference> m_material_textures_refs;
    s_tag_reference m_default_vertex_shader_ref;
    s_tag_reference m_default_pixel_shader_ref;
    c_typed_tag_block<s_explicit_shader> m_explicit_shader_refs;
    s_tag_block m_atmosphere_textures;
    unsigned long max_vs_gprs;
    unsigned long max_ps_gprs;
    s_tag_reference m_active_camo_distort_texture;
    s_tag_reference m_default_performance_throttles;
    s_tag_reference m_shield_impact_parameters;
    long m_motion_blur_taps;
    float m_motion_blur_max_x;
    float m_motion_blur_max_y;
    float m_motion_blur_scale_x;
    float m_motion_blur_scale_y;
    float m_motion_blur_center_falloff;
    float m_motion_blur_expected_dt;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char rasterizer_default_texture_size[(sizeof(s_rasterizer_default_texture) == 0x14) ? 1 : -1];
typedef char rasterizer_explicit_shader_size[(sizeof(c_rasterizer_globals::s_explicit_shader) == 0x20) ? 1 : -1];
typedef char rasterizer_globals_tag_size[(sizeof(c_rasterizer_globals) == 0xa4) ? 1 : -1];
typedef char rasterizer_globals_explicit_shaders_offset[(offsetof(c_rasterizer_globals, m_explicit_shader_refs) == 0x38) ? 1 : -1];
typedef char rasterizer_globals_max_vs_gprs_offset[(offsetof(c_rasterizer_globals, max_vs_gprs) == 0x50) ? 1 : -1];
typedef char rasterizer_globals_max_ps_gprs_offset[(offsetof(c_rasterizer_globals, max_ps_gprs) == 0x54) ? 1 : -1];
typedef char rasterizer_globals_motion_blur_offset[(offsetof(c_rasterizer_globals, m_motion_blur_taps) == 0x88) ? 1 : -1];
#endif

#endif // RASTERIZER_RASTERIZER_GLOBAL_DEFINITIONS_H
