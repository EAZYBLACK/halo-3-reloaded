#include "ai/ai_math_constants.h"
// ailibxbox/actor_combat.obj: from the records 0xbd378 0xbf180 0xbf268 0xc01a8 0xc05e8 0xc0dd8 0xc16f8 0xc1b00 0xc4510 0x51c120 0x51c230 0x51c360 0x51c5c8 0x51c6d0 0x51c8a0 0x51cf68 0x51d068 0x51d1e8 0x51d400 0x51d5f8 0x51d8e8 0x51da98 0x51dce8 0x51df08 0x51e0f8
#include "ai/ai_tls_data.h"
// @flags /TP /O2 /Oc
#include "ai/squad_data.h"
// @compiler xdk6021
#include "ai/ai_collision_constants.h"
#include "ai/character_behavior_properties.h"
#include "ai/character_weapon_properties.h"
#include "physics/collisions.h"
#include "ai/actor_queries.h"
#include "memory/data_types.h"
#include "memory/tls_data_arrays.h"
#include "units/unit_seat_flags.h"
#include "memory/tls_globals.h"
#include <stdlib.h>
#include "game/game_globals_storage.h"
#include "game/game_types.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "units/vehicle_types.h"
#include "ai/ai_point3d.h"
#include "ai/prop_state.h"
#include "ai/actor_datum.h"
#include "ai/prop_datum.h"
#include "ai/weapon_datum_types.h"
#include "units/biped_types.h"
#include "units/vehicle_datum.h"
#include "units/unit_seat.h"
#include "ai/squad_types.h"
// @address 0xcef70 ?actor_should_lower_weapon@@YA_NJ@Z
// @address 0xbf920 ?actor_weapon_properties_get@@YAPAUcharacter_weapon_properties@@J@Z
// @address 0xcf058 ?actor_get_gun_position@@YAXJ_NPATreal_point3d@@@Z
// @address 0xd1520 ?actor_get_weapon_bounds@@YA_NJPAUcharacter_weapon_properties@@PAM11@Z
// @address 0xd1928 ?character_firing_pattern_calculate@@YA_NJMPIAUcharacter_firing_pattern@@@Z
// @address 0xd4330 ?actor_request_grenade_throw@@YA_NJ_N@Z
// @address 0x537d78 ?actor_handle_projectile_impact@@YAXJJ@Z
#include <math.h>

#include "math/real_math.h"
#include "game/game_time_types.h"
#include "ai/actors.h"
#include "game/game.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "units/units.h"
#include "ai/actor_combat.h"
#include "ai/actor_looking.h"
#include "ai/actor_perception.h"
#include "ai/ai.h"
#include "ai/ai_reference_frame.h"
#include "ai/objectives.h"
#include "ai/prop_dialogue.h"
#include "units/unit_seat_source.h"
#include "tag_files/tag_types.h"
#include "ai/ai_information_data.h"
#include "objects/cluster_reference.h"
#include "ai/prop_ref_datum.h"
#include "ai/props.h"
#include "items/projectiles.h"
#include "items/weapons.h"
#include "units/unit_animation.h"
#include "motor/action_system.h"
#include "ai/behavior_misc.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/styles.h"
#include "memory/data.h"
#include "math/random_math_range.h"
#include "game/game_globals.h"
#include "game/game_allegiance.h"
#include "units/vehicles.h"
#include "game/player_types.h"
#include "physics/collision_types.h"
#include "cache/cache_files.h"
#include "math/matrix_math.h"
#include "ai/objective_storage.h"
#include "ai/actor_type_flood_types.h"
#include "ai/clump_datum.h"
#include "ai/swarms.h"
#include "ai/actor_nearby_iterator_types.h"
#include "items/weapon_definitions.h"
#include "units/vehicle_definitions.h"
#include "units/unit_definitions.h"
#include "objects/object_definitions.h"
#include "objects/object_header.h"
#include "models/model_types.h"
#include "objects/object_header_access.h"
#include "math/real_math_trigonometry.h"
#include "items/weapon_definition_access.h"
#include "game/game_time_access.h"
#include "game/game_time_inlines.h"
#include "ai/prop_ref_flags.h"
#include "ai/actor_types.h"
#include "ai/dialogue_event_types.h"
#include "game/game_skull_types.h"
#include "items/weapon_part_index_types.h"
extern "C" {
#include "math/real_math_constants.h"
}
#include "physics/physics_constants_globals.h"






#include "ai/character_firing_pattern_properties.h"

struct character_firing_pattern_properties;
// @address 0xd1af8 ?actor_firing_pattern_properties_get@@YAPAUcharacter_firing_pattern_properties@@J@Z





// @address 0xcf158 ?unit_get_aim_position@@YA_NJPATreal_point3d@@@Z
// @address 0xd02d0 ?unit_get_gun_position@@YA_NJ_NPATreal_point3d@@@Z
// @address 0xaa480 ?unit_get_camera_position@@YAXJPATreal_point3d@@@Z

// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0xcfee8 ?prop_get_target_object_index@@YAJJ@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z








#include "items/projectile_definitions.h"
#include "items/projectile_types.h"
#include "tag_files/tag_groups.h"



#include "items/equipment_definitions.h"








#include "models/model_target_types.h"








// actor_combat_update needs the one-parameter getter shape below; the shared
// two-parameter accessor flips float ties inside that function.
static __forceinline actor_datum *actor_get_direct(long actor_index)
{
 return &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
}

static __forceinline object_datum *actor_combat_object_try_and_get(long object_index)
{
 object_datum *result = 0;
 if (object_index != -1) result = object_get(object_index);
 return result;
}

bool actor_should_lower_weapon(long actor_index)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool result;
 if (actor->look_force_weapon_down)
  result = true;
 else if (actor->force_weapon_up || actor->shoot_at_target || actor->raise_weapon)
  result = false;
 else if (actor->lower_weapon_alternate)
  result = true;
 else
  result = actor->combat_status < _actor_combat_status_certain;
 return result;
}

void actor_get_gun_position(long actor_index, bool primary_trigger, real_point3d *gun_position)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 real_point3d aim_position;
 if (!unit_get_aim_position(actor->unit_index, &aim_position))
  aim_position = actor->position.head_position;
 *gun_position = aim_position;
 if (actor->gunning_unit_index != -1)
 {
  object_datum *unit = actor_combat_object_try_and_get(actor->unit_index);
  if (unit && actor->gunning_unit_index == unit->parent_object_index)
  {
   object_get_origin(unit->parent_object_index, gun_position);
   gun_position->z = aim_position.z;
  }
  else if (!unit_get_gun_position(actor->gunning_unit_index, true, gun_position))
  {
   unit_get_camera_position(actor->unit_index, gun_position);
  }
 }
}

// @address 0xc44f8 ?actor_get_task_style@@YAPAUstyle_definition@@J@Z

bool actor_get_weapon_bounds(long actor_index, character_weapon_properties *weapon_properties_in, float *lower_bound, float *upper_bound, float *maximum_range)
{
 bool result = false;
 character_weapon_properties *weapon = (character_weapon_properties *)weapon_properties_in;
 if (!weapon)
  weapon = (character_weapon_properties *)actor_weapon_properties_get(actor_index);
 if (weapon)
 {
  short attitude = _style_attitude_normal;
  style_definition *style = (style_definition *)actor_get_task_style(actor_index);
  if (style)
   attitude = style->attitude;
  switch (attitude)
  {
  default:
   if (lower_bound)
    *lower_bound = weapon->normal_combat_range_lower_bound;
   if (upper_bound)
    *upper_bound = weapon->normal_combat_range_upper_bound;
   break;
  case _style_attitude_aggressive:
   if (lower_bound)
    *lower_bound = weapon->aggressive_combat_range_lower_bound;
   if (upper_bound)
    *upper_bound = weapon->aggressive_combat_range_upper_bound;
   break;
  case _style_attitude_timid:
   if (lower_bound)
    *lower_bound = weapon->timid_combat_range_lower_bound;
   if (upper_bound)
    *upper_bound = weapon->timid_combat_range_upper_bound;
   break;
  }
  if (maximum_range)
   *maximum_range = weapon->maximum_firing_range;
  result = true;
 }
 return result;
}

// match: 0xd1928: __restrict lets the blend reuse pattern fields across output stores without alias reloads
bool character_firing_pattern_calculate(long actor_index, float accuracy, character_firing_pattern *__restrict firing_pattern)
{
 bool result = false;
 character_firing_pattern_properties *properties = (character_firing_pattern_properties *)actor_firing_pattern_properties_get(actor_index);
 if (properties)
 {
  if (properties->firing_patterns.count() > 0)
  {
   character_firing_pattern *first = &properties->firing_patterns[0];
   result = true;
   if (properties->firing_patterns.count() < 2)
   {
    *firing_pattern = *first;
   }
   else
   {
    character_firing_pattern *second = &properties->firing_patterns[1];
    firing_pattern->rate_of_fire = first->rate_of_fire * (1.0f - accuracy) + second->rate_of_fire * accuracy;
    firing_pattern->target_track_fraction = first->target_track_fraction * (1.0f - accuracy) + second->target_track_fraction * accuracy;
    firing_pattern->target_lead_fraction = first->target_lead_fraction * (1.0f - accuracy) + second->target_lead_fraction * accuracy;
    firing_pattern->burst_origin_radius = first->burst_origin_radius * (1.0f - accuracy) + second->burst_origin_radius * accuracy;
    firing_pattern->burst_origin_angle = first->burst_origin_angle * (1.0f - accuracy) + second->burst_origin_angle * accuracy;
    firing_pattern->burst_return_length_lower_bound = first->burst_return_length_lower_bound * (1.0f - accuracy) + second->burst_return_length_lower_bound * accuracy;
    firing_pattern->burst_return_length_upper_bound = first->burst_return_length_upper_bound * (1.0f - accuracy) + second->burst_return_length_upper_bound * accuracy;
    firing_pattern->burst_return_angle = first->burst_return_angle * (1.0f - accuracy) + second->burst_return_angle * accuracy;
    firing_pattern->burst_duration_lower_bound = first->burst_duration_lower_bound * (1.0f - accuracy) + second->burst_duration_lower_bound * accuracy;
    firing_pattern->burst_duration_upper_bound = first->burst_duration_upper_bound * (1.0f - accuracy) + second->burst_duration_upper_bound * accuracy;
    firing_pattern->burst_separation_lower_bound = first->burst_separation_lower_bound * (1.0f - accuracy) + second->burst_separation_lower_bound * accuracy;
    firing_pattern->burst_separation_upper_bound = first->burst_separation_upper_bound * (1.0f - accuracy) + second->burst_separation_upper_bound * accuracy;
    firing_pattern->weapon_damage_modifier = first->weapon_damage_modifier * (1.0f - accuracy) + second->weapon_damage_modifier * accuracy;
    firing_pattern->projectile_error_angle = first->projectile_error_angle * (1.0f - accuracy) + second->projectile_error_angle * accuracy;
    firing_pattern->burst_maximum_angular_velocity = first->burst_maximum_angular_velocity * (1.0f - accuracy) + second->burst_maximum_angular_velocity * accuracy;
    firing_pattern->burst_maximum_error_angle = first->burst_maximum_error_angle * (1.0f - accuracy) + second->burst_maximum_error_angle * accuracy;
   }
  }
 }
 return result;
}


static __forceinline long ai_seconds_to_ticks_round(float seconds)
{
 return (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * seconds + AI_REAL_CONSTANTS[0]);
}

static __forceinline bool actor_combat_task_group_grenade_allowed(unsigned short objective_index, short task_index)
{
 bool result = false;
 s_task_record *task = &g_tasks_records[(short)(((s_objective_datum *)g_objectives_data->data)[objective_index].first_task_record_index + task_index)];
 if (task->group_grenade_time != -1)
#if defined(_XBOX) && !defined(__clang__)
  result = TLS_GAME_TIME_GLOBALS->time - task->group_grenade_time < ai_seconds_to_ticks_round(AI_REAL_CONSTANTS[0x1518 / 4]);
#else
  result = TLS_GAME_TIME_GLOBALS->time - task->group_grenade_time < ai_seconds_to_ticks_round(2.0f);
#endif
 return result;
}

bool actor_request_grenade_throw(long actor_index, bool probability_pass)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 if (actor->squad_index != -1 && !probability_pass)
 {
  squad_datum *squad = datum_get<squad_datum>(squad_data, actor->squad_index);
  if (::squad_valid_task(squad) && actor_combat_task_group_grenade_allowed(squad->objective_index, squad->task_index))
   probability_pass = true;
 }
 return probability_pass;
}


