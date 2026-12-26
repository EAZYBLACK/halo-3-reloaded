// ailibxbox/actor_type_guardian.obj: from the records 0x571390 0x571448 0x5714c0 0x5715d0 0x571638 0x571740 0x571890 0x5718d8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/behavior_info.h"
#include "memory/data.h"
#include "ai/firing_position_ref_inline.h"
#include "ai/firing_position_ref.h"
#include "math/real_math_types.h"
#include "units/motor_enums.h"
#include "units/action_request.h"
#include "ai/behavior.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "motor/action_system.h"
#include "ai/ai.h"
#include "ai/props.h"
#include "tag_files/tag_groups.h"
#include "ai/actor_type_guardian.h"
#include "ai/actor_datum.h"
#include "ai/actor_firing_position.h"
#include "ai/firing_position_definition.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_state.h"
#include "ai/character_definitions.h"
#include "memory/tls_globals.h"
#include "ai/actor_moving.h"
#include "ai/path_state.h"
// @address 0x58b208 ?guardian_is_surging@@YA_NJ@Z
// @address 0x58b390 ?guardian_isolation_surge_get_impulse@@YAFJPAVc_behavior_state@@@Z
// @address 0x58b3f8 ?guardian_danger_surge_get_impulse@@YAFJPAVc_behavior_state@@@Z


static const float actor_type_guardian_default_proximity(2.0f);

struct s_guardian_surge_behavior_state : public c_behavior_state {
  bool performed;
};

// @address 0x58b150 ?guardian_check_surge_timer@@YA_NJ@Z
bool guardian_check_surge_timer(long actor_index)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  int property_handle = actor->character_index;
  character_guardian_properties *property = 0;

  while (property_handle != -1) {
    character_definition *definition = TAG_GET('char', character_definition, property_handle);
    if (definition->guardian.count > 0) {
      property = (character_guardian_properties *)definition->guardian.address;
      break;
    }
    property_handle = definition->parent_reference.index;
  }

  bool result = false;
  if (property == 0 || actor->behavior_check_timer[12] == -1) {
    result = true;
  } else {
    float elapsed = (float)(long long)(tls_game_time_globals()->time - actor->behavior_check_timer[12]) * tls_game_time_globals()->tick_length;
    if (elapsed > property->surge_delay_time)
      result = true;
  }
  return result;
}

bool guardian_is_surging(long actor_index)
{
  int unit_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->unit_index;
  return action_executing(unit_index, _action_surge) || action_executing(unit_index, _action_phase);
}

// @address 0x58b280 ?guardian_proximity_surge_get_impulse@@YAFJPAVc_behavior_state@@@Z
inline character_guardian_properties *actor_type_guardian_proximity_properties_get(int handle)
{
  while (handle != -1) {
    character_definition *definition = TAG_GET('char', character_definition, handle);
    if (definition->guardian.count > 0)
      return (character_guardian_properties *)definition->guardian.address;
    handle = definition->parent_reference.index;
  }
  return 0;
}
short guardian_proximity_surge_get_impulse(long actor_index, c_behavior_state *new_data)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  short result = -1;
  int prop_index = actor->target_prop_index;
  if (prop_index != -1 && guardian_check_surge_timer(actor_index) && !guardian_is_surging(actor_index)) {
    prop_ref_datum *prop = datum_get<prop_ref_datum>(tls_prop_ref_data(), prop_index);
    character_guardian_properties *properties = actor_type_guardian_proximity_properties_get(actor->character_index);
    float proximity = properties && properties->proximity_surge_distance > 0.0f ? properties->proximity_surge_distance : actor_type_guardian_default_proximity;
    if (prop->distance < proximity && prop->line_of_sight >= _ai_line_of_sight_from_cover)
      result = _surge_behavior;
  }
  return result;
}

short guardian_isolation_surge_get_impulse(long guardian_actor_index, c_behavior_state *)
{
    short result = -1;
    actor_datum *p = datum_get<actor_datum>(tls_actor_data(), guardian_actor_index);
    if (p->isolation_count > 2 && !guardian_is_surging(guardian_actor_index))
        result = _surge_behavior;
    return result;
}

short guardian_danger_surge_get_impulse(long actor_index, c_behavior_state *)
{
    bool danger;
    bool vehicle_danger;
    bool projectile_danger;
    short result;
    result = -1;
    if (guardian_check_surge_timer(actor_index) && !guardian_is_surging(actor_index) &&
        actor_assess_danger(actor_index, 0.3f, &danger, &vehicle_danger, &projectile_danger, 0, 0)) {
        if (vehicle_danger) {
            result = _surge_behavior;
        }
        else if (danger || projectile_danger) {
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            actor->path.valid = false;
            actor->path.ignorable_object_index = NONE;
            actor->path.ignorable_object_flags.clear();
            actor->path_error_stage = _path_error_stage_none;
            actor->path_error_num_thresholds = 0;
            actor->path_status = _path_status_undefined;
            actor->destination_orders.clear();
            if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE))
                actor_discard_firing_position(actor_index, actor->current_position_index, 0);
        }
    }
    return result;
}

