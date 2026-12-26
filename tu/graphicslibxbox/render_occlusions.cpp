// graphicslibxbox/render_occlusions.obj: from the records 0x17eaf8 0x46a2b0 0x46a390
// @flags /TP /O2 /Oc
#include "render/render_object_storage.h"
#include "render/render_view_stack_globals.h"
#include "render/render_lightmap_shadows_calls.h"
#include "rasterizer/rasterizer_viewport_state.h"
#include "cseries/long_sort.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include <xtl.h>
#include <math.h>
#include <string.h>
#include "cseries/cseries.h"
#include "scenario/scenario.h"
#include "render/render_structure.h"
#include "visibility/visibility_projection_types.h"
#include "render/shader_reference_types.h"
#include "visibility/visibility_globals.h"


#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "visibility/visibility_collection_types.h"
#include "visibility/visibility_collection.h"
#include "render/render_structure_globals_types.h"
#include "render/render_object_globals_types.h"

#include "rasterizer/rasterizer_vertex_definitions.h"
#include "render_methods/render_method_definitions.h"

#include "render/structure_renderer.h"


#include "render/views/occlusion_view.h"

#include "render/render_transparents.h"
#include "effects/effects_globals.h"
#include "visibility/visibility_region_types.h"
#include "render/render_occlusions.h"
#include "cubemaps/cubemap_sample.h"



// @address 0x83f770 g_view_stack
// @address 0x8e68d0 ?x_projection_bounds@c_occlusion_view@@2Us_oriented_bounding_box@@A
__declspec(align(8)) s_oriented_bounding_box c_occlusion_view::x_projection_bounds;



// @address 0x18eb70 rasterizer_setup_targets_shadow_generate
void rasterizer_setup_targets_shadow_generate(long clear_targets, long resolve_width, long resolve_height)
{
    c_rasterizer::set_depth_stencil_surface(c_rasterizer::_surface_shadow_1);
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_none);
    c_rasterizer::set_render_target(1, c_rasterizer::_surface_none);
    c_rasterizer::set_render_target(2, c_rasterizer::_surface_none);
    c_rasterizer::set_render_target(3, c_rasterizer::_surface_none);
    g_render_method_submit_cache = k_default_render_method_submit_cache;
    D3DDevice_SetPixelShader(c_rasterizer::get_device(), 0);
    c_rasterizer::end_high_quality_blend();
    rectangle2d bounds;
    bounds.y0 = 0;
    bounds.x0 = 0;
    bounds.x1 = resolve_width;
    bounds.y1 = resolve_height;
    c_rasterizer::set_viewport(bounds, 0.0f, 1.0f);
    c_rasterizer::clear(c_rasterizer::_clear_zbuffer, -1, 1.0f, 0);
    c_rasterizer::set_viewport(g_rasterizer_last_rectangles.viewport, 0.0f, 1.0f);
    c_rasterizer::set_scissor_rect(&g_rasterizer_last_rectangles.scissor);
}


extern "C" {
}


// @address 0x4810d0 ?compute_visibility@c_occlusion_view@@UAAXPBTreal_point3d@@@Z
void c_occlusion_view::compute_visibility(const real_point3d *main_camera_position)
{
    s_visibility_input buffer;
    c_visibility_collection collection(&buffer);
    float separation = sqrtf(
        m_projection_bounds.m_extents.j * m_projection_bounds.m_extents.j
        + m_projection_bounds.m_extents.k * m_projection_bounds.m_extents.k);
    long structure_bsp_index;
    long leaf_index = scenario_leaf_index_from_point(main_camera_position, &structure_bsp_index);
    s_cluster_reference cluster_reference;
    if (leaf_index != NONE)
        cluster_reference = scenario_cluster_reference_from_leaf_index(structure_bsp_index, leaf_index);
    else
        cluster_reference_invalidate(&cluster_reference);
    collection.compute(_visibility_collection_type_lightmap_shadow, FLAG(_visibility_collection_ignore_objects_bit), 0, 0, main_camera_position, separation,
            g_visibility_globals.collection_input->visible_items_marker_index, cluster_reference,
            g_visibility_globals.collection_input->user_index,
            g_visibility_globals.collection_input->player_window_index);
}

