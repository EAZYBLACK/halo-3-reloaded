#ifndef STRUCTURES_STRUCTURE_BSP_DEFINITIONS_H
#define STRUCTURES_STRUCTURE_BSP_DEFINITIONS_H

#include "objects/object_reference_types.h"

// Functions defined in tu/blamlibxbox/structure_bsp_definitions.cpp that other units call.

extern "C" bool ai_get_active_clusters(long structure_bsp_index, unsigned long *activation_bitvector, long cluster_count);

struct s_game_cluster_bit_vectors;

void structure_bsp_compute_cluster_active_pvs(s_cluster_reference cluster_reference, s_game_cluster_bit_vectors *destination_pvs);

#endif // STRUCTURES_STRUCTURE_BSP_DEFINITIONS_H
