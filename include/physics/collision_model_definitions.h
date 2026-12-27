#ifndef PHYSICS_COLLISION_MODEL_DEFINITIONS_H
#define PHYSICS_COLLISION_MODEL_DEFINITIONS_H

// Functions defined in tu/blamlibxbox/collision_model_definitions.cpp that other units call.

void collision_model_fixup(long collision_model_definition_index);
extern "C" bool structure_bsp_fixup_havok_definitions(long structure_bsp_tag_index, void *structure_resources);

#ifdef HALO3_64BIT
struct structure_bsp;
void collision_model_unpack_bsp_instances_64(structure_bsp *bsp);
#endif

#endif // PHYSICS_COLLISION_MODEL_DEFINITIONS_H
