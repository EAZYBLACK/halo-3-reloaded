#ifndef PHYSICS_COLLISION_FEATURES_H
#define PHYSICS_COLLISION_FEATURES_H

enum
{
    _collision_feature_sphere = 0,
    _collision_feature_cylinder,
    _collision_feature_prism,
    NUMBER_OF_COLLISION_FEATURE_TYPES
};

// Functions defined in tu/blamlibxbox/collision_features.cpp that other units call.

struct collision_bsp;
struct collision_bsp_test_sphere_result;
struct collision_feature_list;
struct collision_plane;
struct real_matrix4x3;
struct real_plane3d;
union real_point3d;
union real_vector3d;

void collision_features_from_point(const real_point3d *point, float height, float width, long object_index, unsigned long bsp_reference, long structure_bsp_index,
    long surface_index, unsigned char flags, unsigned char breakable_surface_index, short material_index, collision_feature_list *features);
void collision_features_from_polygon(short point_count, const real_point3d *points, const real_plane3d *plane, float height, float width,
    long object_index, unsigned long bsp_reference, long structure_bsp_index, long surface_index, unsigned char flags, unsigned char breakable_surface_index, short material_index, collision_feature_list *features);
void collision_bsp_get_features_in_sphere(struct collision_bsp const * bsp, struct collision_bsp_test_sphere_result const * result,
    struct real_matrix4x3 const * matrix, float height, float width, long object_index, unsigned long bsp_reference,
    long instanced_geometry_index, long structure_bsp_index, struct collision_feature_list * features);
bool collision_features_test_vector(struct collision_feature_list const * features, union real_point3d const * point,
    union real_vector3d const * vector, struct collision_plane * collision);
extern "C" void collision_features_from_line(const real_point3d *point, const real_vector3d *vector, float height, float width, long object_index,
    unsigned long bsp_reference, long structure_bsp_index, long surface_index, unsigned char flags,
    unsigned char breakable_surface_index, short material_index, collision_feature_list *features);

#endif // PHYSICS_COLLISION_FEATURES_H
