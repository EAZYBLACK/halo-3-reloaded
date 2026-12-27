#ifndef AI_ACTOR_MOVING_VEHICLE_NONDIRECTIONAL_FLYING_H
#define AI_ACTOR_MOVING_VEHICLE_NONDIRECTIONAL_FLYING_H

#include "ai/actor_moving_types.h"

// Functions defined in tu/ailibxbox/actor_moving_vehicle_nondirectional_flying.cpp that other units call.

union real_vector3d;

void steering_control(long actor_index, long unit_index, real_vector3d *desired_facing, float urgency, real_vector3d *current_facing, real_vector3d *output_facing);
e_movement_result actor_move_calculate_nondirectional_flying_movement(long actor_index, long unit_index, const real_vector3d *desired_movement_vector,
    real_vector3d *desired_facing_vector, real_vector3d *desired_throttle, short iteration_index);

#endif // AI_ACTOR_MOVING_VEHICLE_NONDIRECTIONAL_FLYING_H
