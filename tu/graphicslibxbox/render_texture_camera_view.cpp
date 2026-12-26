// graphicslibxbox/render_texture_camera_view.obj: from the records 0x45db10 0x4664e8 0x466650 0x466760 0x466828 0x466870 0x466e58
// @flags /TP /O2 /Oc
#include "render/reflection_capture.h"
#include "cseries/cseries.h"
#define XVIDEO_MODE XDK_XVIDEO_MODE
#include <xtl.h>
#include "render/scripted_exposure.h"
#include "camera/observer_globals_types.h"
#include "render/render_object_storage.h"
#include "render/render_simple_lights.h"
#include "render/render_texture_camera_calls.h"
#include "memory/tls_globals.h"
#include "rasterizer/rasterizer_viewport_state.h"
#include "rasterizer/rasterizer_main_globals.h"
#include "render/render_camera_types.h"
#include "objects/object_reference_types.h"
#include "math/real_math.h"
#include <string.h>
#include "objects/objects.h"
#include "render/render.h"
#include "render/render_visibility_collection.h"
#include "render/render_cameras.h"
#include "render/render_structure.h"
#include "render/render_structure_lighting.h"
#include "rasterizer/rasterizer_states.h"
#include "render/views/render_player_view.h"
#include "render/views/render_view.h"
#include "render/render_objects.h"
#include "sky_atm/atmosphere.h"
#include "sky_atm/atmosphere_fog_interface.h"
#include "render/render_transparents.h"
#include "render/render_lights.h"
#include "visibility/visibility_collection.h"
#include "render/render_structure_globals_types.h"
#include "render/render_object_globals_types.h"
#include "render/render_texture_camera_view_globals.h"
// @address 0x85843c c_performance_throttles::m_current_throttles
#include "rasterizer/dx9/rasterizer_dx9_device.h"
#include "rasterizer/rasterizer_render_targets.h"
#include "render_methods/render_method_submit_globals.h"




#include "rasterizer/rasterizer_textures_cache.h"
#include "rasterizer/rasterizer.h"
#include "interface/user_interface.h"
#include <math.h>
struct s_observer_result;

enum e_render_texture_camera_mode
{
    _render_texture_camera_mode_default,
    _render_texture_camera_mode_object
};

#include "render/render_texture_camera_globals.h"



#include "render/render_view.h"

#include "render/views/player_view_types.h"

#include "render/views/texture_camera_view.h"




typedef char texture_camera_offset_check_129[(sizeof(void *) != 4 || ((offsetof(c_texture_camera_view, m_lights_view) == 0xbe0))) ? 1 : -1];
typedef char texture_camera_offset_check_130[(sizeof(void *) != 4 || ((offsetof(c_texture_camera_view, player_window_index) == 0x29b4))) ? 1 : -1];
typedef char texture_camera_offset_check_131[(sizeof(void *) != 4 || ((offsetof(c_texture_camera_view, m_texture) == 0x29e0))) ? 1 : -1];
typedef char texture_camera_offset_check_132[(sizeof(void *) != 4 || ((offsetof(c_texture_camera_view, m_flags) == 0x2a04))) ? 1 : -1];
typedef char texture_camera_offset_check_133[(sizeof(void *) != 4 || ((offsetof(c_texture_camera_view, m_render_callback) == 0x2a0c))) ? 1 : -1];

#include "render/render_lightmap_shadows_globals.h"
#include "render/object_renderer.h"
#include "render/structure_renderer.h"
#include "render/camera_fx_globals.h"
#include "sky_atm/weighted_atmosphere_parameters.h"

static __forceinline long render_texture_camera_get_render_mode()
{
    return tls_render_texture_camera_globals()->render_mode;
}

static __forceinline long render_texture_camera_get_target_object_index()
{
    long object_index = -1;
    if (tls_render_texture_camera_globals()->target_type == _texture_camera_type_marker_id)
    {
        long target_object_index = tls_render_texture_camera_globals()->target_object_index;
        if (object_try_and_get_and_verify_type(target_object_index, _object_mask_all))
            object_index = target_object_index;
    }
    return object_index;
}

