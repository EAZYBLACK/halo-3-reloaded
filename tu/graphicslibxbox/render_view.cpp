// graphicslibxbox/render_view.obj: from the records 0x148798 0x153e00 0x17e710 0x17e848 0x18f918 0x191318 0x449278 0x449280 0x4493e8 0x449470 0x44dd68 0x44ded8
// @flags /TP /O2 /Oc
#include "camera/observer_globals_types.h"
#include "rasterizer/rasterizer_viewport_state.h"
#include "render/render_camera_types.h"
#include "objects/object_reference_types.h"
#include "cseries/crt_xdk.h"
#include "math/real_math_types.h"
#include <string.h>
#include <ppcintrinsics.h>
#include "scenario/scenario.h"
#include "rasterizer/rasterizer_main.h"
#include "render/render_cameras.h"
#include "interface/user_interface.h"
#include "render/views/render_view.h"
#include "math/matrix_math.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "cache/cache_files.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "rasterizer/rasterizer_render_targets.h"
#include "rasterizer/rasterizer_globals.h"
#include "render/render_water_globals.h"
#include "scenario/scenario_tag.h"
#include "tag_files/tag_types.h"
#include "rasterizer/rasterizer.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "structures/structure_bsp_tag.h"
#include "scenario/scenario_access.h"
#include "cubemaps/cubemap_sample.h"
#include "render/render_view.h"
#include "render/views/world_view.h"
#include "render/views/texture_camera_view.h"
#include "render/views/occlusion_view.h"
#include "render/views/simple_view_types.h"
#include "render/camera_fx_settings_types.h"
#include "render/camera_fx_values.h"
#include "math/real_math.h"
#include "render/ui_view.h"
#include "cache/restricted_memory_regions_externs.h"
#include "render/camera_fx_settings.h"
#include "render/render_game_state.h"
#include "render/views/patchy_fog.h"
#include "render/views/world_view_types.h"
#include "render/views/lightmap_shadows_view.h"
#include "camera/observer_depth_of_field_types.h"
#include "math/real_math_trigonometry.h"
// @address 0x7f0f88 ?global_scenario@@3PAUscenario@@A
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x8c3f24 ?g_active_structure_bsp_mask@@3KA
// @address 0xab960 ?scenario_leaf_index_from_point@@YAJPBTreal_point3d@@PAJ@Z
// @address 0xae568 ?scenario_cluster_reference_from_leaf_index@@YA?AUs_cluster_reference@@JJ@Z
// @address 0x18c6f8 ?render_submit_visibility@c_occlusion_view@@UAAXXZ
// @address 0x473900 ?render_setup@c_lights_view@@UAAXXZ
// @address 0x1745b0 ?render@c_player_view@@UAAXXZ
// @address 0x83f590 g_rasterizer_last_rectangles

// @address 0x75a1ac ?g_view_stack_top@c_view@@0JA
long c_view::g_view_stack_top = -1;

// @address 0x83f770 g_view_stack
extern "C" { c_view *g_view_stack[4]; }

// @address 0x8e6738 ?x_current_player_view@c_player_view@@1PAV1@A
c_player_view *c_player_view::x_current_player_view;

struct s_observer_result;


template<typename T> static __forceinline const T &render_view_max(const T &a, const T &b)
{ return a > b ? a : b; }
template<typename T> static __forceinline const T &render_view_min(const T &a, const T &b)
{ return a < b ? a : b; }

__forceinline c_world_view::c_world_view()
{
    using_stored_cluster = 0;
    stored_cluster = invalid_cluster_reference_get();
}

