// objectslibxbox/vehicle_type_alien_fighter.obj: from the records 0x3729e8 0x372b80 0x373a70 0x373b80 0x373cd8 0x373d50 0x373df0 0x373e80 0x373f00 0x374058
// @flags /TP /O2 /Oc
#include "physics/physics_constants_tls.h"
#include "units/vehicle_type_alien_fighter.h"
#include "units/vehicle_alien_fighter_constants.h"
#include "models/render_model_definitions.h"
#include "memory/tls_globals.h"
#include "simulation/simulation_queue_event_types.h"
#include "units/vehicle_datum.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "tag_files/tag_types.h"
#include "animations/animation_id.h"
#include "objects/object_datum.h"
#include "units/vehicle_types.h"
#include "units/vehicle_definitions.h"
#include "units/vehicles.h"
#include "physics/physics_constants_globals.h"
// @address 0x389aa0 ?compute_function_value@c_vehicle_type_alien_fighter@@QAA_NJJPAMPA_N@Z
// @address 0x389bf8 ?trick_duration@c_vehicle_type_alien_fighter@@AAAMJ@Z
// @address 0x389d10 ?start_trick@c_vehicle_type_alien_fighter@@QAAXJW4e_vehicle_trick_type@@@Z
#include <math.h>
#include "game/game_time_types.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "physics/havok_vehicle_physics.h"
#include "units/vehicle_utilities.h"
#include "math/matrix_math.h"
#include "animations/animation_manager.h"
#include "networking/network_configuration.h"
#include "simulation/game_interface/simulation_game_events.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "networking/network_configuration_types.h"
#include "physics/physics_variable_types.h"
#include "physics/physics_constants_types.h"
#include "render/render_cameras.h"





#include "units/vehicle_alien_fighter_definition.h"
#include "tag_files/string_ids.h"

typedef char alien_fighter_speed_offset[(offsetof(s_vehicle_alien_fighter_definition, speed) == 0x14) ? 1 : -1];
typedef char alien_fighter_slide_offset[(offsetof(s_vehicle_alien_fighter_definition, slide) == 0x24) ? 1 : -1];
typedef char alien_fighter_definition_size[(sizeof(s_vehicle_alien_fighter_definition) == 0x64) ? 1 : -1];
typedef char alien_fighter_trick_event_delay_offset[(offsetof(s_network_configuration, simulation_events)
  + 21 * sizeof(s_simulation_event_relevance_entry)
  + offsetof(s_simulation_event_relevance_entry, cancel_timer_milliseconds) == 0x61c)
  ? 1 : -1];
#include "math/real_math_constant_storage.h"

extern "C" {

// @address 0x595d8 k_alien_fighter_thrust_function_scale
const float k_alien_fighter_thrust_function_scale = 6.6666665f;

}



#include "models/model_types.h"



static __forceinline bool alien_fighter_flags_test(unsigned short flags, long bit) { return ((flags >> bit) & 1) != 0; }
static __forceinline float alien_fighter_arctangent(float y, float x)
{
  return (float)atan2((double)y, (double)x);
}





// @address 0x389990 ?process_animation_channels@c_vehicle_type_alien_fighter@@QAAXJP6AXJPBUrender_model_definition@@PAVc_animation_channel@@MMMPAX@Z21_N@Z
void c_vehicle_type_alien_fighter::process_animation_channels(long vehicle_index,
    void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
    void *user, c_animation_channel *channel, bool find_animations)
{
  vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  vehicle_definition *definition = (vehicle_definition *)tag_get(NONE, object->object.definition_index);
  s_model_definition *model = (s_model_definition *)tag_get(NONE, definition->model.index);
  render_model_definition *render_model = (render_model_definition *)tag_get(NONE, model->render_model_index);
  c_animation_manager *manager = (c_animation_manager *)((char *)object + object->object.animation.offset);
  if (find_animations) {
    m_turn_animation_id = manager->find_parallel_impulse_animation_id(_string_id_global__current, _string_id_global__current, _string_id_global__steering);
  }
  if (m_turn_animation_id.valid()) {
    if (manager->setup_animation_channel_by_index(channel, m_turn_animation_id, 0))
      vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, (vehicles_animation_channel *)channel, m_turn,
          0.0f, 1.0f, user);
  }
}

