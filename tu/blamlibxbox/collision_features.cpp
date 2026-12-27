// blamlibxbox/collision_features.obj: from the records 0x2989a8 0x298b20 0x299020 0x299268 0x299478 0x299740 0x299850 0x299920 0x299a18 0x299cd0 0x299e40 0x29a0d0 0x29a3c0
// @flags /TP /O2 /Oc
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "scenario/scenario.h"
// @address 0x2a9e10 ?collision_features_from_point@@YAXPBTreal_point3d@@MMJKJJEEFPAUcollision_feature_list@@@Z
#include <math.h>
#include "math/real_math.h"
#include "math/projection_math.h"
#include "scenario/scenario_access.h"
#include "physics/collision_features.h"
#include "physics/collision_feature_types.h"
#include "physics/collision_bsp_query_types.h"
#include "math/matrix_math.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "physics/collision_surface_types.h"
#include "physics/structure_bsp_seam_link_types.h"
#include "structures/structure_seam_types.h"
#include "physics/collision_bsp_types.h"
#include "math/real_math_types.h"
#include "scenario/scenario_tag.h"

const float collision_features_k_epsilon = 0.0001f;

#include "structures/structure_bsp_tag.h"
#include "structures/structure_runtime_resources.h"
#include "structures/structure_seams.h"

void collision_features_from_point(const real_point3d *point, float height, float width,
                                   long object_index, unsigned long bsp_reference, long structure_bsp_index, long surface_index, unsigned char flags, unsigned char breakable_surface_index,
                                   short material_index, collision_feature_list *features)
{
    if (features->sphere_count >= 0 && features->sphere_count < 256) {
        collision_sphere *sphere = &features->spheres[features->sphere_count++];
        sphere->object_index = object_index;
        sphere->bsp_reference = bsp_reference;
        sphere->structure_bsp_index = structure_bsp_index;
        sphere->surface_index = surface_index;
        sphere->flags = flags;
        sphere->breakable_surface_index = breakable_surface_index;
        sphere->material_index = material_index;
        sphere->center = *point;
        sphere->radius = width;
    }
    if (height > 0.0f) {
        float bottom = point->z - height;
        if (features->sphere_count < 256) {
            collision_sphere *sphere = &features->spheres[features->sphere_count++];
            sphere->object_index = object_index;
            sphere->bsp_reference = bsp_reference;
            sphere->structure_bsp_index = structure_bsp_index;
            sphere->surface_index = surface_index;
            sphere->flags = flags;
            sphere->breakable_surface_index = breakable_surface_index;
            sphere->material_index = material_index;
            set_real_point3d(&sphere->center, point->x, point->y, bottom);
            sphere->radius = width;
        }
        if (features->cylinder_count >= 0 && features->cylinder_count < 256) {
            collision_cylinder *cylinder = &features->cylinders[features->cylinder_count++];
            cylinder->object_index = object_index;
            cylinder->bsp_reference = bsp_reference;
            cylinder->structure_bsp_index = structure_bsp_index;
            cylinder->surface_index = surface_index;
            cylinder->flags = flags;
            cylinder->breakable_surface_index = breakable_surface_index;
            cylinder->material_index = material_index;
            set_real_point3d(&cylinder->base, point->x, point->y, bottom);
            set_real_vector3d(&cylinder->height, 0.0f, 0.0f, height);
            cylinder->width = width;
        }
    }
}

static __forceinline real_vector2d *collision_features_perpendicular2d(const real_vector2d *vector, real_vector2d *result)
{
    result->i = -vector->j;
    result->j = vector->i;
    return result;
}
void collision_features_from_polygon(short point_count, const real_point3d *points, const real_plane3d *plane, float height, float width,
                                     long object_index, unsigned long bsp_reference, long structure_bsp_index, long surface_index, unsigned char flags, unsigned char breakable_surface_index,
                                     short material_index, collision_feature_list *features)
{
    if (features->prism_count < 256) {
        collision_prism *prism = &features->prisms[features->prism_count++];
        prism->object_index = object_index;
        prism->bsp_reference = bsp_reference;
        prism->structure_bsp_index = structure_bsp_index;
        prism->surface_index = surface_index;
        prism->flags = flags;
        prism->breakable_surface_index = breakable_surface_index;
        prism->material_index = material_index;
        prism->plane = *plane;
        prism->height = width;
        prism->projection_axis = projection_from_vector3d(&prism->plane.normal);
        prism->projection_sign = projection_sign_from_vector3d(&prism->plane.normal, prism->projection_axis);
        prism->point_count = point_count;
        for (short i = 0; i < prism->point_count; i++)
            project_point3d(&points[i], prism->projection_axis, prism->projection_sign, &prism->points[i]);
        if (height > 0.0f && plane->normal.k < 0.0f) {
            prism->plane.distance -= height * prism->plane.normal.k;
            if (prism->projection_axis != 2) {
                short component = global_projection3d_mappings[prism->projection_axis][prism->projection_sign][1] - 2 == 0;
                for (short i = 0; i < prism->point_count; i++)
                    prism->points[i].n[component] -= height;
            }
        }
    }
}