// @address 0x163e70 ?get_starting_cluster@c_world_view@@QAAXPAUs_cluster_reference@@@Z
// match: 0x163e70: pointer __restrict qualifier prevents alias reload
void c_world_view::get_starting_cluster(s_cluster_reference *__restrict cluster_reference)
{
    long bsp_index;
    long leaf_index = scenario_leaf_index_from_point(&this->m_render_camera.position, &bsp_index);
    s_cluster_reference value;
    if (leaf_index != -1)
        value = scenario_cluster_reference_from_leaf_index(bsp_index, leaf_index);
    else
        *(unsigned short *)&value = (unsigned short)-1;
    *cluster_reference = value;
    if (cluster_reference->bsp_index != -1)
    {
        this->stored_cluster = *cluster_reference;
        this->using_stored_cluster = 0;
    }
    else
    {
        signed char previous_bsp_index = this->stored_cluster.bsp_index;
        this->using_stored_cluster = 1;
        long selected_index;
        if (previous_bsp_index != -1 && (g_active_structure_bsp_mask & (1 << previous_bsp_index)) != 0)
            selected_index = previous_bsp_index;
        else
            selected_index = global_structure_bsp_first_active_index_get();
        signed char selected_bsp = (signed char)selected_index;
        cluster_reference->bsp_index = selected_bsp;

        scenario *scenario = global_scenario;
        long zero = 0;
        scenario_structure_bsp_reference *entries = (scenario_structure_bsp_reference *)scenario->structure_bsp_references.address;
        scenario_structure_bsp_reference *entry = &entries[selected_bsp];
        bsp_index = this->stored_cluster.cluster_index;
        const structure_bsp *bsp = (const structure_bsp *)global_tag_instances[(unsigned short)entry->structure_bsp.index].definition;
        long upper = bsp->clusters.count - 1;
        cluster_reference->cluster_index = (unsigned char)render_view_min(render_view_max(bsp_index, zero), upper);
    }
}

// @address 0x1589c0 ?render_camera_build_viewport_frustum_bounds@@YA_NPBUrender_camera@@PATreal_rectangle2d@@@Z

// @address 0x460028 ?render_setup@c_occlusion_view@@UAAXXZ
void c_occlusion_view::render_setup()
{
    render_setup_internal();
}

// @address 0x460198 ?setup_camera@c_fullscreen_view@@QAAXPBUs_observer_result@@@Z
void c_fullscreen_view::setup_camera(const s_observer_result *observer)
{
    real_rectangle2d viewport_bounds;
    memset(&this->rasterizer_camera, 0, sizeof(render_camera));
    ::render_view_compute_fullscreen_bounds(&this->rasterizer_camera);
    render_camera_build(&this->rasterizer_camera, 0);
    render_camera_build_viewport_frustum_bounds(&this->rasterizer_camera, &viewport_bounds);
    render_camera_build_projection(&this->rasterizer_camera, &viewport_bounds, &this->rasterizer_projection, 0.0f);
    memcpy(&this->m_render_camera, &this->rasterizer_camera, sizeof(render_camera));
    memcpy(&this->m_render_projection, &this->rasterizer_projection, sizeof(render_projection));
}

// @address 0x460288 ?render_blank_frame@c_fullscreen_view@@SAXPBTreal_rgb_color@@@Z
void c_fullscreen_view::render_blank_frame(const real_rgb_color *background_color)
{
    float clear_color[4];
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_display);
    c_rasterizer::set_depth_stencil_surface(c_rasterizer::_surface_none);
    float alpha_multiplier = c_rasterizer::get_render_target_alpha_multiplier(0);
    float scale = 1.0f / alpha_multiplier;
    clear_color[0] = background_color->red * scale;
    clear_color[1] = background_color->green * scale;
    clear_color[2] = background_color->blue * scale;
    clear_color[3] = 1.0f;
    c_rasterizer::clearf(c_rasterizer::_clear_target, (const real_vector4d *)clear_color, 1.0f, 1);
}

// @address 0x5a46b8 _blkmov

// @address 0x464b80 ?set@c_camera_fx_values@@QAAXPBVc_camera_fx_settings@@@Z

