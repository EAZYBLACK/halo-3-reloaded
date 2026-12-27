// blamlibxbox/predicted_resources.obj: from the records 0x21ee60 0x21eee0 0x21efe8 0x21f088 0x21f3b8 0x21f4a0 0x21f580 0x21f718 0x21f888 0x21f9c0 0x21fb88 0x21fcc0
// @flags /TP /O2 /Oc
#include "tag_files/tag_types.h"
#include "objects/object_header.h"
#include "objects/object_material_types.h"
#include "tag_files/tag_groups.h"
#include "game/game_globals.h"
#include "game/materials_definitions.h"
// @address 0x22fb30 predicted_resources_add_resources_from_render_geometry_parts
// @address 0x22fbd0 predicted_resources_add_resources_from_render_geometry_instances
#include "cseries/cseries.h"
#include <string.h>
#include "models/models.h"
#include "render/render_objects.h"
#include "cache/predicted_resources.h"
#include "scenario/scenario_geometry.h"
#include "objects/object_datum.h"
#include "cache/cache_file_globals.h"
#include "game/materials.h"
#include "cache/cache_file_allocation_range_types.h"
#include "effects/material_effects_definition_types.h"
#include "cache/render_model_region_types.h"
#include "effects/material_effect_search_types.h"
#include "objects/cluster_reference.h"
#include "effects/material_effect_types.h"
#include "effects/material_effects.h"
#include "geometry/render_geometry_types.h"
#include "scenario/scenario.h"
#include "main/main_render.h"
#include "models/render_model_definitions.h"
#include "structures/structure_bsp_tag.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario_structure_bsp_reference.h"

#include "cache/tag_resource_collector.h"


// Render-method header followed by its material IDs.
#include "render_methods/render_method.h"
struct s_render_method_definition {
    c_render_method render_method;
    long prediction_atom_index;
    long material_ids[4];
};


#include "geometry/render_geometry_mesh_types.h"
#include "geometry/render_geometry_parts.h"
#include "geometry/geometry_material_types.h"
#include "models/model_variant_types.h"
#include "models/model_types.h"

typedef char predicted_resources_material_offset[(offsetof(s_render_method_definition, material_ids) == 0x40) ? 1 : -1];

// Receives the global materials a mesh, a cluster or an object is made of.
class c_predicted_resources_material_collector
{
public:
    virtual void add_surface_material_type(c_global_material_type material_type) = 0;
};

// Remembers each material it was given as a bit.
// @address 0x3eabc ??_7c_simple_material_collector@@6B@
// @address 0x230228 ?add_surface_material_type@c_simple_material_collector@@UAAXVc_global_material_type@@@Z
class c_simple_material_collector : public c_predicted_resources_material_collector
{
public:
    c_simple_material_collector()
    {
        unsigned long *bit = m_visited_surface_materials;
        long remaining = 8;
        do {
            *bit = 0;
            bit++;
        } while (--remaining != 0);
    }
    virtual void add_surface_material_type(c_global_material_type material_type)
    {
        short index = material_type.m_index;
        if (index != -1)
        {
            // match: 0x230228: words keeps this+4 as the lwzx/stwx base; m_visited_surface_materials[] folds +4 into the index
            unsigned long *words = m_visited_surface_materials;
            // match: 0x230228: long bit puts the mask in r8, the 1 in r9; using index swaps them
            long bit = index;
            words[bit >> 5] |= 1 << (bit & 31);
        }
    }
    unsigned long m_visited_surface_materials[8];
};

static __forceinline s_global_material_definition *material_effects_global_material(c_global_material_type material_type)
{
    s_global_material_definition *result = 0;
    if (material_type.m_index != -1)
    {
        if (material_type.m_index >= 0 && material_type.m_index < global_game_globals->global_materials.count())
            result = &((s_global_material_definition *)global_game_globals->global_materials.address)[material_type.m_index];
    }
    return result;
}

