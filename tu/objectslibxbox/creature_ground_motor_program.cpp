// objectslibxbox/creature_ground_motor_program.obj: from the records 0x392218 0x392340 0x3924b8 0x392610 0x3926b0 0x3929a8 0x392c60 0x392d50 0x392f68 0x392ab8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "objects/object_header.h"
#include "math/real_math_types.h"
#include "physics/character_physics_output.h"
#include "units/action_request.h"
#include "objects/object_datum.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "units/unit_dialogue.h"
#include "motor/creature_ground_motor_program.h"
#include "motor/motor_system.h"
#include "creatures/creature_datum.h"
#include "creatures/creature_definitions.h"
#include "cache/cache_files.h"
#include "tag_files/tag_types.h"
#include "motor/motor_system_creature.h"
#include "creatures/creature_datum.h"
#include "units/unit_types.h"
#include "units/motor_program_state.h"
#include "ai/swarms.h"
#include "tag_files/tag_groups.h"
#include "physics/character_physics_definition_types.h"
#include "animations/animation_control_data.h"
#include "animations/animation_manager.h"
#include "animations/animation_interpolation.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "animations/animation_state_change_settings.h"
#include "physics/character_physics_move_output.h"
#include <string.h>
#include "physics/character_physics_component.h"
#include "units/motor_task.h"
#include "units/motor_request.h"
#include "math/real_math_globals.h"
#include "units/biped_definitions.h"
#include <new>
#include "physics/character_physics_input.h"
#include "game/game_time_inline.h"
struct ai_information_packet;
// @address 0x3a8138 ?infect_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a83d8 ?infect_task_interrupted@@YA_NJPAVc_motor_task@@@Z
// @address 0x3a88c8 ?creature_update_movement_desires@@YAXJPAUs_animation_control_data@@W4e_animation_state@s_character_physics_update_output_datum@@@Z
// @address 0x3a8b80 ?creature_move_update_jumping@@YA_NJ@Z
// @address 0x3a8e88 ?creature_ground_in_airborne_state@@YA_NJ@Z

// The creature motor block (creature_datum::creature.motor_state): the motor program state, then the ground program's own
// fields.
struct c_creature_ground_state
{
  c_motor_program_state program_state;
  bool allow_movement_animation;                   // creature_ground_update sets it when the animation may pick the movement state
  unsigned char airborne_ticks;
  unsigned char off_ground_ticks;
};


static __forceinline creature_datum *creature_ground_motor_program_get(long object_index)
{
  return OBJECT_GET(object_index, creature_datum, _object_mask_creature);
}

static __forceinline c_creature_ground_state *creature_ground_motor_program_motor_state(creature_datum *creature)
{
  return (c_creature_ground_state *)object_header_block_get(creature, &creature->creature.motor_state);
}

static __forceinline bool creature_ground_motor_program_airborne(const creature_datum *creature)
{
  return (creature->creature.flags >> _creature_airborne_bit) & 1;
}

// 0x392218
e_motor_result infect_task_submit(long creature_index, const c_motor_request *motor_request)
{
  e_motor_result result = _motor_failed;
bool force = motor_request->force();
c_motor_task *motor_task = motor_task_set_mode_and_state(creature_index, (e_motor_task)motor_request->m_task, (e_action)motor_request->m_action,
    _string_id_global__current, _string_id_global__infection_wrestle, 0.1f, _motor_resource_mask_all, 0, 29, force);
  if (motor_task != 0)
  {
    object_datum *object = object_get(creature_index);
    c_animation_manager *animation = (c_animation_manager *)object_header_block_get(object, &object->animation);
    animation->animation_interpolator()->disable();
    object_wake(creature_index);
    object_disconnect_from_physics(creature_index);
    long animation_object_index = motor_request->m_infect.target_mover_index;
    if (animation_object_index != -1)
    {
      real_point3d origin;
      real_vector3d forward;
      real_vector3d up;
      object_get_origin(animation_object_index, &origin);
      ::object_get_orientation(animation_object_index, &forward, &up);
      ::object_set_position_direct(creature_index, &origin, &forward,
          &up, 0, false);
      object_set_velocities(creature_index, global_zero_vector3d, global_zero_vector3d);
    }
    motor_task->object_index = motor_request->m_infect.target_mover_index;
    motor_task->timer_unsigned = motor_request->m_infect.m_ticks;
    result = _motor_persistent;
  }
  return result;
}

