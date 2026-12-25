#ifndef PHYSICS_PHYSICS_VARIABLES_H
#define PHYSICS_PHYSICS_VARIABLES_H

// Functions defined in tu/blamlibxbox/physics_variables.cpp that other units call.

struct physics_variable_position;

bool physics_variable_position_update_seek(float *position, const physics_variable_position *definition, bool cyclical_position, float desired_position, float speed, float dt);

struct physics_variable_speed;

extern "C" int physics_variable_speed_update_seek(float *speed, const physics_variable_speed *definition, float desired_speed, float magnitude, float dt);

#endif // PHYSICS_PHYSICS_VARIABLES_H
