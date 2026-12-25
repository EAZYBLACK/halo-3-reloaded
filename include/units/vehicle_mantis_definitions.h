#ifndef UNITS_VEHICLE_MANTIS_DEFINITIONS_H
#define UNITS_VEHICLE_MANTIS_DEFINITIONS_H

#include "units/vehicle_utilities.h"
#include "physics/walker_physics_definitions.h"

struct s_vehicle_mantis_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    physics_variable_speed speed;
    physics_variable_speed slide;
    s_walker_physics_definition walker_physics_definition;
    short stable_planted_legs_count;
    float time_with_out_plant_buffer;
    float not_along_up_gravity_scale;
    float speed_acceleration_limit;
    float speed_velocity_match_scale;
    float slide_acceleration_limit;
    float slide_velocity_match_scale;
    float turn_acceleration_limit;
    float turn_velocity_match_scale;
    float jump_set_time;
    float jump_set_interpolation_fraction;
    float jump_leap_time;
    float jump_recovery_time;
    float jump_recovery_interpolation_fraction;
    float jump_set_leg_distance;
    float jump_leg_distance;
};

typedef char mantis_not_along_up_gravity_scale_offset[(offsetof(s_vehicle_mantis_definition, not_along_up_gravity_scale) == 0x74) ? 1 : -1];

typedef char mantis_time_with_out_plant_buffer_offset[(offsetof(s_vehicle_mantis_definition, time_with_out_plant_buffer) == 0x70) ? 1 : -1];
typedef char mantis_definition_size[(sizeof(s_vehicle_mantis_definition) == 0xac) ? 1 : -1];

#endif
