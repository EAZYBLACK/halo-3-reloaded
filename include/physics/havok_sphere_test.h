#ifndef PHYSICS_HAVOK_SPHERE_TEST_H
#define PHYSICS_HAVOK_SPHERE_TEST_H
#include "physics/physics_constants_tls.h"

struct s_havok_sphere_query;
struct s_havok_sphere_test;
struct s_vehicle_physics_cache;

// Legacy scalar view retained until the vehicle full-image operand-rank residue is resolved.

extern "C" void havok_calculate_features_in_simple_shape_phantom(long havok_component_index, float radius,
    const s_havok_sphere_query *friction_points, s_havok_sphere_test *havok_sphere_tests,
    long sphere_test_count, s_vehicle_physics_cache *cache_array, bool cache_valid);

#endif
