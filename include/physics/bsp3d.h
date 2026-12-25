#ifndef PHYSICS_BSP3D_H
#define PHYSICS_BSP3D_H

// Functions defined in tu/blamlibxbox/bsp3d.cpp that other units call, and the node they walk: one 64-bit word with above_child_index in
// bits 63..40, below_child_index in 39..16 and plane_index in 15..0; the console allocates bit-fields from the most significant
// bit, x86 from the least, so the declaration order is reversed for clang.

struct bsp3d;
union real_point3d;

struct bsp3d_node {
#if defined(_XBOX) && !defined(__clang__)
    __int64 above_child_index : 24;
    __int64 below_child_index : 24;
    __int64 plane_index : 16;
#else
    __int64 plane_index : 16;
    __int64 below_child_index : 24;
    __int64 above_child_index : 24;
#endif
};

long bsp3d_test_point(const bsp3d *bsp, long node_index, const real_point3d *point);

#endif // PHYSICS_BSP3D_H