static __forceinline void creature_ground_motor_program_infect_request(action_request *request, const biped_definition *definition)
{
  memset(request, 0, sizeof(*request));
  request->type = _action_hostile_morph;
  request->morph.character_definition_index = definition->reanimation_character.index;
  request->morph.muffin_definition_index = definition->muffin_reference.index;
  request->morph.propagate = false;
  request->morph.morph_to_pending = false;
  request->morph.target_form = -1;
  request->morph.hostile = true;
}
// @address 0x3a8260 ?infect_task_update@@YA_NJPAVc_motor_task@@@Z
bool infect_task_update(long object_index, c_motor_task *task)
{
  long target_index = task->object_index;
  unit_datum *target = OBJECT_TRY_AND_GET(target_index, unit_datum, _object_mask_biped);
  bool result = false;
  if (target && action_executing(target_index, _action_get_infected))
  {
    --task->timer;
    if ((float)task->timer > 0.0f)
      result = true;
    else
    {
      biped_definition *definition =
          TAG_GET('bipd', biped_definition, target->object.definition_index);
      if (definition->reanimation_character.index != -1)
      {
        action_request request;
        creature_ground_motor_program_infect_request(&request, definition);
        if (action_submit(target_index, &request))
        {
          if (target->unit.actor_index != -1)
            ::unit_scream(task->object_index, _vocalization_death_reanimated, -1, _dialogue_priority_scream, 0, 0);
        }
        else
          object_delete(task->object_index);
      }
      else
        object_delete(target_index);
    }
  }
  if (!result)
    object_delete(object_index);
  return result;
}

// 0x3924b8
bool infect_task_interrupted(long mover_index, c_motor_task *motor_task)
{
  creature_datum *creature = creature_ground_motor_program_get(mover_index);
  if (creature->object.parent_object_index == -1)
    ::object_reconnect_to_physics(mover_index);
  long task_object_index = motor_task->object_index;
  unit_datum *target = OBJECT_TRY_AND_GET(task_object_index, unit_datum, _object_mask_biped);
  if (target == 0 || !action_executing(task_object_index, _action_get_infected))
    return true;
  biped_definition *definition =
      TAG_GET('bipd', biped_definition, target->object.definition_index);
  if (definition->reanimation_character.index == -1)
    return true;
  motor_task_interrupt(task_object_index, _motor_resource_mask_all, 0);
  c_motor_request request;
  request.set_force(false);
  request.m_action = _action_none;
  request.m_weapon_draw.m_to_weapon_up = true;
  request.m_weapon_draw.m_immediate = true;
  request.m_initialized = true;
  request.m_task = _motor_task_weapon_draw;
  motor_system_submit(motor_task->object_index, &request);
  action_request submit;
  memset(&submit, 0, sizeof(submit));
  submit.type = _action_ping;
  submit.ping.damage_part = 1;
  submit.ping.incoming_direction.i = target->object.forward.i * -1.0f;
  submit.ping.incoming_direction.j = target->object.forward.j * -1.0f;
  submit.ping.incoming_direction.k = target->object.forward.k * -1.0f;
  submit.ping.incoming_direction_valid = true;
  submit.ping.ping_type = _unit_ping_hard;
  action_submit(motor_task->object_index, &submit);
  return true;
}

