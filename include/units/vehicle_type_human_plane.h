#ifndef UNITS_VEHICLE_TYPE_HUMAN_PLANE_H
#define UNITS_VEHICLE_TYPE_HUMAN_PLANE_H
#include <stddef.h>
#include "animations/animation_id.h"
#include "physics/physics_variable_types.h"
#include "units/vehicle_utilities.h"

struct s_vehicle_human_plane_definition {
    physics_variable_speed speed;
    physics_variable_speed slide;
    physics_variable_speed rise;
    float torque_scale;
    float air_friction_deceleration_scale;
    float thrust_scale;
    float turn_rate_scale_when_boosting;
    float maximum_roll;
    s_vehicle_steering_animation_definition steering_animation;
};

struct s_havok_vehicle_physics_instance;

class c_vehicle_type_human_plane {
public:
    void update_control(long vehicle_index);
    __forceinline bool kills_riders_at_terminal_velocity(long vehicle_index);
    __forceinline bool should_override_deactivation(long vehicle_index);
    bool compute_function_value(long vehicle_index, long function, float *magnitude, bool *active);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance);
    float m_speed;
    float m_slide;
    float m_rise;
    float m_steering;
    float m_turn_animation_position;
    c_animation_id m_turn_animation_id;
};

typedef char human_plane_animation_offset[(offsetof(c_vehicle_type_human_plane, m_turn_animation_id) == 0x14) ? 1 : -1];

typedef char human_plane_rise_offset[(offsetof(s_vehicle_human_plane_definition, rise) == 0x20) ? 1 : -1];
typedef char human_plane_steering_animation_offset[(offsetof(s_vehicle_human_plane_definition, steering_animation) == 0x44) ? 1 : -1];

// Functions defined in tu/objectslibxbox/vehicle_type_human_plane.cpp that other units call.

extern "C" void vehicle_create_ground_effects(long vehicle_index, float hover_fraction, float speed_fraction);

extern "C" {
extern float air_friction_force_scale;
extern unsigned long g_human_plane_init_flags;
}

extern "C" const float k_human_plane_control_limit_fallback;

#endif // UNITS_VEHICLE_TYPE_HUMAN_PLANE_H
