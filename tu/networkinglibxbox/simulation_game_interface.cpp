// networkinglibxbox/simulation_game_interface.obj: from the records 0x3d3598 0x3d3608 0x3d3930 0x3d3b60 0x3d3cf8 0x3d3ef8 0x3d40f8 0x3d4260 0x3d4490 0x3d45a0 0x3d4678 0x3d47a8 0x70c590
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "math/real_math_constant_pool.h"
#include "math/real_math_constants.h"
#include "motor/mover_action_state.h"
// @address 0x7dbd8c g_simulation_object_refresh_event_definition
#include "simulation/player_action.h"
#include "math/real_math_functions.h"
#include "simulation/simulation_game_position_update_types.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_datum.h"
#include "units/motor_enums.h"
#include "game/players.h"
#include "objects/objects.h"
#include "units/units.h"
#include "interface/chud/chud_motion_sensor.h"
#include "simulation/game_interface/simulation_game_interface.h"
#include "simulation/game_interface/simulation_game_objects.h"
#include "simulation/simulation_gamestate_entities.h"
#include "simulation/game_interface/simulation_game_engine_sandbox.h"
#include "simulation/game_interface/simulation_game_internal.h"
#include "motor/action_system.h"
#include "networking/replication/replication_prediction.h"
#include "cache/cache_files.h"
struct s_player_prediction;
struct s_aim_assist_targeting_result;
struct s_player_predicted_aim_assist;
// @address 0x3ed468 ?simulation_game_build_predicted_weapon@@YAXJPBUs_aim_assist_targeting_result@@PAUs_player_motion@@@Z
// @address 0x3ec820 simulation_game_build_motion_data_from_control
// @address 0x3ecdb8 ?simulation_game_build_player_prediction@@YA_NJPAUs_player_prediction@@@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0x144238 ?object_velocity_exceeds_threshold@@YA_NJ@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0xb1750 ?player_action_clear@@YAXPAUplayer_action@@@Z
// @address 0x4215b0 ?simulation_object_get_authoritative_entity_internal@@YAJJ_N@Z
// @address 0x4216a8 ?simulation_object_get_predictive_entity_internal@@YAJJ_N@Z
// @address 0x4214e0 ?simulation_object_get_replicated_object_from_entity@@YAJJ@Z
// @address 0xa93a0 ?vector3d_from_euler_angles2d@@YAPATreal_vector3d@@PAT1@PBTreal_euler_angles2d@@@Z
// @address 0xb8510 ?unit_control_clear@@YAXPAUunit_control_data@@@Z
union real_vector3d;

#include "networking/replication/replication_motion.h"
#include "units/unit_inventory_inline.h"
#include "units/unit_types.h"
#include "ai/weapon_datum_types.h"
#include "memory/data_types.h"
#include "game/game_time_types.h"
// match: 0x3a3fa8: canonical C TLS linkage changes biped_leap post-call reloads.
// Retain this shared legacy slot declaration until its other users migrate together.
#include "simulation/game_interface/simulation_game_interface_globals.h"
#include "game/game_time_access.h"

// dev: simulation_game_build_predicted_aim_assist(const s_aim_assist_targeting_result *, s_player_predicted_aim_assist *)
#include "simulation/simulation_globals.h"
// @address 0x8295e0 g_simulation_globals
#include "simulation/simulation_world_types.h"



#include "items/weapon_definitions.h"

#include "networking/simulation/simulation_type_collection.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "simulation/simulation_game_event_definitions.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/game_interface/simulation_game_vehicles_internals.h"
#include "simulation/game_interface/simulation_game_generics.h"
#include "simulation/game_interface/simulation_game_projectiles.h"
#include "simulation/game_interface/simulation_game_engine_player_definitions.h"
#include "simulation/game_interface/simulation_game_statborg_entity_definition.h"
#include "simulation/game_interface/simulation_game_units.h"
#include "simulation/game_interface/simulation_game_weapons.h"
#include "simulation/game_interface/simulation_game_items.h"
#include "simulation/game_interface/simulation_game_device_definitions.h"
#include "simulation/game_interface/simulation_game_breakable_surfaces.h"
#include <string.h>
#include "cseries/bit_operations.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header_access.h"
#include "math/real_constant_pool_array_legacy.h"
#include "memory/datum_index.h"

static __forceinline const s_unit_weapon_set *simulation_game_motion_weapon(const s_player_motion *motion)
{
    return (const s_unit_weapon_set *)&motion->weapon_set;
}



// 0x3d4260


long simulation_calculate_transmission_period(float relevance, float max_relevance,
    float min_relevance, long min_period, long max_period)
{
    long period;
    if (relevance >= max_relevance)
        period = min_period;
    else if (relevance <= min_relevance)
        period = max_period;
    else
        period = (long)((float)max_period -
            ((relevance - min_relevance) / (max_relevance - min_relevance)) *
            (float)(max_period - min_period));
    return period;
}


