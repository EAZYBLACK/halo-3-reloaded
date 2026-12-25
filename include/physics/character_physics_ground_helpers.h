#ifndef PHYSICS_CHARACTER_PHYSICS_GROUND_HELPERS_H
#define PHYSICS_CHARACTER_PHYSICS_GROUND_HELPERS_H
#include "math/real_math_types.h"
class c_havok_component;
bool calculate_localized_physics_space_linear_velocity(long localized_physics_havok_component_index, long localized_physics_rigid_body_index,
    const real_point3d *world_position, const real_matrix4x3 *last_support_havok_component_matrix, real_matrix4x3 *next_support_havok_component_matrix, real_vector3d *last_localized_physics_velocity,
    // match: 0x26b988: declaration must mangle identically to the restrict-qualified definition
    real_vector3d *__restrict linear_velocity, real_vector3d *space_acceleration, real_matrix3x3 *rotation);
extern "C" unsigned char havok_component_is_active(c_havok_component *component);
#endif
