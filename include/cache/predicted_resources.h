#ifndef CACHE_PREDICTED_RESOURCES_H
#define CACHE_PREDICTED_RESOURCES_H

#include "objects/cluster_reference.h"
#include "memory/wrapped_array.h"

// Functions defined in tu/blamlibxbox/predicted_resources.cpp.

class c_predicted_resources_material_collector;
class c_global_material_type;
class c_tag_resource_collector;
struct s_render_geometry;
struct s_tag_block;

extern "C" void add_material_to_array(long material_name, c_wrapped_array<c_global_material_type> in_out_material_types, long *in_out_count);
extern "C" long render_method_get_materials(long render_method_index, c_wrapped_array<c_global_material_type> in_out_material_types);
extern "C" void predicted_resources_add_resources_from_render_geometry_instances(c_tag_resource_collector *resource_collector,
    const s_render_geometry *render_geometry, s_tag_block *tag_block, long geometry_mesh_index);

void predict_structure_cluster_resources(c_tag_resource_collector *, long, const s_cluster_reference &);

extern "C" void predicted_resources_add_resources_from_object_index(c_tag_resource_collector *resource_collector, long object_index);
extern "C" void predicted_resources_add_all_resources_from_object_definition(c_tag_resource_collector *resource_collector, long object_definition_index);
extern "C" void predicted_resources_add_resources_from_render_geometry_parts(c_tag_resource_collector *resource_collector,
    const s_render_geometry *render_geometry, s_tag_block *material_block, long mesh_index);
extern "C" void predicted_resources_add_resources_from_object_defintion_render_model_permutation(c_tag_resource_collector *resource_collector, long object_definition_index, long region_index, long permutation_index);
extern "C" void predicted_resources_add_materials_from_render_geometry_mesh(c_predicted_resources_material_collector *material_collector,
    const s_render_geometry *render_geometry, const s_tag_block *materials, long mesh_index);
void predicted_resources_add_resources_from_cluster_surface_materials(c_tag_resource_collector *resource_collector, long scenario_definition_index, long game_globals_index, s_cluster_reference cluster_reference);
extern "C" void predicted_resources_add_resources_from_surface_material_type(c_tag_resource_collector *resource_collector, long game_globals_index, c_global_material_type material_type);
extern "C" void predicted_resources_add_materials_from_cluster(c_predicted_resources_material_collector *material_collector,
    long tag_index, s_cluster_reference key);

#endif // CACHE_PREDICTED_RESOURCES_H
