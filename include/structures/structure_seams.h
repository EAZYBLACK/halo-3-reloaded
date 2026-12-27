#ifndef STRUCTURES_STRUCTURE_SEAMS_H
#define STRUCTURES_STRUCTURE_SEAMS_H

#include "objects/object_reference_types.h"
#include "structures/structure_seam_globals.h"

// Functions defined in tu/blamlibxbox/structure_seams.cpp.

void __tls_set_g_hs_runtime_globals_allocator(void *new_address);
void structure_seams_disconnect(long scenario_definition_index, long structure_bsp_index);
extern "C" bool structure_seams_connected_edge_get(long structure_bsp_index, long edge_index, long *connected_structure_bsp_index, long *connected_edge_index);
void __tls_set_g_structure_seam_globals_allocator(void *new_address);

struct s_cluster_stack;

extern "C" bool structure_seams_connected_cluster_references_get(long scenario_definition_index, s_cluster_reference cluster_reference, bool include_initial_cluster, s_cluster_stack *cluster_references);

#include "memory/static_arrays.h"

extern "C" void collision_materials_extant_flags_initialize(long scenario_tag_index, c_static_flags<512> *flags, long structure_bsp_index);
c_static_flags<64> structure_seams_calculate_active_seams_mask();



static __forceinline s_structure_seam_globals *tls_structure_seam_globals()
{
    return g_structure_seam_globals;
}

#endif // STRUCTURES_STRUCTURE_SEAMS_H