static __forceinline prop_ref_datum *actor_combat_prop_ref_get(long prop_ref_index)
{
 return &((prop_ref_datum *)prop_ref_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(prop_ref_index)];
}

static __forceinline long object_get_ultimate_parent_in_headers(s_object_header *object_headers, long object_index)
{
 long result = -1;
 while (object_index != -1)
 {
  result = object_index;
  object_index = object_headers[DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index)].datum->parent_object_index;
 }
 return result;
}


void actor_handle_projectile_impact(long projectile_index, long hit_object_index)
{
 s_object_header *object_headers = (s_object_header *)((s_object_header *)object_header_data->data);
 projectile_datum *projectile = (projectile_datum *)object_headers[DATUM_INDEX_TO_ABSOLUTE_INDEX(projectile_index)].datum;
 object_datum *owner = (object_datum *)object_try_and_get_and_verify_type(projectile->projectile.ignore_object_index, -1);
 if (owner && owner->object_type == _object_type_biped)
 {
  if (((unit_datum *)owner)->unit.actor_index != -1)
  {
   actor_datum *actor = datum_get<actor_datum>(actor_data, ((unit_datum *)owner)->unit.actor_index);
   if (!((long)actor->flags & FLAG(_actor_control_moved_since_last_burst_bit)) && actor->last_burst_start_time > 0 && actor->current_fire_target_type_unsigned == _actor_fire_target_prop &&
    actor->current_fire_target_prop_index != -1 && TLS_GAME_TIME_GLOBALS->time - actor->last_burst_start_time >= projectile->projectile.time_of_flight_ticks)
   {
    bool missed = true;
    if (projectile->projectile.odometer + 0.5f > actor->burst_distance)
    {
     missed = false;
    }
    else if (object_try_and_get_and_verify_type(hit_object_index, -1))
    {
     prop_ref_datum *prop_ref = actor_combat_prop_ref_get(actor->current_fire_target_prop_index);
     long parent_index = object_get_ultimate_parent_in_headers(object_headers, hit_object_index);
     if (parent_index == prop_get_target_object_index(prop_ref->prop_index))
      missed = false;
    }
    if (missed)
    {
     actor->blocked_projectiles_count++;
    }
    else
    {
     actor->blocked_projectiles_count -= 2;
     if (actor->blocked_projectiles_count < 0)
      actor->blocked_projectiles_count = 0;
    }
   }
  }
 }
}

// @address 0xac7d8 ?game_team_is_enemy@@YA_NW4e_game_team@@0@Z

// @address 0x51f0a0 ?actor_nearby_actors_iterator_new@@YAXPAUactor_nearby_actors_iterator@@PBTreal_point3d@@MFF@Z
// @address 0x51f110 ?actor_nearby_actors_iterator_next@@YAPAUactor_datum@@PAUactor_nearby_actors_iterator@@@Z
// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z

// @address 0x537908 ?actor_combat_check_collateral_damage@@YA_NJMMPBTreal_point3d@@PAF1@Z
bool actor_combat_check_collateral_damage(long actor_index, float enemy_radius, float collateral_damage_radius, const real_point3d *target_point, short *enemy_count_reference, short *enemy_player_count_reference)
{
 float search_radius;
 actor_datum *actor;
 float radius_squared;
 float distance_squared;
 short nearby_team;
 short actor_team;
 long swarm_index;
 long object_index;
 short player_actor_team;
 object_datum *object;
 long object_team;
 float object_distance_squared;
 actor_datum *nearby_actor;
 bool result;
 player_datum *player;
 short actor_count;
 short player_count;
 c_data_iterator<player_datum> scan;
 actor_nearby_actors_iterator nearby;
 real_vector3d vector;
 actor = datum_get<actor_datum>(actor_data, actor_index);
 if(enemy_radius > collateral_damage_radius) search_radius = enemy_radius; else search_radius = collateral_damage_radius;
 radius_squared = enemy_radius * enemy_radius;
 distance_squared = collateral_damage_radius * collateral_damage_radius;
 result = true;
 actor_count = 0;
 player_count = 0;
 actor_nearby_actors_iterator_new((actor_nearby_actors_iterator *)&nearby, target_point, search_radius, actor->team_index, _actor_nearby_actors_all);
 nearby_actor = (actor_datum *)actor_nearby_actors_iterator_next((actor_nearby_actors_iterator *)&nearby);
 while (nearby_actor != 0) {
  nearby_team = nearby_actor->team_index;
  actor_team = actor->team_index;
  if (actor_team != nearby_team && game_team_is_enemy((e_game_team)actor_team, (e_game_team)nearby_team)) {
   if (!(nearby.actor_distance_squared >= radius_squared)) {
    swarm_index = nearby_actor->swarm_index;
    if (swarm_index != -1)
     actor_count = (short)(datum_get<swarm_datum>(g_swarm_data, swarm_index)->member_count + actor_count);
    else
     actor_count = (short)(actor_count + 1);
   }
  } else if (nearby.actor_distance_squared < distance_squared) {
   result = false;
   break;
  }
  nearby_actor = (actor_datum *)actor_nearby_actors_iterator_next(&nearby);
 }
 if (result) {
  scan.m_iterator.absolute_index = -1;
  scan.m_iterator.index = -1;
  scan.m_iterator.data = player_data;
  player = (player_datum *)data_iterator_next(&scan.m_iterator);
  scan.m_datum = player;
  while (player != 0) {
   object_index = player->unit_index;
   if (object_index != -1) {
    player_actor_team = actor->team_index;
    object = datum_get<s_object_header>(object_header_data, object_index)->datum;
    object_team = ((unit_datum *)object)->unit.team_index;
    vector_from_points3d(target_point, &object->bounding_sphere_center, &vector);
    object_distance_squared = magnitude_squared3d(&vector);
    if (actor->team_index != object_team && game_team_is_enemy((e_game_team)player_actor_team, (e_game_team)object_team)) {
     if (!(object_distance_squared >= radius_squared)) {
      actor_count = (short)(actor_count + 1);
      player_count = (short)(player_count + 1);
     }
    } else if (object_distance_squared < distance_squared) {
     result = false;
     break;
    }
   }
   player = (player_datum *)data_iterator_next(&scan.m_iterator);
   scan.m_datum = player;
  }
 }
 if (enemy_count_reference) *enemy_count_reference = actor_count;
 if (enemy_player_count_reference) *enemy_player_count_reference = player_count;
 return result;
}

// @address 0x12ba40 ?target_get_prop_class@@YAFPAUactor_datum@@@Z


// @address 0x535f90 ?actor_combat_enable_special_fire_situation@@YA_NJF@Z
bool actor_combat_enable_special_fire_situation(long actor_index, short special_fire_situation)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool result = false;
 switch (special_fire_situation) {
 case _actor_special_fire_situation_enemy_visible: result = actor->current_fire_target_type == _actor_fire_target_prop && target_get_prop_class(actor) >= _prop_class_visible_enemy; break;
 case _actor_special_fire_situation_enemy_out_of_sight:
 result = actor->current_fire_target_type == _actor_fire_target_none && target_get_prop_class(actor) >= _prop_class_uninspected_orphan &&
     game_ticks_to_seconds((float)actor->since_any_target_visible_timer) >= 2.5f;
 break;
 case _actor_special_fire_situation_strafing: result = actor->current_fire_target_type == _actor_fire_target_prop && target_get_prop_class(actor) >= _prop_class_visible_enemy && actor->gunner; break;
 }
 return result;
}

// @address 0xbf7d0 ?prop_state_get@@YAPAUprop_state@@PBUprop_ref_datum@@@Z


// @address 0x5360a0 ?actor_combat_allow_special_fire_situation@@YA_NJF@Z
static __forceinline prop_datum *actor_combat_prop_get(long prop_index)
{
 return &((prop_datum *)prop_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(prop_index)];
}

bool actor_combat_allow_special_fire_situation(long actor_index, short special_fire_situation)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool result = true;
 if (!actor->use_secondary_trigger && special_fire_situation == _actor_special_fire_situation_strafing)
 {
  if (actor->current_fire_target_type_unsigned == _actor_fire_target_prop)
  {
   prop_ref_datum *prop_ref = actor_combat_prop_ref_get(actor->current_fire_target_prop_index);
   prop_state *state = prop_state_get((const prop_ref_datum *)prop_ref);
   if (state->vehicle_index != -1)
    result = true;
   else if (datum_get<prop_datum>(prop_data, prop_ref->prop_index)->player)
    result = false;
   else
   {
    short count = 0;
    actor_combat_check_collateral_damage(actor_index, 6.0f, 0.0f, &state->body_position, &count, 0);
    result = count >= 3;
   }
  }
  else
   result = false;
 }
 return result;
}

static __forceinline bool actor_combat_uninspected_orphan(prop_ref_datum *ref)
{
 bool result;
 if (ref->status >= _prop_status_orphan && ref->tracking_index != -1)
 {
  tracking_datum *orphan = datum_get<tracking_datum>(TLS_PROP_DATA, ref->tracking_index);
  if (orphan)
  {
   short *flags = &orphan->view.flags;
   if (flags)
    result = ((unsigned long)~*flags >> _actor_view_orphan_inspected_bit) & 1;
   else
    result = false;
  }
  else
   result = false;
 }
 else
  result = false;
 return result;
}

// @address 0x537758 ?actor_combat_find_grenade_target@@YA_NJPBTreal_point3d@@JPAJ@Z
bool actor_combat_find_grenade_target(long actor_index, const real_point3d *grenade_target, long grenade_target_prop_index, long *grenade_ignore_object_index)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool result = false;
 character_grenade_properties *properties = actor_grenade_properties_get(actor_index);
 if (properties)
 {
  float distance = distance3d(&actor->position.body_position, grenade_target);
  if (((long)actor->flags & FLAG(_actor_control_grenade_scripted_bit)) || (distance > properties->grenade_range_lower_bound && distance < properties->grenade_range_upper_bound))
  {
   if (grenade_target_prop_index != -1)
   {
    prop_ref_datum *ref = actor_combat_prop_ref_get(grenade_target_prop_index);
    prop_state *state = prop_state_get((const prop_ref_datum *)ref);
    if (((long)actor->flags & FLAG(_actor_control_grenade_scripted_bit)) ||
     (datum_get<prop_datum>(prop_data, ref->prop_index)->enemy && !state->dead &&
      ((ref->status >= _prop_status_acknowledged && ref->status <= _prop_status_becoming_orphaned) || actor_combat_uninspected_orphan(ref))))
    {
     *grenade_ignore_object_index = state->vehicle_index;
     result = true;
    }
   }
   else
    result = true;
  }
 }
 return result;
}

// @address 0x536dd8 ?actor_start_pause@@YAXJPAUcharacter_weapon_properties@@PAUcharacter_firing_pattern@@@Z
void actor_start_pause(long actor_index, character_weapon_properties *weapon_properties, character_firing_pattern *firing_pattern)
{
 float leading = firing_pattern->burst_separation_lower_bound;
 float leading_variance = firing_pattern->burst_separation_upper_bound;
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 unsigned long *seed = TLS_RANDOM_SEED;
 random_seed_next(seed);
 float unit = (float)(*seed >> 16) * 1.5259022e-05f;
 float pause = unit * (leading_variance - leading) + leading;
 pause *= ::game_difficulty_get_team_value(_game_difficulty_burst_separation_delay_scale, (e_game_team)actor->team_index);
 actor->fire_state_timer = (short)ai_seconds_to_ticks_round(pause);
}

static __forceinline float actor_combat_game_difficulty_value_get(short value_type)
{
 short difficulty = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_difficulty : _campaign_difficulty_level_normal;
 return game_difficulty_get_value_by_difficulty(value_type, difficulty);
}