// @address 0x47d568 ?compute_visibility@c_texture_camera_view@@UAAXJ@Z
void c_texture_camera_view::compute_visibility(long player_window_index)
{
    c_texture_camera_view *view = this;
    if (render_texture_camera_get_render_mode() == _render_texture_camera_mode_object)
    {
        long object_index = render_texture_camera_get_target_object_index();
        if (object_index != -1)
            render_visibility_add_object_to_items(object_index, player_window_index, true, true);
    }
    else
    {
        s_cluster_reference starting_cluster;
        unsigned short invalid_cluster = 0xffff;
        memcpy(&starting_cluster, &invalid_cluster, sizeof(starting_cluster));
        view->get_starting_cluster(&starting_cluster);
        render_visibility_camera_collection_compute(view->get_render_camera(), starting_cluster, view->get_render_projection(),
            view->m_user_index, player_window_index, (view->m_flags & FLAG(_render_cluster_only_bit)) != 0);
    }
}

static __forceinline void render_texture_camera_view_begin(rectangle2d rectangle, rectangle2d rectangle2)
{
    c_rasterizer::set_viewport(rectangle, 0.0f, 1.0f);
    g_rasterizer_last_rectangles.viewport = rectangle;
    c_rasterizer::set_scissor_rect(&rectangle2);
    g_rasterizer_last_rectangles.scissor = rectangle2;
}
// @address 0x460220 ?render_setup_internal@c_lightmap_shadows_view@@QBAXXZ
void c_lightmap_shadows_view::render_setup_internal() const
{
    render_texture_camera_view_begin(get_rasterizer_camera()->render_pixel_bounds, get_rasterizer_camera()->render_pixel_bounds);
    render_setup_window(get_rasterizer_camera(), get_rasterizer_projection());
}

struct render_structure_globals;
static __forceinline void render_texture_camera_structure_reset()
{
    g_render_structure_globals.render_cluster_part_count = 0;
    g_render_structure_globals.render_instance_part_count = 0;
    g_render_structure_globals.marker_index = -1;
    g_cluster_sorted_order.m_count = 0;
    g_render_structure_globals.stack_b[5] = -1;
    g_render_structure_globals.last_instance_definition_index = -1;
    g_render_structure_globals.last_structure_instance_index = -1;
}
static __forceinline void render_texture_camera_structure_push()
{
    ++g_render_structure_globals.marker_index;
    g_render_structure_globals.cluster_markers[g_render_structure_globals.marker_index] =
        g_render_structure_globals.render_cluster_part_count;
    g_render_structure_globals.instance_markers[g_render_structure_globals.marker_index] =
        g_render_structure_globals.render_instance_part_count;
}
static __forceinline void render_texture_camera_structure_pop()
{
    --g_render_structure_globals.marker_index;
    g_render_structure_globals.render_cluster_part_count =
        g_render_structure_globals.cluster_markers[g_render_structure_globals.marker_index + 1];
    g_cluster_sorted_order.m_count = (unsigned short)g_render_structure_globals.render_cluster_part_count;
    g_render_structure_globals.render_instance_part_count =
        g_render_structure_globals.instance_markers[g_render_structure_globals.marker_index + 1];
}
static __forceinline void render_texture_camera_object_reset()
{
    s_render_object_globals *g = g_render_object_globals;
    g->object_render_context_count = 0;
    g->total_context_mesh_part_count = 0;
    g->marker_index = -1;
    g->currently_adding_to_context = false;
}
static __forceinline void render_texture_camera_object_push()
{
    s_render_object_globals *g = g_render_object_globals;
    ++g->marker_index;
    g->object_render_context_starting_index[g->marker_index] = g->object_render_context_count;
    g->context_mesh_part_starting_index[g->marker_index] = g->total_context_mesh_part_count;
}
static __forceinline void render_texture_camera_object_pop()
{
    s_render_object_globals *g = g_render_object_globals;
    --g->marker_index;
    g->object_render_context_count = g->object_render_context_starting_index[g->marker_index + 1];
    g->total_context_mesh_part_count = g->context_mesh_part_starting_index[g->marker_index + 1];
}


// @address 0x47dc78 texture_camera_view_render_texture_camera
extern "C" void texture_camera_view_render_texture_camera(c_texture_camera_view *view, long player_window_index)
{
    render_prepare_for_window(player_window_index, view->user_index);
    c_visible_items::clear_all();
    c_transparency_renderer::m_current_marker_index = -1;
    c_transparency_renderer::m_total_transparent_count = 0;
    render_texture_camera_object_reset();
    render_texture_camera_structure_reset();
    c_transparency_renderer::transparent_sorted_order.clear();
    c_visible_items::push_marker();
    render_texture_camera_object_push();
    c_transparency_renderer::push_marker();
    render_texture_camera_structure_push();
    view->compute_visibility(player_window_index);
    view->render_submit_visibility();
    view->render();
    render_texture_camera_structure_pop();
    c_transparency_renderer::pop_marker();
    render_texture_camera_object_pop();
    c_visible_items::pop_marker();
}