static __forceinline long collision_features_structure_seams_connected_structure_bsp_get(long structure_bsp_index, long seam_index)
{
    s_seam_mapping *mapping = &tls_structure_seam_globals()->seam_mappings[seam_index];
    bool above = structure_bsp_index - mapping->bsp_indices[1] == 0;
    long connected_structure_bsp_index = -1;
    if (mapping->bsp_indices[above] == structure_bsp_index)
        connected_structure_bsp_index = mapping->bsp_indices[!above];
    return connected_structure_bsp_index;
}

static __forceinline real_vector2d *collision_features_from_line_perpendicular2d(const real_vector3d *vector, real_vector2d *result)
{
    result->i = -vector->j;
    result->j = vector->i;
    return result;
}
static __forceinline float collision_features_from_line_dot_product2d(const real_point3d *a, const real_vector2d *b)
{
    return a->x * b->i + a->y * b->j;
}
static __forceinline real_point3d *collision_features_from_line_add_vectors3d(const real_point3d *a, const real_vector3d *b, real_point3d *result)
{
    result->x = a->x + b->i;
    result->y = a->y + b->j;
    result->z = a->z + b->k;
    return result;
}
static __forceinline short collision_features_from_line_projection_from_vector3d(const real_vector3d *vector)
{
    float abs_i = (float)fabs(vector->i);
    float abs_j = (float)fabs(vector->j);
    float abs_k = (float)fabs(vector->k);
    short axis;
    if (abs_k >= abs_j && abs_k >= abs_i)
        axis = 2;
    else if (abs_j >= abs_i)
        axis = 1;
    else
        axis = 0;
    return axis;
}
static __forceinline bool collision_features_from_line_projection_sign_from_vector3d(const real_vector3d *vector, short axis)
{
    return (&vector->i)[axis] > 0.0f;
}
static __forceinline real_point2d *collision_features_from_line_project_point3d(const real_point3d *point, short axis, bool sign, real_point2d *result)
{
    const float *coordinates = &point->x;
    float y = coordinates[global_projection3d_mappings[axis][sign][1]];
    float x = coordinates[global_projection3d_mappings[axis][sign][0]];
    result->x = x;
    result->y = y;
    return result;
}