// @address 0x536ed8 ?actor_start_first_burst_delay@@YA_NJPAUcharacter_weapon_properties@@PAUcharacter_firing_pattern@@@Z
bool actor_start_first_burst_delay(long actor_index, character_weapon_properties *weapon_properties, character_firing_pattern *firing_pattern)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool ready = actor->override_firing_restrictions;
 if (actor->current_fire_target_type_unsigned == _actor_fire_target_prop)
 {
  prop_ref_datum *ref = actor_combat_prop_ref_get(actor->current_fire_target_prop_index);
  if (ref->status >= _prop_status_orphan)
   ready = true;
 }
 if (ready || !weapon_properties)
  actor->fire_state_timer = 0;
 else
 {
  // match: 0x536ed8: pointer __restrict qualifier prevents alias reload
  character_weapon_properties *__restrict weapon = (character_weapon_properties *)weapon_properties;
  float lower = weapon->first_burst_delay_lower_bound;
  float upper = weapon->first_burst_delay_upper_bound;
  unsigned long *seed = TLS_RANDOM_SEED;
  random_seed_next(seed);
  float fraction = (float)(*seed >> 16) * 1.5259022e-05f;
  float delay = lower + (upper - lower) * fraction;
  delay *= actor_combat_game_difficulty_value_get(_game_difficulty_new_target_delay_scale);
  actor->fire_state_timer = (short)ai_seconds_to_ticks_round(delay);
 }
 return !ready;
}


static __forceinline long actor_combat_grenade_projectile_definition_index(short grenade_type)
{
 s_game_globals *globals = (s_game_globals *)global_game_globals;
 s_game_globals_grenade *definition = globals->grenades.count() ? &((s_game_globals_grenade *)globals->grenades.address)[grenade_type] : 0;
 long result = -1;
 if (definition && definition->projectile.index != -1)
  result = definition->projectile.index;
 return result;
}

static __forceinline float actor_combat_projectile_get_ballistic_acceleration(long definition_index)
{
 projectile_definition *definition =
     (projectile_definition *)tag_get(NONE, definition_index);
 return -(definition->air_gravity_scale * global_gravity_get());
}


// @address 0x537270 ?actor_combat_build_grenade_trajectory@@YA_NFPBTreal_point3d@@MM0PAM_NPATreal_vector3d@@1131@Z
bool actor_combat_build_grenade_trajectory(short grenade_type, const real_point3d *grenade_origin, float velocity_ideal, float velocity_max,
 // match: 0x537270: pointer __restrict qualifier prevents alias reload
 const real_point3d *desired_impact_point, float *optional_ballistic_fraction_min, bool lob, real_vector3d *__restrict aim_vector, float *aim_speed,
 // match: 0x537270: pointer __restrict qualifier prevents alias reload
 float *arc_time, real_vector3d *__restrict arc_initial_velocity, float *arc_acceleration)
{
 bool result = false;
 long definition_index = actor_combat_grenade_projectile_definition_index(grenade_type);
 if (definition_index != -1)
 {
  bool linear = false;
  float minimum_speed;
  if (projectile_aim(definition_index, grenade_origin, desired_impact_point, &velocity_max, &minimum_speed, 0, 0, 0, aim_vector, aim_speed, arc_time, 0, &linear) != 0)
   result = true;
  if (result == 0 && minimum_speed > 0.0f && minimum_speed < velocity_max)
  {
   minimum_speed = minimum_speed + 0.01f;
   if (projectile_aim(definition_index, grenade_origin, desired_impact_point, &minimum_speed, 0, 0, 0, 0, aim_vector, aim_speed, arc_time, 0, &linear) != 0)
    result = true;
  }
  if (result != 0)
  {
   if (arc_initial_velocity)
    scale_vector3d(aim_vector, *aim_speed, arc_initial_velocity);
   if (arc_acceleration)
    *arc_acceleration = linear ? 0.0f : actor_combat_projectile_get_ballistic_acceleration(definition_index);
  }
 }
 return result;
}


static __forceinline bool actor_combat_game_skull_is_active_primary(long skull)
{
 unsigned long skulls = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_active_primary_skulls : 0;
 return (skulls & (1 << skull)) != 0;
}



// @address 0x537b58 ?actor_combat_plan_grenade_trajectory@@YA_NJFPBVc_ai_point3d@@JJF@Z
bool actor_combat_plan_grenade_trajectory(long actor_index, short trajectory_type, const c_ai_point3d *grenade_target, long grenade_target_prop_index, long grenade_ignore_object_index, short flags)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 character_grenade_properties *properties = actor_grenade_properties_get(actor_index);
 bool result = false;
 real_point3d target;
 ai_point_get_position(grenade_target, &target);
 if (properties)
 {
  real_point3d origin = actor->position.head_position;
  float velocity_scale = actor_combat_game_skull_is_active_primary(_campaign_skull_primary_catch) ? 2.0f : 1.0f;
  real_vector3d velocity;
  float time;
  float ballistic_speed;
  real_vector3d ballistic_velocity;
  float gravity;
  if (actor_combat_build_grenade_trajectory(properties->grenade_type, &origin, properties->grenade_ideal_velocity * velocity_scale,
   properties->grenade_maximum_velocity * velocity_scale, &target, 0, false, &velocity, &time, &ballistic_speed, &ballistic_velocity, &gravity))
  {
   if ((flags & FLAG(_plan_grenade_scripted_bit)) ||
       ai_test_ballistic_line_of_fire(
           actor_index, &origin, ballistic_speed, &ballistic_velocity, gravity, grenade_ignore_object_index, actor->root_vehicle_index != -1))
   {
    actor->grenade_request_ticks = (short)game_seconds_integer_to_ticks(1);
    actor->grenade_current_target = *grenade_target;
    actor->grenade_current_prop_index = grenade_target_prop_index;
    actor->grenade_current_ignore_object_index = grenade_ignore_object_index;
    actor->grenade_current_aim_vector = velocity;
    actor->grenade_current_aim_speed = time;
    if (flags & FLAG(_plan_grenade_aim_at_prop_bit))
     actor->flags |= FLAG(_actor_control_grenade_aim_at_prop_bit);
    else
     actor->flags &= ~FLAG(_actor_control_grenade_aim_at_prop_bit);
    if (flags & FLAG(_plan_grenade_scripted_bit))
     actor->flags |= FLAG(_actor_control_grenade_scripted_bit);
    else
     actor->flags &= ~FLAG(_actor_control_grenade_scripted_bit);
    result = true;
   }
  }
 }
 return result;
}


// @address 0x536540 ?actor_combat_find_nearby_target@@YAXPATreal_point3d@@M@Z
void actor_combat_find_nearby_target(real_point3d *target_point, float miss_distance)
{
    real_point3d origin;
    point_from_line3d(target_point, global_up3d, 1.5f, &origin);
    real_vector3d direction;
    unsigned long *seed = TLS_RANDOM_SEED;
    random_seed_next(seed);
    float unit = (float)(*seed >> 16) * 1.5259022e-05f;
    vector3d_from_angle(&direction, unit * 6.28318530717958647692f - 3.14159265358979323846f);
    real_point3d target;
    point_from_line3d(&origin, &direction, miss_distance, &target);
    collision_result result;
    if ((unsigned char)collision_test_line(k_perception_early_out_collision_flags, target_point, &origin, -1, -1, (collision_result *)&result))
        origin = *target_point;
    if ((unsigned char)collision_test_line(k_perception_collision_flags, &origin, &target, -1, -1, (collision_result *)&result)) {
        float hit_distance = result.fraction * miss_distance - 0.1f;
        if (hit_distance < 0.0f)
            hit_distance = 0.0f;
        point_from_line3d(&origin, &direction, hit_distance, &target);
    }
    *target_point = target;
}

static __forceinline real_point3d *actor_combat_prop_get_position(long prop_index, real_point3d *position)
{
    *position = ((prop_state *)prop_state_get_by_index(prop_index))->body_position;
    return position;
}

