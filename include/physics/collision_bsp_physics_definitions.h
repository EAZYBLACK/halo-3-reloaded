#ifndef PHYSICS_COLLISION_BSP_PHYSICS_DEFINITIONS_H
#define PHYSICS_COLLISION_BSP_PHYSICS_DEFINITIONS_H

// Functions defined in tu/blamlibxbox/collision_bsp_physics_definitions.cpp that other units call.

struct collision_bsp;
struct s_collision_bsp_physics_definition {
#ifdef HALO3_64BIT
    char collision_geometry_shape[0x70];
    char mopp_bv_tree_shape[0x40];
#else
    char collision_geometry_shape[80];
    char mopp_bv_tree_shape[32];
#endif
};
struct s_tag_block;

bool collision_bsp_physics_fixup(s_collision_bsp_physics_definition *collision_bsp_physics_definition, long mopp_code_index, s_tag_block *mopp_codes, const collision_bsp *bsp);


#endif // PHYSICS_COLLISION_BSP_PHYSICS_DEFINITIONS_H
