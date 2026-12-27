// blamlibxbox/collision_bsp_physics_definitions.obj: from the records 0x262d90
// @flags /TP /O2 /Oc
#include "tag_files/tag_groups.h"
#include "physics/collision_bsp_physics_definitions.h"
#include "physics/havok_mopp_code_definitions.h"
#include "physics/collision_bsp_types.h"
#include "physics/havok_collision_geometry_shape.h"
#include "physics/physics_model_shape_internal.h"
#include <new>

// @address 0x274180 ?collision_bsp_physics_fixup@@YA_NPAUs_collision_bsp_physics_definition@@JPAUs_tag_block@@PBUcollision_bsp@@@Z
// @address 0x40c24 k_collision_geometry_shape_vtable
// @address 0x40c44 k_collision_geometry_container_vtable
// @address 0x138c ??_7c_mopp_bv_tree_shape@@6B@
bool collision_bsp_physics_fixup(s_collision_bsp_physics_definition *collision_bsp_physics_definition,
    long mopp_code_index, s_tag_block *mopp_codes, const collision_bsp *bsp)
{
    bool result = false;
    if (bsp->surfaces.count > 0) {
        ::havok_mopp_code_definitions_fixup(mopp_codes);
        phys_bvh_bytecode *code = (phys_bvh_bytecode *)tag_block_get_element_with_size(mopp_codes, mopp_code_index, sizeof(s_havok_mopp_code_definition));
        c_collision_geometry_shape *geometry = new (collision_bsp_physics_definition->collision_geometry_shape)
            c_collision_geometry_shape(phys_fixup_tag(), bsp);
        c_mopp_bv_tree_shape *mopp = new (collision_bsp_physics_definition->mopp_bv_tree_shape)
            c_mopp_bv_tree_shape(phys_fixup_tag(), 0, (phys_compound_shape *)collision_bsp_physics_definition, code);
        result = true;
    }
    return result;
}
