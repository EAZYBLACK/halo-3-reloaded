#ifndef PHYSICS_COLLISION_BSP_H
#define PHYSICS_COLLISION_BSP_H

#include <stddef.h>
#include "cseries/cseries_wrapped.h"

// bits of collision_bsp_test_vector::flags
enum
{
    _collision_bsp_test_front_facing_surfaces_bit = 0,
    _collision_bsp_test_back_facing_surfaces_bit,
    _collision_bsp_test_ignore_two_sided_surfaces_bit,
    _collision_bsp_test_ignore_invisible_surfaces_bit,
    _collision_bsp_test_ignore_breakable_surfaces_bit,
    _collision_bsp_test_allow_early_out_bit
};

// bits of collision_leaf::flags
enum
{
    _collision_leaf_contains_two_sided_bit = 0
};

struct collision_leaf
{
    unsigned char flags;
    unsigned short bsp2d_reference_count;
    unsigned long first_bsp2d_reference_index;
};

struct collision_reference
{
    short plane_index;
    short node_index;
};

#if !defined(_WIN64) && !defined(__LP64__)
typedef char collision_leaf_size[(sizeof(collision_leaf) == 8) ? 1 : -1];
typedef char collision_leaf_count_offset[(offsetof(collision_leaf, bsp2d_reference_count) == 2) ? 1 : -1];
typedef char collision_leaf_first_offset[(offsetof(collision_leaf, first_bsp2d_reference_index) == 4) ? 1 : -1];
#endif
typedef char collision_reference_size[(sizeof(collision_reference) == 4) ? 1 : -1];

// March's collision_materials_extant_flags_test asserts a 512-bit range.
struct s_collision_materials_extant_flags
{
    unsigned long flags[16];
};

typedef char collision_materials_extant_flags_size[(sizeof(s_collision_materials_extant_flags) == 64) ? 1 : -1];

enum e_collision_bsp_test_sphere_flag
{
    _collision_bsp_test_sphere_early_out_bit = 0,
    _collision_bsp_test_sphere_test_leaves_bit,
    _collision_bsp_test_sphere_test_geometry_bit,
    k_collision_bsp_test_sphere_flags_count
};

typedef c_flags<e_collision_bsp_test_sphere_flag, unsigned long, k_collision_bsp_test_sphere_flags_count> c_collision_bsp_test_sphere_flags;

// Functions defined in tu/blamlibxbox/collision_bsp.cpp.

struct collision_bsp;
struct collision_bsp_test_vector_result;
struct collision_bsp_test_sphere_result;
union real_point3d;
union real_vector3d;
struct s_breakable_surface_set;

bool collision_bsp_test_vector(unsigned long flags, const collision_bsp *bsp, const s_collision_materials_extant_flags *collision_materials_extant_flags,
    short breakable_surface_set_count, const s_breakable_surface_set *breakable_surface_sets, const real_point3d *point,
    const real_vector3d *vector, float maximum_t, collision_bsp_test_vector_result *result);
bool collision_bsp_test_sphere(const collision_bsp *bsp, c_collision_bsp_test_sphere_flags flags, long breakable_surface_set_count,
    const s_breakable_surface_set *breakable_surface_sets, const real_point3d *center, float radius,
    collision_bsp_test_sphere_result *result);

union real_point2d;
struct test_sphere_data;
struct test_vector_data;

void bsp3d_test_sphere_recursive(test_sphere_data *data, long child_index);
void bsp2d_test_sphere_recursive(test_sphere_data *data, long child_index, long bsp3d_leaf_index);
void collision_surface_test_sphere(test_sphere_data *data, long surface_index, long bsp3d_leaf_index);
bool collision_bsp_test_vector_recursive(test_vector_data *data, long child_index, float t0, float t1);
bool collision_surface_test_point(const collision_bsp *bsp, short breakable_surface_set_count,
    const s_breakable_surface_set *breakable_surface_sets, long surface_index, short projection_axis, bool projection_sign,
    const real_point2d *point);
long collision_leaf_test_vector(const collision_bsp *bsp, const s_collision_materials_extant_flags *collision_materials_extant_flags,
    short breakable_surface_set_count, const s_breakable_surface_set *breakable_surface_sets, const real_point3d *point,
    const real_vector3d *vector, long leaf_index, long plane_index, float t, bool test_surface_flag);

#endif // PHYSICS_COLLISION_BSP_H