// @address 0x2a9f88 collision_features_from_line
extern "C" void collision_features_from_line(const real_point3d *point, const real_vector3d *vector, float height, float width,
    long object_index, unsigned long bsp_reference, long structure_bsp_index, long surface_index, unsigned char flags, unsigned char breakable_surface_index,
    short material_index, collision_feature_list *features)
{
    const real_vector3d *direction = vector;
    if (features->cylinder_count >= 0 && features->cylinder_count < 256)
    {
        collision_cylinder *cylinder = &features->cylinders[features->cylinder_count++];
        cylinder->object_index = object_index;
        cylinder->bsp_reference = bsp_reference;
        cylinder->structure_bsp_index = structure_bsp_index;
        cylinder->surface_index = surface_index;
        cylinder->flags = flags;
        cylinder->breakable_surface_index = breakable_surface_index;
        cylinder->material_index = material_index;
        cylinder->base = *point;
        cylinder->height = *vector;
        cylinder->width = width;
    }

    if (height > 0.0f)
    {
        if (features->cylinder_count < 256)
        {
            collision_cylinder *cylinder = &features->cylinders[features->cylinder_count++];
            cylinder->object_index = object_index;
            cylinder->bsp_reference = bsp_reference;
            cylinder->structure_bsp_index = structure_bsp_index;
            cylinder->surface_index = surface_index;
            cylinder->flags = flags;
            cylinder->breakable_surface_index = breakable_surface_index;
            cylinder->material_index = material_index;
            set_real_point3d(&cylinder->base, point->x, point->y, point->z - height);
            cylinder->height = *vector;
            cylinder->width = width;
        }

        real_vector2d perpendicular;
        collision_features_from_line_perpendicular2d(direction, &perpendicular);
        // match: 0x2a9f88: dead stores preserve temporary numbering for floating-point instruction selection.
        {
            long tpad[4];
            tpad[1] = (long)((object_index ^ 1) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 2) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 3) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 4) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 5) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 6) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 7) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 8) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 9) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 10) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 11) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 12) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 13) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 14) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 15) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 16) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 17) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 18) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 19) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 20) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 21) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 22) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 23) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 24) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 25) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 26) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 27) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 28) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 29) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 30) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 31) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 32) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 33) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 34) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 35) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 36) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 37) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 38) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 39) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 40) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 41) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 42) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 43) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 44) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 45) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 46) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 47) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 48) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 49) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 50) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 51) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 52) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 53) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 54) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 55) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 56) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 57) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 58) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 59) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 60) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 61) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 62) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 63) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 64) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 65) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 66) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 67) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 68) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 69) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 70) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 71) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 72) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 73) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 74) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 75) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 76) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 77) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 78) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 79) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 80) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 81) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 82) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 83) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 84) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 85) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 86) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 87) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 88) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 89) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 90) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 91) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 92) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 93) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 94) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 95) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 96) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 97) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 98) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 99) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 100) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 101) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 102) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 103) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 104) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 105) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 106) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 107) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 108) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 109) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 110) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 111) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 112) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 113) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 114) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 115) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 116) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 117) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 118) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 119) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 120) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 121) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 122) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 123) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 124) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 125) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 126) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 127) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 128) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 129) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 130) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 131) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 132) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 133) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 134) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 135) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 136) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 137) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 138) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 139) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 140) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 141) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 142) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 143) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 144) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 145) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 146) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 147) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 148) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 149) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 150) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 151) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 152) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 153) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 154) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 155) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 156) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 157) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 158) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 159) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 160) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 161) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 162) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 163) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 164) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 165) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 166) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 167) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 168) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 169) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 170) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 171) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 172) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 173) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 174) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 175) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 176) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 177) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 178) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 179) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 180) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 181) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 182) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 183) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 184) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 185) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 186) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 187) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 188) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 189) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 190) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 191) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 192) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 193) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 194) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 195) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 196) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 197) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 198) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 199) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 200) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 201) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 202) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 203) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 204) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 205) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 206) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 207) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 208) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 209) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 210) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 211) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 212) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 213) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 214) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 215) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 216) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 217) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 218) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 219) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 220) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 221) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 222) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 223) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 224) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 225) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 226) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 227) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 228) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 229) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 230) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 231) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 232) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 233) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 234) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 235) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 236) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 237) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 238) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 239) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 240) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 241) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 242) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 243) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 244) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 245) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 246) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 247) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 248) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 249) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 250) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 251) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 252) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 253) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 254) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 255) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 256) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 257) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 258) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 259) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 260) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 261) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 262) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 263) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 264) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 265) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 266) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 267) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 268) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 269) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 270) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 271) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 272) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 273) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 274) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 275) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 276) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 277) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 278) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 279) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 280) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 281) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 282) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 283) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 284) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 285) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 286) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 287) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 288) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 289) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 290) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 291) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 292) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 293) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 294) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 295) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 296) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 297) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 298) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 299) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 300) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 301) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 302) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 303) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 304) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 305) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 306) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 307) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 308) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 309) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 310) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 311) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 312) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 313) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 314) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 315) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 316) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 317) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 318) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 319) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 320) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 321) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 322) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 323) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 324) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 325) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 326) * (long)structure_bsp_index);
            tpad[3] = (long)((object_index ^ 327) * (long)structure_bsp_index);
            tpad[0] = (long)((object_index ^ 328) * (long)structure_bsp_index);
            tpad[1] = (long)((object_index ^ 329) * (long)structure_bsp_index);
            tpad[2] = (long)((object_index ^ 330) * (long)structure_bsp_index);
        }
        if (normalize2d(&perpendicular) != 0.0f)
        {
            float distance = collision_features_from_line_dot_product2d(point, &perpendicular);
            real_point3d points[4];
            points[0] = *point;
            collision_features_from_line_add_vectors3d(point, direction, &points[1]);
            points[2] = points[1];
            points[2].z -= height;
            points[3] = points[0];
            points[3].z -= height;

            if (features->prism_count < 256)
            {
                collision_prism *prism = &features->prisms[features->prism_count++];
                prism->object_index = object_index;
                prism->bsp_reference = bsp_reference;
                prism->structure_bsp_index = structure_bsp_index;
                prism->surface_index = surface_index;
                prism->flags = flags;
                prism->breakable_surface_index = breakable_surface_index;
                prism->material_index = material_index;
                set_real_vector3d(&prism->plane.normal, perpendicular.i, perpendicular.j, 0.0f);
                prism->plane.distance = distance;
                prism->height = width;
                prism->projection_axis = collision_features_from_line_projection_from_vector3d(&prism->plane.normal);
                prism->projection_sign = collision_features_from_line_projection_sign_from_vector3d(&prism->plane.normal, prism->projection_axis);
                prism->point_count = 4;
                for (short point_index = 0; point_index < prism->point_count; point_index++)
                    collision_features_from_line_project_point3d(&points[point_index], prism->projection_axis, prism->projection_sign, &prism->points[point_index]);
            }

            real_point3d temporary = points[1];
            points[1] = points[3];
            points[3] = temporary;

            if (features->prism_count < 256)
            {
                collision_prism *prism = &features->prisms[features->prism_count++];
                prism->object_index = object_index;
                prism->bsp_reference = bsp_reference;
                prism->structure_bsp_index = structure_bsp_index;
                prism->surface_index = surface_index;
                prism->flags = flags;
                prism->breakable_surface_index = breakable_surface_index;
                prism->material_index = material_index;
                set_real_vector3d(&prism->plane.normal, -perpendicular.i, -perpendicular.j, 0.0f);
                prism->plane.distance = -distance;
                prism->height = width;
                prism->projection_axis = collision_features_from_line_projection_from_vector3d(&prism->plane.normal);
                prism->projection_sign = collision_features_from_line_projection_sign_from_vector3d(&prism->plane.normal, prism->projection_axis);
                prism->point_count = 4;
                for (short point_index = 0; point_index < prism->point_count; point_index++)
                    collision_features_from_line_project_point3d(&points[point_index], prism->projection_axis, prism->projection_sign, &prism->points[point_index]);
            }
        }
    }
}