// @address 0x3ec9b8 simulation_game_reconstruct_simulated_action
// match: 0x3ec9b8: pointer __restrict qualifier prevents alias reload
extern "C" void simulation_game_reconstruct_simulated_action(const s_player_motion *motion,player_action *__restrict action){
 player_action_clear(action);
 action->control_context=motion->control_context;
 action->control_context_identifier=motion->control_context_identifier;
 action->desired_facing_angles=motion->desired_facing_angles;
 action->throttle=motion->throttle;
 SET_BIT(action->control_flags,_unit_control_crouch_modifier_bit,TEST_BIT(motion->motion_flags,_player_motion_crouch_bit));
 SET_BIT(action->control_flags,_unit_control_jump_bit,TEST_BIT(motion->motion_flags,_player_motion_jump_bit));
 SET_BIT(action->control_flags,_unit_control_boost_bit,TEST_BIT(motion->motion_flags,_player_motion_boost_bit));
 SET_BIT(action->control_flags,_unit_control_e_brake_bit,TEST_BIT(motion->motion_flags,_player_motion_e_brake_bit));
 SET_BIT(action->map_editor_data.flags,_player_action_map_editor_flag_moving_down,TEST_BIT(motion->motion_flags,_player_motion_drop_bit));
 SET_BIT(action->map_editor_data.flags,_player_action_map_editor_flag_moving_up,TEST_BIT(motion->motion_flags,_player_motion_lift_bit));
 action->desired_weapon_set = *simulation_game_motion_weapon(motion);
 action->desired_zoom_level=motion->zoom_level;
 SET_BIT(action->control_flags,_unit_control_primary_weapon_predicted_primary_trigger_bit,motion->predicted_weapon_fire[0]);
 SET_BIT(action->control_flags,_unit_control_primary_weapon_predicted_secondary_trigger_bit,motion->predicted_weapon_fire[1]);
 SET_BIT(action->control_flags,_unit_control_secondary_weapon_predicted_primary_trigger_bit,motion->predicted_weapon_fire[2]);
 SET_BIT(action->control_flags,_unit_control_secondary_weapon_predicted_secondary_trigger_bit,motion->predicted_weapon_fire[3]);
 ::simulation_game_reconstruct_predicted_aim_assist(&motion->predicted_aim_assist, &action->aim_assist_data);
 action->player_velocity_exceeds_motion_sensor_threshold = motion->player_velocity_exceeds_motion_sensor_threshold;
}


union real_euler_angles2d;


// @address 0x3ecbb8 simulation_game_reconstruct_simulated_control
// match: 0x3ecbb8: pointer __restrict qualifier prevents alias reload
extern "C" void simulation_game_reconstruct_simulated_control(const s_player_motion *motion, unit_control_data *__restrict control)
{
    unit_control_clear(control);
    if (motion->control_context == _player_action_control_context_unit)
    {
        vector3d_from_euler_angles2d(&control->aiming_vector, (const real_euler_angles2d *)&motion->desired_facing_angles);
        control->facing_vector = control->aiming_vector;
        control->looking_vector = control->aiming_vector;
        control->throttle.xy = motion->throttle;
        if (TEST_BIT(motion->motion_flags, _player_motion_lift_bit))
#if defined(_XBOX) && !defined(__clang__)
            // match: 0x3ecbb8: 1.0f loads off the 0x8202251c base (lis/addi, lfs -0x320); a spelled literal drops the addi
            control->throttle.k = real_constant_pool_zero_array()[-200];
#else
            control->throttle.k = 1.0f;
#endif
        else if (TEST_BIT(motion->motion_flags, _player_motion_drop_bit))
            control->throttle.k = -1.0f;
        else
            control->throttle.k = 0.0f;
        SET_BIT(control->control_flags, _unit_control_crouch_modifier_bit, TEST_BIT(motion->motion_flags, _player_motion_crouch_bit));
        SET_BIT(control->control_flags, _unit_control_jump_bit, TEST_BIT(motion->motion_flags, _player_motion_jump_bit));
        SET_BIT(control->control_flags, _unit_control_boost_bit, TEST_BIT(motion->motion_flags, _player_motion_boost_bit));
        SET_BIT(control->control_flags, _unit_control_e_brake_bit, TEST_BIT(motion->motion_flags, _player_motion_e_brake_bit));
        control->weapon_set = *simulation_game_motion_weapon(motion);
        control->zoom_level = motion->zoom_level;
        SET_BIT(control->control_flags, _unit_control_primary_weapon_predicted_primary_trigger_bit, motion->predicted_weapon_fire[0]);
        SET_BIT(control->control_flags, _unit_control_primary_weapon_predicted_secondary_trigger_bit, motion->predicted_weapon_fire[1]);
        SET_BIT(control->control_flags, _unit_control_secondary_weapon_predicted_primary_trigger_bit, motion->predicted_weapon_fire[2]);
        SET_BIT(control->control_flags, _unit_control_secondary_weapon_predicted_secondary_trigger_bit, motion->predicted_weapon_fire[3]);
        ::simulation_game_reconstruct_predicted_aim_assist(&motion->predicted_aim_assist, &control->aim_assist_data);
    }
}



