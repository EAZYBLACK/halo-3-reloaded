#ifndef UNITS_VEHICLE_TYPE_ALIEN_FIGHTER_H
#define UNITS_VEHICLE_TYPE_ALIEN_FIGHTER_H

#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "animations/animation_id.h"

class c_animation_channel;
struct render_model_definition;
struct s_havok_vehicle_physics_instance;

enum e_vehicle_trick_type {
  _vehicle_trick_type_none = 0,
  _vehicle_trick_type_left_barrel_roll = 1,
  _vehicle_trick_type_right_barrel_roll = 2,
  _vehicle_trick_type_back_loop = 3,
  k_vehicle_trick_type_count = 4,
};

class c_vehicle_type_alien_fighter {
    friend class c_vehicle_type_component;
public:
    __forceinline bool kills_riders_at_terminal_velocity(long vehicle_index);
    __forceinline bool should_override_deactivation(long vehicle_index);
    __forceinline void adjust_gravity(long vehicle_index, real_vector3d *gravity_acceleration);

    void process_animation_channels(long vehicle_index,
        void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
        void *context, c_animation_channel *channel, bool find_animations);
private:
  float trick_duration(long vehicle_index);
  // match: 0x389e20: static, so no unused this parameter is passed (March keeps one).
  static e_vehicle_trick_type compute_new_trick_type(long vehicle_index);
  bool compute_reference_and_trick_rotation(long vehicle_index, const s_havok_vehicle_physics_instance *instance,
      real_matrix3x3 *reference_rotation, real_matrix3x3 *trick_rotation);
public:
  bool compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active);
  void start_trick(long vehicle_index, e_vehicle_trick_type vehicle_trick_type);
  void update_control(long vehicle_index);
  void update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance);
private:
  c_animation_id m_turn_animation_id;
  float m_thrust;
  float m_speed;
  float m_turn;
  float m_slide;
  float m_speed_anti_gravity_fraction;
public:
  signed char m_trick_type;
  unsigned char m_trick_tick;
private:
  float compute_trick_t(long vehicle_index);
public:
  bool is_running_trick(long vehicle_index);
};

#endif // UNITS_VEHICLE_TYPE_ALIEN_FIGHTER_H