// @address 0x2aa6d0 collision_features_from_edge
extern "C" void collision_features_from_edge(const collision_bsp *bsp, long edge_index, const real_matrix4x3 *matrix, float height,
    float width, long object_index, unsigned long bsp_reference, long structure_bsp_index, collision_feature_list *features)
{
    const collision_edge *edge = &((const collision_edge *)bsp->edges.address)[edge_index];
    const collision_surface *left = &((const collision_surface *)bsp->surfaces.address)[edge->surface_indices[0]];
    const collision_surface *right = &((const collision_surface *)bsp->surfaces.address)[edge->surface_indices[1]];
    if (left->plane_designator != right->plane_designator) {
        const real_point3d *start = &((const collision_vertex *)bsp->vertices.address)[edge->vertex_indices[0]].point;
        const real_point3d *end = &((const collision_vertex *)bsp->vertices.address)[edge->vertex_indices[1]].point;
        long left_plane_index = left->plane_designator & 0x7fff;
        long right_plane_index = right->plane_designator & 0x7fff;
        const real_plane3d *left_plane = &((const real_plane3d *)bsp->planes.address)[left_plane_index];
        const real_plane3d *right_plane = &((const real_plane3d *)bsp->planes.address)[right_plane_index];
        bool left_flipped = (left->plane_designator & 0x8000) != 0;
        bool right_flipped = (right->plane_designator & 0x8000) != 0;
        real_vector3d direction;
        vector_from_points3d(start, end, &direction);
        if (left_plane_index == right_plane_index ||
            (left_flipped == right_flipped && triple_product3d(&left_plane->normal, &right_plane->normal, &direction) > -0.0001f) ||
            (left_flipped != right_flipped && triple_product3d(&left_plane->normal, &right_plane->normal, &direction) < collision_features_k_epsilon)) {
            real_point3d transformed_start;
            const real_vector3d *line = matrix ? matrix4x3_transform_vector(matrix, &direction, &direction) : &direction;
            const real_point3d *point = matrix ? matrix4x3_transform_point(matrix, start, &transformed_start) : start;
            collision_features_from_line(point, line, height, width, object_index, bsp_reference, structure_bsp_index, edge->surface_indices[0], left->flags,
                (unsigned char)left->breakable_surface_set_index, left->material_index, features);
        }
    }
}