// @address 0x3ed150 ?simulation_game_build_predicted_aim_assist@@YAXPBUs_aim_assist_targeting_result@@PAUs_player_predicted_aim_assist@@@Z
void simulation_game_build_predicted_aim_assist(struct s_aim_assist_targeting_result const * aim_assist_targeting, struct s_player_predicted_aim_assist * predicted_aim_assist)
{
    long object_index;
    long entity;
    bool authoritative;
    if ((aim_assist_targeting->flags & FLAG(_aim_assist_targeting_result_lead_vector_valid_bit)) == 0)
        return;
    object_index = aim_assist_targeting->object_index;
    if (object_index == -1)
        return;
    if (object_try_and_get_and_verify_type(object_index, (unsigned long)-1) == 0)
        return;
    authoritative = g_simulation_globals.world->m_world_type != _simulation_world_type_synchronous_game_client && g_simulation_globals.world->m_world_type != _simulation_world_type_synchronous_playback_client
        && g_simulation_globals.world->m_world_type != _simulation_world_type_distributed_client;
    if (authoritative)
        entity = simulation_object_get_authoritative_entity_internal(object_index, true);
    else
        entity = simulation_object_get_predictive_entity_internal(object_index, true);
    if (entity == -1)
        return;
    predicted_aim_assist->entity_index = entity;
    predicted_aim_assist->model_target_index = aim_assist_targeting->model_target_index;
    predicted_aim_assist->primary_autoaim_level = aim_assist_targeting->primary_autoaim_level;
    predicted_aim_assist->secondary_autoaim_level = aim_assist_targeting->secondary_autoaim_level;
    predicted_aim_assist->only_target_lead_vector_valid = (aim_assist_targeting->flags & FLAG(_aim_assist_targeting_result_only_lead_vector_valid_bit)) != 0;
    predicted_aim_assist->target_lead_vector_valid = ((aim_assist_targeting->flags >> _aim_assist_targeting_result_lead_vector_valid_bit) & 1) != 0;
    if (predicted_aim_assist->target_lead_vector_valid)
        predicted_aim_assist->target_lead_vector = aim_assist_targeting->target_lead_vector;
}

// @address 0x3ed260 ?simulation_game_reconstruct_predicted_aim_assist@@YAXPBUs_player_predicted_aim_assist@@PAUs_aim_assist_targeting_result@@@Z
void simulation_game_reconstruct_predicted_aim_assist(struct s_player_predicted_aim_assist const * predicted_aim_assist,
    struct s_aim_assist_targeting_result * aim_assist_targeting)
{
    if (predicted_aim_assist->entity_index != -1) {
        int id = simulation_object_get_replicated_object_from_entity(predicted_aim_assist->entity_index);
        if (id != -1) {
            aim_assist_targeting->object_index = id;
            aim_assist_targeting->model_target_index = predicted_aim_assist->model_target_index;
            aim_assist_targeting->primary_autoaim_level = predicted_aim_assist->primary_autoaim_level;
            aim_assist_targeting->secondary_autoaim_level = predicted_aim_assist->secondary_autoaim_level;
            if (predicted_aim_assist->only_target_lead_vector_valid)
                aim_assist_targeting->flags |= FLAG(_aim_assist_targeting_result_only_lead_vector_valid_bit);
            else
                aim_assist_targeting->flags &= ~FLAG(_aim_assist_targeting_result_only_lead_vector_valid_bit);
            if (predicted_aim_assist->target_lead_vector_valid)
                aim_assist_targeting->flags |= FLAG(_aim_assist_targeting_result_lead_vector_valid_bit);
            else
                aim_assist_targeting->flags &= ~FLAG(_aim_assist_targeting_result_lead_vector_valid_bit);
            if (predicted_aim_assist->target_lead_vector_valid)
                aim_assist_targeting->target_lead_vector = predicted_aim_assist->target_lead_vector;
        }
    }
}




static __forceinline long u_networkinglibxbox_simulation_game_interface_object_get_ultimate_parent(long object_index)
{
    long result = -1;
    while (object_index != -1)
    {
        result = object_index;
        object_index = ((unit_datum *)object_get_and_verify_type(
                            object_index, (unsigned long)-1))
                           ->object.parent_object_index;
    }
    return result;
}