static __forceinline float actor_combat_dot_vec(const real_vector3d *a,const real_vector3d *b){return a->i*b->i+a->j*b->j+a->k*b->k;}
// @address 0x537f68 actor_aim_equipment
extern "C" bool actor_aim_equipment(long actor_index, long equipment_index, real_vector3d *velocity)
{
    bool result = false;
    if (equipment_index != -1) {
        s_object_header *header = datum_get<s_object_header>(object_header_data, equipment_index);
        if (((1 << header->object_type) & _object_mask_equipment) != 0) {
            actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
            bool valid = false;
            real_point3d target_point;
            if (((long)actor->flags & (1 << _actor_control_equipment_target_valid_bit)) != 0) {
                ai_point_get_position(&actor->equipment_target, &target_point);
                valid = true;
            } else if (actor->combat_target_prop_index != -1) {
                const equipment_definition *definition = (const equipment_definition *)tag_get(NONE, header->datum->definition_index);
                if ((definition->ai_flags & FLAG(_equipment_dangerous_to_ai_bit)) != 0) {
                    actor_combat_prop_get_position(actor->combat_target_prop_index, &target_point);
                    valid = true;
                }
            }
            bool have_target = valid;
            if (have_target) {
                {
                    real_vector3d check_storage;
                    real_vector3d &check = check_storage;
                    check.i = target_point.x - actor->position.body_position.x;
                    check.k = 0.0f;
                    check.j = target_point.y - actor->position.body_position.y;
                    if (normalize3d(&check) > 0.0f
                        && actor_combat_dot_vec(&actor->facing_vector, &check) > 0.5f)
                    {
                        real_vector3d direction_storage;
                        real_vector3d &direction = direction_storage;
                        real_point3d aim_position;
                        float time;
                        float result_speed;
                        float result_time;
                        unit_get_aim_position(actor->unit_index, &aim_position);
                        projectile_aim_ballistic(7.0f, 1.0f, &aim_position, &target_point, &time, 0, 0, false, &direction,
                        &result_speed, &result_time, 0, 0, 0);
                        if (time < 7.0f) {
                            float adjusted_time = time + 0.02f;
                            if (projectile_aim_ballistic(
                                    adjusted_time, 1.0f, &aim_position, &target_point, 0, 0, 0, false, &direction, &result_speed, &result_time, 0, 0, 0))
                            {
                                velocity->i = direction.i * adjusted_time;
                                velocity->j = direction.j * adjusted_time;
                                velocity->k = direction.k * adjusted_time;
                                actor->flags &= ~(1 << _actor_control_equipment_target_valid_bit);
                                result = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

#define ACTOR_COMBAT_SET_BIT(flags, bit, value) ((value) ? ((flags) |= FLAG(bit)) : ((flags) &= ~FLAG(bit)))

static __forceinline object_datum *actor_combat_weapon_object_get(long object_index)
{
    object_datum *object = datum_get<s_object_header>(object_header_data, object_index)->datum;
    return object;
}





static __forceinline unsigned long *combat_random_seed_address(void)
{
    return TLS_RANDOM_SEED;
}

static __forceinline unsigned long actor_combat_random_boolean(unsigned long *seed)
{
    unsigned long next = random_seed_next(seed);
    return next & 0x80000000;
}

static __forceinline unsigned long actor_combat_random(unsigned long *seed)
{
    random_seed_next(seed);
    return *seed >> 16;
}


static __forceinline float combat_real_random_range(unsigned long *seed, float lower, float upper)
{
    return lower + (upper - lower) * ((float)actor_combat_random(seed) * 1.5259022e-05f);
}

static __forceinline long actor_combat_real_to_long_round(float value)
{
    return (long)(value + 0.5f);
}

static __forceinline long actor_combat_burst_seconds_to_ticks_round(float seconds)
{
    return actor_combat_real_to_long_round((float)TLS_GAME_TIME_GLOBALS->tick_rate * seconds);
}

static __forceinline float actor_combat_tangent(float angle)
{
    return (float)tan((double)angle);
}



static __forceinline float actor_combat_sine(float angle)
{
    return (float)sin((double)angle);
}


// @address 0x536710 ?actor_start_burst@@YAXJJPAUcharacter_weapon_properties@@PAUcharacter_firing_pattern@@@Z
// match: 0x536710: pointer __restrict qualifier prevents alias reload
void actor_start_burst(long actor_index, long weapon_object_index, character_weapon_properties *__restrict weapon_properties,
    // match: 0x536710: pointer __restrict qualifier prevents alias reload
    character_firing_pattern *__restrict firing_pattern)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    object_datum *weapon_object = 0;
    const weapon_definition *weapon_definition = 0;
    bool find_nearby_target = false;
    if (weapon_object_index != -1) {
        weapon_object = actor_combat_weapon_object_get(weapon_object_index);
        weapon_definition = weapon_definition_get(weapon_object->definition_index);
    }
    if (TEST_BIT(actor->flags, _actor_control_next_burst_secondary_bit)) {
        if (!actor_combat_allow_special_fire_situation(actor_index, weapon_properties->special_fire_situation)) {
            ACTOR_COMBAT_SET_BIT(actor->flags, _actor_control_next_burst_secondary_bit, false);
        } else if (weapon_definition && weapon_definition->barrel_count <= 1) {
            ACTOR_COMBAT_SET_BIT(actor->flags, _actor_control_next_burst_secondary_bit, false);
        }
    }
    ACTOR_COMBAT_SET_BIT(actor->flags, _actor_control_fire_burst_secondary_bit, TEST_BIT(actor->flags, _actor_control_next_burst_secondary_bit));
    ACTOR_COMBAT_SET_BIT(actor->flags, _actor_control_next_burst_secondary_bit, false);
    float burst_time = combat_real_random_range(combat_random_seed_address(), firing_pattern->burst_duration_lower_bound, firing_pattern->burst_duration_upper_bound);
    actor->fire_state_timer = (short)actor_combat_burst_seconds_to_ticks_round(burst_time);
    actor->last_burst_start_time = game_time_get();
    ACTOR_COMBAT_SET_BIT(actor->flags, _actor_control_moved_since_last_burst_bit, TEST_BIT(actor->flags, _actor_control_moving_bit));
    actor->burst_error = firing_pattern->projectile_error_angle;
    actor->burst_damage_modifier = 0.0f;
    if (firing_pattern->weapon_damage_modifier > 0.0f)
        actor->burst_damage_modifier = firing_pattern->weapon_damage_modifier;
    if (TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit) || TEST_BIT(actor->flags, _actor_control_overcharging_weapon_bit)) {
        if (weapon_properties->special_damage_modifier > 0.0f)
            actor->burst_damage_modifier *= weapon_properties->special_damage_modifier;
        actor->burst_error += weapon_properties->special_projectile_error;
    }
    float nearby_target_distance = weapon_properties->weapon_bombardment_range;
    if (nearby_target_distance > 0.0f && actor->current_fire_target_type_unsigned == _actor_fire_target_prop) {
        prop_ref_datum *prop_ref = actor_combat_prop_ref_get(actor->current_fire_target_prop_index);
        find_nearby_target = prop_ref->status < _prop_status_acknowledged || prop_ref->line_of_sight == _ai_line_of_sight_clear;
    }
    real_point3d target_point;
    ai_point_get_position(&actor->current_fire_target_position, &target_point);
    if (find_nearby_target)
        actor_combat_find_nearby_target(&target_point, nearby_target_distance);
    real_vector3d vector_to_target;
    vector_from_points3d(&actor->position.head_position, &target_point, &vector_to_target);
    real_vector3d up;
    set_real_vector3d(&up, 0.0f, 0.0f, 1.0f);
    real_vector3d perpendicular;
    cross_product3d(&vector_to_target, &up, &perpendicular);
    normalize3d(&perpendicular);
    float distance = magnitude3d(&vector_to_target);
    actor->burst_distance = distance;
    if (actor_combat_random_boolean(combat_random_seed_address()))
        negate_vector3d(&perpendicular, &perpendicular);
    float max_offset_angle = firing_pattern->burst_origin_angle;
    float max_return_angle = firing_pattern->burst_return_angle;
    float offset_radius = firing_pattern->burst_origin_radius;
    float min_return_radius = firing_pattern->burst_return_length_lower_bound;
    float max_return_radius = firing_pattern->burst_return_length_upper_bound;
    float tracking = firing_pattern->burst_maximum_angular_velocity;
    float offset_angle = combat_real_random_range(combat_random_seed_address(), -max_offset_angle, max_offset_angle);
    float return_angle = offset_angle + combat_real_random_range(combat_random_seed_address(), -max_return_angle, max_return_angle);
    float return_radius = combat_real_random_range(combat_random_seed_address(), min_return_radius, max_return_radius);
    if (offset_radius > 0.0f && distance > 0.0f) {
        float angle = arctangent(offset_radius, distance);
        if (angle > firing_pattern->burst_maximum_error_angle)
            offset_radius = distance * actor_combat_tangent(firing_pattern->burst_maximum_error_angle);
    }
    if (return_radius > 0.0f && distance > 0.0f) {
        float angle = arctangent(return_radius, distance);
        if (angle > 2.0f * firing_pattern->burst_maximum_error_angle)
            return_radius = distance * actor_combat_tangent(2.0f * firing_pattern->burst_maximum_error_angle);
    }
    if (actor->fire_state_timer > 0 && tracking > 0.0f) {
        float max_track_angle = tracking * game_ticks_to_seconds((float)actor->fire_state_timer);
        max_track_angle = (max_track_angle > 0.7853982f) ? 0.7853982f : max_track_angle;
        float max_track_radius = actor->current_fire_target_range * actor_combat_tangent(max_track_angle);
        if (offset_radius > max_track_radius) {
            float scale;
            if (offset_radius < max_track_radius * 1.5f) {
                scale = offset_radius / max_track_radius;
                actor->fire_state_timer = (short)actor_combat_real_to_long_round(scale * (float)actor->fire_state_timer);
            } else {
                scale = 1.5f;
                actor->fire_state_timer = (short)actor_combat_real_to_long_round(scale * (float)actor->fire_state_timer);
                max_track_radius *= scale;
                return_radius *= max_track_radius / offset_radius;
                offset_radius = max_track_radius;
            }
        }
    }
    float cos_offset = cosine_double(offset_angle);
    float sin_offset = actor_combat_sine(offset_angle);
    float cos_return = cosine_double(return_angle);
    float sin_return = actor_combat_sine(return_angle);
    real_vector3d burst_offset;
    burst_offset.i = offset_radius * (perpendicular.i * cos_offset + up.i * sin_offset);
    burst_offset.j = offset_radius * (perpendicular.j * cos_offset + up.j * sin_offset);
    burst_offset.k = offset_radius * (perpendicular.k * cos_offset + up.k * sin_offset);
    real_vector3d burst_return;
    burst_return.i = -return_radius * (perpendicular.i * cos_return + up.i * sin_return);
    burst_return.j = -return_radius * (perpendicular.j * cos_return + up.j * sin_return);
    burst_return.k = -return_radius * (perpendicular.k * cos_return + up.k * sin_return);
    if (actor->fire_state_timer > 0)
        scale_vector3d(&burst_return, 1.0f / (float)actor->fire_state_timer, &burst_return);
    actor->burst_initial_position = actor->current_fire_target_position;
    actor->burst_relative_position = burst_offset;
    actor->burst_adjustment = burst_return;
    point_from_line3d(&target_point, &actor->burst_relative_position, 1.0f, &actor->burst_target);
}

static __forceinline object_header_datum *actor_combat_weapon_header(long index)
{
    return datum_get<s_object_header>(object_header_data, index);
}
// @address 0x536438 ?actor_get_weapon_vector@@YAXJPATreal_vector3d@@@Z
void actor_get_weapon_vector(long actor_index, real_vector3d *weapon_vector)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool found = false;
 long unit_index = actor->unit_index;
 if (actor->gunner && actor->gunning_unit_index != -1)
 {
  unit_index = actor->gunning_unit_index;
  object_header_datum *header = actor_combat_weapon_header(actor->gunning_unit_index);
  if (header->object_type == _object_type_vehicle)
  {
   vehicle_definition *definition =
       (vehicle_definition *)tag_get(NONE, header->datum->definition_index);
   if (definition->definition_flags.test(_vehicle_ai_weapon_cannot_rotate_bit))
   {
    object_get_orientation(actor->gunning_unit_index, weapon_vector, 0);
    found = true;
   }
  }
 }
 if (!found)
 {
  *weapon_vector = ((unit_datum *)object_get(unit_index))->unit.aiming_vector;
  unit_clip_vector_to_aiming_screen_bounds(unit_index, weapon_vector, false);
 }
}

// @address 0x5361d0 ?actor_aim_projectile@@YA_NJPBTreal_point3d@@PATreal_vector3d@@PAM2PAJ@Z
bool actor_aim_projectile(long actor_index, const real_point3d *origin, real_vector3d *vector, float *desired_velocity, float *error_reference, long *aim_unit_index_ref)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 long target_object = -1;
 bool result = false;
 if (actor->fire_state == _actor_fire_state_wild)
 {
  result = true;
 }
 else if (actor->fire_state == _actor_fire_state_bursting)
 {
  character_weapon_properties *weapon_properties = actor_weapon_properties_get(actor_index);
  bool aim_locked = weapon_properties && TEST_BIT(((character_weapon_properties *)weapon_properties)->flags, _weapon_properties_fixed_aiming_vector);
  result = true;
  if (actor->current_fire_target_type_unsigned == _actor_fire_target_prop && actor->current_fire_target_prop_index != -1)
  {
   prop_ref_datum *prop_ref = actor_combat_prop_ref_get(actor->current_fire_target_prop_index);
   if (prop_ref->status >= _prop_status_acknowledged)
    target_object = prop_ref->object_index;
  }
  if (!aim_locked)
  {
   if (TEST_BIT(actor->flags, _actor_control_burst_aim_by_vector_bit))
   {
    *vector = actor->burst_aim_vector;
    if (desired_velocity)
     *desired_velocity = actor->burst_aim_by_vector_velocity;
   }
   else
   {
    vector_from_points3d(origin, &actor->burst_target, vector);
    normalize3d(vector);
   }
   real_vector3d weapon_vector;
   actor_get_weapon_vector(actor_index, &weapon_vector);
   if (dot_product3d(vector, &weapon_vector) < 0.8660254f)
   {
    bool rotate = true;
    real_vector3d axis;
    cross_product3d(&weapon_vector, vector, &axis);
    if (normalize3d(&axis) == 0.0f)
    {
     perpendicular3d(&weapon_vector, &axis);
     if (normalize3d(&axis) == 0.0f)
      rotate = false;
    }
    *vector = weapon_vector;
    if (rotate)
     rotate_vector_about_axis(vector, &axis, 0.5f, 0.8660254f);
   }
  }
  *error_reference = actor->burst_error;
 }
 if (aim_unit_index_ref)
  *aim_unit_index_ref = target_object;
 return result;
}


// @address 0x537058 ?actor_combat_reaim_grenade@@YA_NJPBTreal_point3d@@@Z
bool actor_combat_reaim_grenade(long actor_index, const real_point3d *grenade_origin)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 character_grenade_properties *properties = actor_grenade_properties_get(actor_index);
 bool result = false;
 if (properties)
 {
  long definition_index = actor_combat_grenade_projectile_definition_index(properties->grenade_type);
  real_vector3d aim_vector;
  float time;
  float ballistic_speed;
  bool linear;
  real_point3d target;
  ai_point_get_position(&actor->grenade_current_target, &target);
  if (projectile_aim(definition_index, grenade_origin, &target, 0, 0, 0, &actor->grenade_current_aim_speed, false,
   &aim_vector, &time, &ballistic_speed, 0, &linear))
  {
   real_vector2d horizontal = aim_vector.xy;
   if (normalize2d(&horizontal) > 0.0f &&
    dot_product2d(&horizontal, &actor->facing_vector.xy) > 0.8660254f)
   {
    real_vector3d velocity;
    scale_vector3d(&aim_vector, time, &velocity);
    float gravity = linear ? 0.0f : actor_combat_projectile_get_ballistic_acceleration(definition_index);
    if (ai_test_ballistic_line_of_fire(actor_index, grenade_origin, ballistic_speed, &velocity, gravity,
     actor->grenade_current_ignore_object_index, actor->root_vehicle_index != -1))
    {
     actor->grenade_current_aim_speed = time;
     actor->grenade_current_aim_vector = aim_vector;
     result = true;
    }
   }
  }
 }
 return result;
}

static bool actor_combat_update_grenade_target(long actor_index, const c_ai_point3d *target_point)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 character_grenade_properties *properties = actor_grenade_properties_get(actor_index);
 bool result = false;
 real_point3d position;
 ai_point_get_position(target_point, &position);
 if (properties && actor_combat_check_collateral_damage(actor_index, properties->enemy_radius, properties->collateral_damage_radius, &position, 0, 0))
 {
  actor->grenade_current_target = *target_point;
  result = true;
 }
 return result;
}

// @address 0x537468 ?actor_aim_grenade@@YAJJPBTreal_point3d@@PATreal_vector3d@@@Z
long actor_aim_grenade(long actor_index, const real_point3d *origin, real_vector3d *vector)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 long result = -1;
 long target_index = actor->grenade_current_prop_index;
 if (target_index != -1)
 {
  prop_ref_datum *prop_ref = actor_combat_prop_ref_get(target_index);
  if (prop_ref->status >= _prop_status_acknowledged)
   result = prop_ref->object_index;
  if (prop_ref->status > _prop_status_unacknowledged && TEST_BIT(actor->flags, _actor_control_grenade_aim_at_prop_bit))
  {
   prop_state *state = prop_state_get((const prop_ref_datum *)prop_ref);
   prop_find_pathfinding_location(actor_index, target_index);
   c_ai_point3d target_point = state->pathfinding_point;
   target_point.m_point.z += 0.2f;
   actor_combat_update_grenade_target(actor_index, &target_point);
  }
 }
 actor_combat_reaim_grenade(actor_index, origin);
 real_vector3d aim_vector = actor->grenade_current_aim_vector;
 if (actor->root_vehicle_index == -1)
 {
  real_vector2d flat_aim = aim_vector.xy;
  float length = normalize2d(&flat_aim);
  if (length > 0.0f)
  {
   if (dot_product2d(&actor->facing_vector.xy, &flat_aim) < 0.0f)
   {
    real_vector3d new_aim_vector = actor->facing_vector;
    bool clockwise = cross_product2d(&actor->facing_vector.xy, &flat_aim) > 0.0f;
    rotate_vector_about_axis(&new_aim_vector, global_up3d, (float)(clockwise ? 1 : -1) * 0.5f, 0.0f);
    if (normalize2d(&new_aim_vector.xy) > 0.0f)
    {
     new_aim_vector.i *= length;
     new_aim_vector.j *= length;
    }
    else
    {
     new_aim_vector.i = aim_vector.i;
     new_aim_vector.j = aim_vector.j;
    }
    new_aim_vector.k = aim_vector.k;
    aim_vector = new_aim_vector;
   }
  }
 }
 scale_vector3d(&aim_vector, actor->grenade_current_aim_speed, vector);
 return result;
}


// @address 0xb9328 ?vehicle_get_type@@YA?AW4e_vehicle_type@@J@Z
// @address 0xd0fb0 ?prop_find_pathfinding_location@@YAXJJ@Z
// @address 0xd1128 ?ai_reference_frame_inverse_transform_point@@YA_NFPBTreal_point3d@@PAT1@@Z
// @address 0xd12d0 ?scenario_structure_index_from_point@@YAFPBTreal_point3d@@@Z
// @address 0x10cdf8 ?internal_object_get_markers_by_string_id@@YAFJJPAUobject_marker@@F_N@Z

// @address 0xd0c00 actor_target_get_target_point
bool actor_target_get_target_point(long actor_index, long prop_ref_index, real_point3d *world_position_ref, c_ai_point3d *target_position_ref)
{
 prop_ref_datum *prop_ref = actor_combat_prop_ref_get(prop_ref_index);
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 bool result = false;
 short frame_index = -1;
 real_point3d aim_point;
 object_marker marker;
 prop_state *info;
 if (prop_ref->tracking_index != -1)
 {
  info = &datum_get<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index)->state;
 }
 else
 {
  info = &datum_get<prop_datum>(prop_data, prop_ref->prop_index)->state;
 }
 long target_object = prop_get_target_object_index(prop_ref->prop_index);
 object_datum *target;
 long object_type;
 {
  s_object_header *header = datum_get<s_object_header>(object_header_data, target_object);
  target = header->datum;
  object_type = header->object_type;
 }
 if (target_position_ref)
 {
  if (object_type == _object_type_giant)
   frame_index = -1;
  else
  {
   prop_find_pathfinding_location(actor_index, prop_ref_index);
   frame_index = info->pathfinding_point.location[0];
  }
 }
 character_weapon_properties *weapon_properties = actor_weapon_properties_get(actor_index);
 if ((((character_weapon_properties *)weapon_properties)->flags & 0x10) != 0)
 {
  long type_mask = 1 << object_type;
  bool valid = false;
  if ((type_mask & _object_mask_biped) != 0 && target->parent_object_index == -1)
   valid = true;
  else if ((type_mask & _object_mask_vehicle) != 0 && ((1 << vehicle_get_type(target_object)) & (FLAG(_vehicle_type_human_tank) |
      FLAG(_vehicle_type_human_jeep) | FLAG(_vehicle_type_alien_scout) | FLAG(_vehicle_type_chopper))) != 0)
  {
   void *definition = tag_get(NONE, target->definition_index);
   valid = ((vehicle_definition *)definition)->physics.vehicle_size <= 0;
  }
  if (valid)
  {
   do {
    if ((type_mask & _object_mask_mover) != 0)
    {
     bool blocked = false;
     object_datum *mover_object = datum_get<s_object_header>(object_header_data, target_object)->datum;
     long mover_type = *(long *)((char *)mover_object + ((unit_datum *)mover_object)->unit.motor_offset);
     if (mover_type == _motor_program_biped_climb || mover_type == _motor_program_biped_leap)
      blocked = true;
     if (blocked)
      break;
    }
    prop_find_pathfinding_location(actor_index, prop_ref_index);
    ai_point_get_position(&info->pathfinding_point, &aim_point);
    float blend = info->body_position.z - actor->position.body_position.z;
    float dx = info->center_of_mass.x - aim_point.x;
    float dy = info->center_of_mass.y - aim_point.y;
    float dz = info->center_of_mass.z - aim_point.z;
    blend = ((blend > 0.0f ? blend : 0.0f) < 1.0f) ? (blend > 0.0f ? blend : 0.0f) : 1.0f;
    aim_point.x = dx * blend + aim_point.x;
    aim_point.y = dy * blend + aim_point.y;
    result = true;
    aim_point.z = dz * blend + aim_point.z;
   } while (0);
  }
 }
 if (!result && prop_ref_index == actor->combat_target_prop_index)
 {
  if (((_rotl(actor->targeting_flags, 32 - _ai_target_region_chosen_this_tick_bit)) & 1) == 0)
  {
   actor_target_choose_target_marker(actor_index, target_object);
   actor->targeting_flags |= FLAG(_ai_target_region_chosen_this_tick_bit);
  }
  if (actor->targeting_marker != _string_id_empty_string && internal_object_get_markers_by_string_id(target_object, actor->targeting_marker, &marker, 1, false) != 0)
  {
   result = true;
   aim_point = marker.matrix.position;
  }
 }
 if (!result)
 {
  result = true;
  aim_point = info->center_of_mass;
 }
 if (result)
 {
  if (world_position_ref)
   *world_position_ref = aim_point;
  if (target_position_ref)
  {
   bool frame_result = false;
   if (ai_reference_frame_inverse_transform_point(frame_index, &aim_point, &target_position_ref->m_point))
   {
    target_position_ref->location[0] = frame_index;
    target_position_ref->location[1] = scenario_structure_index_from_point(&aim_point);
    frame_result = true;
   }
   return frame_result;
  }
 }
 return result;
}