static __forceinline float alien_fighter_safe_divide(float numerator, float denominator)
{
  float result = 0.0f;
  if (fabs(denominator) > 0.001f)
    result = numerator / denominator;
  return result;
}
bool c_vehicle_type_alien_fighter::compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active)
{
  vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  vehicle_definition *definition = (vehicle_definition *)tag_get(NONE, object->object.definition_index);
  s_vehicle_alien_fighter_definition *alien_fighter = (s_vehicle_alien_fighter_definition *)definition->alien_fighter.address;
  bool result = true;
  switch (function) {
  case _string_id_global__thrust:
    *magnitude = m_thrust;
    break;
  case _string_id_global__engine_rpm: {
    float forward_value = alien_fighter_safe_divide((float)fabs(m_speed), (float)fabs(alien_fighter->speed.maximum_forward_speed));
    float vertical_value = alien_fighter_safe_divide((float)fabs(m_slide), (float)fabs(alien_fighter->slide.maximum_forward_speed));
    *magnitude = forward_value > vertical_value ? forward_value : vertical_value;
    break;
  }
  case _string_id_global__wingtip_contrail_new: {
    float lower = 0.15f;
    float upper = 0.3f;
    float speed = alien_fighter_safe_divide(magnitude3d(&object->object.translational_velocity), alien_fighter->speed.maximum_forward_speed);
    float numerator = speed * m_thrust - lower;
    float scaled = 0.0f;
    if (fabs(upper - lower) > 0.001f)
      scaled = numerator * k_alien_fighter_thrust_function_scale;
    *magnitude = scaled;
    break;
  }
  default:
    result = false;
    break;
  }
  return result;
}

extern "C" {

// @address 0x59690 k_alien_fighter_trick_angle_period
// Two-pi rounded to float, then widened to double.
const double k_alien_fighter_trick_angle_period = 6.2831855f;


// @address 0x59688 k_alien_fighter_backward_trick_minimum_angle
const float k_alien_fighter_backward_trick_minimum_angle = 2.5132742f;


// @address 0x59684 k_alien_fighter_backward_trick_maximum_angle
const float k_alien_fighter_backward_trick_maximum_angle = 3.7699113f;


// @address 0x59680 k_alien_fighter_roll_trick_minimum_angle
const float k_alien_fighter_roll_trick_minimum_angle = 0.08726646f;


// @address 0x5967c k_alien_fighter_roll_trick_maximum_angle
const float k_alien_fighter_roll_trick_maximum_angle = 6.195919f;

}
// @address 0x389e20 ?compute_new_trick_type@c_vehicle_type_alien_fighter@@CA?AW4e_vehicle_trick_type@@J@Z
e_vehicle_trick_type c_vehicle_type_alien_fighter::compute_new_trick_type(long vehicle_index)
{
  vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  e_vehicle_trick_type trick_type = _vehicle_trick_type_none;
  if (alien_fighter_flags_test(vehicle->vehicle.flags, _vehicle_control_jump_bit) && !(vehicle->unit.control_flags & FLAG(_unit_control_boost_bit))) {
    float forward_abs = vehicle->unit.throttle.i >= 0.0f ? vehicle->unit.throttle.i : -vehicle->unit.throttle.i;
    float strafe_abs = vehicle->unit.throttle.j >= 0.0f ? vehicle->unit.throttle.j : -vehicle->unit.throttle.j;
    if (forward_abs > 0.75f || strafe_abs > 0.7f) {
      float angle = (float)fmod((double)(alien_fighter_arctangent(vehicle->unit.throttle.j,
    vehicle->unit.throttle.i) + 12.566371f), k_alien_fighter_trick_angle_period);
      if (angle >= k_alien_fighter_backward_trick_minimum_angle && angle <= k_alien_fighter_backward_trick_maximum_angle)
        trick_type = _vehicle_trick_type_back_loop;
      else if (angle >= k_alien_fighter_roll_trick_minimum_angle && angle <= k_alien_fighter_roll_trick_maximum_angle) {
        if (angle >= 0.0f && angle <= k_alien_fighter_backward_trick_minimum_angle)
          trick_type = _vehicle_trick_type_left_barrel_roll;
        else
          trick_type = _vehicle_trick_type_right_barrel_roll;
      }
    }
  }
  return trick_type;
}

