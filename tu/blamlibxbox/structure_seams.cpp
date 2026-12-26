// blamlibxbox/structure_seams.obj: from the records 0x9c078 0x198b88 0x1b65b0 0x1b65c0 0x1b66c8 0x1b6a28 0x1b6c40 0x1b6d90 0x1b6e18 0x1b6eb8 0x1b6ed0 0x24ba40
// @flags /TP /O2
#include "objects/object_reference_types.h"
#include "structures/structure_runtime_resources.h"
#include "tag_files/tag_groups.h"
#include "multithreading/thread_tls.h"
#include "math/real_math_types.h"
#include "memory/static_arrays.h"
#include "cache/restricted_memory_regions.h"
// @address 0x1201f74 g_structure_seam_globals
#include "structures/structure_seams.h"
#include "structures/structure_seam_types.h"
#include "cache/cache_files.h"
#include "scenario/scenario.h"
// @address 0x1c6a00 ?structure_seams_disconnect@@YAXJJ@Z
// @address 0x1c6d68 ?structure_seams_calculate_active_seams_mask@@YA?AV?$c_static_flags@$0EA@@@XZ

#include "hs/hs_runtime_data.h"
#include "structures/structure_bsp_tag.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "physics/structure_bsp_seam_link_types.h"
#include "structures/structure_seam_cluster_stack.h"
#include "scenario/scenario_tag.h"
#include "tag_files/tag_types.h"
#include "physics/collision_bsp_types.h"
#include <string.h>
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory.h"
#include "structures/structure_seam_allocator.h"
#include "memory/datum_index.h"


extern "C" {
__declspec(thread) s_structure_seam_globals *g_structure_seam_globals;
}

void __tls_set_g_hs_runtime_globals_allocator(void *new_address)
{
    g_hs_runtime_globals = static_cast<s_hs_runtime_globals *>(new_address);
}






// @address 0xabe50 structure_seams_connected_cluster_references_get
bool structure_seams_connected_cluster_references_get(long scenario_definition_index, s_cluster_reference cluster_reference, bool include_initial_cluster, s_cluster_stack *cluster_references)
{
    scenario *scenario_data = (scenario *)tag_get(0, scenario_definition_index);
    structure_bsp *bsp = (structure_bsp *)tag_get(0,
        ((scenario_structure_bsp_reference *)scenario_data->structure_bsp_references.address)[cluster_reference.bsp_index].structure_bsp.index);
    structure_cluster *cluster = &((structure_cluster *)bsp->clusters.address)[cluster_reference.cluster_index];
    if (include_initial_cluster)
        cluster_references->push_back(cluster_reference);
    long seam_index_index = 0;
    if (cluster->seam_indices.count > 0) {
        s_structure_seam_globals *globals = g_structure_seam_globals;
        do {
        long seam_index = ((signed char *)cluster->seam_indices.address)[seam_index_index];
        s_seam_mapping &mapping = globals->seam_mappings[seam_index];
        bool above = mapping.bsp_indices[1] == cluster_reference.bsp_index;
        if (mapping.bsp_indices[above] == cluster_reference.bsp_index && mapping.bsp_indices[!above] != -1) {
            bool unmatched = false;
            for (long i = 0; i < mapping.cluster_count; ++i) {
                const s_seam_cluster_mapping &cm = mapping.clusters[i];
                if (cm.cluster_indices[above] == cluster_reference.cluster_index) {
                    long other_cluster = cm.cluster_indices[!above];
                    if (other_cluster != -1) {
                        if (!cluster_references->full()) {
                            long other_bsp = mapping.bsp_indices[!above];
                            bool unique = true;
                            for (long j = 0; j < cluster_references->m_count; ++j) {
                                const s_cluster_reference &existing = cluster_references->m_elements[j];
                                if (existing.bsp_index == other_bsp && existing.cluster_index == other_cluster) {
                                    unique = false;
                                    break;
                                }
                            }
                            if (unique) {
                                cluster_references->push();
                                s_cluster_reference *top = cluster_references->get_top();
                                top->bsp_index = (signed char)other_bsp;
                                top->cluster_index = (unsigned char)other_cluster;
                            }
                        }
                    } else {
                        unmatched = true;
                    }
                }
            }
            if (unmatched) {
                for (long i = 0; i < mapping.cluster_count; ++i) {
                    if (mapping.clusters[i].cluster_indices[above] == -1) {
                        if (!cluster_references->full()) {
                            cluster_references->push();
                            long other_cluster = mapping.clusters[i].cluster_indices[!above];
                            long other_bsp = mapping.bsp_indices[!above];
                            s_cluster_reference *top = cluster_references->get_top();
                            top->bsp_index = (signed char)other_bsp;
                            top->cluster_index = (unsigned char)other_cluster;
                        }
                    }
                }
            }
        }
        } while (++seam_index_index < cluster->seam_indices.count);
    }
    return cluster_references->m_count != 0;
}