static __forceinline void *actor_combat_tag_definition_get(long definition_index)
{
 void *definition = tag_get(NONE, definition_index);
 return definition;
}
// @address 0xcffd0 ?actor_target_choose_target_marker@@YA_NJJ@Z
bool actor_target_choose_target_marker(long actor_index, long object_index)
{
 bool result = false;
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 object_datum *object = object_get(object_index);
 const _object_definition *object_definition =
     (const _object_definition *)actor_combat_tag_definition_get(object->definition_index);
 character_weapon_properties *weapon = (character_weapon_properties *)actor_weapon_properties_get(actor_index);
 long chosen_marker = -1;
 float best_score = 0.0f;
 if (object->object_type != _object_type_biped)
 {
  real_point3d origin;
  object_get_origin(object_index, &origin);
  if (weapon)
  {
   if (distance_squared3d(&actor->position.body_position, &origin) < weapon->max_special_target_distance * weapon->max_special_target_distance)
   {
    if (object_definition->model.index != -1)
    {
     const s_model_definition *model = (const s_model_definition *)actor_combat_tag_definition_get(
         object_definition->model.index);
     if (model->targets.count > 0)
     {
      real_point3d gun_position;
      actor_get_gun_position(actor_index, true, &gun_position);
      for (short i = 0; i < model->targets.count; i++)
      {
       const s_model_target *target = &((const s_model_target *)model->targets.address)[i];
       long marker_name = target->marker_name;
       if (target->damage_section_index < 0
        || (target->damage_section_index < (int)((unsigned int)object->damage_section_bytes >> 3)
         && ((const object_region_information *)((const char *)object + object->damage_section_offset))[target->damage_section_index].region_state_properties != 255))
       {
        object_marker markers[1];
        if (internal_object_get_markers_by_string_id(object_index, marker_name, markers, 1, false) != 0)
        {
         real_vector3d direction;
         vector_from_points3d(&markers[0].matrix.position, &gun_position, &direction);
         if (normalize3d(&direction) != 0.0f)
         {
          float angle = angle_between_vectors3d(&markers[0].matrix.forward, &direction);
          if (angle < target->cone_angle)
          {
           float favor = 1.0f - angle * 0.31830987f;
           if (marker_name == actor->targeting_marker)
            favor += 0.3f;
           float score = (target->targeting_relevance + 1.0f) * favor;
           if (score > best_score)
           {
            best_score = score;
            chosen_marker = marker_name;
           }
          }
         }
        }
       }
      }
     }
    }
   }
  }
 }
 if (chosen_marker != -1)
 {
  actor->targeting_marker = chosen_marker;
  result = true;
 }
 else
 {
  actor->targeting_marker = result;
 }
 return result;
}


// @address 0xd0410 ?actor_weapon_aim@@YA_NJJFPBTreal_point3d@@0_NPATreal_vector3d@@PAM33PA_N@Z
bool actor_weapon_aim(long actor_index, long weapon_index, short barrel_index, const real_point3d *origin,
 const real_point3d *target_point, bool lob, real_vector3d *result_aim_vector, float *result_ticks, float *result_distance,
 float *result_velocity, bool *result_linear)
{
 actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
 object_datum *weapon = actor_combat_weapon_object_get(weapon_index);
 character_weapon_properties *properties = character_weapon_properties_get(actor->character_definition_index, weapon->definition_index);
 bool result = false;
 if (properties)
 {
  bool ballistic = false;
  float maximum_time_scale = 0.0f;
  const weapon_definition *definition = weapon_definition_get(weapon->definition_index);
  if (barrel_index >= 0 && barrel_index < definition->barrel_count)
  {
   long projectile_definition_index = definition->barrels[barrel_index].projectile_index;
   if (projectile_definition_index != -1)
   {
    const projectile_definition *projectile = (const projectile_definition *)tag_get(NONE, projectile_definition_index);
    if (((_rotl(projectile->targeting_flags, 32 - _projectile_aim_ballistic_bit) & 1) != 0) && projectile->air_gravity_scale > 0.0f
     && properties->ballistic_range_bounds.lower > 0.0f
     && properties->ballistic_range_bounds.upper > properties->ballistic_range_bounds.lower
     && properties->ballistic_fraction_bounds.lower > 0.0f
     && properties->ballistic_fraction_bounds.upper > 0.0f)
    {
     real_vector3d displacement;
     vector_from_points3d(origin, target_point, &displacement);
     float distance = sqrtf(displacement.k * displacement.k + displacement.j * displacement.j + displacement.i * displacement.i);
     float minimum_fraction = 1.0f - MIN(properties->ballistic_fraction_bounds.upper, 1.0f);
     float maximum_fraction = 1.0f - MIN(properties->ballistic_fraction_bounds.lower, 1.0f);
     if (distance >= properties->ballistic_range_bounds.upper)
      maximum_time_scale = minimum_fraction;
     else if (distance <= properties->ballistic_range_bounds.lower)
      maximum_time_scale = maximum_fraction;
     else
      maximum_time_scale = (distance - properties->ballistic_range_bounds.lower) * (minimum_fraction - maximum_fraction)
       / (properties->ballistic_range_bounds.upper - properties->ballistic_range_bounds.lower) + maximum_fraction;
     ballistic = true;
    }
   }
   if (!ballistic && actor->root_vehicle_index == -1 && !actor_is_giant((actor_datum *)actor))
   {
    real_point3d aim_origin = actor->position.body_position;
    aim_origin.z = origin->z;
    return weapon_aim(weapon_index, barrel_index, &aim_origin, target_point, NULL, lob, result_aim_vector, NULL,
     result_distance, result_velocity, result_linear);
   }
   result = weapon_aim(weapon_index, barrel_index, origin, target_point,
    (ballistic && maximum_time_scale > 0.0f) ? &maximum_time_scale : NULL, lob, result_aim_vector, NULL,
    result_distance, result_velocity, result_linear);
  }
 }
 return result;
}



static __forceinline s_object_header *actor_combat_update_header_get(long object_index)
{
 return &((s_object_header *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index)];
}