float c_vehicle_type_alien_fighter::trick_duration(long vehicle_index)
{
  object_datum *object = (object_datum *)object_get_and_verify_type(vehicle_index, NONE);
  vehicle_definition *definition = (vehicle_definition *)tag_get(NONE, object->definition_index);
  s_vehicle_alien_fighter_definition *alien_fighter = (s_vehicle_alien_fighter_definition *)definition->alien_fighter.address;
  if (m_trick_type > _vehicle_trick_type_none) {
    if (m_trick_type > _vehicle_trick_type_right_barrel_roll) {
      if (m_trick_type != _vehicle_trick_type_back_loop)
        return 0.0f;
      return alien_fighter->loop_trick_duration;
    }
    return alien_fighter->roll_trick_duration;
  }
  return 0.0f;
}



const float alien_fighter_real_one = 1.0f;
const float alien_fighter_real_zero = 0.0f;

// @address 0x389c70 ?compute_trick_t@c_vehicle_type_alien_fighter@@AAAMJ@Z
float c_vehicle_type_alien_fighter::compute_trick_t(long vehicle_index)
{
  float elapsed = (float)this->m_trick_tick * tls_game_time_globals()->tick_length;
  float duration = this->trick_duration(vehicle_index);
  float result = alien_fighter_real_zero;
  if (elapsed < duration) {
    if (this->m_trick_type == _vehicle_trick_type_left_barrel_roll || this->m_trick_type == _vehicle_trick_type_right_barrel_roll) {
      float t = alien_fighter_real_one - elapsed / duration;
      result = alien_fighter_real_one - t * t;
    } else {
      float t = elapsed / duration;
      result = t * t;
    }
  }
  return result;
}


static __forceinline void alien_fighter_request_trick(long object_index, e_vehicle_trick_type trick)
{
  long reference = object_index;
  long controlling_player_index = -1;
  if (simulation_query_predictive_event(object_index, _simulation_query_control_motion, &controlling_player_index)) {
    long player_index = controlling_player_index;
    controlling_player_index = trick;
    simulation_event_generate(_simulation_event_type_vehicle_trick, 1, &reference, player_index,
    sizeof(controlling_player_index), &controlling_player_index,
        g_network_configuration.simulation_events[_simulation_event_type_vehicle_trick].cancel_timer_milliseconds);
  }
}

void c_vehicle_type_alien_fighter::start_trick(long vehicle_index, e_vehicle_trick_type vehicle_trick_type)
{
  m_trick_type = vehicle_trick_type;
  m_trick_tick = 0;
  alien_fighter_request_trick(vehicle_index, vehicle_trick_type);
}

// @address 0x389da0 ?is_running_trick@c_vehicle_type_alien_fighter@@QAA_NJ@Z
bool c_vehicle_type_alien_fighter::is_running_trick(long vehicle_index)
{
  bool result = false;
  if (m_trick_type != _vehicle_trick_type_none) {
    float scaled = (float)this->m_trick_tick * tls_game_time_globals()->tick_length;
    result = scaled < trick_duration(vehicle_index);
  }
  return result;
}

// @address 0x388908 ?update_control@c_vehicle_type_alien_fighter@@QAAXJ@Z
void c_vehicle_type_alien_fighter::update_control(long vehicle_index)
{
  vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  vehicle_definition *definition = (vehicle_definition *)tag_get(NONE, object->object.definition_index);
  s_vehicle_alien_fighter_definition *alien_fighter = (s_vehicle_alien_fighter_definition *)definition->alien_fighter.address;
  bool running_trick = is_running_trick(vehicle_index);
  if (object->unit.throttle_scale != 0.0f) {
    float throttle = object->unit.throttle.i;
    if (!(throttle < 0.0f)) {
      float limit = alien_fighter->cruising_throttle;
      if (!(throttle > limit))
        object->unit.throttle.i = limit;
    }
    if (vehicle_update_boost(vehicle_index, (unsigned char)running_trick) != 0 && (unsigned char)running_trick != 0) {
      signed char trick = m_trick_type;
      if (trick == _vehicle_trick_type_left_barrel_roll) {
        const real_matrix4x3 *identity = &k_negative_identity4x3;
        identity -= 1;
        // match: 0x388908: value range assumption guides branch lowering
        __assume(identity != &k_negative_identity4x3);
        object->unit.throttle = identity->left;
        float speed = alien_fighter->slide.maximum_forward_speed;
        if (speed < 0.0f)
          speed = -speed;
        m_slide = speed;
      }
      else if (trick == _vehicle_trick_type_right_barrel_roll) {
        object->unit.throttle = k_negative_identity4x3.left;
        float speed = alien_fighter->slide.maximum_reverse_speed;
        if (speed < 0.0f)
          speed = -speed;
        m_slide = -speed;
      }
    }
  }
  vehicle_update_control_classic(vehicle_index, &object->object.forward, &object->object.up,
    object->unit.throttle.i, object->unit.throttle.j,
    &alien_fighter->steering, &alien_fighter->turning,
    &alien_fighter->speed,
    &alien_fighter->slide,
    false, false, &m_turn, &m_speed, &m_slide);
}


