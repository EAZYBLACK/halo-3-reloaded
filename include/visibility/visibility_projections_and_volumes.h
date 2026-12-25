#ifndef VISIBILITY_VISIBILITY_PROJECTIONS_AND_VOLUMES_H
#define VISIBILITY_VISIBILITY_PROJECTIONS_AND_VOLUMES_H

// Functions defined in tu/blamlibxbox/visibility_projections_and_volumes.cpp that other units call.

union real_point3d;
union real_rectangle2d;
union real_rectangle3d;
struct s_visibility_region;
struct visibility_projection;
struct visibility_volume;

bool visibility_volume_build(const visibility_projection *projection, long projection_index, const real_rectangle2d *frustum_bounds, visibility_volume *volume);
bool visibility_region_test_sphere(const s_visibility_region *region, long region_cluster_index, const real_point3d *bounding_center, float bounding_radius, bool *fully_contained);
bool visibility_project_connected_points_clipped(const visibility_projection *projection, float k_near_plane_offset,
    const real_point3d *k_world_volume_points, long k_world_volume_points_count, real_point3d *clipped_projected_point_cloud_out, short *clipped_projected_point_cloud_out_count,
    long k_max_clipped_points_out, real_rectangle3d *projected_bounds, bool clip_near_plane, bool clip_far_plane, bool clip_output_points_to_projection);

#include <vectorintrinsics.h>

extern const float visibility_projections_and_volumes_zero;
// Tests a sphere against six planes using VMX vector intrinsics.
extern "C" long visibility_volume_test_sphere_planes(const __vector4 *planes, const real_point3d *center, float radius);

#endif // VISIBILITY_VISIBILITY_PROJECTIONS_AND_VOLUMES_H