void simulation_game_build_predicted_weapon(long unit_index, const s_aim_assist_targeting_result *aim_assist_targeting, s_player_motion *player_motion)
{
    long weapon_indices[2];
    player_motion->predicted_aim_assist.primary_autoaim_level = 0.0f;
    player_motion->predicted_weapon_fire[0] = 0;
    player_motion->predicted_aim_assist.secondary_autoaim_level = 0.0f;
    player_motion->predicted_aim_assist.entity_index = -1;
    player_motion->predicted_aim_assist.model_target_index = -1;
    player_motion->predicted_weapon_fire[1] = 0;
    player_motion->predicted_weapon_fire[2] = 0;
    player_motion->predicted_weapon_fire[3] = 0;
    player_motion->predicted_aim_assist_valid = 0;
    if (unit_index == -1)
        return;
    unit_datum *unit =
        (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    weapon_indices[0] = unit_inventory_get_weapon_or_none(unit_index, unit->unit.current_weapon_index);
    weapon_indices[1] = unit_inventory_get_weapon_or_none(unit_index, unit->unit.secondary_weapon_index);
    if (weapon_indices[0] == -1 && weapon_indices[1] == -1)
    {
        long parent_index = u_networkinglibxbox_simulation_game_interface_object_get_ultimate_parent(unit_index);
        if (parent_index != -1)
        {
            unit_datum *parent =
                (unit_datum *)object_get_and_verify_type(
                    parent_index, (unsigned long)-1);
            if (((1 << parent->object.object_type) & _object_mask_unit) != 0 && parent->unit.weapon_control_unit_index == unit_index)
            {
                weapon_indices[0] = unit_inventory_get_weapon_or_none(parent_index, parent->unit.current_weapon_index);
                weapon_indices[1] = unit_inventory_get_weapon_or_none(parent_index, parent->unit.secondary_weapon_index);
            }
        }
        if (weapon_indices[0] == -1 && weapon_indices[1] == -1)
            get_ultimate_parent_weapon_control_weapon_indicies((unsigned int)unit_index, (int *)weapon_indices);
    }

    long *weapon_index = weapon_indices;
    for (long index = 0; index < 2; index++)
    {
        if (*weapon_index != -1)
        {
            s_data_array *header_array = object_header_data;
            s_object_header *weapon_header = &((s_object_header *)header_array->data)[datum_index_to_absolute_index(*weapon_index)];
            weapon_datum *weapon = (weapon_datum *)weapon_header->datum;
            weapon_definition *definition =
                (weapon_definition *)tag_get(0x77656170, weapon->definition_index);
            if (definition->trigger_count > 0)
            {
                long trigger_index = 0;
                for (;trigger_index < definition->trigger_count;trigger_index++)
                {
                    weapon_trigger *trigger = &weapon->triggers[trigger_index];
                    weapon_trigger_definition *trigger_definition = &definition->triggers[trigger_index];
                    if (trigger_definition->trigger_prediction_type != _trigger_prediction_type_spew)
                    {
                        if (trigger_definition->trigger_prediction_type == _trigger_prediction_type_charge && (trigger->state == _trigger_state_charging || trigger->state == _trigger_state_charged))
                            player_motion->predicted_weapon_fire[(index << 1) + trigger_index] = 1;
                    }
                    else if ((trigger->flags & FLAG(_weapon_trigger_spewing_bit)) != 0 || trigger->recent_spew_timer != 0)
                    {
                        if (trigger_definition->primary_barrel_index != -1 && definition->barrels[trigger_definition->primary_barrel_index].barrel_prediction_type == _barrel_prediction_type_continuous)
                        {
                            player_motion->predicted_weapon_fire[(index << 1) + trigger_index] = 1;
                            player_motion->predicted_aim_assist_valid = 1;
                        }
                    }
                    if (trigger->state == _trigger_state_locking || trigger->state == _trigger_state_locked)
                        player_motion->predicted_aim_assist_valid = 1;
                }
            }
        }
        weapon_index++;

    }
    if (player_motion->predicted_aim_assist_valid)
        ::simulation_game_build_predicted_aim_assist(aim_assist_targeting, &player_motion->predicted_aim_assist);
}


// @address 0x3ed338 get_ultimate_parent_weapon_control_weapon_indicies
extern "C" void get_ultimate_parent_weapon_control_weapon_indicies(unsigned int controlled_unit_index,int *control_weapon_indices)

{
  s_object_header *object_headers;
  unit_datum *candidate_datum;
  unsigned int control_chain_index;
  int resolved_weapon_index;
  unsigned int ultimate_parent_index;
  int current_object_index;
  current_object_index = controlled_unit_index;
  
  if (controlled_unit_index == 0xffffffff) {
    return;
  }
  object_headers = (s_object_header *)object_header_data->data;
  do {
    ultimate_parent_index = current_object_index;
    current_object_index = object_headers[datum_index_to_absolute_index(ultimate_parent_index)].datum->parent_object_index;
  } while (current_object_index != 0xffffffff);
  if (ultimate_parent_index == 0xffffffff) {
    return;
  }
  current_object_index = object_headers[datum_index_to_absolute_index(ultimate_parent_index)].datum->first_child_object_index;
  if (current_object_index == 0xffffffff) {
    return;
  }
  do {
    candidate_datum = (unit_datum *)object_headers[datum_index_to_absolute_index(current_object_index)].datum;
    if (((int)((1 << ((int)candidate_datum->object.object_type) & _object_mask_unit)) != 0) &&
       ((unsigned int)candidate_datum->unit.weapon_control_unit_index != 0xffffffff)) {
      unsigned __int64 link = (unsigned int)candidate_datum->unit.weapon_control_unit_index;
      current_object_index = -1;
      while (control_chain_index = (int)link, (int)link != -1) {
        current_object_index = control_chain_index;
        link = (unsigned int)((unit_datum *)object_headers[datum_index_to_absolute_index(control_chain_index)].datum)->unit.weapon_control_unit_index;
      }
      if ((int)current_object_index == (int)controlled_unit_index) {
        if ((int)(*control_weapon_indices) == -1) {
          resolved_weapon_index = -1;
          if (candidate_datum->unit.current_weapon_index != -1) {
            resolved_weapon_index = candidate_datum->unit.weapon_object_indices[candidate_datum->unit.current_weapon_index];
          }
          *control_weapon_indices = resolved_weapon_index;
        }
        if ((int)(control_weapon_indices[1]) == -1) {
          resolved_weapon_index = -1;
          if (candidate_datum->unit.secondary_weapon_index != -1) {
            resolved_weapon_index = candidate_datum->unit.weapon_object_indices[candidate_datum->unit.secondary_weapon_index];
          }
          control_weapon_indices[1] = resolved_weapon_index;
        }
      }
    }
    current_object_index = candidate_datum->object.next_object_index;
  } while (current_object_index != 0xffffffff);
  return;
}

// @address 0x7dbed4 g_simulation_map_variant_entity_definition

// @address 0x7dbeac g_simulation_player_respawn_request_event_definition
// @address 0x7dbeb0 g_simulation_player_editor_request_event_definition
// @address 0x7dbeec g_simulation_unit_enter_vehicle_event_definition
// @address 0x7dbefc g_simulation_unit_throw_release_event_definition
// @address 0x7dbf00 g_simulation_unit_melee_initiate_event_definition
// @address 0x7dbf04 g_simulation_unit_melee_damage_event_definition
// @address 0x7dbf0c g_simulation_vehicle_flip_event_definition
// @address 0x7dbf10 g_simulation_vehicle_trick_event_definition
// @address 0x7dbf14 g_simulation_unit_pickup_event_definition
// @address 0x7dbf18 g_simulation_unit_equipment_use_event_definition
// @address 0x7dbf44 g_simulation_projectile_effect_event_definition
// @address 0x7dbf6c g_simulation_weapon_reload_event_definition
// @address 0x7dbf78 g_simulation_weapon_drop_event_definition
// @address 0x7dbf7c g_simulation_weapon_effect_event_definition
// @address 0x7dbf80 g_simulation_weapon_empty_click_event_definition
// @address 0x7dbf88 g_simulation_device_touch_event_definition
// @address 0x7dbf8c g_simulation_game_engine_event_definition
// @address 0x7dbeb8 g_simulation_damage_aftermath_event_definition
// @address 0x7dbebc g_simulation_damage_section_response_event_definition
// @address 0x7dbec0 g_simulation_breakable_surface_damage_event_definition
// @address 0x7dbef0 g_simulation_unit_exit_vehicle_event_definition
// @address 0x7dbef4 g_simulation_unit_board_vehicle_event_definition
// @address 0x7dbef8 g_simulation_unit_throw_initiate_event_definition
// @address 0x7dbf40 g_simulation_projectile_attached_event_definition
// @address 0x7dbf48 g_simulation_projectile_impact_effect_event_definition
// @address 0x7dbf68 g_simulation_weapon_fire_event_definition
// @address 0x7dbf70 g_simulation_weapon_pickup_event_definition
// @address 0x7dbf74 g_simulation_weapon_put_away_event_definition
// @address 0x7dbf4c g_simulation_projectile_object_impact_effect_event_definition

// @address 0x46148 ??_7c_simulation_sandbox_engine_globals_definition@@6B@
// @address 0x7228b8 ??__Fthe_instance@?1??instance@c_simulation_sandbox_engine_globals_definition@@SAAAV1@XZ@YAXXZ
// @address 0x7e9920 ??_B?1??instance@c_simulation_sandbox_engine_globals_definition@@SAAAV1@XZ@51
// @address 0x11bcc28 ?the_instance@?1??instance@c_simulation_sandbox_engine_globals_definition@@SAAAV2@XZ@4V2@A
inline c_simulation_sandbox_engine_globals_definition::c_simulation_sandbox_engine_globals_definition()
{
    c_simulation_sandbox_engine_globals_definition::next_available_update_bit = 6;
}

inline c_simulation_sandbox_engine_globals_definition &c_simulation_sandbox_engine_globals_definition::instance()
{
    static c_simulation_sandbox_engine_globals_definition the_instance;
    return the_instance;
}

// @address 0x3ec2c8 ?simulation_game_register_types@@YAXPAVc_simulation_type_collection@@PAJ1@Z
void simulation_game_register_types(c_simulation_type_collection *simulation_type_collection,long *entity_count,long *event_count) {
 // match: 0x3ec2c8: the collection qualifier lets the sandbox guard load precede the stores for entity types 3 through 6.
 c_simulation_type_collection *__restrict types=simulation_type_collection;
 long * entity_type_count=entity_count;
 // match: 0x3ec2c8: the event-count qualifier keeps the final count store in r10 through the pointer in r11.
 long *__restrict event_type_count=event_count;
 types->register_entity_definition(_simulation_entity_type_slayer_engine_globals,&g_simulation_slayer_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_ctf_engine_globals,&g_simulation_ctf_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_assault_engine_globals,&g_simulation_assault_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_oddball_engine_globals,&g_simulation_oddball_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_king_engine_globals,&g_simulation_king_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_territories_engine_globals,&g_simulation_territories_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_juggernaut_engine_globals,&g_simulation_juggernaut_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_sandbox_engine_globals,&c_simulation_sandbox_engine_globals_definition::instance());
 types->register_entity_definition(_simulation_entity_type_infection_engine_globals,&g_simulation_infection_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_vip_engine_globals,&g_simulation_vip_engine_globals_definition);
 types->register_entity_definition(_simulation_entity_type_game_engine_player,&g_simulation_game_engine_player_entity_definition);
 types->register_entity_definition(_simulation_entity_type_game_statborg,&g_simulation_game_statborg_entity_definition);
 types->register_entity_definition(_simulation_entity_type_breakable_surface_group,&g_simulation_breakable_surface_group_entity_definition);
 types->register_entity_definition(_simulation_entity_type_map_variant,&g_simulation_map_variant_entity_definition);
 types->register_entity_definition(_simulation_entity_type_unit,&g_simulation_unit_entity_definition);
 types->register_entity_definition(_simulation_entity_type_item,&g_simulation_item_entity_definition);
 types->register_entity_definition(_simulation_entity_type_generic,&g_simulation_generic_entity_definition);
 types->register_entity_definition(_simulation_entity_type_generic_garbage,&g_simulation_generic_garbage_entity_definition);
 types->register_entity_definition(_simulation_entity_type_vehicle,&g_simulation_vehicle_entity_definition);
 types->register_entity_definition(_simulation_entity_type_projectile,&g_simulation_projectile_entity_definition);
 types->register_entity_definition(_simulation_entity_type_weapon,&g_simulation_weapon_entity_definition);
 types->register_entity_definition(_simulation_entity_type_device,&g_simulation_device_entity_definition);
 types->register_event_definition(_simulation_event_type_damage_aftermath,&g_simulation_damage_aftermath_event_definition);
 types->register_event_definition(_simulation_event_type_damage_section_response,&g_simulation_damage_section_response_event_definition);
 types->register_event_definition(_simulation_event_type_projectile_attached,&g_simulation_projectile_attached_event_definition);
 types->register_event_definition(_simulation_event_type_projectile_effect,&g_simulation_projectile_effect_event_definition);
 types->register_event_definition(_simulation_event_type_projectile_impact_effect,&g_simulation_projectile_impact_effect_event_definition);
 types->register_event_definition(_simulation_event_type_projectile_object_impact_effect,&g_simulation_projectile_object_impact_effect_event_definition);
 types->register_event_definition(_simulation_event_type_game_engine,&g_simulation_game_engine_event_definition);
 types->register_event_definition(_simulation_event_type_unit_board_vehicle,&g_simulation_unit_board_vehicle_event_definition);
 types->register_event_definition(_simulation_event_type_unit_pickup,&g_simulation_unit_pickup_event_definition);
 types->register_event_definition(_simulation_event_type_breakable_surface_damage,&g_simulation_breakable_surface_damage_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_effect,&g_simulation_weapon_effect_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_empty_click,&g_simulation_weapon_empty_click_event_definition);
 types->register_event_definition(_simulation_event_type_unit_exit_vehicle,&g_simulation_unit_exit_vehicle_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_fire,&g_simulation_weapon_fire_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_reload,&g_simulation_weapon_reload_event_definition);
 types->register_event_definition(_simulation_event_type_unit_throw_initiate,&g_simulation_unit_throw_initiate_event_definition);
 types->register_event_definition(_simulation_event_type_unit_melee_initiate,&g_simulation_unit_melee_initiate_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_pickup,&g_simulation_weapon_pickup_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_put_away,&g_simulation_weapon_put_away_event_definition);
 types->register_event_definition(_simulation_event_type_weapon_drop,&g_simulation_weapon_drop_event_definition);
 types->register_event_definition(_simulation_event_type_vehicle_flip,&g_simulation_vehicle_flip_event_definition);
 types->register_event_definition(_simulation_event_type_vehicle_trick,&g_simulation_vehicle_trick_event_definition);
 types->register_event_definition(_simulation_event_type_device_touch,&g_simulation_device_touch_event_definition);
 types->register_event_definition(_simulation_event_type_unit_throw_release,&g_simulation_unit_throw_release_event_definition);
 types->register_event_definition(_simulation_event_type_unit_melee_damage,&g_simulation_unit_melee_damage_event_definition);
 types->register_event_definition(_simulation_event_type_unit_melee_clang,&g_simulation_unit_melee_clang_event_definition);
 types->register_event_definition(_simulation_event_type_unit_enter_vehicle,&g_simulation_unit_enter_vehicle_event_definition);
 types->register_event_definition(_simulation_event_type_game_engine_request_boot_player,&g_simulation_game_engine_request_boot_player_event_definition);
 types->register_event_definition(_simulation_event_type_unit_equipment_use,&g_simulation_unit_equipment_use_event_definition);
 types->register_event_definition(_simulation_event_type_unit_equipment_pickup,&g_simulation_unit_equipment_pickup_event_definition);
 types->register_event_definition(_simulation_event_type_player_respawn_request,&g_simulation_player_respawn_request_event_definition);
 types->register_event_definition(_simulation_event_type_player_edit_request,&g_simulation_player_editor_request_event_definition);
 types->register_event_definition(_simulation_event_type_projectile_supercombine_request,&g_simulation_projectile_supercombine_request_event_definition);
 types->register_event_definition(_simulation_event_type_object_refresh,&g_simulation_object_refresh_event_definition);
 *entity_type_count=22;
 *event_type_count=34;
}


static __forceinline const s_unit_weapon_set *simulation_game_control_weapon(const unit_control_data *control)
{
    return (const s_unit_weapon_set *)&control->weapon_set;
}
static __forceinline s_unit_weapon_set *simulation_game_motion_weapon(s_player_motion *motion)
{
    return (s_unit_weapon_set *)&motion->weapon_set;
}

static __forceinline const s_unit_weapon_set *simulation_game_action_weapon(const player_action *action)
{
    return (const s_unit_weapon_set *)&action->desired_weapon_set;
}

// @address 0x3ec5f0 simulation_game_build_motion_data_from_action
// match: 0x3ec5f0: pointer __restrict qualifier prevents alias reload
extern "C" void simulation_game_build_motion_data_from_action(const player_action *action, long unit_index, s_player_motion *__restrict motion)
{
    memset(motion, 0, sizeof(s_player_motion));
    motion->control_context = action->control_context;
    motion->control_context_identifier = action->control_context_identifier;
    motion->desired_facing_angles = action->desired_facing_angles;
    if (!action->map_editor_data.rotation_valid)
        motion->throttle = action->throttle;
    SET_BIT(motion->motion_flags, _player_motion_crouch_bit, TEST_BIT(action->control_flags, _unit_control_crouch_modifier_bit));
    SET_BIT(motion->motion_flags, _player_motion_jump_bit, TEST_BIT(action->control_flags, _unit_control_jump_bit));
    SET_BIT(motion->motion_flags, _player_motion_boost_bit, TEST_BIT(action->control_flags, _unit_control_boost_bit));
    SET_BIT(motion->motion_flags, _player_motion_e_brake_bit, TEST_BIT(action->control_flags, _unit_control_e_brake_bit));
    SET_BIT(motion->motion_flags, _player_motion_lift_bit, TEST_BIT(action->map_editor_data.flags, _player_action_map_editor_flag_moving_up));
    SET_BIT(motion->motion_flags, _player_motion_drop_bit, TEST_BIT(action->map_editor_data.flags, _player_action_map_editor_flag_moving_down));
    if (unit_index != -1)
    {
        unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
        motion->zoom_level = unit->unit.current_zoom_level;
        *simulation_game_motion_weapon(motion) = unit->unit.current_weapon_set;
        motion->player_velocity_exceeds_motion_sensor_threshold = object_velocity_exceeds_threshold(unit_index);
    }
    else
    {
        simulation_game_motion_weapon(motion)->set_identifier = -1;
        simulation_game_motion_weapon(motion)->weapon_indices[0] = -1;
        simulation_game_motion_weapon(motion)->weapon_indices[1] = -1;
        motion->zoom_level = -1;
    }
    // match: 0x3ec5f0: pointer __restrict qualifier prevents alias reload
    const player_action *__restrict da = action;
    if ((unsigned short)simulation_game_action_weapon(da)->set_identifier == (unsigned short)simulation_game_motion_weapon(motion)->set_identifier)
        *simulation_game_motion_weapon(motion) = *simulation_game_action_weapon(action);
    if (action->desired_zoom_level != -1)
        motion->zoom_level = action->desired_zoom_level;
    if (simulation_game_motion_weapon(motion)->weapon_indices[0] != -1 &&
        simulation_game_motion_weapon(motion)->weapon_indices[0] == simulation_game_motion_weapon(motion)->weapon_indices[1])
        simulation_game_motion_weapon(motion)->weapon_indices[1] = -1;
    simulation_game_build_predicted_weapon(unit_index, (const s_aim_assist_targeting_result *)&action->aim_assist_data, motion);
}

// dev: simulation_game_build_motion_data_from_control(const unit_control_data *, long, s_player_motion *)
extern "C" void simulation_game_build_motion_data_from_control(const unit_control_data *control_data, long unit_index, s_player_motion *motion_data)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    memset(motion_data, 0, sizeof(s_player_motion));
    motion_data->control_context = _player_action_control_context_unit;
    motion_data->control_context_identifier = unit->unit.control_context_identifier;
    euler_angles2d_from_vector3d((real_euler_angles2d *)&motion_data->desired_facing_angles, &control_data->aiming_vector);
    if (motion_data->desired_facing_angles.yaw < 0.0f)
        motion_data->desired_facing_angles.yaw += 6.2831855f;
    motion_data->throttle = control_data->throttle.xy;
    SET_BIT(motion_data->motion_flags, _player_motion_crouch_bit, TEST_BIT(control_data->control_flags, _unit_control_crouch_modifier_bit));
    SET_BIT(motion_data->motion_flags, _player_motion_jump_bit, TEST_BIT(control_data->control_flags, _unit_control_jump_bit));
    SET_BIT(motion_data->motion_flags, _player_motion_boost_bit, TEST_BIT(control_data->control_flags, _unit_control_boost_bit));
    SET_BIT(motion_data->motion_flags, _player_motion_e_brake_bit, TEST_BIT(control_data->control_flags, _unit_control_e_brake_bit));
    *simulation_game_motion_weapon(motion_data) = unit->unit.current_weapon_set;
    if ((unsigned short)simulation_game_control_weapon(control_data)->set_identifier == (unsigned short)simulation_game_motion_weapon(motion_data)->set_identifier)
        *simulation_game_motion_weapon(motion_data) = *simulation_game_control_weapon(control_data);
    motion_data->zoom_level = control_data->zoom_level;
    simulation_game_build_predicted_weapon(unit_index, (const s_aim_assist_targeting_result *)&control_data->aim_assist_data, motion_data);
}

