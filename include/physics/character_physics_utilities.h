#ifndef PHYSICS_CHARACTER_PHYSICS_UTILITIES_H
#define PHYSICS_CHARACTER_PHYSICS_UTILITIES_H

// Functions defined in tu/blamlibxbox/character_physics_utilities.cpp that other units call.

union real_vector3d;
struct s_character_physics_flying_definition;

// @address 0x7e676c k_flying_stationary_angular_velocity
extern "C" { extern float k_flying_stationary_angular_velocity; }

bool character_physics_flying_update_turning(long object_index, const s_character_physics_flying_definition *flying,
	const real_vector3d *desired_facing_vector, const real_vector3d *throttle, float turning_threshold, float *bank);

#endif // PHYSICS_CHARACTER_PHYSICS_UTILITIES_H
