// blamlibxbox/main_screenshot.obj: from the records 0x2a3928 0x2a3c60 0x2a40a8 0x2a5d70
// @flags /TP /O2 /Oc
#include "render/render_view_stack_globals.h"
// @compiler xdk6130
#include <xtl.h>
#include <xgraphics.h>
#include "cseries/cseries.h"
#include "math/real_math.h"
#include <math.h>
#include <string.h>
#include <ppcintrinsics.h>
#include "effects/player_effects.h"
#include "interface/chud/chud.h"
#include "interface/interface_constants.h"
#include "bink/bink_playback.h"
#include "bink/bink_playback_types.h"
#include "render/render_view.h"
#include "cutscene/cinematics.h"
#include "rasterizer/dx9/rasterizer_dx9_dynamic_geometry.h"
#include "render/render_cameras.h"
#include "render/views/render_view.h"
#include "render/views/render_player_view.h"
#include "render/views/player_view_types.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "rasterizer/rasterizer.h"
#include "render/screen_postprocess.h"
#include "render/depth_of_field_types.h"
#include "render/depth_of_field_globals.h"
#include "render/ui_view.h"
#include "render/screen_postprocess_settings.h"
#include "render/screen_postprocess_xenon.h"
#include "interface/user_interface_window_manager.h"
#include "rasterizer/rasterizer_hue_saturation.h"

#include "main/screenshot_globals.h"
#include "main/screenshot_globals_header.h"
#include "main/main_screenshot_globals.h"
#include "main/main_screenshot.h"
#include "main/screenshot_render_engine.h"
#include "main/saved_camera.h"
#include "render/render.h"
#include "render/render_camera_types.h"
#include "render/screen_postprocess_blur.h"
// match: 0x2b59c8: retain full-register distortion argument; the owner bool declaration adds narrowing.
#include "main/main_screenshot_composite.h"
#include "rasterizer/rasterizer_global_definitions.h"

static __forceinline void main_screenshot_set_memexport_stream(s_gpu_memexport_stream_constant *stream, void *buffer, long buffer_size)
{
    ULONG_PTR address = (ULONG_PTR)buffer;
    stream->address = (unsigned long)(((((address >> 20) + 0x200) & 0x1000) + (address & 0x1ffffffc)) >> 2 | 0x40000000);
    stream->format = 0x4b000000;
    stream->flags = (stream->flags & 0xc0f8) | 0x4b000000 | 0x602;
    stream->size = ((buffer_size / 4) & 0x7fffff) | 0x4b000000;
}

// @address 0x2b7698 screenshot_to_memory
// TU2: hands the camera back through out_saved_camera, for the screenshot file's 'scnc' chunk.
extern "C" unsigned char screenshot_to_memory(long render_width, long render_height, unsigned long buffer_width,
    unsigned long buffer_height, void *buffer, long buffer_bytes, s_saved_camera *out_saved_camera, long volatile *completion_fence_handle)
{
    volatile s_screenshot_globals *globals = screenshot_globals_get();
    unsigned char result = false;
    unsigned char started;
    if (globals->in_progress)
        started = false;
    else
        started = init_screenshot((short)render_width, (short)render_height);
    if (started)
    {
        globals->raw_HDR = false;
        globals->tile_callback = rasterizer_export_screenshot_tile;
        globals->force_exact_tiling_by_expanding_size = true;
        globals->fence_destination = completion_fence_handle;
        globals->force_smaller_tiles = true;
        memset(buffer, 0, buffer_bytes);
        XGSetTextureHeader(buffer_width, buffer_height, 1, 4, D3DFMT_LIN_A8R8G8B8, D3DPOOL_DEFAULT, 0, 0, 0, (D3DTexture *)&globals->texture, 0, 0);
        XGOffsetBaseTextureAddress((D3DBaseTexture *)&globals->texture, buffer, buffer);
        main_screenshot_set_memexport_stream((s_gpu_memexport_stream_constant *)&globals->export_stream, buffer, buffer_bytes);
        __lwsync();
        globals->saved_camera_buffer = out_saved_camera;
        globals->take_screenshot = true;
        result = true;
    }
    return result;
}