static __forceinline player_datum *u_networkinglibxbox_simulation_game_interface_player_get(long i) {
    return &((player_datum *)player_data->data)[(unsigned short)i];
}
static __forceinline unit_datum *u_networkinglibxbox_simulation_game_interface_object_get_and_verify_type(long i, unsigned long mask)
{
    (void)mask;
    return (unit_datum *)((s_object_header *)object_header_data->data)[(unsigned short)i].datum;
}
bool simulation_game_build_player_prediction(long player_index, struct s_player_prediction * player_prediction)
{
    player_datum *player = u_networkinglibxbox_simulation_game_interface_player_get(player_index);
    long object_index = -1;
    long edit_object_index = -1;
    bool result = false;
    unsigned char flags;
    if (player->unit_index != -1) {
        unit_datum *unit = u_networkinglibxbox_simulation_game_interface_object_get_and_verify_type(player->unit_index, _object_mask_unit);
        flags = unit->unit.control_context_identifier;
        if (unit->object.parent_object_index != -1) {
            unit_datum *parent = u_networkinglibxbox_simulation_game_interface_object_get_and_verify_type(unit->object.parent_object_index, ~0UL);
            if (((1 << parent->object.object_type) & _object_mask_unit)
                && player->unit_index == parent->unit.motion_control_unit_index) object_index = unit->object.parent_object_index;
        } else {
            if (!game_engine_is_player_in_edit_mode(player_index, &edit_object_index, 0) || edit_object_index == -1 ||
                (!player->player_locked_for_manipulation && (game_time_globals->time & 1)))
                object_index = player->unit_index;
            else object_index = edit_object_index;
        }
    }
    if (object_index != -1) {
        long entity = simulation_object_get_predictive_entity_internal(object_index, true);
        if (entity != -1) {
            memset(player_prediction, 0, sizeof(*player_prediction));
            player_prediction->predicted_entity_index = entity;
            player_prediction->predicted_gamestate_index = -1;
            player_prediction->control_context_identifier = flags;
            object_get_origin(object_index, &player_prediction->position);
            ::object_get_orientation(object_index, &player_prediction->forward, &player_prediction->up);
            object_get_velocities(object_index, &player_prediction->translational_velocity, &player_prediction->angular_velocity);
            result = true;
        }
    }
    return result;
}

