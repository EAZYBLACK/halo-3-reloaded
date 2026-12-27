// blamlibxbox/collision_model_definitions.obj: from the records 0x1c15c0 0x1c16b8
// @flags /TP /O2 /Oc
// @address 0x1d13f0 ?collision_model_fixup@@YAXJ@Z
// @address 0x274180 ?collision_bsp_physics_fixup@@YA_NPAUs_collision_bsp_physics_definition@@JPAUs_tag_block@@PBUcollision_bsp@@@Z
// @address 0x2742a0 ?collision_instanced_geometry_definition_fixup@@YAXPAUs_collision_instanced_geometry_definition@@JJ@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
#include <stddef.h>
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"
#include "physics/havok_mopp_code_definitions.h"
#include "physics/collision_model_definitions.h"
#include "physics/collision_bsp_physics_definitions.h"
#include "physics/collision_instanced_geometry_definitions.h"
#include "physics/collision_bsp_types.h"
#include "physics/collision_instanced_geometry_definition_types.h"
#include "tag_files/tag_groups.h"
#include "structures/structure_bsp_tag.h"
#include "physics/collision_model_definition_types.h"
#include "structures/structure_instanced_geometry_definition.h"
#include "structures/structure_instanced_geometry.h"
#include "memory/datum_index.h"
#ifdef HALO3_64BIT
#include "physics/havok_tag_unpack_64.h"
#include "physics/havok_collision_geometry_shape.h"
#include "physics/physics_model_shape_internal.h"
#endif

typedef char instanced_geometry_resource_size[(sizeof(structure_instanced_geometry_definition) == 0xb8) ? 1 : -1];
typedef char instanced_geometry_resource_collision_offset[(offsetof(structure_instanced_geometry_definition, bsp) == 0x14) ? 1 : -1];
typedef char instanced_geometry_resource_mopp_offset[(offsetof(structure_instanced_geometry_definition, mopp_codes) == 0x80) ? 1 : -1];

#ifdef HALO3_64BIT
static void unpack_collision_bsp_physics_block_64(s_tag_block *block)
{
    if (block->count <= 0 || tag_block_is_unpacked_64(block))
        return;

    s_collision_bsp_physics_definition *dst = (s_collision_bsp_physics_definition *)havok_unpack_alloc_64(
        (size_t)block->count * sizeof(s_collision_bsp_physics_definition));
    const char *src_base = (const char *)block->address;
    for (long i = 0; i < block->count; i++)
    {
        const char *src = src_base + (size_t)i * 0x70;
        c_collision_geometry_shape *geom = (c_collision_geometry_shape *)dst[i].collision_geometry_shape;
        memcpy(&geom->m_center, src + 0x20, sizeof(phys_vec4));
        memcpy(&geom->m_half_extent, src + 0x30, sizeof(phys_vec4));
        memcpy(&geom->m_model_definition_index, src + 0x40, sizeof(long));
        geom->m_structure_bsp_index = *(const signed char *)(src + 0x48);
        geom->m_type = *(const unsigned char *)(src + 0x49);
        memcpy(&geom->m_instance_index, src + 0x4a, sizeof(short));
        memcpy(&geom->m_scale, src + 0x4c, sizeof(float));

        c_mopp_bv_tree_shape *mopp = (c_mopp_bv_tree_shape *)dst[i].mopp_bv_tree_shape;
        memcpy(&mopp->m_scale, src + 0x6c, sizeof(float));
    }
    block->address = dst;
    tag_block_mark_unpacked_64(block);
}

void collision_model_unpack_bsp_instances_64(structure_bsp *bsp)
{
    s_tag_block &instances = bsp->instanced_geometry_instances;
    structure_instanced_geometry_instance *entries = (structure_instanced_geometry_instance *)instances.address;
    for (long index = 0; index < instances.count; ++index)
        unpack_collision_bsp_physics_block_64(&entries[index].bsp_physics);
}
#endif

void collision_model_fixup(long collision_model_definition_index)
{
    const cache_file_tag_instance *instances = global_tag_instances;
    collision_model_definition *definition = (collision_model_definition *)instances[datum_index_to_absolute_index(collision_model_definition_index)].definition;
    if ((definition->flags & 1) == 0) {
        for (int region_index = 0; region_index < definition->regions.count; region_index = region_index + 1) {
            collision_model_region *region = &((collision_model_region *)definition->regions.address)[region_index];
            for (int permutation_index = 0; permutation_index < region->permutations.count; permutation_index = permutation_index + 1) {
                collision_model_permutation *permutation = &((collision_model_permutation *)region->permutations.address)[permutation_index];
#ifdef HALO3_64BIT
                unpack_collision_bsp_physics_block_64(&permutation->bsp_physics);
#endif
                for (int physics_index = 0; physics_index < permutation->bsp_physics.count; physics_index = physics_index + 1) {
                    s_collision_bsp_physics_definition *physics = (s_collision_bsp_physics_definition *)permutation->bsp_physics.address;
                    if (permutation->mopp_codes.count > 0) {
                        collision_model_bsp *bsps = (collision_model_bsp *)permutation->bsps.address;
                        collision_bsp_physics_fixup((s_collision_bsp_physics_definition *)&physics[physics_index],
                            physics_index, &permutation->mopp_codes,
                            &bsps[physics_index].bsp);
                    }
                }
            }
        }
    }
}

// @address 0x1d14e8 structure_bsp_fixup_havok_definitions
bool structure_bsp_fixup_havok_definitions(long structure_bsp_tag_index, void *structure_resources)
{
    const cache_file_tag_instance *instances = global_tag_instances;
    structure_bsp *definition = (structure_bsp *)instances[datum_index_to_absolute_index(structure_bsp_tag_index)].definition;
    s_structure_bsp_resources *resources = (s_structure_bsp_resources *)structure_resources;
    s_structure_bsp_resources *resources_alias = resources;
    for (int i = 0; i < resources->instanced_geometry_definitions.count; i = i + 1) {
        structure_instanced_geometry_definition *entries = (structure_instanced_geometry_definition *)
            resources_alias->instanced_geometry_definitions.address;
        ::havok_mopp_code_definitions_fixup(&entries[i].mopp_codes);
    }
    for (int attachment_index = 0; attachment_index < definition->instanced_geometry_instances.count; attachment_index = attachment_index + 1) {
        structure_instanced_geometry_instance *instance = &((structure_instanced_geometry_instance *)
            definition->instanced_geometry_instances.address)[attachment_index];
        structure_instanced_geometry_definition *entry = &((structure_instanced_geometry_definition *)
            resources->instanced_geometry_definitions.address)[instance->definition_block_index];
        if (instance->physics_count > 0) {
            collision_bsp_physics_fixup((s_collision_bsp_physics_definition *)instance->bsp_physics.address, 0,
                &entry->mopp_codes, &entry->bsp);
        }
    }
    for (int marker_index = 0; marker_index < definition->clusters.count; marker_index = marker_index + 1) {
        collision_instanced_geometry_definition_fixup(&((structure_cluster *)definition->clusters.address)[marker_index].collision_instanced_geometry_definition,
            structure_bsp_tag_index, marker_index);
    }
    return true;
}