static __forceinline short collision_features_surface_polygon(const collision_bsp *bsp, long surface_index, real_point3d *points)
{
    const collision_surface *surface = &((const collision_surface *)bsp->surfaces.address)[surface_index];
    long first_edge = (unsigned short)surface->first_edge_index;
    long edge_index = first_edge;
    short count = 0;
    do {
        const collision_edge *edge = &((const collision_edge *)bsp->edges.address)[edge_index];
        long side = edge->surface_indices[1] == surface_index;
        points[count++] = ((const collision_vertex *)bsp->vertices.address)[edge->vertex_indices[side]].point;
        edge_index = (unsigned short)edge->edge_indices[side];
    } while (edge_index != first_edge);
    return count;
}
static __forceinline real_plane3d *collision_features_get_plane(const collision_bsp *bsp, long designator, real_plane3d *result)
{
    const real_plane3d *plane = &((const real_plane3d *)bsp->planes.address)[designator & 0x7fff];
    if (designator & 0x8000) {
        result->normal.i = -plane->normal.i;
        result->normal.j = -plane->normal.j;
        result->normal.k = -plane->normal.k;
        result->distance = -plane->distance;
    } else {
        *result = *plane;
    }
    return result;
}
static __forceinline real_point3d *collision_features_transform_point(const real_matrix4x3 *matrix, const real_point3d *point, real_point3d *const &result)
{
    float x = point->x * matrix->scale;
    float y = point->y * matrix->scale;
    float z = point->z * matrix->scale;
    result->x = matrix->forward.i * x + matrix->left.i * y + matrix->up.i * z + matrix->position.x;
    result->y = matrix->forward.j * x + matrix->left.j * y + matrix->up.j * z + matrix->position.y;
    result->z = matrix->forward.k * x + matrix->left.k * y + matrix->up.k * z + matrix->position.z;
    return result;
}
static __forceinline real_vector3d *collision_features_rotate_vector(const real_matrix4x3 *matrix, const real_vector3d *vector, real_vector3d *result)
{
    float i = vector->i, j = vector->j, k = vector->k;
    result->i = matrix->forward.i * i + matrix->left.i * j + matrix->up.i * k;
    result->j = matrix->forward.j * i + matrix->left.j * j + matrix->up.j * k;
    result->k = matrix->forward.k * i + matrix->left.k * j + matrix->up.k * k;
    return result;
}
static __forceinline real_plane3d *collision_features_transform_plane(const real_matrix4x3 *matrix, const real_plane3d *plane, real_plane3d *result)
{
    collision_features_rotate_vector(matrix, &plane->normal, &result->normal);
    result->distance = matrix->scale * plane->distance + dot_product3d(&matrix->position, &result->normal);
    return result;
}

// @address 0x2aa8e0 collision_features_from_surface
extern "C" void collision_features_from_surface(const collision_bsp *bsp, long surface_index, const real_matrix4x3 *matrix, float height,
    float width, long object_index, unsigned long bsp_reference, long structure_bsp_index, collision_feature_list *features)
{
    const collision_surface *surface = &((const collision_surface *)bsp->surfaces.address)[surface_index];
    real_point3d points[8];
    short count = collision_features_surface_polygon(bsp, surface_index, points);
    real_plane3d plane;
    collision_features_get_plane(bsp, surface->plane_designator, &plane);
    if (matrix) {
        for (short i = 0; i < count; i++)
            collision_features_transform_point(matrix, &points[i], &points[i]);
        collision_features_transform_plane(matrix, &plane, &plane);
    }
    collision_features_from_polygon(count, points, &plane, height, width, object_index, bsp_reference, structure_bsp_index, surface_index,
        surface->flags, (unsigned char)surface->breakable_surface_set_index, surface->material_index, features);
}

static __forceinline s_structure_bsp_resources *collision_features_structure_bsp_resources_get(structure_bsp *bsp)
{
    const s_structure_bsp_resource *resource = &bsp->resource_interface;
    const c_structure_bsp_resource_interface *resource_interface = &resource->tag_resources;
    return resource->use_tag_resource ? resource_interface->get_resources() : (s_structure_bsp_resources *)resource->raw_resources.address;
}

// @address 0x2aaba8 ?structure_bsp_surface_is_active@@YA_NJJ@Z
bool structure_bsp_surface_is_active(long structure_bsp_index, long surface_index)
{
    structure_bsp *bsp = global_structure_bsp_get(structure_bsp_index);
    collision_bsp *collision = collision_features_structure_bsp_resources_get(bsp)->collision_bsp;
    bool active = true;
    short seam_link_index = ((s_collision_surface *)collision->surfaces.address)[surface_index].material_index;
    if (seam_link_index != -1) {
        short seam_index = ((s_structure_bsp_seam_link *)bsp->collision_materials.address)[seam_link_index].seam_mapping_block_index;
        if (seam_index != -1 && collision_features_structure_seams_connected_structure_bsp_get(structure_bsp_index, seam_index) != -1)
            active = false;
    }
    return active;
}

// @address 0x2aacb8 ?structure_bsp_edge_is_active@@YA_NJJ@Z
bool structure_bsp_edge_is_active(long structure_bsp_index, long edge_index)
{
    structure_bsp *bsp = global_structure_bsp_get(structure_bsp_index);
    collision_bsp *collision = (collision_bsp *)collision_features_structure_bsp_resources_get(bsp)->collision_bsp;
    collision_edge *edge = &((collision_edge *)collision->edges.address)[edge_index];
    const short *surfaces = &edge->surface_indices[0];
    bool active = false;
    for (unsigned long side = 0; side < 2; side++) {
        short surface_index = surfaces[side];
        if (surface_index != -1 && structure_bsp_surface_is_active(structure_bsp_index, surface_index)) {
            active = true;
            break;
        }
    }
    return active;
}