static __forceinline s_action_state *u_networkinglibxbox_simulation_game_interface_unit_control_get(unit_datum *unit)
{
    return (s_action_state *)((char *)unit + unit->unit.action_offset);
}
static __forceinline void u_networkinglibxbox_simulation_game_interface_apply_predicted_object(long object_index, const real_point3d *position,
    const real_vector3d *forward, const real_vector3d *up, const real_vector3d *linear_velocity, const real_vector3d *angular_velocity)
{
    e_simulation_game_position_update_result result = simulation_evaluate_position_update(object_index,
        _position_update_context_predicted,
        position, forward, up, linear_velocity, angular_velocity);
    simulation_apply_position_update(object_index, _position_update_context_predicted, result, position, forward, up, linear_velocity, angular_velocity);
}
// @address 0x3ecf20 ?simulation_game_process_player_prediction@@YAXJPBUs_player_prediction@@@Z
void simulation_game_process_player_prediction(long player_index, const s_player_prediction *player_prediction)
{
    if (player_prediction->predicted_gamestate_index != -1)
    {
        long object_index = simulation_gamestate_entity_get_object_index(player_prediction->predicted_gamestate_index);
        if (object_index != -1)
        {
            unit_datum *object = u_networkinglibxbox_simulation_game_interface_object_get_and_verify_type(object_index, ~0UL);
            bool valid = false;
            if (game_engine_is_player_in_edit_mode(player_index, 0, 0))
                valid = true;
            else if ((1 << object->object.object_type) & _object_mask_unit)
            {
                if (object->unit.player_index == player_index && !(bool)((object->object.damage_flags >> _object_dead_bit) & 1))
                    valid = true;
                else if (object->unit.motion_control_unit_index != -1)
                {
                    unit_datum *driver = u_networkinglibxbox_simulation_game_interface_object_get_and_verify_type(object->unit.motion_control_unit_index, _object_mask_unit);
                    if (driver->unit.player_index == player_index)
                        valid = true;
                }
            }
            if (((1 << object->object.object_type) & _object_mask_unit) && action_executing(object_index, _action_melee_player) &&
                !u_networkinglibxbox_simulation_game_interface_unit_control_get(object)->morph_propagate)
                valid = false;
            long player_unit = u_networkinglibxbox_simulation_game_interface_player_get(player_index)->unit_index;
            if (player_unit != -1 &&
                u_networkinglibxbox_simulation_game_interface_object_get_and_verify_type(player_unit, _object_mask_unit)->unit.control_context_identifier != player_prediction->control_context_identifier)
            {
                long edited_object_index = -1;
                if (!game_engine_is_player_in_edit_mode(player_index, &edited_object_index, 0) || edited_object_index != object_index)
                    valid = false;
            }
            valid = valid && object->object.parent_object_index == -1;
            if (valid)
                u_networkinglibxbox_simulation_game_interface_apply_predicted_object(object_index,
                    &player_prediction->position, &player_prediction->forward, &player_prediction->up, &player_prediction->translational_velocity, &player_prediction->angular_velocity);
        }
    }
}

extern "C" {
// @address 0x83d748 c_simulation_sandbox_engine_globals_definition::next_available_update_bit
long c_simulation_sandbox_engine_globals_definition::next_available_update_bit;
}