static __forceinline unit_datum *actor_combat_update_object_get(long object_index)
{
 return (unit_datum *)actor_combat_update_header_get(object_index)->datum;
}

static __forceinline long actor_combat_update_ultimate_parent(long object_index)
{
 long result = -1;
 while (object_index != -1)
 {
  result = object_index;
  object_index = actor_combat_update_object_get(object_index)->object.parent_object_index;
 }
 return result;
}

// @rdata 0x820222ec
static const float k_actor_combat_update_one = 1.0f;
// @rdata 0x82029ca4
static const float k_actor_combat_update_sqrt_half = 0.70710677f;

static __forceinline bool actor_combat_update_flag_test(unsigned long flags, long bit)
{
 return (flags >> bit) & 1;
}

static __forceinline long actor_combat_update_seconds_to_ticks(float seconds)
{
 return (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * seconds + 0.5f);
}

static __forceinline const weapon_definition *actor_combat_update_weapon_definition_get(long actor_index)
{
 const weapon_definition *definition = 0;
 long weapon_index = actor_get_weapon(actor_index);
 if (weapon_index != -1)
  definition = weapon_definition_get(actor_combat_update_object_get(weapon_index)->object.definition_index);
 return definition;
}

static __forceinline short actor_combat_update_unit_get_grenade_count(long unit_index, short grenade_type)
{
 return grenade_type != -1 ? actor_combat_update_object_get(unit_index)->unit.grenade_counts[grenade_type] : 0;
}

static __forceinline void actor_combat_update_unit_select_grenade(long unit_index, short grenade_type)
{
 unit_datum *unit = actor_combat_update_object_get(unit_index);
 unit->unit.desired_grenade_index = (signed char)grenade_type;
 unit->unit.current_grenade_index = unit->unit.desired_grenade_index;
}

static __forceinline short actor_combat_update_unit_add_grenade(long unit_index, short grenade_type, short count)
{
 unit_datum *unit = actor_combat_update_object_get(unit_index);
 unit->unit.grenade_counts[grenade_type] += count;
 actor_combat_update_unit_select_grenade(unit_index, grenade_type);
 return unit->unit.grenade_counts[grenade_type];
}

static __forceinline long actor_combat_update_unit_inventory_get_weapon(long unit_index, short slot)
{
 unit_datum *unit = actor_combat_update_object_get(unit_index);
 long weapon_index = -1;
 if (slot != -1)
  weapon_index = unit->unit.weapon_object_indices[slot];
 return weapon_index;
}

static __forceinline long actor_combat_update_secondary_weapon_get(long actor_index)
{
 actor_datum *actor = actor_get_direct(actor_index);
 long weapon_index = -1;
 if (actor_get_direct(actor_index)->unit_index != -1)
 {
  unit_datum *unit = actor_combat_update_object_get(actor->unit_index);
  weapon_index = actor_combat_update_unit_inventory_get_weapon(actor->unit_index, unit->unit.secondary_weapon_index);
 }
 return weapon_index;
}

static __forceinline short actor_combat_update_difficulty(void)
{
 return game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_difficulty : _campaign_difficulty_level_normal;
}