// @address 0x22f9a8 add_material_to_array
void add_material_to_array(long material_name, c_wrapped_array<c_global_material_type> in_out_material_types, long *in_out_count)
{
    long n = *in_out_count;
    if (n >= in_out_material_types.count()) return;
    short found = -1;
    s_game_globals *globals = global_game_globals;
    long total = globals->global_materials.count();
    long i = 0;
    if (total > 0) {
        s_global_material_definition *entry = (s_global_material_definition *)globals->global_materials.address;
        do {
            if (material_name == entry->material_name) {
                found = (short)i;
                break;
            }
            i++;
            entry++;
        } while (i < total);
    }
    if (found == -1) return;
    in_out_material_types[n].m_index = found;
    *in_out_count = n + 1;
}

// @address 0x22fa28 render_method_get_materials
long render_method_get_materials(long render_method_index, c_wrapped_array<c_global_material_type> in_out_material_types)
{
    long count = 0;
    if (render_method_index != -1) {
        unsigned long group_tag = tag_get_group_tag(render_method_index);
        switch (group_tag) {
        case 'rmcs':
            add_material_to_array(
                TAG_GET('rmcs', s_render_method_definition, render_method_index)->material_ids[0], in_out_material_types, &count);
            break;
        case 'rmct':
            add_material_to_array(
                TAG_GET('rmct', s_render_method_definition, render_method_index)->material_ids[0], in_out_material_types, &count);
            break;
        case 'rmfl':
            add_material_to_array(
                TAG_GET('rmfl', s_render_method_definition, render_method_index)->material_ids[0], in_out_material_types, &count);
            break;
        case 'rmhg':
            add_material_to_array(
                TAG_GET('rmhg', s_render_method_definition, render_method_index)->material_ids[0], in_out_material_types, &count);
            break;
        case 'rmsh':
            add_material_to_array(
                TAG_GET('rmsh', s_render_method_definition, render_method_index)->material_ids[0], in_out_material_types, &count);
            break;
        case 'rmsk':
            add_material_to_array(
                TAG_GET('rmsk', s_render_method_definition, render_method_index)->material_ids[0], in_out_material_types, &count);
            break;
        case 'rmtr':
        {
            s_render_method_definition *definition = TAG_GET('rmtr', s_render_method_definition, render_method_index);
            add_material_to_array(definition->material_ids[0], in_out_material_types, &count);
            add_material_to_array(definition->material_ids[1], in_out_material_types, &count);
            add_material_to_array(definition->material_ids[2], in_out_material_types, &count);
            add_material_to_array(definition->material_ids[3], in_out_material_types, &count);
            break;
        }
        }
    }
    return count;
}

void predicted_resources_add_resources_from_render_geometry_parts(c_tag_resource_collector *resource_collector,
    const s_render_geometry *render_geometry, s_tag_block *material_block, long mesh_index)
{
    if (mesh_index != -1) {
        s_mesh *group = &((s_mesh *)render_geometry->meshes.address)[mesh_index];
        for (int i = 0; i < group->parts.count; i++) {
            short element = ((s_part *)group->parts.address)[i].render_method_index;
            if (element != -1) {
                int value = ((geometry_material *)material_block->address)[element].render_method.index;
                if (value != -1) {
                    resource_collector->add_tag(value);
                }
            }
        }
    }
}

void predicted_resources_add_resources_from_render_geometry_instances(c_tag_resource_collector *resource_collector,
    const s_render_geometry *render_geometry, s_tag_block *tag_block, long geometry_mesh_index)
{
    if (geometry_mesh_index != -1) {
        const s_mesh *mesh = &((s_mesh *)render_geometry->meshes.address)[geometry_mesh_index];
        for (long bucket_index = 0; bucket_index < mesh->instance_buckets.count; bucket_index++) {
            predicted_resources_add_resources_from_render_geometry_parts(resource_collector, render_geometry, tag_block,
                TAG_BLOCK_GET_ELEMENT(&mesh->instance_buckets, bucket_index, s_instance_bucket)->mesh_index);
        }
    }
}