// @address 0x58b500 ?behavior_surge_activate@@YA_NJPAVc_behavior_state@@@Z
static __forceinline character_guardian_properties *character_definition_guardian_properties_get(long character_definition_index)
{
  character_guardian_properties *result = 0;
  while (character_definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, character_definition_index);
    if (definition->guardian.count > 0) {
      result = (character_guardian_properties *)definition->guardian.address;
      break;
    }
    character_definition_index = definition->parent_reference.index;
  }
  return result;
}
static __forceinline void actor_type_guardian_path_clear(long actor_index)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  actor->path.valid = false;
  actor->path.ignorable_object_index = NONE;
  actor->path.ignorable_object_flags.clear();
  actor->path_error_stage = _path_error_stage_none;
  actor->path_error_num_thresholds = 0;
  actor->path_status = _path_status_undefined;
  actor->destination_orders.clear();
}
bool behavior_surge_activate(long actor_index, c_behavior_state *data)
{
  bool result = false;
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  character_guardian_properties *properties = character_definition_guardian_properties_get(actor->character_index);
  action_request request;
  memset(&request, 0, sizeof(request));
  request.surge.phase_destination_valid = 0;
  request.type = _action_surge;
  request.surge.time = properties ? properties->surge_time : 1.0f;
  if (action_submit(actor->unit_index, &request)) {
    union {
      firing_position_ref reference;
      int word;
    } no_firing_position;
    actor_type_guardian_path_clear(actor_index);
    no_firing_position.reference = FP_REF_NONE;
    actor_set_current_firing_position(actor_index, no_firing_position.word);
    actor->flags &= ~FLAG(_actor_control_phase_destination_valid_bit);
    static_cast<s_guardian_surge_behavior_state *>(data)->performed = false;
    actor->behavior_check_timer[12] = tls_game_time_globals()->time;
    result = true;
  }
  return result;
}

// @address 0x58b650 ?behavior_surge_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_surge_next(long actor_index, c_behavior_state *surge_state, c_behavior_state *)
{
  short result;
  result = -2;
  if ((static_cast<s_guardian_surge_behavior_state *>(surge_state)->performed != '\0') && (guardian_is_surging(actor_index) == 0)) {
    result = -1;
  }
  return result;
}

// @address 0x58b698 ?behavior_surge_perform@@YA_NJPAVc_behavior_state@@@Z
bool behavior_surge_perform(long actor_index, c_behavior_state *behavior_state)
{
  s_guardian_surge_behavior_state *state = (s_guardian_surge_behavior_state *)behavior_state;
  actor_datum *a = datum_get<actor_datum>(tls_actor_data(), actor_index);
  bool result = true;
  if (a->pathfinding_timeslice && !state->performed) {
    float self_radius = 5.0f;
    float target_radius = 3.0f;
    character_guardian_properties *properties = character_definition_guardian_properties_get(a->character_index);
    if (properties) {
      if (properties->current_pos_dist > 0.0f)
        self_radius = properties->current_pos_dist;
      if (properties->target_pos_dist > 0.0f)
        target_radius = properties->target_pos_dist;
    }
    firing_position_evaluation_context c;
    memset(&c, 0, sizeof(c));
    c.evaluation_mode = _firing_point_evaluation_mode_fight;
    c.use_straight_line_distance_to_fp = true;
    c.influence_point[c.influence_point_count].reject = true;
    c.influence_point[c.influence_point_count].point = a->position.body_position;
    c.influence_point[c.influence_point_count].radius = self_radius;
    c.influence_point_count++;
    if (a->target_prop_index != -1) {
      prop_state *p = (prop_state *)prop_state_get_by_index(a->target_prop_index);
      c.influence_point[c.influence_point_count].reject = true;
      c.influence_point[c.influence_point_count].point = p->body_position;
      c.influence_point[c.influence_point_count].radius = target_radius;
      c.influence_point_count++;
    }
    firing_position position;
    long index;
    bool found;
    firing_position_ref ref;
    {
      c_path_state path;
      ref = actor_select_firing_position(actor_index, &c, &position, &index,
                         (path_state *)path.m_path_state, &found);
    }
    if (!fp_ref_equals(ref, FP_REF_NONE)) {
      actor_change_firing_position(actor_index, ref, &position, index, 0, false);
      a->phase_destination = position.definition->position;
      a->flags |= FLAG(_actor_control_phase_destination_valid_bit);
    }
    state->performed = true;
  }
  return result;
}

// @address 0x1c3400 ?behavior_surge_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_surge_get_desire(long, const s_behavior_input *, const s_behavior_arguments *)
{
    return _desire_none;
}

// @address 0x233de8 ?behavior_surge_control@@YAXJPAVc_behavior_state@@@Z
void behavior_surge_control(long, c_behavior_state *)
{
}

// @address 0x7e61c0 ?surge_behavior@@3VPrimitive_behavior@@A
Primitive_behavior surge_behavior = Primitive_behavior(_surge_behavior, k_behavior_always, behavior_surge_get_desire, behavior_surge_next,
    behavior_surge_activate, 0, -1, behavior_surge_perform, behavior_surge_control);

// @address 0x7e6184 ?guardian_proximity_surge_impulse@@3VBehavior_impulse@@A
Behavior_impulse guardian_proximity_surge_impulse = Behavior_impulse(_guardian_proximity_surge_impulse, k_behavior_always,
    guardian_proximity_surge_get_impulse);

// @address 0x7e61ac ?guardian_danger_surge_impulse@@3VBehavior_impulse@@A
Behavior_impulse guardian_danger_surge_impulse = Behavior_impulse(_guardian_danger_surge_impulse, k_behavior_always, guardian_danger_surge_get_impulse);

// @address 0x7e6198 ?guardian_isolation_surge_impulse@@3VBehavior_impulse@@A
Behavior_impulse guardian_isolation_surge_impulse = Behavior_impulse(_guardian_isolation_surge_impulse, k_behavior_always,
    guardian_isolation_surge_get_impulse);
