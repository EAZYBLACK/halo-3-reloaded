#ifndef RENDER_SCREEN_POSTPROCESS_H
#define RENDER_SCREEN_POSTPROCESS_H

#include "rasterizer/rasterizer.h"
#include "math/real_math_types.h"

class c_player_view;
class c_camera_fx_values;

class c_screen_postprocess {
public:
    static void copy(long, c_rasterizer::e_surface, c_rasterizer::e_surface, c_rasterizer::e_sampler_filter_mode,
        c_rasterizer::e_sampler_address_mode, float, float, float, float, real_rectangle2d *);
    static c_rasterizer::e_surface postprocess_bloom_buffer(c_rasterizer::e_surface, c_camera_fx_values &, c_rasterizer::e_splitscreen_res);
    static c_rasterizer::e_surface blur_display(float horizontal_blur_size, float vertical_blur_size);
    static void blit(long, c_rasterizer::e_surface, c_rasterizer::e_surface, c_rasterizer::e_sampler_filter_mode,
        c_rasterizer::e_sampler_address_mode, float, float, float, float, real_rectangle2d *, real_rectangle2d *);
    static void gaussian_blur_fixed(c_rasterizer::e_surface, c_rasterizer::e_surface, float, float, float, float);
    static void gaussian_blur(c_rasterizer::e_surface, c_rasterizer::e_surface, float, float);
    static void resolve_frame_buffers(const rectangle2d *bounds);
    static void postprocess_player_view(c_player_view *view);
    static void setup_rasterizer_for_postprocess(bool clear_targets);
    static void apply_binary_op_ex(long, c_rasterizer::e_surface, c_rasterizer::e_surface, c_rasterizer::e_surface,
        c_rasterizer::e_sampler_filter_mode, c_rasterizer::e_sampler_address_mode, float, float, float, float, real_rectangle2d *);

    struct s_settings
    {
        bool m_postprocess;
        long m_display_alpha;
        long m_accum;
        long m_bloom_source;
        long m_accum_filter;
        long m_bloom;
        long m_bling;
        bool m_persist;
        long m_downsample;
        float m_postprocess_exposure;
        bool m_allow_debug_display;
        bool m_tone_curve;
        float m_tone_curve_white_point;
        unsigned char m_auto_exposure_lock;
        long m_debug_mode;
    };

    static s_settings x_editable_settings;
    static s_settings x_settings_internal;
};

 

#endif // RENDER_SCREEN_POSTPROCESS_H
