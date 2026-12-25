#ifndef PHYSICS_WATER_PHYSICS_H
#define PHYSICS_WATER_PHYSICS_H

// Functions defined in tu/blamlibxbox/water_physics.cpp.

union real_point3d;
union real_vector3d;
struct s_water_physics_test_sphere_result;
struct s_water_physics_test_vector_result;

bool water_physics_test_sphere(bool force_full_test, const real_point3d *origin, float radius, s_water_physics_test_sphere_result *result);
bool water_physics_test_vector(const real_point3d *position, const real_vector3d *vector, s_water_physics_test_vector_result *result);
bool water_physics_update(long object_index);

class c_global_material_type;

extern "C" bool scenario_position_underwater(const real_point3d *position, c_global_material_type *material_type, long *water_name);
extern "C" float scenario_position_water_depth(const real_point3d *position);

struct s_water_physics_model;

extern "C" unsigned char water_physcis_model_sphere_should_create_rippple(const s_water_physics_model *model, long object_index, float depth, float velocity,
    long serialized_sphere_index, long sphere_count);

#endif // PHYSICS_WATER_PHYSICS_H