// ===== 0x466870 c_texture_camera_view::render =====
struct D3DDevice;
struct D3DSurface;


// @address 0x47d630 ?render_submit_visibility@c_texture_camera_view@@UAAXXZ
void c_texture_camera_view::render_submit_visibility()
{
    bool visible = (m_flags & FLAG(_render_transparents_bit)) != 0;
    ::c_structure_renderer::submit_visibility(visible);
    ::c_object_renderer::submit_visibility(visible ? FLAG(_submit_visibility_transparents) | FLAG(_submit_visibility_treat_active_camo_as_opaque) : 0);
}










extern "C" {
// @address 0x8e68a7 c_texture_camera_view::m_is_rendering_texture_camera
unsigned char c_texture_camera_view::m_is_rendering_texture_camera;
// @address 0x75a15c g_render_method_submit_cached_definition_index
// @address 0x83f770 g_view_stack

// @address 0x750e44 g_texture_cam_exposure
float g_texture_cam_exposure = 1.0f;
// @address 0x750e48 g_texture_cam_illum_scale
float g_texture_cam_illum_scale = 1.0f;
}
// @address 0x7dc02c c_rasterizer::m_albedo_texture
c_rasterizer_texture_ref c_rasterizer::m_albedo_texture;
// @address 0x7dc030 c_rasterizer::m_normal_texture
c_rasterizer_texture_ref c_rasterizer::m_normal_texture;

// @rdata 0x820222ec
static const float k_render_texture_camera_one = 1.0f;
// @rdata 0x82022578
static const float k_render_texture_camera_zero = 0.0f;

static __forceinline void render_texture_camera_build_simple_lights(c_lights_view *lights)
{
    lights->fade_and_process_highest_priority_visible_lights(lights->m_user_index, 0, c_performance_throttles::m_current_throttles.gpu_dynamic_light_max_count, 0, 1, lights->exposure,
        add_simple_light_callback);
}

static __forceinline void render_texture_camera_restore_viewport_and_scissor()
{
    c_rasterizer::set_viewport(g_rasterizer_last_rectangles.viewport, k_render_texture_camera_zero, k_render_texture_camera_one);
    c_rasterizer::set_scissor_rect(&g_rasterizer_last_rectangles.scissor);
}

static __forceinline void render_texture_camera_clear_simple_lights(c_lights_view *lights, long user_index)
{
    lights->m_simple_light_count = 0;
    memset(lights->simple_light_data, 0, sizeof(lights->simple_light_data));
    lights->m_user_index = user_index;
}

static __forceinline void render_texture_camera_submit_simple_lights(c_lights_view *lights)
{
    c_lights_view::submit_light_draw_list_to_shader(lights->simple_light_data, lights->m_simple_light_count);
}

static __forceinline void render_texture_camera_set_albedo_buffer_source_texture(c_rasterizer_texture_ref albedo, c_rasterizer_texture_ref normal)
{
    c_rasterizer::m_albedo_texture = albedo;
    c_rasterizer::m_normal_texture = normal;
}

static __forceinline void render_texture_camera_render_lights(c_lights_view *lights, long user_index,
    long window_index, D3DSurface *surface_a, D3DSurface *surface_b, D3DSurface *surface_c)
{
    lights->render_target1 = surface_b;
    lights->render_target0 = surface_a;
    lights->m_user_index = user_index;
    lights->depth_stencil = surface_c;
    const s_performance_throttles &settings = c_performance_throttles::m_current_throttles;
    lights->fade_and_process_highest_priority_visible_lights(lights->m_user_index, window_index, settings.cpu_dynamic_light_max_count, 1, 0, lights->exposure, (void (*)(int, int, float,
        void *))render_cpu_light_callback);
}