// @address 0x2b5248 ?init_tiling_settings@c_screenshot_render_engine@@AAA_NXZ
bool c_screenshot_render_engine::init_tiling_settings()
{
    bool result = false;
    volatile s_screenshot_globals *globals = screenshot_globals_get();
    long width = globals->screenshot_width;
    long height = globals->screenshot_height;
    bool depth_of_field = g_depth_of_field_game_globals->enabled;
    m_screenshot_width = width;
    m_screenshot_height = height;
    m_depth_of_field = depth_of_field;
    do
    {
        if (!depth_of_field && !c_render_globals::get_distortion_history() && !screenshot_globals_get()->force_smaller_tiles)
        {
            m_tile_width = c_rasterizer::render_globals.k_render_resolution_x;
            m_tile_height = c_rasterizer::render_globals.k_render_resolution_y;
        }
        else
        {
            float ratio_x = (float)width / (float)c_rasterizer::render_globals.k_render_resolution_x;
            float ratio_y = (float)height / (float)c_rasterizer::render_globals.k_render_resolution_y;
            long x = (long)(float)ceil(ratio_x * 20.0f);
            long y = (long)(float)ceil(ratio_y * 20.0f);
            if (x * 4 > c_rasterizer::render_globals.k_render_resolution_x || y * 4 > c_rasterizer::render_globals.k_render_resolution_y)
                break;
            m_tile_width = (long)(float)ceil((float)c_rasterizer::render_globals.k_render_resolution_x * 0.5f);
            m_tile_height = (long)(float)ceil((float)c_rasterizer::render_globals.k_render_resolution_y * 0.5f);
        }
        m_tile_width &= -16;
        m_tile_height &= -16;
        m_tile_count_x = (long)(float)ceil((float)m_screenshot_width / (float)m_tile_width);
        m_tile_count_y = (long)(float)ceil((float)m_screenshot_height / (float)m_tile_height);
        while ((m_tile_width - 16) * m_tile_count_x >= m_screenshot_width)
            m_tile_width -= 16;
        while ((m_tile_height - 16) * m_tile_count_y >= m_screenshot_height)
            m_tile_height -= 16;
        if (screenshot_globals_get()->force_exact_tiling_by_expanding_size)
        {
            m_screenshot_width = m_tile_width * m_tile_count_x;
            m_screenshot_height = m_tile_height * m_tile_count_y;
        }
        result = true;
    } while (false);
    return result;
}

extern "C" {
// @address 0x757504 g_screenspace_scale_x
float g_screenspace_scale_x = 1.0f;
// @address 0x757508 g_screenspace_scale_y
float g_screenspace_scale_y = 1.0f;

// @address 0x8e688c g_screenspace_offset_x
float g_screenspace_offset_x;
// @address 0x8e6890 g_screenspace_offset_y
float g_screenspace_offset_y;

}

// match: 0x2b5580: keeps memcpy(camera, camera, ...) as a bl memcpy; the intrinsic drops the self-copy call
#pragma function(memcpy)
// @address 0x2b5580 ?build_camera_view@c_screenshot_render_engine@@AAA_NJJ@Z
// match: 0x2b5580: __restrict hoists the size loads above the first memcpy (frame 0xd0, not 0xc0)
bool c_screenshot_render_engine::build_camera_view(long tile_x, long tile_y)
{
    c_screenshot_render_engine *__restrict engine = this;
    c_view *view = engine->m_view;
    render_camera *camera = view->get_rasterizer_camera_modifiable();
    memcpy(&view->m_render_camera, camera, sizeof(*camera));
    camera->enlarge_view = true;
    camera->enlarge_size.x = (float)c_rasterizer::render_globals.k_render_resolution_x / (float)engine->m_screenshot_width;
    camera->enlarge_size.y = (float)c_rasterizer::render_globals.k_render_resolution_y / (float)engine->m_screenshot_height;
    camera->enlarge_center.x = (((float)tile_x + 0.5f) * (float)engine->m_tile_width / (float)engine->m_screenshot_width) * 2.0f - 1.0f;
    camera->enlarge_center.y = -((((float)tile_y + 0.5f) * (float)engine->m_tile_height / (float)engine->m_screenshot_height) * 2.0f - 1.0f);
    memcpy(camera, camera, sizeof(*camera));
    {
        real_rectangle2d bounds;
        render_camera_build_viewport_frustum_bounds(camera, &bounds);
        render_camera_build_projection(camera, &bounds, view->get_rasterizer_projection_modifiable(), 0.0f);
    }
    memcpy(&engine->m_view->m_render_projection, engine->m_view->get_rasterizer_projection(), sizeof(render_projection));
    g_screenspace_scale_x = (float)engine->m_screenshot_width / (float)c_rasterizer::render_globals.k_render_resolution_x;
    g_screenspace_scale_y = (float)engine->m_screenshot_height / (float)c_rasterizer::render_globals.k_render_resolution_y;
    g_screenspace_offset_x = -((float)(engine->m_tile_width * tile_x) - (float)(c_rasterizer::render_globals.k_render_resolution_x - engine->m_tile_width) * 0.5f);
    g_screenspace_offset_y = -((float)(engine->m_tile_height * tile_y) - (float)(c_rasterizer::render_globals.k_render_resolution_y - engine->m_tile_height) * 0.5f);
    return true;
}