void c_camera_fx_values::set(const c_camera_fx_settings *settings)
{
    this->set_exposure(settings->m_exposure.target);
    this->m_render_target_index = -1;
    this->m_previous_render_target_index = -1;
    this->m_prev_exposure = 0.0f;
    this->m_auto_exposure_sensitivity = settings->m_auto_exposure_sensitivity.target;
    this->m_exposure_anti_bloom = settings->m_exposure_anti_bloom.target;
    this->m_bloom_point = settings->m_bloom_point.target;
    this->m_bloom_inherent = settings->m_bloom_inherent.target;
    this->m_bloom_intensity = settings->m_bloom_intensity.target;
    this->m_bloom_large_color = settings->m_bloom_large_color.color;
    this->m_bloom_medium_color = settings->m_bloom_medium_color.color;
    this->m_bloom_small_color = settings->m_bloom_small_color.color;
    this->m_bling_intensity = settings->m_bling_intensity.target;
    this->m_bling_angle = settings->m_bling_angle.target;
    this->m_bling_count = settings->m_bling_count.target;
}

// @address 0xab0e0 ?normalize3d@@YAMPATreal_vector3d@@@Z
// @address 0x102468 ?matrix4x3_inverse@@YAXPBUreal_matrix4x3@@PAU1@@Z


// @address 0x18e788 ?setup_camera@c_lightmap_shadows_view@@QAAXJJ@Z
void c_lightmap_shadows_view::setup_camera(long shadow_resolution_x, long shadow_resolution_y)
{
    short pixel_width = (short)shadow_resolution_x;
    short pixel_height = (short)shadow_resolution_y;
    render_camera *camera = &rasterizer_camera;
    rectangle2d &title_bounds = camera->render_title_safe_pixel_bounds;
    title_bounds.x1 = pixel_width;
    camera->render_pixel_bounds.x1 = pixel_width;
    title_bounds.y1 = pixel_height;
    title_bounds.x0 = 0;
    camera->render_pixel_bounds.x0 = 0;
    title_bounds.y0 = 0;
    short *render_y = camera->render_pixel_bounds.n + 2;
    render_y[-2] = 0;
    render_y[0] = pixel_height;
    point_from_line3d(&m_projection_bounds.m_transform.position, &m_projection_bounds.m_transform.forward,
        -2.0f * m_projection_bounds.m_extents.i, &camera->position);
    const real_vector3d *forward = &m_projection_bounds.m_transform.forward;
    camera->forward = *forward;
    const real_vector3d *up = &m_projection_bounds.m_transform.up;
    camera->up = *up;
    camera->z_near = m_projection_bounds.m_extents.i;
    camera->z_far = m_projection_bounds.m_extents.i * 2.0f + camera->z_near;
    camera->mirrored = false;
    camera->enlarge_view = false;
    camera->vertical_field_of_view = 0.0055555557f;
    camera->field_of_view_scale = 1.0f;
    render_camera_build_orthogonal_projection(&m_projection_bounds, &camera->render_pixel_bounds, &rasterizer_projection);
    memcpy(&m_render_camera, camera, sizeof(m_render_camera));
    memcpy(&m_render_projection, &rasterizer_projection, sizeof(m_render_projection));
}

// match: 0x18e8c0: the shared cross_product3d swaps one fmadds pair in this function.
static __forceinline real_vector3d *render_view_cross_product3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    result->i = a->j * b->k - a->k * b->j;
    result->j = a->k * b->i - a->i * b->k;
    result->k = a->i * b->j - a->j * b->i;
    return result;
}

