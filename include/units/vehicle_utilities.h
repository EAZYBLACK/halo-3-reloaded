#ifndef UNITS_VEHICLE_UTILITIES_H
#define UNITS_VEHICLE_UTILITIES_H

#include <stddef.h>
#include "physics/physics_variable_types.h"

struct s_vehicle_steering_control_definition
{
    float overdampen_cusp;
    float overdampen_exponent;
};

struct s_vehicle_turning_control_definition
{
    physics_variable_position turn;
    float turn_rate;
};

struct s_vehicle_steering_animation_definition
{
    float interpolation_scale;
    float interpolation_max_angle;
};

typedef char vehicle_steering_control_size[(sizeof(s_vehicle_steering_control_definition) == 8) ? 1 : -1];
typedef char vehicle_turning_control_size[(sizeof(s_vehicle_turning_control_definition) == 12) ? 1 : -1];
typedef char vehicle_turning_control_rate_offset[(offsetof(s_vehicle_turning_control_definition, turn_rate) == 8) ? 1 : -1];
typedef char vehicle_steering_animation_size[(sizeof(s_vehicle_steering_animation_definition) == 8) ? 1 : -1];

// Functions defined in tu/objectslibxbox/vehicle_utilities.cpp.

struct physics_variable_speed;
union real_vector3d;
struct s_havok_vehicle_physics_instance;
struct s_vehicle_steering_control_definition;
struct s_vehicle_turning_control_definition;

float vehicle_update_control_classic(long vehicle_index, const real_vector3d *forward, const real_vector3d *up,
    float throttle_speed, float throttle_slide, const s_vehicle_steering_control_definition *steering_definition,
    const s_vehicle_turning_control_definition *turning_definition, const physics_variable_speed *speed_definition,
    const physics_variable_speed *slide_definition, bool reverse, bool force_jump, float *turn_position, float *speed,
    float *slide);
void vehicle_try_to_join_local_physics(long vehicle_index, const s_havok_vehicle_physics_instance *instance);
void vehicle_degrade_variable(float *variable);
void vehicle_scale_gravity_for_friction_point_vehicle(long vehicle_index, const real_vector3d *normal, real_vector3d *gravity_acceleration, float scale);
real_vector3d *vehicle_compute_acceleration(const real_vector3d *current_velocity, const real_vector3d *desired_velocity, float maximum_acceleration, float maximum_deceleration, real_vector3d *acceleration, float dt);
float vehicle_compute_throttle1d(long vehicle_index);
void vehicle_update_antigravity_hover(const s_havok_vehicle_physics_instance *instance, float *hover_height);
void vehicle_compute_relative_throttle(long vehicle_index, real_vector3d *relative_throttle);
void vehicle_calculate_turning_torque(const s_havok_vehicle_physics_instance *instance, const real_vector3d *angular_velocity,
    real_vector3d *torque, bool oversized_turning_style, float torque_scale, float hover, float steering);
extern "C" unsigned char vehicle_update_boost(long vehicle_index, unsigned char force_boost_control);
extern "C" bool vehicle_has_element_value(long object_index, long element_value);

class c_vehicle_type_human_plane;
typedef c_vehicle_type_human_plane vehicle_utilities_engine_input;

extern "C" void vehicle_update_engine_scales(vehicle_utilities_engine_input *input, long object_index);

enum e_vehicle_type;
e_vehicle_type vehicle_get_type(long vehicle_index);

#endif // UNITS_VEHICLE_UTILITIES_H
