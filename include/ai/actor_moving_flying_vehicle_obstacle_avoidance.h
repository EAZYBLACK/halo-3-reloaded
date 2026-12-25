#ifndef AI_ACTOR_MOVING_FLYING_VEHICLE_OBSTACLE_AVOIDANCE_H
#define AI_ACTOR_MOVING_FLYING_VEHICLE_OBSTACLE_AVOIDANCE_H

// Functions defined in tu/ailibxbox/actor_moving_flying_vehicle_obstacle_avoidance.cpp that other units call.

union real_vector3d;

extern "C" bool actor_moving_nondirectional_flying_vector_avoidance(long actor_index, long unit_index, real_vector3d *facing_vector,
	const real_vector3d *movement_vector, real_vector3d *avoidance_impulse, float *throttle_scale, float *urgency, bool forward_movement);

#endif // AI_ACTOR_MOVING_FLYING_VEHICLE_OBSTACLE_AVOIDANCE_H
