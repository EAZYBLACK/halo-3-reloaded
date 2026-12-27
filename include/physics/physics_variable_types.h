#ifndef PHYSICS_PHYSICS_VARIABLE_TYPES_H
#define PHYSICS_PHYSICS_VARIABLE_TYPES_H

struct physics_variable_speed
{
    float maximum_forward_speed;
    float maximum_reverse_speed;
    float acceleration;
    float deceleration;
};

struct physics_variable_position
{
    float maximum_position;
    float minimum_position;
};

typedef char physics_variable_speed_size[(sizeof(physics_variable_speed) == 16) ? 1 : -1];
typedef char physics_variable_position_size[(sizeof(physics_variable_position) == 8) ? 1 : -1];

#endif // PHYSICS_PHYSICS_VARIABLE_TYPES_H