static __forceinline real_vector3d *alien_fighter_cross_product3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
  float i = a->j * b->k - a->k * b->j;
  float k = a->i * b->j - a->j * b->i;
  float j = a->k * b->i - a->i * b->k;
  result->i = i;
  result->j = j;
  result->k = k;
  return result;
}
static __forceinline float alien_fighter_cosine(float angle) { return (float)cos(angle); }
static __forceinline float alien_fighter_sine(float angle) { return (float)sin(angle); }
static __forceinline void alien_fighter_rotate_vector(real_vector3d *vector, const real_vector3d *perpendicular, float sine, float cosine)
{
  vector->i = vector->i * cosine + perpendicular->i * sine;
  vector->j = vector->j * cosine + perpendicular->j * sine;
  vector->k = vector->k * cosine + perpendicular->k * sine;
}
static __forceinline void alien_fighter_yaw_vectors(real_vector3d *vector, const real_vector3d *axis, float sine, float cosine)
{
  real_vector3d perpendicular;
  alien_fighter_cross_product3d(axis, vector, &perpendicular);
  alien_fighter_rotate_vector(vector, &perpendicular, sine, cosine);
}
static __forceinline void alien_fighter_pitch_vectors(real_vector3d *forward, real_vector3d *up, float sine, float cosine)
{
  real_vector3d negative_forward;
  negative_forward.i = -forward->i;
  negative_forward.j = -forward->j;
  negative_forward.k = -forward->k;
  real_vector3d *rotated = forward;
  alien_fighter_rotate_vector(rotated, up, sine, cosine);
  alien_fighter_rotate_vector(up, &negative_forward, sine, cosine);
}

// @address 0x389f78 ?compute_reference_and_trick_rotation@c_vehicle_type_alien_fighter@@AAA_NJPBUs_havok_vehicle_physics_instance@@PAUreal_matrix3x3@@1@Z
bool c_vehicle_type_alien_fighter::compute_reference_and_trick_rotation(
    long vehicle_index, const s_havok_vehicle_physics_instance *instance, real_matrix3x3 *reference_rotation, real_matrix3x3 *trick_rotation)
{
  vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  float t = compute_trick_t(vehicle_index);
  bool running = t > 0.0f ? true : false;

  reference_rotation->forward = object->unit.desired_facing_vector;
  const real_vector3d *up = global_up3d;
  reference_rotation->up = *up;
  real_vector3d projection;
  scale_vector3d(&reference_rotation->forward, dot_product3d(&reference_rotation->forward, &reference_rotation->up), &projection);
  subtract_vectors3d(&reference_rotation->up, &projection, &reference_rotation->up);
  if (normalize3d(&reference_rotation->up) == 0.0f) {
    const real_vector3d *fallback = global_forward3d;
    reference_rotation->up = *fallback;
  }
  alien_fighter_cross_product3d(&reference_rotation->up, &reference_rotation->forward, &reference_rotation->left);

  if (running) {
    *trick_rotation = *reference_rotation;
    switch (m_trick_type) {
    case _vehicle_trick_type_left_barrel_roll: {
      float angle = -t * 6.086836f + 0.19634955f;
      float cosine = alien_fighter_cosine(angle);
      float sine = alien_fighter_sine(angle);
      alien_fighter_yaw_vectors(&trick_rotation->up, &trick_rotation->forward, sine, cosine);
      break;
    }
    case _vehicle_trick_type_right_barrel_roll: {
      float angle = t * 6.086836f - 0.19634955f;
      float cosine = alien_fighter_cosine(angle);
      float sine = alien_fighter_sine(angle);
      alien_fighter_yaw_vectors(&trick_rotation->up, &trick_rotation->forward, sine, cosine);
      break;
    }
    case _vehicle_trick_type_back_loop: {
      float angle = t * 6.2831855f;
      float cosine = alien_fighter_cosine(angle);
      float sine = alien_fighter_sine(angle);
      alien_fighter_pitch_vectors(&trick_rotation->forward, &trick_rotation->up, sine, cosine);
      break;
    }
    default:
      // match: 0x389f78: unreachable hint omits dead branch check
      __assume(0);
    }
    alien_fighter_cross_product3d(&trick_rotation->up, &trick_rotation->forward, &trick_rotation->left);
  }
  else {
    *trick_rotation = instance->world_matrix.matrix3x3;
  }
  return running;
}