// @address 0x18e8c0 ?render_camera_build_orthogonal_projection@@YAXPBUs_oriented_bounding_box@@PBTrectangle2d@@PAUrender_projection@@@Z
void render_camera_build_orthogonal_projection(
    const s_oriented_bounding_box *camera, const rectangle2d *render_pixel_bounds, render_projection *projection)
{
    real_vector3d forward = camera->m_transform.forward;
    real_vector3d left;
    real_vector3d up;
    render_view_cross_product3d(&forward, &camera->m_transform.up, &left);
    render_view_cross_product3d(&left, &forward, &up);
    normalize3d(&left);
    normalize3d(&up);
    normalize3d(&forward);

    projection->view_to_world.forward = left;
    projection->view_to_world.left = up;
    projection->view_to_world.up = forward;
    point_from_line3d(&camera->m_transform.position, &camera->m_transform.forward, -camera->m_extents.i, &projection->view_to_world.position);
    projection->view_to_world.scale = 1.0f;
    matrix4x3_inverse(&projection->view_to_world, &projection->world_to_view);

    float window_width = render_pixel_bounds->x1 - render_pixel_bounds->x0;
    projection->world_to_screen_size.i = window_width / (2.0f * camera->m_extents.j);
    projection->world_to_screen_size.j = (float)(render_pixel_bounds->y1 - render_pixel_bounds->y0) / (2.0f * camera->m_extents.k);
    projection->projection_bounds.y0 = -1.0f;
    projection->projection_bounds.x0 = -1.0f;
    projection->projection_bounds.y1 = 1.0f;
    projection->projection_bounds.x1 = 1.0f;

    float z_near = 0.0f;
    float z_far = camera->m_extents.i * 2.0f;
    memset(projection->projection_matrix, 0, sizeof(projection->projection_matrix));
    projection->projection_matrix[0][0] = 1.0f / camera->m_extents.j;
    projection->projection_matrix[3][0] = (float)(-1.0 / (render_pixel_bounds->x1 - render_pixel_bounds->x0));
    projection->projection_matrix[1][1] = 1.0f / camera->m_extents.k;
    projection->projection_matrix[3][1] = (float)(1.0 / (render_pixel_bounds->y1 - render_pixel_bounds->y0));
    float z_range = z_far - z_near;
    projection->projection_matrix[2][2] = 1.0f / z_range;
    projection->projection_matrix[3][2] = -z_near / (z_far - z_near);
    projection->projection_matrix[3][3] = 1.0f;
}

// @address 0x1a0ff8 ?render@c_ui_view@@UAAXXZ
void c_ui_view::render()
{
    rectangle2d window_bounds;
    int widescreen = rasterizer_get_is_widescreen()->fIsWideScreen;
    if (widescreen)
    {
        window_bounds.y0 = 0;
        window_bounds.x0 = 0;
        window_bounds.x1 = (short)c_rasterizer::render_globals.k_render_resolution_x;
        window_bounds.y1 = (short)c_rasterizer::render_globals.k_render_resolution_y;
    }
    else
    {
        window_bounds.y0 = 0;
        window_bounds.x0 = 0;
        window_bounds.x1 = 640;
        window_bounds.y1 = 480;
    }
    user_interface_render(-1, -1, _console_window, &window_bounds, m_render_surface, m_is_screenshot);
}

// @address 0x464cf0 ?initialize_for_new_map@s_render_game_state@@SAXXZ
void s_render_game_state::initialize_for_new_map()
{
    unsigned int users = 4;
    s_player_window *window = render_game_globals->player_window;
    // match: 0x464cf0: a separate value cursor keeps two induction registers.
    char *values = (char *)&window->m_camera_fx_values;
    do
    {
        window->m_camera_fx_settings.set_defaults(true);
        ((c_camera_fx_values *)values)->set(&window->m_camera_fx_settings);
        ++window;
        values += sizeof(*window);
    } while (--users != 0);
}

__forceinline c_patchy_fog::c_patchy_fog()
    {
        m_roll = 0.0f;
        m_closest_fog_z = 0.0f;
        m_distance_to_first_sheet = 0.0f;
        m_starting_sheet_attribute_index = 0;
        memset(m_lateral_offsets, 0, sizeof(m_lateral_offsets));
        memset(m_vertical_offsets, 0, sizeof(m_vertical_offsets));
        m_data.position = *global_origin3d;
        m_data.forward = *global_zero_vector3d;
        m_data.left = *global_zero_vector3d;
    }