// @address 0xcd168 ?actor_combat_update@@YAXJ@Z
void actor_combat_update(long actor_index)
{
 actor_datum *actor = actor_get_direct(actor_index);
 long weapon_index = actor_get_weapon(actor_index);
 long secondary_weapon_index = actor_combat_update_secondary_weapon_get(actor_index);
 character_weapon_properties *weapon_properties = 0;
 const weapon_definition *weapon_definition = 0;
 character_grenade_properties *grenade_properties = actor_grenade_properties_get(actor_index);
 character_engage_properties *engage_properties = character_definition_engage_multi_properties_get(actor_index);
 unit_datum *unit = 0;
 bool hold_burst_start = false;
 bool should_fire = false;
 bool seat_prevents_firing = false;
 bool target_changed = false;
 bool target_valid = false;
 float collateral_damage_radius = 0.0f;
 short firing_decision = -1;
 real_point3d gun_position;
 real_point3d target_position;

 if (actor->unit_index != -1)
  unit = actor_combat_update_object_get(actor->unit_index);
 actor->weapon_flags = 0;
 if (actor->flags & FLAG(_actor_control_moving_bit))
 {
  actor->blocked_projectiles_count = 0;
  actor->flags |= FLAG(_actor_control_moved_since_last_burst_bit);
 }
 if (weapon_index != -1)
 {
  weapon_datum *weapon = (weapon_datum *)actor_combat_update_object_get(weapon_index);
  weapon_definition = actor_combat_update_weapon_definition_get(actor_index);
  weapon_properties = character_weapon_properties_get(actor_get_direct(actor_index)->character_definition_index, weapon->definition_index);
  if (actor_combat_update_flag_test(weapon->flags, _weapon_overheated_bit))
   actor->weapon_flags = FLAG(_actor_weapon_overheated_bit);
 }
 actor_unit_control_lower_weapon(actor_index, actor_should_lower_weapon(actor_index));
 bool has_ranged_weapon = actor_has_ranged_weapon(actor_index);
 if (actor->fire_state_timer > 0)
  actor->fire_state_timer--;
 if (actor->burst_disable_timer > 0)
  actor->burst_disable_timer--;
 if (actor->trigger_delay_timer > 0)
  actor->trigger_delay_timer--;
 if (actor->special_fire_delay > 0)
  actor->special_fire_delay--;
 if ((short)actor->current_fire_target_type_unsigned > _actor_fire_target_none)
  actor->current_fire_target_timer++;
 if (actor->suppress_shooting_ticks > 0)
  actor->suppress_shooting_ticks--;

 if (unit && unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1)
 {
  unit_datum *vehicle = actor_combat_update_object_get(unit->object.parent_object_index);
  unit_definition *definition = (unit_definition *)tag_get(NONE, vehicle->object.definition_index);
  unsigned long *seat_flags = &((unit_seat *)definition->seats.address)[unit->unit.parent_seat_index].flags;
  if (actor_combat_update_flag_test(*seat_flags, _unit_seat_ai_firing_disabled))
  {
   seat_prevents_firing = true;
   actor->current_fire_target_type_unsigned = _actor_fire_target_none;
  }
  if (actor_combat_update_flag_test(*seat_flags, _unit_seat_ai_firing_disabled_at_full_acceleration) &&
   TEST_BIT(actor_combat_update_object_get(actor->unit_index)->unit.unit_flags_bytes[BIG_ENDIAN_VIEW_INDEX(0, 4)], _unit_controllable_bit))
  {
   actor->current_fire_target_type_unsigned = _actor_fire_target_none;
   seat_prevents_firing = true;
   actor_dialogue_event(actor_index, _dialogue_vehicle_slow_down, -1, NULL);
  }
 }

 if (!seat_prevents_firing && actor->fire_state != _actor_fire_state_bursting)
 {
  short new_type = _actor_fire_target_none;
  if (actor->shoot_at_target)
  {
   if (actor->fire_target_type == _actor_fire_target_manual_point)
   {
    new_type = _actor_fire_target_manual_point;
   }
   else
   {
    long prop_index = actor->fire_target_type == _actor_fire_target_prop ? actor->fire_target_prop_index : actor->combat_target_prop_index;
    if (prop_index != -1)
     new_type = _actor_fire_target_prop;
   }
  }
  if (new_type != (short)actor->current_fire_target_type_unsigned)
  {
   target_changed = true;
  }
  else if (new_type == _actor_fire_target_prop)
  {
   if (actor->fire_target_type == _actor_fire_target_prop)
    target_changed = actor->fire_target_prop_index != actor->current_fire_target_prop_index;
   else
    target_changed = actor->combat_target_prop_index != actor->current_fire_target_prop_index;
  }
  else if (new_type == _actor_fire_target_manual_point)
  {
   target_changed = ai_distance_squared3d(&actor->current_fire_target_manual_point, &actor->fire_target_point) > 0.25f;
  }
  if (target_changed)
   actor->current_fire_target_timer = 0;
  actor->current_fire_target_type_unsigned = new_type;
  if (new_type == _actor_fire_target_prop)
  {
   if (actor->fire_target_type == _actor_fire_target_prop)
    actor->current_fire_target_prop_index = actor->fire_target_prop_index;
   else
    actor->current_fire_target_prop_index = actor->combat_target_prop_index;
  }
  else if (new_type == _actor_fire_target_manual_point)
  {
   actor->current_fire_target_manual_point = actor->fire_target_point;
  }
 }

 actor->flags &= ~FLAG(_actor_control_aiming_at_fire_target_bit);
 actor_get_gun_position(actor_index, true, &gun_position);

 if (actor->grenade_request_ticks > 0)
 {
  bool thrown = false;
  if (behavior_try_to_throw_grenade(actor_index))
  {
   if (grenade_properties)
   {
    if (actor_combat_update_unit_get_grenade_count(actor->unit_index, grenade_properties->grenade_type) == 0)
     actor_combat_update_unit_add_grenade(actor->unit_index, grenade_properties->grenade_type, 1);
   }
   if (action_submit(actor->unit_index, _action_grenade))
   {
    actor_dialogue_event(actor_index, _dialogue_throwing_grenade, -1, NULL);
    actor->grenade_last_throw_time = game_time_get();
    should_fire = false;
    thrown = true;
    actor->grenade_request_ticks = 0;
   }
  }
  if (!thrown)
   actor->grenade_request_ticks--;
 }
 else
 {
  if (actor->suppress_shooting_ticks > 0 || !actor_has_ranged_weapon(actor_index))
   { should_fire = false; goto fire_decided; }
  long flags = actor->flags;
  if (flags & FLAG(_actor_control_weapon_lowered_bit))
   { should_fire = false; goto fire_decided; }
  long unit_index = actor->unit_index;
  if (!unit_animation_weapon_raised(unit_index))
   { should_fire = false; goto fire_decided; }
  if ((engage_properties && TEST_BIT((unsigned long)engage_properties->flags, _character_engage_crouch_shooting_disallowed_bit) && TEST_BIT(flags, _actor_control_crouching_bit)) ||
   (actor->root_vehicle_index != -1 && TEST_BIT(flags, _actor_control_crouching_bit)))
   { should_fire = false; goto fire_decided; }
  if (unit && unit->object.type == _object_type_biped)
  {
   bool stunned = false;
   unit_datum *biped = actor_combat_update_object_get(unit_index);
   if (biped->object.type == _object_type_biped)
    stunned = ((biped_datum *)biped)->biped.stun_ticks > 0;
   if (stunned)
    { should_fire = false; goto fire_decided; }
  }
  short fire_state = actor->fire_state;
  if (fire_state == _actor_fire_state_wild)
  {
   should_fire = true;
   goto fire_decided;
  }
  if (actor->suppress_combat)
  {
   if (actor->clump_index == -1 ||
    ((clump_datum *)clump_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->clump_index)].behavior_current_state != _group_state_postcombat)
    { should_fire = false; goto fire_decided; }
  }
  if (!weapon_properties)
   { should_fire = false; goto fire_decided; }
  character_weapon_properties *properties = (character_weapon_properties *)weapon_properties;
  if (unit)
  {
   if ((!actor->passenger && TEST_BIT(properties->flags, _weapon_properties_crouch_to_shoot) && unit->unit.crouch_amount < k_actor_combat_update_one) ||
    (actor_combat_update_header_get(unit_index)->object_type == _object_type_giant && giant_waiting_to_buckle_or_buckling(unit_index)))
    { should_fire = false; goto fire_decided; }
  }

  if (actor->use_secondary_trigger && weapon_definition->barrel_count > 1)
  {
   actor->flags = flags | FLAG(_actor_control_next_burst_secondary_bit);
  }
  else if (properties->special_fire_mode > _actor_special_fire_mode_none)
  {
   float chance = properties->special_fire_chance;
   bool special = true;
   if (fire_state == _actor_fire_state_bursting || actor->special_fire_delay > 0 || actor->special_fire_deny_attempts > 0)
    special = false;
   if (special)
   {
    game_difficulty_get_team_value(_game_difficulty_special_fire_delay_scale, (e_game_team)actor->team_index);
    switch (properties->special_fire_mode)
    {
    case _actor_special_fire_mode_overcharge:
     chance *= game_difficulty_get_team_value(_game_difficulty_overcharge_chance_scale, (e_game_team)actor->team_index);
     if (weapon_definition->barrel_count <= 0)
      special = false;
     break;
    case _actor_special_fire_mode_secondary:
     special = weapon_definition->barrel_count > 1;
     break;
    }
   }
   if (special)
    special = actor_combat_enable_special_fire_situation(actor_index, properties->special_fire_situation);
   if (special)
   {
    float time = combat_real_random_range(combat_random_seed_address(), 0.0f, 1.5f) + properties->special_fire_delay;
    float roll = (float)actor_combat_random(combat_random_seed_address()) * 1.5259022e-05f;
    actor->special_fire_delay = (short)actor_combat_update_seconds_to_ticks(time);
    special = roll < chance;
   }
   if (special)
    special = actor_combat_allow_special_fire_situation(actor_index, properties->special_fire_situation);
   if (special)
   {
    if ((unsigned short)properties->special_fire_situation == _actor_special_fire_situation_strafing)
     actor->special_fire_deny_attempts = properties->special_fire_situation;
    switch (properties->special_fire_mode)
    {
    case _actor_special_fire_mode_overcharge:
     actor->flags |= FLAG(_actor_control_overcharging_weapon_bit);
     break;
    case _actor_special_fire_mode_secondary:
     actor->flags |= FLAG(_actor_control_next_burst_secondary_bit);
     break;
    }
   }
  }

  short firing_type = actor->current_fire_target_type_unsigned;
  if (firing_type > _actor_fire_target_none)
  {
   long visibility_interval = actor_combat_update_seconds_to_ticks(0.33f);
   if (firing_type == _actor_fire_target_prop)
   {
    long prop_ref_index = actor->current_fire_target_prop_index;
    prop_ref_datum *prop_ref = actor_combat_prop_ref_get(prop_ref_index);
    prop_state *state = prop_state_get((const prop_ref_datum *)prop_ref);
    actor->current_fire_target_range = prop_ref->distance;
    actor_target_get_target_point(actor_index, prop_ref_index, &target_position, &actor->current_fire_target_position);
    target_valid = true;
    if (TEST_BIT(prop_ref->flags.m_storage, _prop_ref_behind_glass))
    {
     actor->current_fire_target_line_of_sight = _ai_line_of_sight_obstructed;
    }
    else
    {
     switch (prop_ref->line_of_sight)
     {
     case _ai_line_of_sight_occluded:
      actor->current_fire_target_line_of_sight = _ai_line_of_sight_occluded;
      break;
     case _ai_line_of_sight_from_cover:
     case _ai_line_of_sight_to_cover:
      actor->current_fire_target_line_of_sight = _ai_line_of_sight_clear;
      break;
     default:
      actor->current_fire_target_line_of_sight = _ai_line_of_sight_obstructed;
      break;
     }
    }
    if (state->underwater)
     actor->flags |= FLAG(_actor_control_current_fire_target_underwater_bit);
    else
     actor->flags &= ~FLAG(_actor_control_current_fire_target_underwater_bit);
    if (!game_test_cluster_activation(&state->body_location.cluster_reference))
     actor->flags |= FLAG(_actor_control_current_fire_target_outside_active_area_bit);
    else
     actor->flags &= ~FLAG(_actor_control_current_fire_target_outside_active_area_bit);
   }
   else
   {
    actor->current_fire_target_position = actor->current_fire_target_manual_point;
    actor->current_fire_target_range = sqrtf(ai_distance_squared3d(&actor->current_fire_target_manual_point, &actor->position.head_position));
    actor->flags &= ~FLAG(_actor_control_current_fire_target_underwater_bit);
    actor->flags &= ~FLAG(_actor_control_current_fire_target_outside_active_area_bit);
    ai_point_get_position(&actor->current_fire_target_position, &target_position);
    target_valid = true;
    if (actor->current_fire_target_timer % visibility_interval == 0)
    {
     s_cluster_reference invalid_cluster;
     invalid_cluster.value() = -1;
     s_cluster_reference cluster;
     if ((unsigned char)actor->position.body_location.cluster_reference.bsp_index != 255)
      cluster = actor->position.body_location.cluster_reference;
     else
      cluster.value() = -1;
     long ignore_index = actor->unit_index;
     while (ignore_index != -1)
     {
      unit_datum *object = actor_combat_update_object_get(ignore_index);
      if (!actor_combat_update_flag_test(object->object.flags, _object_created_with_parent_bit))
       break;
      ignore_index = object->object.parent_object_index;
     }
     actor->current_fire_target_line_of_sight = ai_test_line_of_sight(&actor->position.head_position, cluster, &target_position,
      invalid_cluster, _ai_line_of_sight_normal, true, -1, ignore_index, actor->root_vehicle_index != -1, target_valid, 0, 0);
    }
   }
   actor->flags &= ~FLAG(_actor_control_current_fire_target_superballistic_bit);
   if (actor->bombard_target && !(properties->weapon_bombardment_range <= 0.0f))
    actor->flags |= FLAG(_actor_control_current_fire_target_bombardment_bit);
   else
    actor->flags &= ~FLAG(_actor_control_current_fire_target_bombardment_bit);
   if (!actor_weapon_aim(actor_index, weapon_index, _weapon_barrel_primary, &gun_position, &target_position, TEST_BIT(actor->flags, _actor_control_current_fire_target_superballistic_bit),
    &actor->current_fire_target_aim_vector, 0, &actor->current_fire_target_distance, 0, 0))
    actor->current_fire_target_type_unsigned = _actor_fire_target_none;
  }

  if (actor->current_fire_target_type_unsigned == _actor_fire_target_none)
   { should_fire = false; goto fire_decided; }
  flags = actor->flags;
  if (TEST_BIT(flags, _actor_control_current_fire_target_outside_active_area_bit))
   { should_fire = false; goto fire_decided; }
  bool ready = actor->override_firing_restrictions;
  if ((!ready && actor->burst_disable_timer > 0) ||
   (actor_move_animation_busy(actor_index) && !actor_is_evading(actor_index)) ||
   (!ready && actor->in_midair && !actor->flying))
   { should_fire = false; goto fire_decided; }
  if (TEST_BIT(flags, _actor_control_current_fire_target_underwater_bit) || actor->underwater || !TEST_BIT(flags, _actor_control_aiming_succeeded_bit))
   { should_fire = false; goto fire_decided; }
  if (actor->fire_target_type == _actor_fire_target_none)
  {
   if (!aiming_at_target(actor_index))
    { should_fire = false; goto fire_decided; }
   bool looking = false;
   actor_datum *looker = actor_get_direct(actor_index);
   if (looker->look_type == _look_type_none)
   {
    if (looker->combat_status >= _actor_combat_status_active)
     looking = aiming_at_target(actor_index);
   }
   else if (looker->look_type == _look_type_default)
   {
    if (looker->look_direction.direction_type == _ai_direction_target || (looker->look_direction.direction_type == _ai_direction_prop && looker->look_direction.object_index == looker->combat_target_prop_index))
     looking = true;
   }
   if (!looking)
    { should_fire = false; goto fire_decided; }
  }
#if !defined(_XBOX) || defined(__clang__)
  // Mounted turrets inherit the driver's perception. Check the gun's path to the
  // aim point even during a burst, while the driver can still be tracking the target.
  if (actor->type == _actor_mounted_weapon && actor->root_vehicle_index != NONE && actor->current_fire_target_type_unsigned == _actor_fire_target_prop &&
      !actor->disregard_visibility && !TEST_BIT(actor->flags, _actor_control_current_fire_target_bombardment_bit))
  {
   long target_root = actor_combat_update_ultimate_parent(actor_combat_prop_ref_get(actor->current_fire_target_prop_index)->object_index);
   collision_result hit;
   if (collision_test_line(k_perception_collision_flags, &gun_position, &target_position,
                           actor->root_vehicle_index, target_root, &hit))
    { should_fire = false; goto fire_decided; }
  }
#endif
  if (actor->fire_state == _actor_fire_state_bursting)
  {
   should_fire = true;
   goto fire_decided;
  }
  if (actor->current_fire_target_line_of_sight == _ai_line_of_sight_clear || actor->current_fire_target_line_of_sight == _ai_line_of_sight_occluded)
   actor->flags = flags | FLAG(_actor_control_current_fire_target_visible_bit);
  else
   actor->flags = flags & ~FLAG(_actor_control_current_fire_target_visible_bit);
  if (!actor->disregard_visibility && !TEST_BIT(actor->flags, _actor_control_current_fire_target_visible_bit) && !TEST_BIT(actor->flags, _actor_control_current_fire_target_bombardment_bit))
   { should_fire = false; goto fire_decided; }
  if (!ready && has_ranged_weapon && actor->current_fire_target_range >= properties->maximum_firing_range)
   { should_fire = false; goto fire_decided; }
  if (!ready && has_ranged_weapon && actor->current_fire_target_range <= properties->minimum_firing_range)
   { should_fire = false; goto fire_decided; }
  should_fire = true;
  actor->flags |= FLAG(_actor_control_aiming_at_fire_target_bit);
  if (!TEST_BIT(properties->flags, _weapon_properties_fixed_aiming_vector))
  {
   float threshold;
   if (actor->current_fire_target_range < 1.5f)
    threshold = actor->current_fire_target_range * 0.17526217f + k_actor_combat_update_sqrt_half;
   else
    threshold = 0.97f;
   real_vector3d weapon_vector;
   actor_get_weapon_vector(actor_index, &weapon_vector);
   const real_vector3d &target_aim = actor->current_fire_target_aim_vector;
   const float weapon_alignment = target_aim.k * weapon_vector.k + target_aim.j * weapon_vector.j + target_aim.i * weapon_vector.i;
   if (weapon_alignment < threshold)
    hold_burst_start = true;
  }
 }