// 0x3929a8
void creature_update_movement_desires(long creature_index, s_animation_control_data *animation_control_data,
    s_character_physics_update_output_datum::e_animation_state animation_state)
{
  creature_datum *creature = creature_ground_motor_program_get(creature_index);
  if (!creature_ground_motor_program_motor_state(creature)->allow_movement_animation)
    return;
  bool handled = false;
  if (creature_ground_motor_program_airborne(creature) &&
      (creature->creature.physics.get_mode() == c_character_physics_component::_mode_ground ||
          creature->creature.physics.get_mode() == c_character_physics_component::_mode_dead) &&
      creature->object.parent_object_index == -1)
  {
    if (creature->object.translational_velocity.k > 0.0f)
      animation_control_data->state_desired = _string_id_global__leap_airborne;
    else
      animation_control_data->state_desired = _string_id_global__airborne;
    handled = true;
  }
  if (!handled)
  {
    switch (animation_state)
    {
    case s_character_physics_update_output_datum::_state_idle: animation_control_data->state_desired = _string_id_global__idle; break;
    case s_character_physics_update_output_datum::_state_move_right: animation_control_data->state_desired = _string_id_global__move_right; break;
    case s_character_physics_update_output_datum::_state_move_left: animation_control_data->state_desired = _string_id_global__move_left; break;
    case s_character_physics_update_output_datum::_state_move_front: animation_control_data->state_desired = _string_id_global__move_front; break;
    case s_character_physics_update_output_datum::_state_move_back: animation_control_data->state_desired = _string_id_global__move_back; break;
    }
  }
}

bool creature_ground_in_airborne_state(long creature_index)
{
  bool result = (creature_ground_motor_program_get(creature_index)->creature.flags >> _creature_airborne_bit) & 1;
  return result;
}

static __forceinline bool creature_ground_motor_program_swarm_creature_aim_jump(long object_index, real_vector3d *out)
{
  bool result = false;
  creature_datum *creature = creature_ground_motor_program_get(object_index);
  swarm_creature_state *state;
  if (creature->creature.ai_state_type == _ai_creature_state_swarm)
    state = (swarm_creature_state *)object_header_block_get(creature, &creature->creature.ai_state_storage);
  else
    state = 0;
  if (state != 0 && state->jump_targeted)
  {
    state->jump_targeted = false;
    result = true;
    *out = state->jump_velocity;
  }
  return result;
}

static __forceinline bool creature_ground_motor_program_ai_creature_aim_jump(long object_index, real_vector3d *out)
{
  bool result = false;
  creature_datum *creature = creature_ground_motor_program_get(object_index);
  long link_type = creature->creature.ai_state_type;
  if (link_type == _ai_creature_state_swarm)
    result = creature_ground_motor_program_swarm_creature_aim_jump(object_index, out);
  return result;
}

// 0x392c60
bool creature_move_update_jumping(long creature_index)
{
  bool result = false;
  creature_datum *creature = creature_ground_motor_program_get(creature_index);
  real_vector3d velocity;
  if ((creature->creature.control_data.control_flags & FLAG(_creature_control_action_jump_bit)) != 0 && !creature_ground_motor_program_airborne(creature) &&
      creature->creature.ai_state_type != -1 &&
      (unsigned char)creature_ground_motor_program_ai_creature_aim_jump(creature_index, &velocity) != 0)
  {
    object_set_velocities(creature_index, &velocity, 0);
    result = true;
  }
  return result;
}

static __forceinline void creature_ground_motor_program_set_airborne(unsigned short &flags, bool airborne = true)
{
  if (airborne)
    flags |= 1 << _creature_airborne_bit;
  else
    flags &= ~(1 << _creature_airborne_bit);
}
// @address 0x3a8530 ?creature_ground_activate@@YA_NJ@Z
bool creature_ground_activate(long creature_index)
{
  creature_datum *creature = creature_ground_motor_program_get(creature_index);
  c_creature_ground_state *motor_state = creature_ground_motor_program_motor_state(creature);
  creature_ground_motor_program_set_airborne(creature->creature.flags);
  creature->creature.physics.set_mode(c_character_physics_component::_mode_ground);
  motor_task_set_mode_and_state(creature_index, _motor_task_default, _action_none, _string_id_global__default, _string_id_global__default, 0.0f, _motor_resource_mask_state, FLAG(_allow_default_state), k_animation_playback_looping_flags, false);
  motor_state->allow_movement_animation = false;
  motor_state->airborne_ticks = 0;
  motor_state->off_ground_ticks = 0;
  return true;
}