// @address 0x22ffe8 predicted_resources_add_materials_from_cluster
extern "C" void predicted_resources_add_materials_from_cluster(c_predicted_resources_material_collector *material_collector, long scenario_definition_index, s_cluster_reference cluster_reference)
{
    signed char bsp_index = cluster_reference.bsp_index;
    unsigned char cluster_index = cluster_reference.cluster_index;
    struct scenario *scenario = TAG_GET('scnr', struct scenario, scenario_definition_index);
    scenario_structure_bsp_reference *reference = TAG_BLOCK_GET_ELEMENT(&scenario->structure_bsp_references, bsp_index, scenario_structure_bsp_reference);
    structure_bsp *bsp = TAG_GET('sbsp', structure_bsp, reference->structure_bsp.index);
    structure_cluster *cluster = TAG_BLOCK_GET_ELEMENT(&bsp->clusters, cluster_index, structure_cluster);
    const s_render_geometry *geometry = (const s_render_geometry *)scenario_structure_bsp_get_render_geometry(scenario_definition_index, bsp_index);
    const s_tag_block *materials = &bsp->materials;
    predicted_resources_add_materials_from_render_geometry_mesh(material_collector, geometry, materials, cluster->mesh_index);
    const s_mesh *mesh = TAG_BLOCK_GET_ELEMENT(&geometry->meshes, cluster->mesh_index, s_mesh);
    long bucket_index = 0;
    if (mesh->instance_buckets.count > 0) {
        long bucket_offset = 0;
        do {
            const s_instance_bucket *bucket =
                (const s_instance_bucket *)((char *)mesh->instance_buckets.address + bucket_offset);
            predicted_resources_add_materials_from_render_geometry_mesh(material_collector, geometry, materials, bucket->mesh_index);
            bucket_index++;
            bucket_offset += sizeof(s_instance_bucket);
        } while (bucket_index < mesh->instance_buckets.count);
    }
}

// @address 0x2300c8 predicted_resources_add_resources_from_surface_material_type
void predicted_resources_add_resources_from_surface_material_type(c_tag_resource_collector *resource_collector, long game_globals_index, c_global_material_type material_type)
{
    if (material_type.m_index != -1)
    {
        s_global_material_definition *material = material_effects_global_material(material_type);
        for (long i = 0; i < 17; i++)
        {
            long sound = material->sounds[i].index;
            if (sound != -1)
            {
                resource_collector->add_tag(sound);
            }
        }

        tag_iterator iterator;
        iterator.absolute_index = 0;
        iterator.key_group_tag = 'foot';
        for (long tag_index = tag_iterator_next(&iterator); tag_index != -1; tag_index = tag_iterator_next(&iterator))
        {
            for (long effect_type = 0; effect_type < k_material_effect_type_count; effect_type++)
            {
                long resolved_effect_type = material_effect_resolve_effect_type(tag_index, _material_effect_search_effects, effect_type);
                if (resolved_effect_type != -1)
                {
                    s_material_effects_definition *effects_def = TAG_GET('foot', s_material_effects_definition, tag_index);
                    s_material_effect *effect = TAG_BLOCK_GET_ELEMENT(&effects_def->effects, resolved_effect_type, s_material_effect);
                    s_material_effect_material *found_material = material_effect_find_material_internal(effect, _material_effect_search_effects, material_type);
                    if (found_material)
                    {
                        resource_collector->add_tag(found_material->tag.index);
                        resource_collector->add_tag(found_material->secondary_tag.index);
                    }
                }
            }
        }
    }
}
// @address 0x230260 ?predicted_resources_add_resources_from_cluster_surface_materials@@YAXPAVc_tag_resource_collector@@JJUs_cluster_reference@@@Z
void predicted_resources_add_resources_from_cluster_surface_materials(c_tag_resource_collector *resource_collector, long scenario_definition_index, long game_globals_index, s_cluster_reference cluster_reference)
{
    if (cluster_reference.bsp_index != -1) {
        long handle = resource_collector->find_or_add_resource_molecule(scenario_definition_index, 0, (cluster_reference.bsp_index << 8) | cluster_reference.cluster_index);
        if (!resource_collector->predict_molecule(handle)) {
            resource_collector->begin_prediction_molecule(handle);
            c_simple_material_collector material_collector;
            predicted_resources_add_materials_from_cluster(&material_collector, scenario_definition_index, cluster_reference);
            s_game_globals *definition = TAG_GET('matg', s_game_globals, game_globals_index);
            for (long i = 0; i < 256; i++) {
                if ((material_collector.m_visited_surface_materials[i >> 5] & (1 << (i & 31))) != 0) {
                    short material = (short)i;
                    short clamped = -1;
                    if (material != -1) {
                        if (material >= 0 && material < definition->global_materials.count())
                            clamped = material;
                    }
                    else
                        clamped = -1;
                    c_global_material_type material_type;
                    material_type.m_index = clamped;
                    predicted_resources_add_resources_from_surface_material_type(resource_collector, game_globals_index, material_type);
                }
            }
            resource_collector->end_prediction_molecule();
        }
    }
}
// @address 0x2303d0 predicted_resources_add_resources_from_object_defintion_render_model_permutation
void predicted_resources_add_resources_from_object_defintion_render_model_permutation(c_tag_resource_collector *resource_collector, long object_definition_index, long region_index, long permutation_index)
{
    if (permutation_index != -1)
    {
        long handle = resource_collector->find_or_add_resource_molecule(object_definition_index, region_index, permutation_index);
        if (!resource_collector->predict_molecule(handle))
        {
            resource_collector->begin_prediction_molecule(handle);
            if (object_definition_index != -1)
            {
                const s_object_material_definition *object_definition = TAG_GET('obje', const s_object_material_definition, object_definition_index);
                if (object_definition->model.index != -1)
                {
                    const s_model_definition *model_definition = TAG_GET('hlmt', const s_model_definition, object_definition->model.index);
                    if (model_definition->render_model_index != -1)
                    {
                        long section_index = 0;
                        render_model_definition *render_model = TAG_GET('mode', render_model_definition, model_definition->render_model_index);
                        const render_model_permutation *permutation =
                            &((s_render_model_region *)render_model->regions.address)[region_index].permutations[permutation_index];
                        if (permutation->mesh_count != 0)
                        {
                            do
                            {
                                predicted_resources_add_resources_from_render_geometry_parts(resource_collector, &render_model->render_geometry,
                                    &render_model->materials, permutation->mesh_start_index + section_index);
                                section_index++;
                            } while (section_index < permutation->mesh_count);
                        }
                    }
                }
            }
            resource_collector->end_prediction_molecule();
        }
    }
}