// @address 0x1c6588 __tls_set_g_structure_seam_globals_allocator
void __tls_set_g_structure_seam_globals_allocator(void *new_address)
{
    g_structure_seam_globals = (s_structure_seam_globals *)new_address;
}


// @address 0x1c6598 collision_materials_extant_flags_initialize
void collision_materials_extant_flags_initialize(long scenario_tag_index, c_static_flags<512> *flags, long structure_bsp_index)
{
    unsigned long *active_seam_flags = g_structure_seam_globals->active_seams_mask.m_storage;
    scenario *scenario_data = (scenario *)tag_get(0, scenario_tag_index);
    structure_bsp *bsp =
        (structure_bsp *)tag_get(0, ((scenario_structure_bsp_reference *)scenario_data->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index);
    flags->clear();
    for (long index = 0; index < bsp->collision_materials.count; ++index) {
        short seam_index = ((s_structure_bsp_seam_link *)bsp->collision_materials.address)[index].seam_mapping_block_index;
        if (seam_index != -1 && (active_seam_flags[seam_index >> 5] & (1 << (seam_index & 31))) != 0)
            flags->set(index, false);
        else
            flags->set(index, true);
    }
}



static __forceinline structure_bsp *structure_seams_connect_bsp_get(scenario *scenario_data, long index)
{
    return (structure_bsp *)tag_get(0, ((scenario_structure_bsp_reference *)scenario_data->structure_bsp_references.address)[index].structure_bsp.index);
}

void structure_seams_disconnect(long scenario_definition_index, long structure_bsp_index)
{
    structure_bsp *structure = structure_seams_connect_bsp_get(
        (scenario *)tag_get(0, global_scenario_index), structure_bsp_index);
    for (long seam_index = 0; seam_index < structure->seam_mappings.count(); ++seam_index) {
        s_seam_mapping &seam_mapping = g_structure_seam_globals->seam_mappings[seam_index];
        if (seam_mapping.bsp_indices[0] == structure_bsp_index ||
            seam_mapping.bsp_indices[1] == structure_bsp_index) {
            bool side = seam_mapping.bsp_indices[1] == structure_bsp_index;
            seam_mapping.bsp_indices[side] = -1;
            for (long cluster_mapping_index = 0; cluster_mapping_index < seam_mapping.cluster_count; ++cluster_mapping_index) {
                seam_mapping.clusters[cluster_mapping_index].cluster_indices[side] = -1;
                seam_mapping.clusters[cluster_mapping_index].cluster_mapping_indices[side] = -1;
            }
            for (long cluster_mapping_index = 0; cluster_mapping_index < seam_mapping.cluster_count; ++cluster_mapping_index) {
                if ((unsigned char)seam_mapping.clusters[cluster_mapping_index].cluster_indices[0] == 255 &&
                    (unsigned char)seam_mapping.clusters[cluster_mapping_index].cluster_indices[1] == 255) {
                    for (long move_index = cluster_mapping_index; move_index < seam_mapping.cluster_count - 1; ++move_index)
                        memcpy(&seam_mapping.clusters[move_index], &seam_mapping.clusters[move_index + 1], sizeof(s_seam_cluster_mapping));
                    --seam_mapping.cluster_count;
                    --cluster_mapping_index;
                }
            }
        }
    }
    g_structure_seam_globals->active_seams_mask = structure_seams_calculate_active_seams_mask();
    g_structure_seam_globals->connected_bsps_mask &= ~(1 << structure_bsp_index);
}

c_static_flags<64> structure_seams_calculate_active_seams_mask()
{
    c_static_flags<64> active_seams;
    active_seams.clear();
    for (long seam_index = 0; seam_index < 64; ++seam_index) {
        s_seam_mapping &mapping = g_structure_seam_globals->seam_mappings[seam_index];
        active_seams.set(seam_index, (unsigned char)mapping.bsp_indices[0] != 255 && (unsigned char)mapping.bsp_indices[1] != 255);
    }
    return active_seams;
}


// Registers a member of field layout 1 (see restricted_memory_register_member) and publishes its
// per-thread address. One of a family of identical allocators that differ
// only in the layout index, the update callback and the thread-local pointer.








// @address 0x1c6df0 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_structure_seam_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_structure_seam_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, 0, __tls_set_g_structure_seam_globals_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  g_structure_seam_globals = (s_structure_seam_globals *)address;
  return restricted_region_get_base_address(k_game_state_shared_region) + g_restricted_regions[k_game_state_shared_region].get_member_offset(member_index);
}



