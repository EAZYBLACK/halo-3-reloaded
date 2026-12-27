// graphicslibxbox/render_transparents.obj: from the records 0x9bcb8 0x17f810 0x463400 0x463558
// @flags /TP /O2 /Oc
// @address 0xaba90 ?plane3d_distance_to_point@@YAMPBUreal_plane3d@@PBTreal_point3d@@@Z
// @address 0x47a218 transparent_layer_and_z_sort_proc
// @address 0x858474 ?m_markers@c_transparency_renderer@@0PAUs_transparency_marker@@A
// @address 0x886ec0 ?transparents@c_transparency_renderer@@0V?$c_static_array@Us_transparent_types@@$0EAA@@@A
// @address 0x7df520 ?transparent_sorted_order@c_transparency_renderer@@0V?$c_sorter@Us_transparent_types@@$0EAA@@@A
// @address 0x8e68a8 g_transparent_sort_mode
// @address 0x74cb03 use_command_buffers
// @address 0x1152710 g_command_buffer_cache
#include <xtl.h>
#include <ppcintrinsics.h>
#define REAL_MATH_PLANE_DISTANCE_LINKAGE extern
#include "math/real_math.h"
#undef REAL_MATH_PLANE_DISTANCE_LINKAGE
#include "render/render_transparents.h"
#include "render/render_objects.h"
#include "render/render_structure.h"
#include "render/lighting_interface.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/xenon/command_buffer_cache.h"
#include "render/render_structure_globals_types.h"

s_transparency_marker c_transparency_renderer::m_markers[6];

// The sorter holds a link-time pointer to the transparent records, so it stays an
// aggregate with no constructor call.
c_static_array<s_transparent_types, c_transparency_renderer::k_maximum_transparent_count> c_transparency_renderer::transparents;
c_sorter<s_transparent_types, c_transparency_renderer::k_maximum_transparent_count> c_transparency_renderer::transparent_sorted_order = { { 0 }, 0, transparents.m_storage };

struct s_transparent_side_vote { float value; };

extern "C" bool transparent_layer_and_z_sort_proc(unsigned short index_a, unsigned short index_b, s_transparent_types *records)
{
    s_transparent_types *a = &records[index_a];
    s_transparent_types *b = &records[index_b];
    if (a->sort_layer != b->sort_layer)
        return a->sort_layer > b->sort_layer;
    if (g_transparent_sort_mode == _transparent_sort_method_point_plane_qsort && a->use_plane + b->use_plane == 1) {
        struct { real_point3d point; float pad; real_plane3d plane; } l;
        bool behind;
        bool in_front;
        if (a->use_plane) {
            l.point = b->centroid;
            l.plane = a->plane;
            in_front = false;
            behind = true;
        } else {
            l.point = a->centroid;
            l.plane = b->plane;
            in_front = true;
            behind = false;
        }
        float distance = l.point.x * l.plane.n.i + l.plane.n.j * l.point.y;
        distance += l.plane.n.k * l.point.z;
        if (distance - l.plane.d < 0.0f)
            return behind;
        return in_front;
    }
    return a->z_sort > b->z_sort;
}

// @address 0x18f888 ?render@c_transparency_renderer@@SAX_N@Z
void c_transparency_renderer::render(bool depth_test)
{
    if (use_command_buffers)
        render_objects_set_hiz_stencil_state(&g_command_buffer_cache);
    if (depth_test)
        ::c_rasterizer::set_z_buffer_mode(c_rasterizer::_z_buffer_mode_read);
    D3DDevice_SetRenderState_ColorWriteEnable(c_rasterizer::get_device(), 7);
    D3DDevice_SetRenderState_CullMode(c_rasterizer::get_device(), D3DCULL_CW);
    if (!g_render_structure_globals.lightmaps_available_on_all_active_bsps)
        c_lighting_interface::setup_default_lighting();
    long first_transparent = m_markers[m_current_marker_index].starting_transparent_index;
    long total_transparent_count = m_total_transparent_count;
    for (long transparent_index = first_transparent; transparent_index < total_transparent_count; ++transparent_index) {
        s_transparent_types *transparent = &transparents[transparent_sorted_order.get_order_entry(transparent_index)];
        transparent->render_callback(transparent->user_data, transparent->user_context);
    }
}

static __forceinline s_transparent_side_vote render_transparents_sign(float distance)
{
    s_transparent_side_vote result;
    result.value = (float)__fsel(distance, 1.0f, -1.0f);
    return result;
}

// @address 0x47a370 ?plane_location_testing@c_transparency_renderer@@SAJGG@Z
long c_transparency_renderer::plane_location_testing(unsigned short test_plane_order_index, unsigned short reference_plane_order_index)
{
    const s_transparent_types *a = &c_transparency_renderer::transparents[test_plane_order_index];
    const s_transparent_types *b = &c_transparency_renderer::transparents[reference_plane_order_index];
    float sum = 0.0f;
    for (long i = 0; i < 9; ++i)
        sum += render_transparents_sign(plane3d_distance_to_point(&b->plane, &a->anchor_points[i])).value;
    return (long)sum;
}
