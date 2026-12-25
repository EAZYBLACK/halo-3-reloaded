#ifndef RENDER_RENDER_STRUCTURE_H
#define RENDER_RENDER_STRUCTURE_H

#include "render_methods/render_method_definitions.h"
#include "render/render_structure_globals_types.h"
#include "render/render_transparents.h"
#include "render/structure_renderer.h"

// Functions defined in tu/graphicslibxbox/render_structure.cpp.

bool cluster_sort_proc(short first_index, short second_index, const void *data);
extern "C" void structure_renderer_render_static_lighting();

struct render_structure_globals;

extern "C" void structure_renderer_render_instance_mesh_part(long instance_mesh_part_index, long entry_point, long mesh_part_mask);

// Data defined in tu/graphicslibxbox/render_structure.cpp that other units use.
extern render_structure_globals g_render_structure_globals;
struct s_render_cluster_part;
template<class t_element, long k_maximum_count> class c_sorter;
extern c_sorter<s_render_cluster_part, 512> g_cluster_sorted_order;
extern "C" void structure_renderer_render_lights(e_entry_point entry_point);

inline void c_structure_renderer::reset()
{
    g_render_structure_globals.render_cluster_part_count = 0;
    g_render_structure_globals.render_instance_part_count = 0;
    g_render_structure_globals.marker_index = -1;
    g_cluster_sorted_order.m_count = 0;
    g_render_structure_globals.stack_b[5] = -1;
    g_render_structure_globals.last_instance_definition_index = -1;
    g_render_structure_globals.last_structure_instance_index = -1;
}

#endif // RENDER_RENDER_STRUCTURE_H