fire_decided:

 if (should_fire && actor->current_fire_target_type_unsigned == _actor_fire_target_prop)
 {
  unsigned char *const &target_refs = (unsigned char *)tls_prop_ref_data()->data;
  const long &target_ref_offset = DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->current_fire_target_prop_index) * (long)sizeof(prop_ref_datum);
  const prop_ref_datum *target_ref = (const prop_ref_datum *)(target_refs + target_ref_offset);
  long target_index = actor_combat_prop_get(target_ref->prop_index)->object_index;
  s_object_header *target_header = actor_combat_update_header_get(target_index);
  if ((1 << target_header->object_type) & _object_mask_unit)
  {
   unit_datum *target = (unit_datum *)target_header->datum;
   long vehicle_index = target->object.parent_object_index;
   if (vehicle_index != -1 && (unsigned short)target->unit.parent_seat_index != 0xffff)
   {
    s_object_header *vehicle_header = actor_combat_update_header_get(vehicle_index);
    if ((1 << vehicle_header->object_type) & _object_mask_vehicle)
    {
     long target_root = actor_combat_update_ultimate_parent(target_index);
     long actor_root = actor_combat_update_ultimate_parent(actor->unit_index);
     long squad_index;
     short squad_team;
     if (target_root != actor_root && unit_seat_test_flag(vehicle_index, target->unit.parent_seat_index, _unit_seat_boarding_bit))
     {
      squad_index = ((vehicle_datum *)vehicle_header->datum)->vehicle.squad_index;
      if (squad_index != -1)
      {
       squad_team = datum_get<squad_datum>(squad_data, squad_index)->team_index;
       if (actor->team_index == squad_team || game_team_is_ally((e_game_team)actor->team_index, (e_game_team)squad_team))
       {
        should_fire = false;
       }
      }
     }
     else
     {
      unit_seat_source seats[64];
      short seat_count = 0;
      unit_get_all_seats_internal(target_root, (unit_seat_source *)seats, &seat_count, 64, 0);
      short count = seat_count;
      for (short seat = 0; seat < count; seat++)
      {
       if (actor_combat_update_flag_test(seats[seat].seat->flags, _unit_seat_boarding_bit))
       {
        long occupant_index = unit_seat_get_occupant(seats[seat].unit_index, seats[seat].seat_index);
        if (occupant_index != -1)
        {
         unit_datum *occupant = actor_combat_update_object_get(occupant_index);
         if (actor->team_index == occupant->unit.team_index || game_team_is_ally((e_game_team)actor->team_index, (e_game_team)occupant->unit.team_index))
         {
          should_fire = false;
          break;
         }
        }
       }
      }
     }
    }
   }
  }
 }

 if (weapon_definition && weapon_definition->barrel_count > 0)
 {
  long projectile_definition_index = weapon_definition->barrels[_weapon_barrel_primary].projectile_index;
  if (projectile_definition_index != -1)
   collateral_damage_radius = ((const projectile_definition *)global_tag_instances[
       DATUM_INDEX_TO_ABSOLUTE_INDEX(projectile_definition_index)].definition)->danger_radius;
 }
 if (should_fire && target_valid && (short)actor->current_fire_target_type_unsigned > _actor_fire_target_none && collateral_damage_radius > 0.0f)
 {
  if (!actor_combat_check_collateral_damage(actor_index, 0.0f, collateral_damage_radius + k_actor_combat_update_one, &target_position, 0, 0))
   should_fire = false;
 }
 if (!should_fire)
  actor->fire_state = _actor_fire_state_none;
 long fire_state = actor->fire_state;
 switch (fire_state)
 {
 case _actor_fire_state_none:
  if (should_fire)
   firing_decision = _actor_fire_state_holding;
  break;
 case _actor_fire_state_holding:
  if (!hold_burst_start && actor->fire_state_timer == 0)
   firing_decision = _actor_fire_state_bursting;
  break;
 case _actor_fire_state_pausing:
  if (!hold_burst_start && actor->fire_state_timer == 0)
   firing_decision = _actor_fire_state_bursting;
  break;
 case _actor_fire_state_bursting:
  if (actor->fire_state_timer == 0)
   firing_decision = _actor_fire_state_pausing;
  break;
 case _actor_fire_state_wild:
  if (actor->fire_state_timer == 0)
   firing_decision = _actor_fire_state_none;
  break;
 }

 character_firing_pattern pattern;
 if (weapon_properties)
 {
  character_weapon_properties *properties = (character_weapon_properties *)weapon_properties;
  const float *accuracy;
  switch (actor_combat_update_difficulty())
  {
  case _campaign_difficulty_level_hard:
   accuracy = properties->accuracy[1];
   break;
  case _campaign_difficulty_level_impossible:
   accuracy = properties->accuracy[2];
   break;
  default:
   accuracy = properties->accuracy[0];
   break;
  }
  if (!target_changed && fire_state != _actor_fire_state_holding && fire_state != _actor_fire_state_wild && fire_state != _actor_fire_state_none)
   actor->accuracy = (accuracy[1] - accuracy[0]) / ((float)TLS_GAME_TIME_GLOBALS->tick_rate * accuracy[2]) + actor->accuracy;
  else
   actor->accuracy = accuracy[0];
  actor->accuracy = PIN(actor->accuracy, 0.0f, accuracy[1]);
  if (!character_firing_pattern_calculate(actor_index, actor->accuracy, &pattern))
   firing_decision = fire_state == _actor_fire_state_none ? -1 : _actor_fire_state_none;
 }
 if (firing_decision != -1)
 {
  switch (firing_decision)
  {
  case _actor_fire_state_holding:
   if (!actor_start_first_burst_delay(actor_index, weapon_properties, &pattern) && !hold_burst_start)
   {
    firing_decision = _actor_fire_state_bursting;
    actor_start_burst(actor_index, weapon_index, weapon_properties, &pattern);
   }
   break;
  case _actor_fire_state_bursting:
   actor_start_burst(actor_index, weapon_index, weapon_properties, &pattern);
   break;
  case _actor_fire_state_pausing:
   actor_start_pause(actor_index, weapon_properties, &pattern);
   break;
  }
  actor->fire_state = firing_decision;
 }

 if (weapon_properties)
 {
  character_weapon_properties *properties = (character_weapon_properties *)weapon_properties;
  bool fire_primary = false;
  bool fire_secondary = false;
  actor->flags &= ~FLAG(_actor_control_burst_aim_by_vector_bit);
  if (actor->fire_state == _actor_fire_state_wild)
  {
   fire_primary = true;
   actor->last_burst_start_time = -1;
  }
  else if (actor->fire_state == _actor_fire_state_bursting)
  {
   long ignore_object_index = -1;
   if (TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit) && weapon_definition)
   {
    if (weapon_definition->barrel_count > 1)
     actor->flags |= FLAG(_actor_control_fire_burst_secondary_bit);
    else
     actor->flags &= ~FLAG(_actor_control_fire_burst_secondary_bit);
   }
   ai_point_get_position(&actor->burst_initial_position, &actor->burst_origin);
   if (actor->current_fire_target_type_unsigned == _actor_fire_target_prop)
   {
    long prop_ref_index = actor->current_fire_target_prop_index;
    prop_ref_datum *prop_ref = actor_combat_prop_ref_get(prop_ref_index);
    unit_datum *target = actor_combat_update_object_get(prop_ref->object_index);
    prop_state *state = prop_state_get((const prop_ref_datum *)prop_ref);
    if (target->object.parent_object_index != -1 && ((1 << actor_combat_update_header_get(target->object.parent_object_index)->object_type) & _object_mask_unit))
     ignore_object_index = target->object.parent_object_index;
    const character_firing_pattern *firing_pattern = &pattern;
    float tracking = firing_pattern->target_track_fraction;
    float tracking_value = game_difficulty_get_value_by_difficulty(_game_difficulty_target_tracking_bonus, actor_combat_update_difficulty()) + tracking;
    if ((tracking_value >= k_actor_combat_update_one || tracking_value > 0.0f) && !TEST_BIT(actor->flags, _actor_control_current_fire_target_bombardment_bit))
    {
     real_point3d burst_position;
     real_point3d target_point;
     real_vector3d delta;
     ai_point_get_position(&actor->burst_initial_position, &burst_position);
     actor_target_get_target_point(actor_index, prop_ref_index, &target_point, 0);
     vector_from_points3d(&burst_position, &target_point, &delta);
     point_from_line3d(&actor->burst_origin, &delta, tracking, &actor->burst_origin);
    }
    float leading = firing_pattern->target_lead_fraction;
    if (leading >= k_actor_combat_update_one || leading > 0.0f)
    {
     real_vector3d velocity;
     scale_vector3d(&state->velocity, weapon_estimate_time_to_target(weapon_index, TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit), actor->current_fire_target_distance), &velocity);
     point_from_line3d(&actor->burst_origin, &velocity, leading, &actor->burst_origin);
    }
   }
   const real_vector3d &burst_offset = actor->burst_relative_position;
   add_vectors3d(&burst_offset, &actor->burst_adjustment, &actor->burst_relative_position);
   point_from_line3d(&actor->burst_origin, &actor->burst_relative_position, 1.0f, &actor->burst_target);
   if (TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit))
    actor_get_gun_position(actor_index, false, &gun_position);
   float distance_squared = distance_squared3d(&gun_position, &actor->burst_target);
   if (distance_squared < properties->minimum_firing_range * properties->minimum_firing_range)
   {
    real_vector3d direction;
    vector_from_points3d(&gun_position, &actor->burst_target, &direction);
    if (normalize3d(&direction) > 0.0f)
     point_from_line3d(&actor->burst_target, &direction, properties->minimum_firing_range - sqrtf(distance_squared), &actor->burst_target);
   }
   float aim_speed;
   bool aiming_success;
   actor_weapon_aim(actor_index, weapon_index, TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit), &gun_position, &actor->burst_target, TEST_BIT(actor->flags, _actor_control_current_fire_target_superballistic_bit),
    &actor->burst_aim_vector, 0, 0, &aim_speed, &aiming_success);
   if (!aiming_success)
    actor->flags |= FLAG(_actor_control_burst_aim_by_vector_bit);
   else
    actor->flags &= ~FLAG(_actor_control_burst_aim_by_vector_bit);
   if (TEST_BIT(actor->flags, _actor_control_burst_aim_by_vector_bit))
    actor->burst_aim_by_vector_velocity = aim_speed;
   real_point3d unit_gun_position;
   if (unit_get_gun_position(actor->unit_index, true, &unit_gun_position))
    gun_position = unit_gun_position;
   real_vector3d fire_vector;
   long hit_prop_ref_index = -1;
   vector_from_points3d(&gun_position, &actor->burst_target, &fire_vector);
   bool clear = false;
   if (!ai_test_line_of_fire(actor_index, ignore_object_index, &gun_position, &fire_vector, &hit_prop_ref_index) ||
    (collateral_damage_radius > 0.0f && !ai_test_line_of_fire_geometry(actor_index, ignore_object_index, &gun_position, &actor->burst_target)))
    clear = true;
   if (!clear)
   {
    actor->blocked_timer = 0;
    if (TEST_BIT(actor->flags, _actor_control_fire_burst_secondary_bit))
     fire_secondary = true;
    else
     fire_primary = true;
   }
   else
   {
    if (actor->blocked_timer < TLS_GAME_TIME_GLOBALS->tick_rate * 60)
     actor->blocked_timer++;
    actor->fire_state_timer++;
    if (hit_prop_ref_index != -1)
    {
     bool exempt = false;
     actor_datum *self = datum_get<actor_datum>(actor_data, actor_index);
     if (self->path.valid && self->path_status_unsigned == _path_status_executing)
      exempt = true;
     if (!exempt && actor->root_vehicle_index == -1 && target_get_prop_class((actor_datum *)actor) >= _prop_class_visible_enemy)
     {
      prop_ref_datum *hit_ref = actor_combat_prop_ref_get(hit_prop_ref_index);
      prop_datum *hit_prop = actor_combat_prop_get(hit_ref->prop_index);
      if (hit_prop->player && !hit_prop->enemy)
      {
       if (actor->last_player_blocking_time != TLS_GAME_TIME_GLOBALS->time - 1)
        actor->player_blocking_ticks = 0;
       if (actor->player_blocking_ticks < 0x7fff)
        actor->player_blocking_ticks++;
       if (actor->player_blocking_ticks == actor_combat_update_seconds_to_ticks(k_actor_combat_update_one))
        actor_dialogue_event(actor_index, _dialogue_player_blocking, hit_ref->object_index, NULL);
       actor->last_player_blocking_time = TLS_GAME_TIME_GLOBALS->time;
      }
     }
    }
   }
  }

  float trigger = 0.0f;
  bool primary_trigger = false;
  bool secondary_trigger = false;
  if (fire_primary)
  {
   if (TEST_BIT(actor->flags, _actor_control_overcharging_weapon_bit))
   {
    actor->flags &= ~FLAG(_actor_control_overcharging_weapon_bit);
   }
   else if (pattern.rate_of_fire < 0.0001f)
   {
    trigger = k_actor_combat_update_one;
    primary_trigger = true;
   }
   else if (actor->trigger_delay_timer == 0)
   {
    trigger = k_actor_combat_update_one;
    primary_trigger = true;
    short ticks = (short)actor_combat_real_to_long_round((float)TLS_GAME_TIME_GLOBALS->tick_rate / pattern.rate_of_fire);
    if (ticks < 2)
     ticks = 2;
    actor->trigger_delay_timer = ticks;
   }
  }
  else if (fire_secondary)
  {
   if (TEST_BIT(actor->flags, _actor_control_overcharging_weapon_bit))
    actor->flags &= ~FLAG(_actor_control_overcharging_weapon_bit);
   else
    secondary_trigger = true;
  }
  else if (TEST_BIT(actor->flags, _actor_control_overcharging_weapon_bit))
  {
   trigger = k_actor_combat_update_one;
   primary_trigger = true;
  }
  if (primary_trigger)
   actor->output_control_flags |= FLAG(_unit_control_primary_weapon_primary_trigger_bit);
  else
   actor->output_control_flags &= ~FLAG(_unit_control_primary_weapon_primary_trigger_bit);
  actor->output_analog_primary_trigger = trigger;
  if (secondary_trigger)
   actor->output_control_flags |= FLAG(_unit_control_primary_weapon_secondary_trigger_bit);
  else
   actor->output_control_flags &= ~FLAG(_unit_control_primary_weapon_secondary_trigger_bit);
  if (actor->gunner)
  {
   if (secondary_trigger)
    actor->output_control_flags |= FLAG(_unit_control_tertiary_weapon_bit);
   else
    actor->output_control_flags &= ~FLAG(_unit_control_tertiary_weapon_bit);
  }
  if (secondary_weapon_index != -1)
  {
   if (primary_trigger)
    actor->output_control_flags |= FLAG(_unit_control_secondary_weapon_primary_trigger_bit);
   else
    actor->output_control_flags &= ~FLAG(_unit_control_secondary_weapon_primary_trigger_bit);
   actor->output_analog_secondary_trigger = trigger;
   if (secondary_trigger)
    actor->output_control_flags |= FLAG(_unit_control_secondary_weapon_secondary_trigger_bit);
   else
    actor->output_control_flags &= ~FLAG(_unit_control_secondary_weapon_secondary_trigger_bit);
  }
 }
}