__forceinline c_first_person_view::c_first_person_view() {}

__forceinline c_lightmap_shadows_view::c_lightmap_shadows_view() {}

struct s_render_game_state;

typedef char render_view_player_size[(sizeof(void *) != 4 || ((sizeof(c_player_view) == 0x29e0))) ? 1 : -1];

// @address 0x460030 ??0c_player_view@@QAA@XZ
c_player_view::c_player_view()
{
    XMemSet(&last_view_matrix, 0, sizeof(last_view_matrix));
    XMemSet(&last_projection_matrix, 0, sizeof(last_projection_matrix));
}

// @address 0x8e6714 g_antialiasing_mode
static __forceinline void render_view_set_viewport_and_scissor(rectangle2d viewport, rectangle2d scissor)
{
    c_rasterizer::set_viewport(viewport, 0.0f, 1.0f);
    g_rasterizer_last_rectangles.viewport = viewport;
    c_rasterizer::set_scissor_rect(&scissor);
    g_rasterizer_last_rectangles.scissor = scissor;
}
// @address 0x19f560 ui_view_setup_camera
extern "C" void ui_view_setup_camera(c_ui_view *view, long, long surface)
{
    render_camera *camera = &view->rasterizer_camera;
    view->m_render_surface = surface;
    render_view_compute_fullscreen_bounds(camera);
    render_camera_build(camera, 0);
    g_antialiasing_mode = 0;
    render_view_set_viewport_and_scissor(view->rasterizer_camera.render_pixel_bounds, view->rasterizer_camera.render_pixel_bounds);
    if (c_rasterizer::get_render_target(0) != view->m_render_surface) {
        c_rasterizer::set_render_target(0, (c_rasterizer::e_surface)view->m_render_surface);
        c_rasterizer::clear(c_rasterizer::_clear_target, 0, 0.0f, 0);
    }
}

extern "C" {
// @address 0x7df1b4 k_render_default_horizontal_fov
float k_render_default_horizontal_fov = 70.0f * 0.01745329252f;
// @address 0x75a244 global_z_far
}

static __forceinline float render_view_tangent(float angle)
{
    return (float)tan((double)angle);
}

static __forceinline float render_view_read_z_plane(const float *plane)
{
    return *plane;
}

static __forceinline void render_view_get_z_planes(float *near_plane, float *far_plane)
{
    *near_plane = render_view_read_z_plane(&global_z_near);
    *far_plane = render_view_read_z_plane(&global_z_far);
}

// @address 0x158808 render_camera_build
extern "C" void render_camera_build(render_camera *camera, const s_observer_result *observer)
{
    if (observer)
    {
        float field_of_view_scale = 0.785f;
        camera->position = observer->position;
        camera->forward = observer->forward;
        camera->up = observer->up;
        camera->vertical_field_of_view = observer->vertical_field_of_view;
        camera->field_of_view_scale = observer->field_of_view_scale;
        camera->vertical_field_of_view *= field_of_view_scale;
        camera->field_of_view_scale *= field_of_view_scale;
    }
    else
    {
        camera->position = *global_origin3d;
        camera->forward = *global_forward3d;
        camera->up = *global_up3d;
        rectangle2d bounds;
        bounds.y0 = 0;
        bounds.x0 = 0;
        bounds.x1 = (short)c_rasterizer::render_globals.k_render_resolution_x;
        bounds.y1 = (short)c_rasterizer::render_globals.k_render_resolution_y;
        float aspect_ratio = (float)bounds.x1 / (float)bounds.y1;
        camera->vertical_field_of_view = 2.0f * arctangent(render_view_tangent(0.5f * k_render_default_horizontal_fov) / aspect_ratio, 1.0f);
        camera->field_of_view_scale = 1.0f;
    }
    camera->mirrored = false;
    render_view_get_z_planes(&camera->z_near, &camera->z_far);
    camera->enlarge_view = false;
}

c_player_view c_player_view::x_global_player_views[4];