// @address 0x2aad88 ?structure_bsp_vertex_is_active@@YA_NJJ@Z
bool structure_bsp_vertex_is_active(long structure_bsp_index, long vertex_index)
{
    structure_bsp *bsp = global_structure_bsp_get(structure_bsp_index);
    collision_bsp *collision = (collision_bsp *)collision_features_structure_bsp_resources_get(bsp)->collision_bsp;
    unsigned short edge_index = ((const collision_vertex *)collision->vertices.address)[vertex_index].first_edge_index;
    collision_edge *edge = &((collision_edge *)collision->edges.address)[edge_index];
    long next_edge = edge->vertex_indices[0] == vertex_index ? (unsigned short)edge->edge_indices[0] : (unsigned short)edge->edge_indices[1];
    bool active = false;
    if (structure_bsp_edge_is_active(structure_bsp_index, edge_index) || next_edge != -1 && structure_bsp_edge_is_active(structure_bsp_index, next_edge))
        active = true;
    return active;
}

// @address 0x2ab2a8 collision_cylinder_test_vector
extern "C" bool collision_cylinder_test_vector(const collision_cylinder *cylinder, const real_point3d *point, const real_vector3d *vector,
    // match: 0x2ab2a8: pointer __restrict qualifier prevents alias reload
    float *__restrict fraction, real_plane3d *plane)
{
    float height_squared = magnitude_squared3d(&cylinder->height);
    float height_dot_vector = dot_product3d(&cylinder->height, vector);
    float vector_squared = magnitude_squared3d(vector);
    float a = height_squared * vector_squared - height_dot_vector * height_dot_vector;
    if (a == 0.0f)
        return false;
    real_vector3d relative;
    vector_from_points3d(&cylinder->base, point, &relative);
    float height_dot_relative = dot_product3d(&cylinder->height, &relative);
    float vector_dot_relative = dot_product3d(vector, &relative);
    float relative_squared = magnitude_squared3d(&relative);
    float radius_squared = cylinder->width * cylinder->width;
    float b = height_dot_relative * height_dot_vector - height_squared * vector_dot_relative;
    float c = height_squared * (relative_squared - radius_squared) - height_dot_relative * height_dot_relative;
    float discriminant = b * b - a * c;
    if (discriminant < 0.0f)
        return false;
    float root = sqrtf(discriminant);
    float inverse_a = 1.0f / a;
    float start = (b - root) * inverse_a;
    float end = (b + root) * inverse_a;
    if (start > 1.0f || end < 0.0f)
        return false;
    start = start > 0.0f ? start : 0.0f;
    end = end < 1.0f ? end : 1.0f;
    if (height_dot_vector != 0.0f) {
        float bottom = -height_dot_relative / height_dot_vector;
        float top = (height_squared - height_dot_relative) / height_dot_vector;
        if (height_dot_vector > 0.0f) {
            if (start < bottom)
                start = bottom;
            if (end > top)
                end = top;
        } else {
            if (start < top)
                start = top;
            if (end > bottom)
                end = bottom;
        }
        if (start > end)
            return false;
    } else if (height_dot_relative < 0.0f || height_dot_relative > height_squared) {
        return false;
    }
    *fraction = start;
    real_vector3d intersection;
    point_from_line3d(&relative, vector, *fraction, &intersection);
    point_from_line3d(&intersection, &cylinder->height,
        -dot_product3d(&cylinder->height, &intersection) / height_squared, &plane->normal);
    if (normalize3d(&plane->normal) == 0.0f)
        set_real_vector3d(&plane->normal, 1.0f, 0.0f, 0.0f);
    plane->distance = dot_product3d(&cylinder->base, &plane->normal) + cylinder->width;
    return true;
}

static __forceinline void collision_features_from_vertex(const collision_bsp *bsp, long vertex_index, const real_matrix4x3 *matrix,
    float height, float width, long object_index, unsigned long bsp_reference, long structure_bsp_index, collision_feature_list *features)
{
    const collision_vertex *vertex = &((const collision_vertex *)bsp->vertices.address)[vertex_index];
    long surface_index = ((const collision_edge *)bsp->edges.address)[(unsigned short)vertex->first_edge_index].surface_indices[0];
    const collision_surface *surface = &((const collision_surface *)bsp->surfaces.address)[surface_index];
    real_point3d transformed_point;
    const real_point3d *point = matrix ? collision_features_transform_point(matrix, &vertex->point, &transformed_point) : &vertex->point;
    collision_features_from_point(point, height, width, object_index, bsp_reference, structure_bsp_index, surface_index, surface->flags,
        (unsigned char)surface->breakable_surface_set_index, surface->material_index, features);
}