// @address 0x2b664 k_creature_ground_airborne_delay
static __forceinline float creature_ground_motor_program_airborne_duration(const _creature_definition *definition)
{
  bool longer_duration = (definition->physics.flags >> s_character_physics_definition::_climb_any_surface_bit) & 1;
#if defined(_XBOX) && !defined(__clang__)
  // match: 0x3a8c70: the 2.0f scale (-0x6e34) and 0.15f delay load off one 0x8202b10c base; spelled literals reschedule both duration tests
  const float *constants = k_creature_ground_airborne_delay;
  return (longer_duration ? constants[-7053] : 1.0f) * constants[0];
#else
  return (longer_duration ? 2.0f : 1.0f) * 0.15f;
#endif
}
static __forceinline float creature_ground_motor_program_ticks_to_seconds(float ticks)
{
  return tls_game_time_globals()->tick_length * ticks;
}
static __forceinline float creature_ground_motor_program_dot(const real_vector3d *a, const real_vector3d *b)
{
  return a->i * b->i + a->j * b->j + a->k * b->k;
}
// @address 0x3a85d0 ?creature_update_turning@@YAXJ@Z
void creature_update_turning(long creature_index)
{
  creature_datum *creature = creature_ground_motor_program_get(creature_index);
  _creature_definition *definition =
      TAG_GET('crea', _creature_definition, creature->object.definition_index);
  if (!motor_animation_resource_busy(creature_index, _motor_resource_state))
  {
    float velocity = definition->turning_velocity_maximum;
    float acceleration = definition->turning_acceleration_maximum;
    if (creature->creature.control_data.turning_speed == _creature_turning_speed_casual) {
      velocity *= definition->casual_turning_modifier;
      acceleration *= definition->casual_turning_modifier;
    }
    real_vector3d facing;
    real_vector3d angular_velocity;
    if (velocity == 0.0f && acceleration == 0.0f) {
      facing = creature->creature.control_data.forward;
      angular_velocity = *global_zero_vector3d;
    } else {
      object_get_orientation(creature_index, &facing, 0);
      angular_velocity = creature->creature.turning_velocity;
      angular_accelerate_to_position(
          &facing, &creature->creature.control_data.forward, game_tick_length(), &angular_velocity, velocity, acceleration);
    }
    real_vector3d forward, left, up;
    {
      real_vector3d up_velocity = *global_zero_vector3d;
      real_vector3d desired_up;
      object_get_orientation(creature_index, 0, &up);
      {
        real_vector3d desired_left;
        real_vector3d_build_axes_from_vectors(&facing, &creature->creature.control_data.up, &forward, &desired_left, &desired_up);
      }
      {
        real_vector3d up_forward;
        real_vector3d_build_axes_from_vectors(&facing, &up, &up_forward, &left, &up);
        if (angle_between_vectors3d(&desired_up, &up) > game_tick_length() * velocity) {
          angular_accelerate_to_position(&up, &desired_up, game_tick_length(), &up_velocity, velocity, acceleration * 2.0f);
          real_vector3d_build_axes_from_vectors(&facing, &up, &up_forward, &left, &up);
        }
        else
          up = desired_up;
      }
    }
    {
      real_point3d position = creature->object.relative_position;
      object_type_fix_transform(creature_index, &position, &forward, &up);
    }
    float up_dot = creature_ground_motor_program_dot(&up, &creature->object.up);
    float forward_dot = creature_ground_motor_program_dot(&forward, &creature->object.forward);
    if (up_dot < 0.9999f || forward_dot < 0.9999f) {
      creature->object.up = up;
      creature->object.forward = forward;
      object_set_requires_motion(creature_index);
    }
    creature->creature.turning_velocity = angular_velocity;
  }
}

