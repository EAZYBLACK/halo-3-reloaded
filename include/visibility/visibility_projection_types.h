#ifndef VISIBILITY_VISIBILITY_PROJECTION_TYPES_H
#define VISIBILITY_VISIBILITY_PROJECTION_TYPES_H

#include <stddef.h>
#include <vectorintrinsics.h>
#include "math/matrix_math_types.h"

struct visibility_volume
{
    __vector4 vector_planes[6];
    short projection_index;
    short region_cluster_index;
    long plane_index;
    short plane_bsp_index;
    short parent_volume_index;
    real_rectangle2d frustum_bounds;
    float portal_nearest_z;
    real_point3d world_vertices[5];
    real_rectangle3d world_bounds;
    real_plane3d world_planes[6];
    real_vector3d world_edge_vectors[4];
};

struct visibility_projection
{
    bool parallel_projection_flag;
    real_matrix4x3 world_to_basis;
    real_matrix4x3 basis_to_world;
    bool near_bounded_flag;
    float near_distance;
    real_plane3d near_plane;
    bool far_bounded_flag;
    bool far_bounded_spherical_flag;
    float far_distance;
    bool volume_bounded_flag;
    visibility_volume volume;
    long convex_hull_point_count;
    real_point2d convex_hull_points[5];
};

typedef char visibility_volume_size[(sizeof(visibility_volume) == 0x170) ? 1 : -1];
typedef char visibility_volume_cluster_offset[(offsetof(visibility_volume, region_cluster_index) == 0x62) ? 1 : -1];
typedef char visibility_volume_flags_offset[(offsetof(visibility_volume, plane_index) == 0x64) ? 1 : -1];
typedef char visibility_volume_frustum_bounds_offset[(offsetof(visibility_volume, frustum_bounds) == 0x6c) ? 1 : -1];
typedef char visibility_volume_portal_nearest_z_offset[(offsetof(visibility_volume, portal_nearest_z) == 0x7c) ? 1 : -1];
typedef char visibility_volume_world_vertices_offset[(offsetof(visibility_volume, world_vertices) == 0x80) ? 1 : -1];
typedef char visibility_volume_world_planes_offset[(offsetof(visibility_volume, world_planes) == 0xd4) ? 1 : -1];
typedef char visibility_projection_size[(sizeof(visibility_projection) == 0x230) ? 1 : -1];
typedef char visibility_projection_far_valid_offset[(offsetof(visibility_projection, far_bounded_flag) == 0x84) ? 1 : -1];
typedef char visibility_projection_far_reversed_offset[(offsetof(visibility_projection, far_bounded_spherical_flag) == 0x85) ? 1 : -1];
typedef char visibility_projection_volume_offset[(offsetof(visibility_projection, volume) == 0x90) ? 1 : -1];
typedef char visibility_projection_convex_hull_point_count_offset[(offsetof(visibility_projection, convex_hull_point_count) == 0x200) ? 1 : -1];

#endif // VISIBILITY_VISIBILITY_PROJECTION_TYPES_H