#define ALIEN_FIGHTER_ABS(value) ((value) >= 0.0f ? (value) : -(value))

static __forceinline const s_vehicle_alien_fighter_definition *alien_fighter_definition_get(long definition_index)
{
  return (const s_vehicle_alien_fighter_definition *)((vehicle_definition *)tag_get(NONE, definition_index))->alien_fighter.address;
}

static __forceinline bool alien_fighter_can_select_new_trick(long vehicle_index, unsigned char count)
{
  const vehicle_datum *vehicle = (const vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  return count > (long)(alien_fighter_definition_get(vehicle->object.definition_index)->maximum_trick_frequency
    * (float)tls_game_time_globals()->tick_rate + 0.5f);
}

static __forceinline bool alien_fighter_vehicle_is_running_trick(long vehicle_index)
{
  bool result;
  if (vehicle_get_type(vehicle_index) != _vehicle_type_alien_fighter)
    result = false;
  else {
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
    result = ((c_vehicle_type_alien_fighter *)vehicle->vehicle.type_state)->is_running_trick(vehicle_index);
  }
  return result;
}

static __forceinline real_matrix3x3 *alien_fighter_matrix3x3_from_forward_and_up(real_matrix3x3 *matrix,
    const real_vector3d *forward, const real_vector3d *up)
{
  matrix->forward = *forward;
  matrix->left.i = up->j * forward->k - up->k * forward->j;
  matrix->left.j = up->k * forward->i - up->i * forward->k;
  matrix->left.k = up->i * forward->j - up->j * forward->i;
  matrix->up = *up;
  return matrix;
}

static __forceinline void alien_fighter_update_pitch_vectors(real_vector3d *forward, real_vector3d *up, float sine, float cosine)
{
  real_vector3d negative_forward;
  negate_vector3d(forward, &negative_forward);
  forward->i = forward->i * cosine + up->i * sine;
  forward->j = forward->j * cosine + up->j * sine;
  forward->k = forward->k * cosine + up->k * sine;
  up->i = up->i * cosine + negative_forward.i * sine;
  up->j = up->j * cosine + negative_forward.j * sine;
  up->k = up->k * cosine + negative_forward.k * sine;
}

static __forceinline void alien_fighter_update_yaw_vectors(real_vector3d *vector, const real_vector3d *axis, float sine, float cosine)
{
  real_vector3d perpendicular;
  cross_product3d(axis, vector, &perpendicular);
  vector->i = vector->i * cosine + perpendicular.i * sine;
  vector->j = vector->j * cosine + perpendicular.j * sine;
  vector->k = vector->k * cosine + perpendicular.k * sine;
}

static __forceinline float alien_fighter_update_projection_dot(const real_vector3d *a, const real_vector3d *b)
{
  return (a->i * b->i + a->j * b->j) + a->k * b->k;
}

static __forceinline real_vector3d *alien_fighter_update_scale_vector3d(const real_vector3d *vector, const float &scale, real_vector3d *result)
{
  result->i = vector->i * scale;
  result->j = vector->j * scale;
  result->k = vector->k * scale;
  return result;
}

// @address 0x388aa0 ?update_physics@c_vehicle_type_alien_fighter@@QAAXJPAUs_havok_vehicle_physics_instance@@@Z
void c_vehicle_type_alien_fighter::update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance)
{
  vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  const vehicle_definition *definition = (const vehicle_definition *)tag_get(NONE, object->object.definition_index);
  const s_vehicle_alien_fighter_definition *alien_fighter = alien_fighter_definition_get(object->object.definition_index);
  float minimum_pitch = 0.0f;
  float vertical_control = 0.0f;
  float maximum_pitch = 0.5890486f;
  if (alien_fighter_can_select_new_trick(vehicle_index, m_trick_tick)) {
    e_vehicle_trick_type trick = compute_new_trick_type(vehicle_index);
    if (trick != _vehicle_trick_type_none)
      start_trick(vehicle_index, trick);
  }

  float pitch = alien_fighter_arctangent(object->object.forward.k, sqrtf(magnitude_squared2d(&object->object.forward.xy)));
  float boost = alien_fighter_flags_test(object->vehicle.flags, _vehicle_control_boost_bit)
    ? 1.0f + unit_compute_boost_fraction(vehicle_index) * (definition->boost_peak_power - 1.0f)
    : 1.0f;
  float pitch_scale = 1.0f + (pitch >= 0.0f ? -1.0f : 1.0f) * alien_fighter->dive_speed_scale
    * (PIN(ALIEN_FIGHTER_ABS(pitch), minimum_pitch, maximum_pitch) - minimum_pitch) / (maximum_pitch - minimum_pitch);
  float maximum_forward_speed = alien_fighter->speed.maximum_forward_speed * pitch_scale * boost;
  real_matrix3x3 reference_rotation;
  (void)&reference_rotation.left.j;
  real_matrix3x3 trick_rotation;
  bool running_trick = compute_reference_and_trick_rotation(vehicle_index, instance, &reference_rotation, &trick_rotation);
  m_trick_tick = (unsigned char)MIN(m_trick_tick + 1, 254);

  real_vector3d velocity;
  (void)&velocity.j;
  real_vector3d angular_velocity;
  object_get_velocities(vehicle_index, &velocity, &angular_velocity);
  subtract_vectors3d(&velocity, &g_physics_constants->velocity_frame, &velocity);
  real_vector3d desired_velocity;
  scale_vector3d(&object->object.forward, m_speed * pitch_scale * boost, &desired_velocity);
  float acceleration_scale;
  if (alien_fighter_flags_test(object->vehicle.flags, _vehicle_control_boost_bit) && !running_trick && !alien_fighter_flags_test(object->vehicle.flags, _vehicle_control_jump_bit))
    acceleration_scale = 1.0f;
  else if (m_speed > 0.0f)
    acceleration_scale = ALIEN_FIGHTER_ABS(maximum_forward_speed) < 0.001f ? 0.0f : m_speed / maximum_forward_speed;
  else
    acceleration_scale = ALIEN_FIGHTER_ABS(alien_fighter->speed.maximum_reverse_speed) < 0.001f
      ? 0.0f : -m_speed / alien_fighter->speed.maximum_reverse_speed;

  real_vector3d acceleration;
  vehicle_compute_acceleration(&velocity, &desired_velocity, alien_fighter->speed.acceleration * acceleration_scale,
    alien_fighter->speed.deceleration * acceleration_scale, &acceleration, tls_game_time_globals()->tick_length);
  if (m_speed == 0.0f) {
    real_vector3d projection;
    scale_vector3d(&reference_rotation.left, dot_product3d(&reference_rotation.left, &velocity), &projection);
    real_vector3d lateral_velocity;
    subtract_vectors3d(&velocity, &projection, &lateral_velocity);
    lateral_velocity.k = 0.0f;
    if (normalize3d(&lateral_velocity) != 0.0f) {
      real_vector3d correction;
      scale_vector3d(&lateral_velocity, -alien_fighter->finger_off_stick_deceleration_factor * ALIEN_FIGHTER_ABS(alien_fighter->speed.deceleration), &correction);
      add_vectors3d(&acceleration, &correction, &acceleration);
    }
  }
  if (m_speed <= 0.0f) {
    real_vector3d new_velocity;
    add_vectors3d(&velocity, &acceleration, &new_velocity);
    for (long axis = 0; axis < 3; axis++) {
      bool nonpositive;
      if (acceleration.n[axis] <= 0.0f)
        nonpositive = true;
      else
        nonpositive = false;
      acceleration.n[axis] = (new_velocity.n[axis] >= 0.0f ? 1 : 0) == nonpositive ? acceleration.n[axis] : -velocity.n[axis];
    }
    acceleration.k = 0.0f;
  }

  bool running_roll;
  // match: 0x388aa0: zero-bit rotate preserves 32-bit GPR value
  if (alien_fighter_vehicle_is_running_trick(vehicle_index) && ((long)_rotl(_rotl(_rotl(m_trick_type, 0), 0), 0) == 1 || m_trick_type == _vehicle_trick_type_right_barrel_roll))
    running_roll = true;
  else
    running_roll = false;
  if (!alien_fighter_flags_test(object->vehicle.flags, _vehicle_control_boost_bit) || running_roll) {
    float trick_scale = running_roll ? alien_fighter->strafe_boost_scale_factor * boost * (1.0f - compute_trick_t(vehicle_index)) : 1.0f;
    vertical_control = m_slide;
    float positive_limit = alien_fighter->speed.maximum_forward_speed * trick_scale;
    float negative_limit = alien_fighter->speed.maximum_forward_speed * trick_scale;
    float vertical_fraction = trick_scale * vertical_control > 0.0f
      ? (ALIEN_FIGHTER_ABS(positive_limit) < 0.001f ? 0.0f : (trick_scale / positive_limit) * vertical_control)
      : (ALIEN_FIGHTER_ABS(negative_limit) < 0.001f ? 0.0f : (-trick_scale / negative_limit) * vertical_control);
    real_vector3d desired_vertical_velocity;
    alien_fighter_update_scale_vector3d(&reference_rotation.left, vertical_control * trick_scale, &desired_vertical_velocity);
    float vertical_speed = dot_product3d(&reference_rotation.left, &velocity);
    real_vector3d current_vertical_velocity;
    scale_vector3d(&reference_rotation.left, vertical_speed, &current_vertical_velocity);
    real_vector3d vertical_acceleration;
    vehicle_compute_acceleration(&current_vertical_velocity, &desired_vertical_velocity,
    alien_fighter->slide.acceleration * vertical_fraction,
      (trick_scale * vertical_fraction) * alien_fighter->slide.deceleration, &vertical_acceleration,
    tls_game_time_globals()->tick_length);
    float vertical_component = alien_fighter_update_projection_dot(&acceleration, &reference_rotation.left);
    real_vector3d vertical_correction;
    scale_vector3d(&reference_rotation.left, vertical_component * vertical_fraction, &vertical_correction);
    subtract_vectors3d(&acceleration, &vertical_correction, &acceleration);
    add_vectors3d(&vertical_acceleration, &acceleration, &acceleration);
    if (vertical_control == 0.0f) {
      float current_speed = dot_product3d(&velocity, &reference_rotation.left);
      float absolute_speed = ALIEN_FIGHTER_ABS(current_speed);
      float damping = PIN(alien_fighter->finger_off_stick_deceleration_factor * alien_fighter->slide.deceleration, -absolute_speed, absolute_speed);
      real_vector3d correction;
      scale_vector3d(&reference_rotation.left, current_speed < 0.0f ? damping : -damping, &correction);
      add_vectors3d(&acceleration, &correction, &acceleration);
    }
  }

  float horizontal_speed = sqrtf(magnitude_squared2d(&velocity.xy));
  float speed = MAX(ALIEN_FIGHTER_ABS(this->m_speed), MAX(ALIEN_FIGHTER_ABS(m_slide), horizontal_speed));
  m_speed_anti_gravity_fraction = PIN(speed - alien_fighter->full_gravity_speed, 0.0f, alien_fighter->zero_gravity_speed)
    / (alien_fighter->zero_gravity_speed - alien_fighter->full_gravity_speed);
  m_speed_anti_gravity_fraction = PIN(m_speed_anti_gravity_fraction, 0.0f, 1.0f);
  m_speed_anti_gravity_fraction = running_trick ? 1.0f : m_speed_anti_gravity_fraction;
  if (this->m_speed == 0.0f && !running_trick)
    m_speed_anti_gravity_fraction *= 1.0f - PIN(velocity.k, 0.0f, 1.0f) * 0.2f;
  acceleration.k *= m_speed_anti_gravity_fraction;
  real_vector3d magic_force;
  scale_vector3d(&acceleration, instance->mass * object->unit.throttle_scale, &magic_force);

  float turn_rate = alien_fighter->turning.turn_rate;
  real_matrix3x3 current_rotation;
  alien_fighter_matrix3x3_from_forward_and_up(&current_rotation, &object->object.forward, &object->object.up);
  real_matrix3x3 desired_rotation;
  if (running_trick)
    desired_rotation = trick_rotation;
  else {
    desired_rotation.forward = object->unit.desired_facing_vector;
    point_from_line3d(global_up3d, &desired_rotation.forward,
      -desired_rotation.forward.k, &desired_rotation.up);
    if (normalize3d(&desired_rotation.up) == 0.0f)
      desired_rotation.up = *global_forward3d;
  }
  if (unit_is_player_controlled(vehicle_index))
    alien_fighter_update_pitch_vectors(&desired_rotation.forward, &desired_rotation.up,
      alien_fighter_sine(alien_fighter->fixed_gun_pitch), alien_fighter_cosine(alien_fighter->fixed_gun_pitch));
  if (!running_trick || m_trick_type != _vehicle_trick_type_back_loop) {
    float forward_limit = alien_fighter->speed.maximum_forward_speed;
    float turn_limit = alien_fighter->turning.turn.maximum_position;
    float forward_fraction = forward_limit < 0.001f ? 0.0f : ALIEN_FIGHTER_ABS(this->m_speed) / forward_limit;
    float absolute_turn_fraction = (float)fabs(turn_limit < 0.001f ? 0.0f : m_turn / turn_limit);
    float vertical_fraction = alien_fighter->slide.maximum_forward_speed < 0.001f ? 0.0f : m_slide / alien_fighter->slide.maximum_forward_speed;
    float dead_zone = ALIEN_FIGHTER_ABS(absolute_turn_fraction) * 2.0f;
    float side_speed = cross_product2d(&desired_rotation.forward.xy, &velocity.xy);
    float side_correction = ALIEN_FIGHTER_ABS(side_speed) < 0.001f ? 0.0f
      : side_speed < 0.0f ? MIN(side_speed + dead_zone, 0.0f) - dead_zone
      : MAX(side_speed - dead_zone, 0.0f) + dead_zone;
    float turn_fraction_max = MAX(forward_fraction, absolute_turn_fraction);
    float skid = turn_fraction_max / maximum_forward_speed * side_correction * turn_limit;
    float bank = vertical_fraction * turn_limit * -0.7f;
    float yaw = bank < 0.0f
      ? (skid < 0.0f ? (skid > bank ? bank : skid) : skid + bank)
      : (skid >= 0.0f ? (skid > bank ? skid : bank) : skid + bank);
    alien_fighter_update_yaw_vectors(&desired_rotation.up, &desired_rotation.forward,
      alien_fighter_sine(yaw), alien_fighter_cosine(yaw));
  }
  cross_product3d(&desired_rotation.up, &desired_rotation.forward, &desired_rotation.left);
  matrix3x3_transpose(&current_rotation, &current_rotation);
  real_vector3d angular_acceleration;
  {
  real_matrix3x3 relative_rotation;
  matrix3x3_multiply(&desired_rotation, &current_rotation, &relative_rotation);
  real_quaternion quaternion;
  matrix3x3_rotation_to_quaternion(&relative_rotation, &quaternion);
  float angle;
  real_vector3d axis;
  quaternion_to_angle_and_vector(&quaternion, &angle, &axis);
  real_vector3d desired_angular_velocity;
  scale_vector3d(&axis, angle * turn_rate / 3.1415927f, &desired_angular_velocity);
  angular_acceleration.i = 0.0f;
  subtract_vectors3d(&desired_angular_velocity, &object->object.angular_velocity, &angular_acceleration);
  scale_vector3d(&angular_acceleration, 1.0f / tls_game_time_globals()->tick_length, &angular_acceleration);
  }
  real_vector3d magic_torque;
  {
  real_matrix3x3 inertia_rotation = instance->world_matrix.matrix3x3;
  real_matrix3x3 inertia;
  matrix3x3_multiply(&inertia_rotation, &instance->inertia_tensor, &inertia);
  matrix3x3_multiply(&inertia, matrix3x3_transpose(&inertia_rotation, &inertia_rotation), &inertia);
  matrix3x3_transform_vector(&inertia, &angular_acceleration, &magic_torque);
  }
  scale_vector3d(&magic_torque, alien_fighter->torque_scale * object->unit.throttle_scale, &magic_torque);

  float thrust_deceleration = 0.05f;
  float angular_speed = sqrtf(magnitude_squared3d(&object->object.angular_velocity)) / alien_fighter->turning.turn_rate;
  float thrust_adjustment = 0.0f;
  float previous_thrust = m_thrust;
  if (angular_speed > previous_thrust) {
    thrust_adjustment = PIN((1.0f - m_thrust) * (1.0f - m_thrust) * 0.2f, 0.01f, 0.05f);
    thrust_adjustment = angular_speed - m_thrust > thrust_adjustment ? thrust_adjustment : angular_speed - m_thrust;
  } else {
    thrust_adjustment = -MAX((m_thrust * m_thrust) * thrust_deceleration, 0.005f);
    thrust_adjustment = MAX(angular_speed - m_thrust, thrust_adjustment);
  }
  previous_thrust += thrust_adjustment;
  m_thrust = previous_thrust;
  for (long wheel_index = 0; wheel_index < instance->physics->anti_gravity_points.count; wheel_index++)
    instance->anti_gravity_points[wheel_index].antigrav_fraction = object->unit.throttle_scale;
  havok_vehicle_physics_update(vehicle_index, instance, 0.0f, true, &magic_force, &magic_torque, 0);
}
