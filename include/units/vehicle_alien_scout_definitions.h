#ifndef UNITS_VEHICLE_ALIEN_SCOUT_DEFINITIONS_H
#define UNITS_VEHICLE_ALIEN_SCOUT_DEFINITIONS_H

#include <stddef.h>
#include "physics/physics_variable_types.h"
#include "units/vehicle_utilities.h"

struct s_engine_function_definition
{
    long damage_state_region_name;
    float minimum_function_speed;
    float maximum_function_speed;
    float engine_function_acceleration;
    float maximum_vehicle_speed;
};

struct s_vehicle_alien_scout_definition
{
    // values of s_vehicle_alien_scout_definition::specific_type
    enum e_specific_type
    {
        _specific_type_none = 0,
        _specific_type_ghost,
        _specific_type_spectre,
        _specific_type_wraith,
        _specific_type_hover_craft,
        k_specific_type_count
    };

    // bits of s_vehicle_alien_scout_definition::flags
    enum e_flags
    {
        _locked_camera_bit = 0,
        k_flags_count
    };

    s_vehicle_steering_control_definition steering;
    physics_variable_speed speed;
    physics_variable_speed slide;
    char specific_type;                           // none, ghost, spectre, wraith, hover craft
    unsigned char flags;                          // bit 0: locked camera
    char pad[2];
    float drag_coefficient;
    float constant_deceleration;
    float torque_scale;
    s_engine_function_definition engine_function_definition;
    s_engine_function_definition contrail_function_definition;
    float gear_cycle_rate_min;
    float gear_cycle_rate_max;
    s_vehicle_steering_animation_definition steering_animation;
};

typedef char alien_scout_specific_type_offset[(offsetof(s_vehicle_alien_scout_definition, specific_type) == 0x28) ? 1 : -1];
typedef char alien_scout_engine_minimum_offset[(offsetof(s_vehicle_alien_scout_definition, engine_function_definition.minimum_function_speed) == 0x3c) ? 1 : -1];
typedef char alien_scout_engine_maximum_offset[(offsetof(s_vehicle_alien_scout_definition, engine_function_definition.maximum_function_speed) == 0x40) ? 1 : -1];
typedef char alien_scout_steering_animation_offset[(offsetof(s_vehicle_alien_scout_definition, steering_animation) == 0x68) ? 1 : -1];

#endif