// @address 0x119f700 g_window_manager
// @address 0x83f770 g_view_stack

static __forceinline bool main_screenshot_bink_playback_in_progress()
{
    return bink_globals.initialized && bink_globals.playing;
}

// match: 0x2b59c8: precise mode is required by fenv_access(on) below (it does not compile without it)
#pragma float_control(precise, on, push)
// match: 0x2b59c8: MAX evaluates __fsqrts twice (compare, then result), not one fsqrts + fmr
#pragma fenv_access(on)
static __forceinline float main_screenshot_blur_sigma()
{
    float blur = g_depth_of_field_game_globals->actual_blur;
    float square = blur * blur;
    float bias = 2.5f;
    float minimum = 0.004f;
    return MAX(__fsqrts(square - bias), minimum);
}
// match: 0x2b59c8: restores default fenv access after main_screenshot_blur_sigma
#pragma fenv_access(off)
// match: 0x2b59c8: restores the float model after main_screenshot_blur_sigma
#pragma float_control(pop)

// @address 0x2b59c8 ?composite_single_tile@c_screenshot_render_engine@@AAAXJJ@Z
void c_screenshot_render_engine::composite_single_tile(long tile_x, long tile_y)
{
    c_screen_postprocess::setup_rasterizer_for_postprocess(true);
    if (m_depth_of_field)
    {
        c_rasterizer::g_HDR_alpha_blend = false;
        c_screen_postprocess::copy(c_rasterizer_globals::_shader_copy, c_rasterizer::_surface_accum_LDR, c_rasterizer::_surface_aux_depth_of_field_high_rez, c_rasterizer::_sampler_filter_bilinear,
            c_rasterizer::_sampler_address_clamp, 1.0f, 1.0f, 1.0f, 1.0f, 0);
        c_rasterizer::resolve_surface(c_rasterizer::_surface_aux_depth_of_field_high_rez, 0, 0, 0, 0);
        float sigma = main_screenshot_blur_sigma() * 0.25f;
        float sigma_y;
        float sigma_x = sigma * (float)m_screenshot_width / (float)c_rasterizer::render_globals.k_render_resolution_x;
        sigma_y = sigma * (float)m_screenshot_height / (float)c_rasterizer::render_globals.k_render_resolution_y;
#if !defined(_XBOX) || defined(__clang__)
        screen_postprocess_gaussian_blur_arbitrary(sigma_x, sigma_y);
#else
        // match: 0x2b59c8: retains the loads of 50 into r4 and r3 between the stack stores after resolve_surface.
        screen_postprocess_gaussian_blur_arbitrary(c_rasterizer::_surface_aux_depth_of_field_high_rez, c_rasterizer::_surface_aux_depth_of_field_high_rez, sigma_x, sigma_y);
#endif
    }
    volatile s_screenshot_globals *globals = screenshot_globals_get();
    c_rasterizer::e_surface target = (c_rasterizer::e_surface)(globals->raw_HDR ? c_rasterizer::_surface_screenshot_composite_16f : c_rasterizer::_surface_screenshot_composite_16i);
    real_rectangle2d bounds;
    float render_width = (float)c_rasterizer::render_globals.k_render_resolution_x;
    float render_height = (float)c_rasterizer::render_globals.k_render_resolution_y;
    bounds.x0 = -((float)(m_tile_width * tile_x) - (float)(c_rasterizer::render_globals.k_render_resolution_x - m_tile_width) * 0.5f) / render_width;
    bounds.y0 = -((float)(m_tile_height * tile_y) - (float)(c_rasterizer::render_globals.k_render_resolution_y - m_tile_height) * 0.5f) / render_height;
    bounds.x1 = bounds.x0 + (float)m_screenshot_width / render_width;
    bounds.y1 = bounds.y0 + (float)m_screenshot_height / render_height;
    hue_saturation_control_set_hue_saturaton_and_color_filters(g_hue_saturation_control_in_gamestate, m_screen_effects.hue_right - m_screen_effects.hue_left,
        m_screen_effects.saturate - m_screen_effects.desaturate, m_screen_effects.contrast_enhance, &m_screen_effects.color_filter, &m_screen_effects.color_floor);
    float exposure_value = m_screen_effects.gamma_enhance + 1.0f - m_screen_effects.gamma_reduce;
    float minimum_exposure = 0.01f;
    float maximum_exposure = 10.0f;
    float exposure_scale = (exposure_value > minimum_exposure ? exposure_value : minimum_exposure) < maximum_exposure
        ? ((double)exposure_value > (double)minimum_exposure ? exposure_value : minimum_exposure)
        : maximum_exposure;
    real_vector4d exposure_constant;
    exposure_constant.i = exposure_constant.j = exposure_constant.k = exposure_constant.l = exposure_scale;
    c_rasterizer::get_device()->SetPixelShaderConstantF(232, exposure_constant.n, 1);
    long old_composite_mask = c_screen_postprocess::x_editable_settings.m_accum;
    (void)globals->simple_screenshot;
    c_screen_postprocess::x_editable_settings.m_accum = 1;
    if (globals->raw_HDR)
        c_screen_postprocess::x_editable_settings.m_accum = 3;
    long distortion = !globals->raw_HDR && !globals->simple_screenshot && c_screen_postprocess::x_editable_settings.m_tone_curve;
    long shader = m_depth_of_field && !globals->raw_HDR ? c_rasterizer_globals::_shader_screenshot_combine_DOF : c_rasterizer_globals::_shader_screenshot_combine;
    screen_postprocess_postprocess_final_composite(shader, target, c_rasterizer::_surface_aux_small, 1.0f, distortion, !globals->raw_HDR, m_depth_of_field,
        m_view->get_rasterizer_camera()->z_near, m_view->get_rasterizer_camera()->z_far, 0, &bounds, 0);
    if (globals->render_ui && !globals->raw_HDR)
    {
        c_player_view::set_global_player_view(m_view);
        c_view::begin(m_view);
        c_rasterizer::set_render_target(0, target);
        rasterizer_setup_render_target_globals_with_exposure(1.0f, 1.0f, 7.0f, true);
        rectangle2d window_bounds;
        interface_get_current_window_settings(0, 0, &window_bounds, 0);
        c_rasterizer::begin_high_quality_blend();
        c_rasterizer::set_render_target(0, target);
        c_rasterizer::set_render_target(1, c_rasterizer::_surface_none);
        window_manager_render(&g_window_manager, _window0, 0, &window_bounds, true);
        chud_draw_screen(0);
        player_effect_render(0);
        c_view::end();
        c_player_view::set_global_player_view(0);
        c_ui_view ui_view;
        ui_view_setup_camera(&ui_view, 0, target);
        c_view::begin(&ui_view);
        if (main_screenshot_bink_playback_in_progress())
            bink_playback_render();
        cinematic_render(true, true);
        ui_view.m_is_screenshot = true;
        ui_view.c_ui_view::render();
        c_view::end();
    }
    c_rasterizer::resolve_surface(target, 0, 0, 0, 0);
    if (!globals->raw_HDR)
    {
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);
        c_screen_postprocess::copy(c_rasterizer_globals::_shader_gamma_correct, (c_rasterizer::e_surface)target, c_rasterizer::_surface_screenshot_composite_8bit, c_rasterizer::_sampler_filter_point,
            c_rasterizer::_sampler_address_clamp, 0.5128205f, 1.0f, 1.0f, 1.0f, 0);
        c_rasterizer::resolve_surface(c_rasterizer::_surface_screenshot_composite_8bit, 0, 0, 0, 0);
    }
    c_screen_postprocess::x_editable_settings.m_accum = old_composite_mask;
}


// @address 0x120201c g_hue_saturation_control_in_gamestate