// TU2 (12070): guessed name. rasterizer_setup_render_target_globals_with_exposure with the texture camera's own exposure and
// 7 stops, except the alpha multiplier (w) is a fixed 1.0. c_texture_camera_view::render calls it instead when
// g_user_interface_is_alternate_title is set.
// @address 0x45fbd8 render_texture_camera_set_exposure_constants
static void render_texture_camera_set_exposure_constants()
{
    float exposure = g_texture_cam_exposure;
    float multiplier = g_texture_cam_illum_scale;

    real_vector4d constants;
    constants.n[0] = exposure;
    constants.n[1] = (float)pow(2.0, 7.0);
    constants.n[2] = c_rasterizer::get_render_target_alpha_multiplier(1);
    constants.n[3] = k_render_texture_camera_one;
    g_rasterizer_device->SetVertexShaderConstantF(232, (const float *)&constants, 1);
    g_rasterizer_device->SetPixelShaderConstantF(0, (const float *)&constants, 1);

    real_vector4d scale;
    scale.n[0] = multiplier;
    scale.n[1] = exposure * multiplier;
    scale.n[3] = k_render_texture_camera_zero;
    scale.n[2] = k_render_texture_camera_zero;
    g_rasterizer_device->SetVertexShaderConstantF(239, (const float *)&scale, 1);
    g_rasterizer_device->SetPixelShaderConstantF(12, (const float *)&scale, 1);

    int flags[2];
    flags[0] = c_rasterizer::g_LDR_render_mode == c_rasterizer::_render_mode_gamma2 && !c_rasterizer::g_HDR_alpha_blend;
    flags[1] = c_rasterizer::g_HDR_render_mode == c_rasterizer::_render_mode_gamma2 && !c_rasterizer::g_HDR_alpha_blend;
    g_rasterizer_device->SetPixelShaderConstantB(14, flags, 2);
}