// @address 0x2aae80 ?collision_bsp_get_features_in_sphere@@YAXPBUcollision_bsp@@PBUcollision_bsp_test_sphere_result@@PBUreal_matrix4x3@@MMJKJJPAUcollision_feature_list@@@Z
void collision_bsp_get_features_in_sphere(struct collision_bsp const *bsp, struct collision_bsp_test_sphere_result const *result,
    struct real_matrix4x3 const *matrix, float height, float width, long object_index, unsigned long bsp_reference, long instanced_geometry_index,
    long structure_bsp_index, struct collision_feature_list *features)
{
    for (long i = 0; i < result->vertex_count; i++) {
        if (object_index != -1 || instanced_geometry_index != -1 ||
            (structure_bsp_index != -1 && structure_bsp_vertex_is_active(structure_bsp_index, result->vertex_indices[i])))
            collision_features_from_vertex(bsp, result->vertex_indices[i], matrix, height, width, object_index, bsp_reference, structure_bsp_index, features);
    }
    for (long i = 0; i < result->edge_count; i++) {
        if (object_index != -1 || instanced_geometry_index != -1 ||
            (structure_bsp_index != -1 && structure_bsp_edge_is_active(structure_bsp_index, result->edge_indices[i])))
            collision_features_from_edge(bsp, result->edge_indices[i], matrix, height, width, object_index, bsp_reference, structure_bsp_index, features);
    }
    for (long i = 0; i < result->surface_count; i++) {
        if (object_index != -1 || instanced_geometry_index != -1 ||
            (structure_bsp_index != -1 && structure_bsp_surface_is_active(structure_bsp_index, result->surface_indices[i])))
            collision_features_from_surface(bsp, result->surface_indices[i], matrix, height, width, object_index, bsp_reference, structure_bsp_index, features);
    }
}

// @address 0x2ab138 collision_sphere_test_vector
extern "C" bool collision_sphere_test_vector(
    // match: 0x2ab138: pointer __restrict qualifier prevents alias reload
    const collision_sphere *sphere, const real_point3d *point, const real_vector3d *vector, float *__restrict fraction, real_plane3d *plane)
{
    real_vector3d relative;
    vector_from_points3d(point, &sphere->center, &relative);
    float distance_squared = magnitude_squared3d(&relative) - sphere->radius * sphere->radius;
    bool hit = false;
    if (!(distance_squared > 0.0f)) {
        *fraction = 0.0f;
        hit = true;
    } else {
        float projection = dot_product3d(vector, &relative);
        if (projection > 0.0f) {
            float vector_squared = magnitude_squared3d(vector);
            float discriminant = projection * projection - vector_squared * distance_squared;
            if (discriminant >= 0.0f) {
                float near_distance = projection - sqrtf(discriminant);
                if (near_distance <= vector_squared) {
                    *fraction = near_distance / vector_squared;
                    hit = true;
                }
            }
        }
    }
    if (hit) {
        real_vector3d scaled;
        float vi = vector->i;
        float vj = vector->j;
        float vk = vector->k;
        float t = *fraction;
        scaled.i = vi * t;
        scaled.j = vj * t;
        scaled.k = vk * t;
        plane->normal.j = scaled.j - relative.j;
        plane->normal.i = scaled.i - relative.i;
        plane->normal.k = scaled.k - relative.k;
        if (!(normalize3d(&plane->normal) != 0.0f))
            set_real_vector3d(&plane->normal, 0.0f, 0.0f, 1.0f);
        plane->distance = dot_product3d(&sphere->center, &plane->normal) + sphere->radius;
    }
    return hit;
}

// match: 0x2ab538: the shared external function adds a call and changes the frame.
static __forceinline float collision_features_plane3d_distance_to_point(const real_plane3d *plane, const real_point3d *point)
{
    return plane->normal.i * point->x + plane->normal.j * point->y + plane->normal.k * point->z - plane->distance;
}