// @address 0x3a8c70 ?creature_ground_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program creature_ground_move(long creature_index, c_motor_request *request_ref)
{
  creature_datum *creature = creature_ground_motor_program_get(creature_index);
  s_character_physics_move_output_datum output;
  bool moved = motor_system_creature_move(creature_index, &output);
  if (creature->object.havok_component_index != -1)
  {
    c_creature_ground_state *motor_state = creature_ground_motor_program_motor_state(creature);
    _creature_definition *definition =
        TAG_GET('crea', _creature_definition, creature->object.definition_index);
    bool jumping = creature_move_update_jumping(creature_index);
    if (moved)
    {
      if (creature_ground_motor_program_airborne(creature))
      {
        if (!(output.flags & FLAG(s_character_physics_move_output_datum::_no_contact_with_ground_bit)))
        {
          float duration = creature_ground_motor_program_airborne_duration(definition);
          if (creature_ground_motor_program_ticks_to_seconds(motor_state->airborne_ticks) > duration)
            creature_ground_motor_program_set_airborne(creature->creature.flags, false);
        }
      }
      else if (jumping)
        creature_ground_motor_program_set_airborne(creature->creature.flags, true);
      else if (output.flags & FLAG(s_character_physics_move_output_datum::_no_contact_with_ground_bit))
      {
        float duration = creature_ground_motor_program_airborne_duration(definition);
        motor_state->off_ground_ticks = (unsigned char)MIN(motor_state->off_ground_ticks + 1, 254);
        if (creature_ground_motor_program_ticks_to_seconds(motor_state->off_ground_ticks) > duration)
          creature_ground_motor_program_set_airborne(creature->creature.flags, true);
      }
      else
        motor_state->off_ground_ticks = 0;
      if (creature_ground_motor_program_airborne(creature))
      {
        motor_state->airborne_ticks = (unsigned char)MIN(motor_state->airborne_ticks + 1, 254);
        motor_state->off_ground_ticks = 0;
      }
      else
        motor_state->airborne_ticks = 0;
    }
  }
  return _motor_program_none;
}



static __forceinline bool creature_ground_update_control(long object_index, s_animation_control_data *animation_control)
{
  creature_datum *creature = creature_ground_motor_program_get(object_index);
  c_animation_manager *animation = (c_animation_manager *)object_header_block_get(creature, &creature->object.animation);
  c_creature_ground_state *motor_state = creature_ground_motor_program_motor_state(creature);
  bool result = false;
  animation_control->mode_desired = _string_id_global__current;
  animation_control->state_desired = _string_id_global__current;
  motor_state->allow_movement_animation = false;
  bool dead = (creature->object.damage_flags >> _object_dead_bit) & 1;
  if (!dead)
  {
    animation_control->mode_desired = creature->creature.control_data.animation_mode;
    animation_control->state_desired = creature->creature.control_data.animation_state;
    if (creature->creature.control_data.control_flags & FLAG(_creature_control_action_initiate_bit))
    {
      creature->creature.flags |= FLAG(_creature_action_playing_bit);
    }
    else
    {
      bool marker_active = (creature->creature.flags >> _creature_action_playing_bit) & 1;
      if (marker_active && (creature->creature.control_data.control_flags & FLAG(_creature_control_action_override_bit)) == 0)
        animation_control->state_desired = animation->get_state_name();
      else
        motor_state->allow_movement_animation = true;
    }
    result = true;
  }
  return result;
}

// @address 0x3a89d8 ?creature_ground_update@@YA_NJPAUs_animation_control_data@@@Z
bool creature_ground_update(long creature_index, s_animation_control_data *animation_control_data)
{
  s_animation_control_data control;
  control.set_defaults();
  animation_control_data = &control;
  bool result = false;
  creature_datum *creature = creature_ground_motor_program_get(creature_index);
  if (creature->object.havok_component_index != -1)
  {
    result = result | creature_ground_update_control(creature_index, animation_control_data);
    if (creature->object.parent_object_index == -1)
      creature_update_turning(creature_index);
    s_character_physics_update_input_datum input;
    s_character_physics_update_output_datum output;
    if ((unsigned char)motor_system_creature_physics_update(creature_index, &input, &output) != 0)
      creature_update_movement_desires(creature_index, &control, output.animation_state);
  }
  {
    s_animation_state_change_settings settings;
    s_state_changes_requested requested;
    motor_animation_build_state_change_settings_from_control_data(creature_index, &control, &requested, &settings);
    result = (0 != motor_task_execute_state_change_settings(creature_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
  }
  return result;
}
