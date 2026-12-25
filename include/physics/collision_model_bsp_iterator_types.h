#ifndef PHYSICS_COLLISION_MODEL_BSP_ITERATOR_TYPES_H
#define PHYSICS_COLLISION_MODEL_BSP_ITERATOR_TYPES_H

#include "memory/data_types.h"

struct collision_model_definition;

struct collision_model_bsp_iterator {collision_model_definition *collision_model;signed char collision_region_permutation_indices[16];unsigned long bsp_reference;void *bsp;};

#endif // PHYSICS_COLLISION_MODEL_BSP_ITERATOR_TYPES_H