// @address 0x2ab538 collision_prism_test_vector
extern "C" bool collision_prism_test_vector(
    // match: 0x2ab538: pointer __restrict qualifier prevents alias reload
    const collision_prism *prism, const real_point3d *point, const real_vector3d *vector, float *__restrict fraction, real_plane3d *plane)
{
    float lower = 0.0f, upper = 1.0f;
    float distance = collision_features_plane3d_distance_to_point(&prism->plane, point);
    float dot = dot_product3d(vector, &prism->plane.normal);
    if (fabsf(dot - 0.0f) >= collision_features_k_epsilon) {
        float inverse = 1.0f / dot;
        float near_fraction = -inverse * distance;
        float far_fraction = -inverse * (distance - prism->height);
        if (dot > 0.0f) {
            if (lower < near_fraction)
                lower = near_fraction;
            if (upper > far_fraction)
                upper = far_fraction;
        } else {
            if (lower < far_fraction)
                lower = far_fraction;
            if (upper > near_fraction)
                upper = near_fraction;
        }
        if (lower > upper)
            return false;
    } else if (distance < 0.0f || distance >= prism->height) {
        return false;
    }
    real_point3d projected_point;
    point_from_line3d(point, &prism->plane.normal, -distance, &projected_point);
    real_vector3d projected_vector;
    point_from_line3d(vector, &prism->plane.normal, -dot, &projected_vector);
    real_point2d point2;
    project_point3d(&projected_point, prism->projection_axis, prism->projection_sign, &point2);
    real_vector2d vector2;
    project_vector3d(&projected_vector, prism->projection_axis, prism->projection_sign, &vector2);
    for (long i = 0; i < prism->point_count; i++) {
        const real_point2d *a = &prism->points[i];
        const real_point2d *b = &prism->points[i + 1 < prism->point_count ? i + 1 : 0];
        real_vector2d edge, offset;
        vector_from_points2d(a, b, &edge);
        vector_from_points2d(a, &point2, &offset);
        float denominator = cross_product2d(&vector2, &edge);
        float numerator = cross_product2d(&edge, &offset);
        if (fabsf(denominator - 0.0f) >= collision_features_k_epsilon) {
            float f = numerator / denominator;
            if (denominator < 0.0f) {
                if (lower < f)
                    lower = f;
            } else {
                if (upper > f)
                    upper = f;
            }
            if (lower > upper)
                return false;
        } else if (numerator < 0.0f) {
            return false;
        }
    }
    *fraction = lower;
    plane->normal = prism->plane.normal;
    plane->distance = prism->plane.distance + prism->height;
    return true;
}

template<class T> static __forceinline void collision_features_plane_set_user(collision_plane *result, const T *feature)
{
    result->object_index = feature->object_index;
    result->bsp_reference = feature->bsp_reference;
    result->surface_index = feature->surface_index;
    result->flags = feature->flags;
    result->breakable_surface_index = feature->breakable_surface_index;
    result->material_index = feature->material_index;
}

// @address 0x2ab828 ?collision_features_test_vector@@YA_NPBUcollision_feature_list@@PBTreal_point3d@@PBTreal_vector3d@@PAUcollision_plane@@@Z
bool collision_features_test_vector(struct collision_feature_list const *features, union real_point3d const *point,
    union real_vector3d const *vector, struct collision_plane *collision)
{
    float best_t = 3.4028234663852886e+38f;
    float threshold = -0.0001f;
    short best_type = -1;
    short best_index = -1;
    real_plane3d best_plane;
    for (short type = 0; type < NUMBER_OF_COLLISION_FEATURE_TYPES; type++) {
        for (short index = 0; index < features->count[type]; index++) {
            float t;
            real_plane3d plane;
            if ((type == _collision_feature_sphere && collision_sphere_test_vector(&features->spheres[index], point, vector, &t, &plane)) ||
                (type == _collision_feature_cylinder && collision_cylinder_test_vector(&features->cylinders[index], point, vector, &t, &plane)) ||
                (type == _collision_feature_prism && collision_prism_test_vector(&features->prisms[index], point, vector, &t, &plane))) {
                if (best_t > t && dot_product3d(vector, &plane.normal) < threshold) {
                    best_t = t;
                    best_type = type;
                    best_index = index;
                    best_plane = plane;
                }
            }
        }
    }
    if (best_type != -1) {
        collision->t = best_t;
        point_from_line3d(point, vector, best_t, &collision->point);
        collision->plane = best_plane;
        switch (best_type) {
        case _collision_feature_sphere:
            collision_features_plane_set_user(collision, &features->spheres[best_index]);
            break;
        case _collision_feature_cylinder:
            collision_features_plane_set_user(collision, &features->cylinders[best_index]);
            break;
        case _collision_feature_prism:
            collision_features_plane_set_user(collision, &features->prisms[best_index]);
            break;
        }
        return true;
    }
    collision->t = 1.0f;
    point_from_line3d(point, vector, 1.0f, &collision->point);
    return false;
}