// @address 0x22ff00 predicted_resources_add_materials_from_render_geometry_mesh
extern "C" void predicted_resources_add_materials_from_render_geometry_mesh(c_predicted_resources_material_collector *material_collector,
    const s_render_geometry *render_geometry, const s_tag_block *materials, long mesh_index)
{
    const s_mesh *mesh = &((const s_mesh *)render_geometry->meshes.address)[mesh_index];
    for (long part_index = 0; part_index < mesh->parts.count; ++part_index)
    {
        const geometry_material *material =
            &((const geometry_material *)materials->address)[((s_part *)mesh->parts.address)[part_index].render_method_index];
        if (material->render_method.index != -1)
        {
            c_static_array<c_global_material_type, 4> render_method_material_types;
            c_wrapped_array<c_global_material_type> view(render_method_material_types.get_elements(), 4);
            const c_wrapped_array<c_global_material_type> *view_pointer = &view;
            long count = render_method_get_materials(material->render_method.index, *view_pointer);
            for (long index = 0; index < count; ++index)
                material_collector->add_surface_material_type((*view_pointer)[index]);
        }
    }
}

// @address 0x230508 predicted_resources_add_resources_from_model_instances
extern "C" void predicted_resources_add_resources_from_model_instances(c_tag_resource_collector *resource_collector, long object_definition_index, long variant_index)
{
    long handle = resource_collector->find_or_add_resource_molecule(object_definition_index, 16, variant_index);
    if (!resource_collector->predict_molecule(handle))
    {
        resource_collector->begin_prediction_molecule(handle);
        s_object_material_definition *object = TAG_GET('obje', s_object_material_definition, object_definition_index);
        if (object->model.index != -1)
        {
            s_model_definition *model = TAG_GET('hlmt', s_model_definition, object->model.index);
            if (variant_index != -1)
            {
                s_model_variant *variant = &((s_model_variant *)model->variants.address)[variant_index];
                if (variant->instance_group_index != -1)
                {
                    if (model->render_model_index != -1)
                    {
                        render_model_definition *render_model = TAG_GET('mode', render_model_definition, model->render_model_index);
                        if (render_model && render_model->instance_mesh_index != -1)
                        {
                            c_static_flags_no_init<64> instances;
                            instances.clear();
                            model_instance_group_calculate_all_possible_instances(object->model.index, variant->instance_group_index,
                                instances.get_writeable_bits_direct());
                            if (render_model->instance_mesh_index != -1)
                            {
                                const s_mesh *group = &((s_mesh *)render_model->render_geometry.meshes.address)[render_model->instance_mesh_index];
                                for (long instance_index = 0; instance_index < group->parts.count; ++instance_index)
                                {
                                    if (instances.test(instance_index))
                                    {
                                        short section_index = ((s_part *)group->parts.address)[instance_index].render_method_index;
                                        long shader_index = ((geometry_material *)render_model->materials.address)[section_index].render_method.index;
                                        if (shader_index != -1)
                                            resource_collector->add_tag(shader_index);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        resource_collector->end_prediction_molecule();
    }
}


// @address 0x2306d0 predicted_resources_add_resources_from_object_index
extern "C" void predicted_resources_add_resources_from_object_index(c_tag_resource_collector *resource_collector, long object_index)
{
    if (object_index == -1) return;
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, NONE);
    long tag_index = object->definition_index;
    if (tag_index == -1) return;
    long permutation_table_size = object->region_information_size;
    char *permutation_table = (char *)object + object->region_information_offset;
    if ((bool)((object->flags >> _object_render_model_has_instances_bit) & 1))
        permutation_table_size -= 16;
    long region_count = permutation_table_size / 10;
    signed char *permutation_indices = (signed char *)(permutation_table + region_count * 8);
    for (long region_index = 0; region_index < region_count; region_index++)
        predicted_resources_add_resources_from_object_defintion_render_model_permutation(resource_collector, tag_index, region_index, permutation_indices[region_index]);

    void *address;
    if (!object_get_render_model_instance_bitfield_visible(object_index, &address)) return;
    const long *word = (const long *)address;
    bool found = false;
    unsigned long word_index = 0;
    do
    {
        if (word_index >= 2) break;
        found = *word != 0;
        word++;
        word_index++;
    } while (!found);
    if (found)
        predicted_resources_add_resources_from_model_instances(resource_collector, tag_index, object->variant_index);
}

// @address 0x230808 predicted_resources_add_all_resources_from_object_definition
extern "C" void predicted_resources_add_all_resources_from_object_definition(c_tag_resource_collector *resource_collector, long object_definition_index)
{
    if (object_definition_index == -1) return;
    s_object_material_definition *object = TAG_GET('obje', s_object_material_definition, object_definition_index);
    if (object->model.index != -1)
    {
        s_model_definition *model = TAG_GET('hlmt', s_model_definition, object->model.index);
        for (long region_index = 0; region_index < model->runtime_regions.count; region_index++)
        {
            const s_model_region *region = &((s_model_region *)model->runtime_regions.address)[region_index];
            for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
                predicted_resources_add_resources_from_object_defintion_render_model_permutation(resource_collector, object_definition_index, region_index, permutation_index);
        }
        for (long variant_index = 0; variant_index < model->variants.count; variant_index++)
            predicted_resources_add_resources_from_model_instances(resource_collector, object_definition_index, variant_index);
    }
    predicted_resources_add_attachment_resources_from_object_definition(resource_collector, object_definition_index);
}
// @address 0x7f0684 ?global_game_globals@@3PAUs_game_globals@@A
// @address 0x967fb0 ?g_cache_file_globals@@3Us_cache_file_globals@@A
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x26f790 ?material_effect_find_material_internal@@YAPAUs_material_effect_material@@PBUs_material_effect@@W4e_material_effect_search@@Vc_global_material_type@@@Z
// @address 0x274568 ?model_instance_group_calculate_all_possible_instances@@YAXJJPAK@Z
// @address 0x1b1b18 ?tag_iterator_next@@YAJPAUtag_iterator@@@Z
