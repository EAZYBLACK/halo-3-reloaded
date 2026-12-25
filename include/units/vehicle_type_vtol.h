#ifndef UNITS_VEHICLE_TYPE_VTOL_H
#define UNITS_VEHICLE_TYPE_VTOL_H

#include "math/real_math_types.h"
#include "animations/animation_id.h"

#include "units/vehicle_utilities.h"
struct s_havok_vehicle_physics_instance;
struct render_model_definition;
class c_animation_channel;

class c_vehicle_type_vtol {
    friend void vehicle_update_engine_scales(vehicle_utilities_engine_input *input, long object_index);
private:
    // match: 0x38b8a0: restrict is mangled into the emitted symbol (CAXJPIAT); without it the definition emits CAXJPAT and misses its address tag
    static void compute_throttle(long vehicle_index, real_vector3d *__restrict throttle);
    static void interpolate_lift_angles(long vehicle_index, float *angles, float *velocity, const float *desired_angles, bool render_angles);
    static void update_rotor_damping(long vehicle_index);
public:
    __forceinline void update_control(long vehicle_index);
    __forceinline bool kills_riders_at_terminal_velocity(long vehicle_index);
    __forceinline bool should_override_deactivation(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance);
    void process_animation_channels(long vehicle_index,
        void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
        void *user, c_animation_channel *channel, bool find_animations);
    bool compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active);
    float m_steering;
    float m_turn;
    float m_target_elevation;
    unsigned char m_lift_effect_scale_left_history[4];
    unsigned char m_lift_effect_scale_right_history[4];
    real_euler_angles2d m_left_lift_angles;
    union { struct { float lift_i, lift_j; }; real_euler_angles2d m_left_render_lift_angles; };
    real_euler_angles2d m_right_lift_angles;
    union { struct { float lower_i, lower_j; }; real_euler_angles2d m_right_render_lift_angles; };
    real_vector2d m_left_lift_velocity, m_left_render_lift_velocity;
    real_vector2d m_right_lift_velocity, m_right_render_lift_velocity;
    c_animation_id animation_ids[2];
    float m_gear_position;
private:
    void compute_engine_scales(float *scale_a, float *scale_b) const;
  void update_lift_vector(long vehicle_index, const s_havok_vehicle_physics_instance *instance, const real_vector3d *throttle, float desired_acceleration_k,
      long marker_name, real_vector3d *lift_vector, real_point3d *lift_origin, real_euler_angles2d *angles, real_euler_angles2d *render_angles,
      real_vector2d *velocity, real_vector2d *render_velocity, float *effect_scale);
};


// Functions defined in tu/objectslibxbox/vehicle_type_vtol.cpp.

extern "C" float calculate_acceleration_magnitude_vtol(bool govern_velocity, bool acceleration_as_force, float mass, float target,
    float acceleration, float velocity_towards_target, float maximum_velocity, float dead_radius, float hookes_law_e, bool disable_damping, float *scale);

#endif // UNITS_VEHICLE_TYPE_VTOL_H