static __forceinline void render_occlusions_push_structure_marker()
{
    render_structure_globals *globals = &g_render_structure_globals;
    ++globals->marker_index;
    globals->cluster_markers[globals->marker_index] = globals->render_cluster_part_count;
    globals->instance_markers[globals->marker_index] = globals->render_instance_part_count;
}

static __forceinline void render_occlusions_pop_structure_marker()
{
    --g_render_structure_globals.marker_index;
    g_render_structure_globals.render_cluster_part_count =
        g_render_structure_globals.cluster_markers[g_render_structure_globals.marker_index + 1];
    g_cluster_sorted_order.m_count = (unsigned short)g_render_structure_globals.render_cluster_part_count;
    g_render_structure_globals.render_instance_part_count =
        g_render_structure_globals.instance_markers[g_render_structure_globals.marker_index + 1];
}

static __forceinline void render_occlusions_push_object_marker()
{
    s_render_object_globals *globals = g_render_object_globals;
    ++globals->marker_index;
    globals->object_render_context_starting_index[globals->marker_index] = globals->object_render_context_count;
    globals->context_mesh_part_starting_index[globals->marker_index] = globals->total_context_mesh_part_count;
}

static __forceinline void render_occlusions_pop_object_marker()
{
    s_render_object_globals *globals = g_render_object_globals;
    --globals->marker_index;
    globals->object_render_context_count = globals->object_render_context_starting_index[globals->marker_index + 1];
    globals->total_context_mesh_part_count = globals->context_mesh_part_starting_index[globals->marker_index + 1];
}

static __forceinline void render_occlusions()
{
    c_rasterizer::set_z_buffer_mode(c_rasterizer::_z_buffer_mode_write);
    D3DDevice_SetRenderState_CullMode(c_rasterizer::get_device(), 0);
    D3DDevice_SetRenderState_ColorWriteEnable(c_rasterizer::get_device(), 15);
    long first = g_render_structure_globals.cluster_markers[g_render_structure_globals.marker_index];
    unsigned long count = (unsigned short)g_cluster_sorted_order.m_count - first;
    if (count >= 2)
        templated_sort<short>::qsort(&g_cluster_sorted_order.m_order[first], count, cluster_sort_proc, (const void *)g_cluster_sorted_order.m_context);
    c_structure_renderer::render_cluster_parts(_entry_point_shadow_generate, FLAG(_render_structure_mesh_part_shadow_casting_bit));
}

// @address 0x4811b0 ?render@c_occlusion_view@@UAAXPBTreal_point3d@@@Z
void c_occlusion_view::render(const real_point3d *main_camera_position)
{
    c_visible_items::push_marker();
    memcpy(&m_projection_bounds, &x_projection_bounds, sizeof(m_projection_bounds));
    compute_visibility(main_camera_position);
    setup_camera(c_rasterizer::render_globals.k_shadow_resolution, c_rasterizer::render_globals.k_shadow_resolution);
    render_setup();
    render_occlusions_push_structure_marker();
    render_occlusions_push_object_marker();
    render_submit_visibility();
    c_view::begin(this);
    rasterizer_setup_targets_shadow_generate(1, c_rasterizer::render_globals.k_shadow_resolution, c_rasterizer::render_globals.k_shadow_resolution);
    render_occlusions();
    c_rasterizer::resolve_surface(c_rasterizer::_surface_shadow_1, 4, 0, 0, 0);
    c_view::end();
    c_rasterizer::clear_sampler_textures(0xffff);
    render_occlusions_pop_object_marker();
    render_occlusions_pop_structure_marker();
    c_visible_items::pop_marker();
}