// @address 0x1c6e90 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_structure_seam_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_structure_seam_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}


// @address 0x1c6ea8 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_structure_seam_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_structure_seam_globals_allocator>::deallocate(void *address)
{
    int value = m_member_index;
    g_structure_seam_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

static __forceinline structure_bsp *structure_seams_global_bsp_get(scenario_structure_bsp_reference *references, long index)
{
    return (structure_bsp *)tag_get(0, references[index].structure_bsp.index);
}
static __forceinline s_structure_bsp_resources *structure_seams_resources_get(s_structure_bsp_resource *resource)
{
    s_structure_bsp_resources *result;
    if (resource->use_tag_resource)
        result = resource->tag_resources.get_resources();
    else
        result = (s_structure_bsp_resources *)resource->raw_resources.address;
    return result;
}
static __forceinline long structure_seams_other_bsp(long first_bsp, long second_bsp, long bsp_index)
{
    long result = first_bsp;
    if (result == bsp_index)
        result = second_bsp;
    return result;
}
// @address 0x1c6c18 structure_seams_connected_edge_get
// match: 0x1c6c18: pointer __restrict qualifier prevents alias reload
extern "C" bool structure_seams_connected_edge_get(long structure_bsp_index, long edge_index, long * __restrict connected_structure_bsp_index, long *connected_edge_index)
{
    scenario_structure_bsp_reference *references = (scenario_structure_bsp_reference *)((scenario *)global_scenario)->structure_bsp_references.address;
    structure_bsp *bsp = structure_seams_global_bsp_get(references, structure_bsp_index);
    s_structure_bsp_resources *resources = structure_seams_resources_get(&bsp->resource_interface);
    bool result = false;
    collision_edge *edge = &((collision_edge *)resources->collision_bsp->edges.address)[edge_index];
    if (edge->surface_indices[0] != -1 && edge->surface_indices[1] != -1) {
        s_structure_edge_to_seam_edge_mapping *edge_mapping = &bsp->structure_edge_to_seam_edge_mapping[edge_index];
        short seam_index = edge_mapping->seam_index;
        if (seam_index != -1) {
            s_seam_mapping *mapping = &g_structure_seam_globals->seam_mappings[seam_index];
            long first_bsp = mapping->bsp_indices[0];
            long second_bsp = mapping->bsp_indices[1];
            if (first_bsp != -1 && second_bsp != -1) {
                long connected_bsp = structure_seams_other_bsp(first_bsp, second_bsp, structure_bsp_index);
                long seam_edge_index = edge_mapping->seam_edge_index;
                *connected_structure_bsp_index = connected_bsp;
                structure_bsp *other_bsp = structure_seams_global_bsp_get(references, connected_bsp);
                *connected_edge_index = other_bsp->seam_mappings[seam_index].original_geometry[seam_edge_index];
                result = *connected_edge_index != -1;
            }
        }
    }
    return result;
}

static __forceinline bool structure_seams_identifiers_are_equal(const char *first, const char *second)
{
    unsigned long remaining = 16;
    const char *cursor = first;
    do {
        if (*cursor != 0)
            break;
        --remaining;
        ++cursor;
    } while (remaining != 0);
    return remaining != 0 && memcmp(first, second, sizeof(((s_structure_seam *)0)->seam_identifier)) == 0;
}
static __forceinline real_vector3d *structure_seams_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *result)
{
    result->i = b->x - a->x;
    result->j = b->y - a->y;
    result->k = b->z - a->z;
    return result;
}
static __forceinline float structure_seams_magnitude_squared(const real_vector3d *v)
{
    return v->k * v->k + (v->i * v->i + v->j * v->j);
}
static __forceinline float structure_seams_distance_squared(const real_point3d *a, const real_point3d *b)
{
    real_vector3d delta;
    structure_seams_vector_from_points(a, b, &delta);
    return structure_seams_magnitude_squared(&delta);
}
// @address 0x1c66a0 ?structure_seams_connect@@YAXJJ@Z
void structure_seams_connect(long scenario_definition_index, long structure_bsp_index)
{
    s_structure_seam_globals *globals = g_structure_seam_globals;
    long bsp_index = structure_bsp_index;
    if ((unsigned long)((1 << bsp_index) & g_structure_seam_globals->connected_bsps_mask) == 0) {
        const cache_file_tag_instance *scenario_entry =
            &global_tag_instances[datum_index_to_absolute_index(scenario_definition_index)];
        structure_bsp *structure = structure_seams_connect_bsp_get(
            (scenario *)scenario_entry->definition, structure_bsp_index);
        for (long seam_index = 0; seam_index < structure->seam_mappings.count(); ++seam_index) {
            s_structure_seam *seam = &structure->seam_mappings[seam_index];
            s_seam_mapping &mapping = g_structure_seam_globals->seam_mappings[seam_index];
            for (long cluster_index = 0; cluster_index < seam->final_geometry.count(); ++cluster_index) {
                bool matched = false;
                s_structure_seam_cluster_mapping *cluster = &seam->final_geometry[cluster_index];
                if (mapping.bsp_indices[0] != structure_bsp_index && mapping.bsp_indices[1] != structure_bsp_index) {
                    if (mapping.bsp_indices[0] == -1)
                        mapping.bsp_indices[0] = (signed char)structure_bsp_index;
                    else if (mapping.bsp_indices[1] == -1)
                        mapping.bsp_indices[1] = (signed char)structure_bsp_index;
                    else
                        break;
                }
                bool above = mapping.bsp_indices[1] == structure_bsp_index;
                long other_bsp_index = mapping.bsp_indices[!above];
                if (other_bsp_index != -1) {
                    structure_bsp *other = structure_seams_connect_bsp_get(
                        (scenario *)scenario_entry->definition, other_bsp_index);
                    if (seam_index < 0 || seam_index >= other->seam_mappings.count() ||
                        !structure_seams_identifiers_are_equal(other->seam_mappings[seam_index].seam_identifier,
                            structure->seam_mappings[seam_index].seam_identifier)) {
                        mapping.bsp_indices[above] = -1;
                        break;
                    }
                }
                if (mapping.bsp_indices[!above] != -1) {
                        // match: 0x1c66a0: pointer __restrict qualifier prevents alias reload
                        s_structure_seam_cluster_mapping *__restrict matching_cluster = cluster;
                        long runtime_index = 0;
                        if (mapping.cluster_count > 0) {
                        signed char *cluster_indices = &mapping.clusters[0].cluster_indices[above];
                        do {
                            if ((unsigned char)*cluster_indices == 255 &&
                                !(structure_seams_distance_squared(&mapping.clusters[runtime_index].position, &matching_cluster->cluster_center) >= 0.040000003f)) {
                                long mapped_cluster_index = matching_cluster->cluster_index;
                                matched = true;
                                cluster_indices[2] = (signed char)cluster_index;
                                *cluster_indices = (signed char)mapped_cluster_index;
                            }
                            ++runtime_index;
                            cluster_indices += sizeof(s_seam_cluster_mapping);
                        } while (runtime_index < mapping.cluster_count);
                        }
                }
                if (!matched && mapping.cluster_count != 32) {
                    s_seam_cluster_mapping &runtime = mapping.clusters[mapping.cluster_count];
                    runtime.position = cluster->cluster_center;
                    mapping.clusters[mapping.cluster_count].cluster_indices[above] = (signed char)cluster->cluster_index;
                    mapping.clusters[mapping.cluster_count].cluster_mapping_indices[above] = (signed char)cluster_index;
                    ++mapping.cluster_count;
                }
            }
        }
        g_structure_seam_globals->active_seams_mask = structure_seams_calculate_active_seams_mask();
        g_structure_seam_globals->connected_bsps_mask |= (1 << bsp_index);
    }
}

// @address 0x1a8af8 ?scenario_initialize_for_new_structure_bsp@@YAXK@Z
void scenario_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    unsigned long active_mask = g_active_structure_bsp_mask | activating_structure_bsp_mask;
    long bsp_index = 0;
    do {
        long bit = 1 << bsp_index;
        if ((bit & activating_structure_bsp_mask) != 0 &&
            (unsigned long)(g_structure_seam_globals->connected_bsps_mask & bit) == 0)
            structure_seams_connect((global_scenario_index), bsp_index);
        ++bsp_index;
    } while (bsp_index < 16);
    bsp_index = 0;
    do {
        if (((1 << bsp_index) & active_mask) != 0)
            collision_materials_extant_flags_initialize((global_scenario_index), &g_structure_seam_globals->collision_materials_extant_flags[bsp_index], bsp_index);
        ++bsp_index;
    } while (bsp_index < 16);
}


c_structure_seam_globals_allocator g_structure_seam_globals_allocator;