// @address 0x47d678 ?render@c_texture_camera_view@@UAAXXZ
void c_texture_camera_view::render()
{
    c_texture_camera_view *view = this;
    c_rasterizer_texture_ref texture;

    c_texture_camera_view::m_is_rendering_texture_camera = 1;
    c_view::begin(this);
    g_render_method_submit_cached_definition_index = -1;
    c_rasterizer::set_render_target(2, c_rasterizer::_surface_none);
    c_rasterizer::set_render_target(3, c_rasterizer::_surface_none);
    if (view->m_flags & FLAG(_render_static_lighting_bit))
    {
        render_texture_camera_clear_simple_lights(&view->m_lights_view, 0);
        view->m_lights_view.exposure = scripted_exposure_game_globals->m_light_intensity_scale;
        if (view->m_flags & FLAG(_render_dynamic_lights_bit))
            render_texture_camera_build_simple_lights(&view->m_lights_view);
        c_rasterizer::end_high_quality_blend();
        D3DDevice_SetRenderTarget_External(c_rasterizer::get_device(), 0, view->m_albedo_surface);
        D3DDevice_SetRenderTarget_External(c_rasterizer::get_device(), 1, view->m_normal_surface);
        rasterizer_set_depth_stencil_surface_direct(view->m_depth_surface);
        c_rasterizer::clear(c_rasterizer::_clear_zbuffer | ((view->m_flags & FLAG(_render_clear_albedo_buffer_bit)) ? c_rasterizer::_clear_target : 0), 0x80808080, k_render_texture_camera_one, 0);
        if (view->m_flags & FLAG(_render_objects_bit))
            c_object_renderer::render_albedo(FLAG(_render_object_mesh_part_lit_bit));
        if (view->m_flags & FLAG(_render_structure_bit))
            c_structure_renderer::render_albedo();
        if (view->m_flags & FLAG(_render_objects_bit))
            object_renderer_submit_and_render_sky(_entry_point_default, view->player_window_index);
        c_player_view::render_albedo_decals((view->m_flags >> _render_objects_bit) & 1, 0);
        D3DDevice_SetRenderTarget_External(c_rasterizer::get_device(), 0, view->m_albedo_surface);
        D3DDevice_SetRenderTarget_External(c_rasterizer::get_device(), 1, view->m_normal_surface);
        render_texture_camera_restore_viewport_and_scissor();
        c_rasterizer::begin_high_quality_blend();
        texture = view->m_albedo_texture;
        c_rasterizer::resolve_entire_surface(texture, 0);
        texture = view->m_normal_texture;
        c_rasterizer::resolve_entire_surface(texture, 1);
        D3DDevice_SetRenderTarget_External(c_rasterizer::get_device(), 0, view->m_render_surface);
        render_texture_camera_set_albedo_buffer_source_texture(view->m_albedo_texture, view->m_normal_texture);
        render_method_submit_single_extern(_render_method_extern_texture_global_target_texaccum);
        render_method_submit_single_extern(_render_method_extern_texture_global_target_normal);
        c_rasterizer::set_render_target(1, c_rasterizer::_surface_none);
        if (render_texture_camera_get_render_mode() == _render_texture_camera_mode_object || (view->m_flags & FLAG(_render_clear_lighting_buffer_bit)))
            c_rasterizer::clear(c_rasterizer::_clear_target, 0, k_render_texture_camera_one, 0);
        if (g_user_interface_is_alternate_title)
            render_texture_camera_set_exposure_constants();
        else
            rasterizer_setup_render_target_globals_with_exposure(g_texture_cam_exposure, g_texture_cam_illum_scale, 7.0f, false);
        c_rasterizer::end_high_quality_blend();
        render_texture_camera_submit_simple_lights(&view->m_lights_view);
        c_rasterizer::set_using_albedo_sampler(true);
        if (view->m_flags & FLAG(_render_objects_bit))
            c_object_renderer::render_static_lighting(FLAG(_render_object_mesh_part_lit_bit));
        if (view->m_flags & FLAG(_render_structure_bit))
            structure_renderer_render_static_lighting();
        if (view->m_flags & FLAG(_render_objects_bit))
            object_renderer_submit_and_render_sky(_entry_point_albedo, view->player_window_index);
        c_rasterizer::begin_high_quality_blend();
    }
    else if (view->m_flags & FLAG(_render_shadow_generate_bit))
    {
        D3DDevice_SetRenderTarget_External(c_rasterizer::get_device(), 0, view->m_render_surface);
        rasterizer_set_depth_stencil_surface_direct(view->m_depth_surface);
        c_rasterizer::clear(31, 0xffffffff, k_render_texture_camera_one, 0);
        if (view->m_flags & FLAG(_render_structure_bit))
            structure_renderer_render_shadows_generate(c_rasterizer::_z_buffer_mode_shadow_generate);
        if (view->m_flags & FLAG(_render_objects_bit))
        {
            c_object_renderer::render_shadows_generate(c_rasterizer::_z_buffer_mode_shadow_generate);
        }
    }

    if (view->m_flags & FLAG(_render_dynamic_lights_bit))
        render_texture_camera_render_lights(&view->m_lights_view, view->user_index, view->player_window_index, view->m_render_surface, 0, view->m_depth_surface);
    if (view->m_flags & FLAG(_render_lightmap_shadows_bit))
        player_view_render_lightmap_shadows(this);
    if ((view->m_flags & FLAG(_render_static_lighting_bit)) && (view->m_flags & FLAG(_render_transparents_bit)))
    {
        render_texture_camera_submit_simple_lights(&view->m_lights_view);
        c_rasterizer::set_using_albedo_sampler(false);
        unsigned int window_index = view->player_window_index;
        unsigned short count = (unsigned short)c_transparency_renderer::m_total_transparent_count;
        long index = ++c_transparency_renderer::m_current_marker_index;
        render_texture_camera_object_push();
        c_transparency_renderer::m_markers[index].starting_transparent_index = count;
        c_transparency_renderer::transparent_sorted_order.set_count(count);
        c_visible_items::push_marker();
        c_visibility_collection::expand_sky_object(window_index);
        ::c_object_renderer::submit_visibility(FLAG(_submit_visibility_transparents));
        render_player_view_sort_transparents();
        c_transparency_renderer::render(true);
        c_visible_items::pop_marker();
        c_transparency_renderer::pop_marker();
        render_texture_camera_object_pop();
        render_player_view_sort_transparents();
        c_transparency_renderer::render(true);
        c_rasterizer::set_using_albedo_sampler(true);
    }
    if ((view->m_flags & FLAG(_render_callback_bit)) && view->m_render_callback != 0)
        view->m_render_callback(view->m_callback_user_data);

    texture = view->m_texture;
    c_rasterizer::resolve_entire_surface(texture, 0);
    c_rasterizer::m_albedo_texture.clear();
    c_rasterizer::m_normal_texture.clear();
    g_render_method_submit_cached_definition_index = -1;
    c_view::end();
    c_texture_camera_view::m_is_rendering_texture_camera = 0;
}


extern "C" {
}

