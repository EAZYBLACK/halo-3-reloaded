#ifndef UNITS_VEHICLE_TYPE_CHOPPER_H
#define UNITS_VEHICLE_TYPE_CHOPPER_H

#include "math/real_math_types.h"
#include "animations/animation_id.h"
#include "units/vehicle_engine.h"
#include "units/vehicle_counters.h"

class c_animation_channel;
struct render_model_definition;
struct s_havok_vehicle_physics_instance;

class c_vehicle_type_chopper {
public:
    __forceinline bool kills_riders_at_terminal_velocity(long vehicle_index);
    __forceinline bool should_override_deactivation(long vehicle_index);

    void process_animation_channels(long vehicle_index,
        void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
        void *context, c_animation_channel *channel, bool find_animations);
public:
    s_vehicle_engine engine;
    c_animation_id ground_speed_animation_id;
    c_animation_id turn_animation_id;
    char m_last_relative_angular_velocity[0x28 - 0x1c];
    float wheel;
    float wheel_speed;
    float turn;
    float bank;
    c_vehicle_stop_counter m_stop_counter;
    c_vehicle_braking_counter m_braking_counter;
    bool m_control_e_brake;
    bool compute_function_value(long vehicle_index, long function_name, float *magnitude, bool *force_active);
    void update_control(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance);
    private:
    void update_damping(long vehicle_index, struct s_havok_vehicle_physics_instance *instance);
    // match: 0x38e948: static form drops the unused this parameter; March declares it non-static.
    static void update_boost(long vehicle_index, s_havok_vehicle_physics_instance *instance);
};

#endif // UNITS_VEHICLE_TYPE_CHOPPER_H
