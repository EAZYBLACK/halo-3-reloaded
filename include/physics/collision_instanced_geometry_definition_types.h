#ifndef PHYSICS_COLLISION_INSTANCED_GEOMETRY_DEFINITION_TYPES_H
#define PHYSICS_COLLISION_INSTANCED_GEOMETRY_DEFINITION_TYPES_H

struct phys_shape;

struct s_collision_instanced_geometry_definition {
    char cluster_collision_instanced_geometry_shape[44];
    char cluster_collision_instanced_geometry_mopp_bv_tree_shape[28];
    s_tag_block collision_mopp_code_block;
};

static __forceinline const phys_shape *collision_instanced_geometry_get_mopp_shape(
    const s_collision_instanced_geometry_definition *definition)
{
#ifdef HALO3_64BIT
    return *(const phys_shape *const *)definition->cluster_collision_instanced_geometry_mopp_bv_tree_shape;
#else
    return (const phys_shape *)definition->cluster_collision_instanced_geometry_mopp_bv_tree_shape;
#endif
}

#endif // PHYSICS_COLLISION_INSTANCED_GEOMETRY_DEFINITION_TYPES_H