// @address 0x47d458 ?render_setup@c_texture_camera_view@@UAAXXZ
void c_texture_camera_view::render_setup()
{
    c_texture_camera_view *view = this;
    render_texture_camera_view_begin(view->get_rasterizer_camera()->render_pixel_bounds, view->get_rasterizer_camera()->render_pixel_bounds);
    render_setup_window(view->get_rasterizer_camera(), view->get_rasterizer_projection());
    particle_system_begin_view(view->user_index);
    s_cluster_reference cluster;
    view->get_starting_cluster(&cluster);
    atmosphere_fog_interface_compute_cluster_weights(cluster, &view->get_rasterizer_camera()->position);
    c_atmosphere_fog_interface::m_last_custom_index = -1;
    s_weighted_atmosphere_parameters parameters;
    parameters.atmosphere_enabled = false;
    memset(&parameters.sun_intensity, 0, sizeof(parameters) - offsetof(s_weighted_atmosphere_parameters, sun_intensity));
    c_atmosphere_fog_interface::populate_atmosphere_parameters(cluster, &parameters);
    memcpy(&c_atmosphere_fog_interface::m_default_parameters, &parameters, sizeof(parameters));
    c_atmosphere_fog_interface::m_last_custom_index = -2;
    c_atmosphere_fog_interface::set_constant(&c_atmosphere_fog_interface::m_default_parameters, true, true);
    if (c_atmosphere_fog_interface::m_last_custom_index != -2)
    {
        c_atmosphere_fog_interface::m_last_custom_index = -2;
        c_atmosphere_fog_interface::set_constant(&c_atmosphere_fog_interface::m_default_parameters, true, true);
    }
}

extern "C" {
// @address 0x750e40 g_texture_camera_near_plane
float g_texture_camera_near_plane = 0.001f;
}
// @address 0x47d2f0 ?setup_camera@c_texture_camera_view@@QAAXPBUs_observer_result@@J@Z
void c_texture_camera_view::setup_camera(const s_observer_result *observer, long user_index)
{
    render_camera *camera = &rasterizer_camera;
    m_user_index = -1;
    memset(&this->player_window_index, 0, 7 * sizeof(long));
    long width = 0;
    long height = 0;
    player_window_count = 1;
    m_texture.get_width_height(0, &width, &height);
    camera->render_pixel_bounds.x0 = camera->render_title_safe_pixel_bounds.x0 =
        camera->window_pixel_bounds.x0 = camera->window_title_safe_pixel_bounds.x0 = 0;
    camera->render_pixel_bounds.y0 = camera->render_title_safe_pixel_bounds.y0 =
        camera->window_pixel_bounds.y0 = camera->window_title_safe_pixel_bounds.y0 = 0;
    camera->display_pixel_bounds.x0 = 0;
    camera->display_pixel_bounds.y0 = 0;
    camera->display_pixel_bounds.x1 = 430;
    camera->display_pixel_bounds.y1 = 240;
    camera->render_pixel_bounds.x1 = camera->render_title_safe_pixel_bounds.x1 =
        camera->window_pixel_bounds.x1 = camera->window_title_safe_pixel_bounds.x1 = (short)width;
    camera->render_pixel_bounds.y1 = camera->render_title_safe_pixel_bounds.y1 =
        camera->window_pixel_bounds.y1 = camera->window_title_safe_pixel_bounds.y1 = (short)height;
    render_camera_build(camera, observer);
    float camera_value = observer->vertical_field_of_view;
    float &field_of_view_output = camera->vertical_field_of_view;
    camera->field_of_view_scale = observer->field_of_view_scale;
    camera->mirrored = false;
    camera->enlarge_view = false;
    field_of_view_output = camera_value;
    camera_value = g_texture_camera_near_plane;
    if (!(camera_value > 0.001f))
        camera_value = 0.001f;
    camera->z_near = camera_value;
    real_rectangle2d bounds;
    render_camera_build_viewport_frustum_bounds(camera, &bounds);
#if !defined(_XBOX) || defined(__clang__)
    if (g_reflection_capturing) // the side of a cube is square, not 16:9
        render_camera_build_projection(camera, &bounds, &rasterizer_projection, 1.0f);
    else
#endif
    render_camera_build_projection(camera, &bounds, &rasterizer_projection, tls_render_texture_camera_globals()->aspect_ratio);
    memcpy(&m_render_camera, camera, sizeof(render_camera));
    memcpy(&m_render_projection, &rasterizer_projection, sizeof(render_projection));
}
