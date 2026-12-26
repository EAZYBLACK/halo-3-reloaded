// ailibxbox/ai_vehicles.obj: from the records 0xae098 0xb5580 0xb56d0 0xb5870 0xb5978 0xb5a38 0x519360 0x519440 0x519570 0x519790 0x519920 0x519cf8 0x519e98 0x51a030 0x51a178 0x51a2d0 0x51a388 0x51a480 0x51a4f8 0x51a6d8 0x51a838 0x51a9d8 0x51acf0 0x51ae28 0x51aef8 0x51af98 0x51b100 0x51b1d8 0x51b3b8 0x51b420 0x51b4b8 0x51b568
#include "tag_files/tag_groups.h"
#include "memory/data.h"
#include "units/unit_seat_flags.h"
#include "units/unit_seat_helpers.h"
#include "game/game_time_inline.h"
#include "game/game_time_inlines.h"
#include "game/game_globals_inline.h"
#include "ai/ai_dialogue.h"
#include "math/real_math_constants.h"
#include "ai/actor_queries.h"
#include "ai/ai_information_data.h"
#include "ai/ai_player_types.h"
#include "units/unit_seat.h"
#include "units/vehicle_datum.h"
#include <string.h>
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "objects/object_datum.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "game/game_types.h"
#include "game/game_globals_storage.h"
#include "units/vehicle_types.h"
#include "units/unit_passenger_iterator.h"
#include "units/motor_enums.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_state.h"
#include "ai/actor_globals.h"
#include "ai/squad_types.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include "ai/actors.h"
#include "objects/objects.h"
#include "units/units.h"
#include "ai/actor_dynamic_firing_position.h"
#include "ai/actor_perception.h"
#include "ai/ai_player.h"
#include "ai/ai_vehicles.h"
#include "ai/ai_vehicle_enterable.h"
#include "ai/prop_dialogue.h"
#include "ai/props.h"
#include "ai/squads.h"
#include "units/vehicles.h"
#include "ai/character_definitions.h"
#include "ai/character_properties_types.h"
#include "game/game_allegiance.h"
#include "game/player_types.h"
#include "math/real_math_types.h"
#include "ai/seat_entry_info_types.h"
#include "ai/squad_array_types.h"
#include "cache/cache_files.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "ai/actor_datum.h"
#include "units/unit_definitions.h"
#include "units/unit_seat_source.h"
#include "ai/ai_player_tls.h"
#include "units/vehicle_definitions.h"
#include "ai/dialogue_event.h"
#include "math/real_constant_pool_ten.h"
#include "ai/objective_definitions.h"
#include "ai/actor_firing_position.h"
#include "ai/dialogue_event_types.h"
#include "ai/squad_area_iterator.h"
// @flags /TP /O2
// @rdata 0x820341bc
static const float k_ai_vehicle_maximum_pickup_speed_squared = 0.25f;
// @rdata 0x82022550
static const float k_ai_vehicle_seat_close_distance = 1.1f;
// @rdata 0x82022570
static const float k_ai_vehicle_seat_can_enter_dot = 0.6f;
// @rdata 0x82022578
static const float k_ai_vehicle_seat_zero = 0.0f;
// @rdata 0x82022e14
static const float k_ai_vehicle_seat_aligned_distance = 0.4f;
// @address 0x534b60 ?ai_vehicle_reserve_seat@@YA_NJJJM@Z
// @address 0x533fb8 ?actor_attach_to_seat@@YAXJJFM_N@Z
// @address 0x534c98 ?ai_vehicle_cancel_reservation@@YA_NJ@Z
// @address 0x533b38 ?actor_handle_vehicle_detach@@YAXJJJF@Z
// @address 0x36a7c0 ?vehicle_get_driver_seat@@YAFJPAJ@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0xab0e0 ?normalize3d@@YAMPATreal_vector3d@@@Z
// @address 0xac870 ?game_team_is_ally@@YA_NW4e_game_team@@0@Z
// @address 0xb18b0 ?vehicle_is_flipped@@YA_NJ@Z
// @address 0xb9328 ?vehicle_get_type@@YA?AW4e_vehicle_type@@J@Z
// @address 0xbdf30 ?character_definition_movement_properties_get@@YAPAUcharacter_movement_properties@@J@Z
// @address 0xbe458 ?normalize2d@@YAMPATreal_vector2d@@@Z
// @address 0xbf7d0 ?prop_state_get@@YAPAUprop_state@@PBUprop_ref_datum@@@Z
// @address 0xcbcd0 ?actor_unit_control_crouch@@YAXJ_N@Z
// @address 0x51a530 ?actor_set_active@@YA_NJ_N@Z
// @address 0x574020 ?actor_dynamic_firing_set_support_object@@YAXJJ@Z
// @address 0xac7d8 ?game_team_is_enemy@@YA_NW4e_game_team@@0@Z
// @address 0xe8fc0 ?unit_get_best_seat_entrance_animation@@YAJJJFPATreal_point3d@@0@Z
// @address 0x5346a8 ?ai_unit_get_seat_score@@YAMJJFM_N@Z

struct unit_seat_source;
struct s_task;
struct seat_entry_info;
enum e_unit_seat_flags;

extern "C" {
struct s_data_array;
}

namespace {
static __forceinline vehicle_datum *ai_vehicle_unit_get(long unit_index)
{
    return (vehicle_datum *)object_header_get(unit_index)->datum;
}
static __forceinline const unit_definition *ai_vehicle_definition_get(long definition_index)
{
    return (const unit_definition *)tag_get(0, definition_index);
}
static __forceinline bool ai_vehicle_flag_test(unsigned long flags, int bit)
{
    bool result = (flags & (1 << bit)) != 0;
    return result;
}
static __forceinline bool ai_vehicles_flag_test_rotl(unsigned long flags, int bit)
{
    bool result = (bool)(_rotl(flags, 32 - bit) & 1);
    return result;
}
}

extern "C" {
}
namespace {
const float ai_vehicles_attach_delay = 1.0f;
const float ai_vehicles_force_attach_delay = 0.5f;
const float ai_vehicles_pickup_wait_delay = 2.0f;
const float ai_vehicles_reservation_expire_delay = 5.0f;
}


// @address 0xc54b8 ?ai_vehicle_occupied_by_enemy@@YA_NJW4e_game_team@@@Z
bool ai_vehicle_occupied_by_enemy(long vehicle_index, e_game_team team_index)
{
    bool result = false;
    c_multi_unit_passenger_iterator iterator;
    iterator.begin(vehicle_index);
    while (iterator.next()) {
        vehicle_datum *passenger = ai_vehicle_unit_get(iterator.m_passenger_unit_index);
        if ((passenger->unit.actor_index != -1 || passenger->unit.player_index != -1)
            && (unsigned char)game_team_is_enemy((e_game_team)passenger->unit.team_index, team_index)) {
            short seat_index = passenger->unit.parent_seat_index;
            vehicle_datum *parent = ai_vehicle_unit_get(iterator.m_passenger_parent_unit_index);
            const unit_definition *definition = ai_vehicle_definition_get(parent->object.definition_index);
            if (seat_index >= 0 && seat_index < definition->seats.s_tag_block::count) {
                const unit_seat *seat = &((unit_seat *)definition->seats.address)[iterator.m_passenger_seat_index];
                if (!ai_vehicle_flag_test(seat->flags, _unit_seat_boarding_bit)) {
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}

long ai_get_root_vehicle(long vehicle_index)
{
    long current = vehicle_index;
    if ((int)vehicle_index != -1) {
        do {
            object_datum *object = object_header_get(current)->datum;
            bool linked = (object->flags >> _object_created_with_parent_bit) & 1;
            if (!linked) {
                break;
            }
            current = object->parent_object_index;
        } while (current != 0xffffffff);
    }
    if (object_header_get(current)->object_type != _object_type_vehicle) {
        return vehicle_index;
    }
    return current;
}

short ai_vehicle_get_num_flip_actors(long vehicle_index)
{
  object_datum *object = object_header_get(vehicle_index)->datum;
  vehicle_definition *definition = (vehicle_definition *)tag_get(0, object->definition_index);
  return definition->physics.vehicle_size > 0 ? 2 : 1;
}


struct seat_entry_info;



static __forceinline short ai_vehicles_player_index_get(long player_index)
{
    short result = -1;
    for (long index = 0; index < 4; ++index) {
        if (tls_ai_players()[index].player_index == player_index) {
            result = (short)index;
            break;
        }
    }
    return result;
}
// @address 0xe9158 ?unit_has_seat_entrance_animation@@YA_NJJF@Z

// @address 0xc5760 ?ai_unit_seat_allowed@@YA_NJJFW4e_game_team@@@Z
bool ai_unit_seat_allowed(long actor_index, long unit_index, short seat_index, e_game_team team_index)
{
    bool result = false;
    if (!ai_unit_seat_disallowed(actor_index, unit_index, seat_index, team_index)) {
        long current_unit_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->unit_index;
        if (current_unit_index != -1) {
            vehicle_datum *current_unit = ai_vehicle_unit_get(current_unit_index);
            if (seat_index == current_unit->unit.parent_seat_index && unit_index == current_unit->object.parent_object_index) {
                result = true;
            } else if (unit_has_seat_entrance_animation(current_unit_index, unit_index, seat_index)) {
                result = true;
            }
        }
    }
    return result;
}

// @address 0xc5820 ?ai_unit_seat_disallowed@@YA_NJJFW4e_game_team@@@Z
bool ai_unit_seat_disallowed(long actor_index, long unit_index, short seat_index, e_game_team team_index)
{
    bool result = false;
    long actor_unit_index = -1;
    long occupant_index = -1;
    actor_datum *actor = 0;
    vehicle_datum *unit = ai_vehicle_unit_get(unit_index);
    if (ai_vehicles_flag_test_rotl(unit->object.damage_flags, _object_dead_bit)) {
        result = true;
    } else {
        if (seat_index >= 0 && seat_index < 64
            && object_header_get(unit_index)->object_type == _object_type_vehicle)
            occupant_index = ::unit_seat_get_occupant(unit_index, seat_index);
        if (!game_is_campaign() || !(unsigned char)game_team_is_enemy(team_index, _campaign_team_player)) {
            for (short player_index = 0; player_index < 4; ++player_index) {
                ai_player_state *state = &tls_ai_players()[player_index];
                if (state->player_index != -1 && state->recent_vehicle_index == unit_index
                    && state->recent_seat_index == seat_index && (short)state->recent_vehicle_ticks > 0) {
                    player_datum *player = datum_get<player_datum>(tls_player_data(), state->player_index);
                    if (!(unsigned char)game_team_is_enemy(team_index, (e_game_team)player->configuration.host.team_index)) {
                        result = true;
                        goto done;
                    }
                }
            }
            if (occupant_index != -1 && ai_vehicle_unit_get(occupant_index)->unit.player_index != -1) {
                result = true;
                goto done;
            }
        }
        if (actor_index != -1) {
            actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            actor_unit_index = actor->unit_index;
            if ((short &)actor->attached_seat_index_unsigned == seat_index && actor->attached_seat_unit_index == unit_index
                && actor->attachment_status >= _vehicle_attachment_locked && (actor->vehicle_flags & FLAG(_vehicle_memory_scripted_entry_bit)))
                goto done;
        }
        if (seat_index >= 0 && seat_index < 64
            && object_header_get(unit_index)->object_type == _object_type_vehicle) {
            vehicle_datum *vehicle = (vehicle_datum *)unit;
            if (vehicle->vehicle.disallowed_seats[seat_index >> 5] & (1 << (seat_index & 31))) {
                result = true;
                if (actor && (short &)actor->attached_seat_index_unsigned == seat_index && actor->attached_seat_unit_index == unit_index)
                    result = false;
            }
            if (!result) {
                long reservation_index = ::ai_vehicle_get_reservation(unit_index, seat_index, team_index);
                if (occupant_index != -1 && occupant_index != actor_unit_index) {
                    result = true;
                    goto done;
                }
                else if (reservation_index != -1 && reservation_index != actor_index) {
                    actor_datum *reservation_actor = datum_get<actor_datum>(tls_actor_data(), reservation_index);
                    if (reservation_actor->attachment_status >= _vehicle_attachment_locked) {
                        result = true;
                        goto done;
                    }
                }
            }
        }
        if (!result && actor && actor->recent_vehicle_disallow_ticks > 0
            && actor->recent_vehicle_index == unit_index && actor->recent_seat_index == seat_index)
            result = true;
    }
done:
    return result;
}

// @address 0x533280 ?actor_handle_seat_exit@@YAXJJFPAW4e_motor_program@@@Z
void actor_handle_seat_exit(long actor_index, long vehicle_index, short seat_index, e_motor_program *motor_program)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if ((short &)actor->attached_seat_index_unsigned == seat_index && actor->attached_seat_unit_index == vehicle_index) {
        actor->attachment_status = _vehicle_attachment_recent;
        actor->attachment_recent_ticks = 0;
        actor->vehicle_flags &= ~FLAG(_vehicle_memory_scripted_entry_bit);
    }
    if (motor_program)
        *motor_program = _motor_program_none;
    if (object_header_get(vehicle_index)->object_type == _object_type_vehicle) {
        actor_unit_control_crouch(actor_index, false);
        if (motor_program && vehicle_get_type(vehicle_index) == _vehicle_type_human_plane) {
            character_movement_properties *movement = character_definition_movement_properties_get(actor->character_index);
            if (movement && actor->unit_index != -1
                && object_header_get(actor->unit_index)->object_type == _object_type_biped
                && (movement->flags & FLAG(_character_movement_has_flying_mode)) != 0)
                *motor_program = _motor_program_biped_flying;
        }
    }
}



// @address 0x5331a0 ?actor_handle_seat_entry@@YAXJJF@Z
void actor_handle_seat_entry(long actor_index, long parent_unit_index, short parent_seat_index)
{
    if (tls_actor_globals()->ai_initialized_for_map
        && object_header_get(parent_unit_index)->object_type == _object_type_vehicle) {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        if (!::unit_seat_test_flag(parent_unit_index, parent_seat_index, _unit_seat_boarding_bit)) {
            long root_vehicle = ai_get_root_vehicle(parent_unit_index);
            if ((short)ai_vehicle_seat_count(root_vehicle, 0) > 1)
                actor_dialogue_event(actor_index, _dialogue_vehicle_enter, root_vehicle, NULL);
        }
        actor_unit_control_crouch(actor_index, false);
        memset(&actor->turn, 0, sizeof(actor->turn));
        actor->turn.turn_index = -1;
    }
}

// @address 0x228ac literal_10_0f
struct character_vehicle_properties;
// @address 0xc6450 ?character_vehicle_properties_get@@YAPAUcharacter_vehicle_properties@@JJ@Z
// @address 0x568358 ?squad_adoption_distance_to_actor@@YAMJJF@Z

namespace {
}

// @address 0x533b38 ?actor_handle_vehicle_detach@@YAXJJJF@Z
void actor_handle_vehicle_detach(long actor_index, long vehicle_index, long parent_unit_index, short parent_seat_index)
{
    if (!tls_actor_globals()->ai_initialized_for_map)
        return;
    object_header_datum *entry = object_header_get(vehicle_index);
    if (entry->object_type != _object_type_vehicle)
        return;
    vehicle_datum *vehicle = (vehicle_datum *)entry->datum;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (vehicle_get_type(vehicle_index) != _vehicle_type_turret || vehicle->object.parent_object_index != -1) {
        character_vehicle_properties *properties =
            (character_vehicle_properties *)character_vehicle_properties_get(actor_index, vehicle->object.definition_index);
        if (properties != 0 && actor->prevehicle_squad_index != -1
            && (properties->flags & FLAG(_character_vehicle_exiting_units_assume_prevehicle_squad)) != 0) {
            actor_change_squad(actor_index, (short)actor->prevehicle_squad_index);
        } else if (actor->prevehicle_squad_index != -1
                   && squad_adoption_distance_to_actor(actor->prevehicle_squad_index, actor_index, _squad_area_infantry)
#if defined(_XBOX) && !defined(__clang__)
                          // match: 0x533b38: 10.0f loads off the 0x82022850 GPR base (literal: fr31, savegpr 24->25)
                          < literal_10_0f[0])
#else
                          < 10.0f)
#endif
        {
            actor_change_squad(actor_index, (short)actor->prevehicle_squad_index);
        } else if (vehicle->vehicle.squad_index == -1
                   || squad_adoption_distance_to_actor(vehicle->vehicle.squad_index, actor_index, _squad_area_infantry)
#if defined(_XBOX) && !defined(__clang__)
                          >= literal_10_0f[0])
#else
                          >= 10.0f)
#endif
        {
            actor->squad_limbo = true;
            actor->squad_adoption_attempts = 0;
            actor->squad_adoption_timeout = (short)game_seconds_integer_to_ticks(2);
            actor_dynamic_firing_set_support_object(actor_index, vehicle_index);
        }
    }
    if (!actor->squad_limbo)
        actor->prevehicle_squad_index = -1;
    actor->recent_seat_index = parent_seat_index;
    actor->recent_vehicle_index = parent_unit_index;
    actor->recent_vehicle_exit_ticks = (short)game_seconds_integer_to_ticks(15);
}

// @address 0x533cd8 ?ai_handle_driver_change@@YAXJ@Z
void ai_handle_driver_change(long parent_unit_index)
{
    if (tls_actor_globals()->ai_initialized_for_map) {
        vehicle_datum *vehicle = ai_vehicle_unit_get(parent_unit_index);
        long child_index = vehicle->object.first_child_object_index;
        while (child_index != -1) {
            vehicle_datum *child = ai_vehicle_unit_get(child_index);
            if (((1 << child->object.object_type) & _object_mask_unit) != 0 && child->unit.parent_seat_index == -1) {
                const unit_definition *definition = ai_vehicle_definition_get(child->object.definition_index);
                if (definition->automatic_spawn_character.index != -1) {
                    if (vehicle->unit.motion_control_unit_index != -1) {
                        vehicle_datum *controller = ai_vehicle_unit_get(vehicle->unit.motion_control_unit_index);
                        if (child->unit.actor_index != -1
                            && datum_get<actor_datum>(tls_actor_data(), child->unit.actor_index)->team_index != controller->unit.team_index)
                            ::actor_delete(child->unit.actor_index, false);
                        if (child->unit.actor_index == -1) {
                            short squad_index = -1;
                            if (controller->unit.actor_index != -1)
                                squad_index = (short)datum_get<actor_datum>(tls_actor_data(), controller->unit.actor_index)->squad_index;
                            long actor_index = ::actor_create(child_index, definition->automatic_spawn_character.index, (short)squad_index, false);
                            if (actor_index != -1) {
                                actor_set_active(actor_index, true);
                                actor_set_team(actor_index, (short)controller->unit.team_index);
                            }
                        }
                    } else if (child->unit.actor_index != -1) {
                        ::actor_delete(child->unit.actor_index, false);
                    }
                }
            }
            child_index = child->object.next_object_index;
        }
    }
}

void actor_attach_to_seat(long actor_index, long unit_index, short seat_index, float score, bool scripted)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (unit_index == actor->attached_seat_unit_index && seat_index == (short &)actor->attached_seat_index_unsigned)
    {
        if (unit_index != -1 && seat_index != -1)
        {
            if (scripted)
            {
                ::actor_handle_seat_attach(actor_index, unit_index, seat_index);
                actor->attachment_status = _vehicle_attachment_locked;
                actor->attached_seat_score = FLT_MAX;
            }
            if (scripted)
                actor->vehicle_flags |= FLAG(_vehicle_memory_scripted_entry_bit);
            else
                actor->vehicle_flags &= ~FLAG(_vehicle_memory_scripted_entry_bit);
        }
    }
    else
    {
        ai_vehicle_cancel_reservation(actor_index);
        actor->attached_seat_unit_index = -1;
        (short &)actor->attached_seat_index_unsigned = -1;
        if (seat_index != -1)
        {
            ai_vehicle_reserve_seat(actor_index, unit_index, seat_index, score);
            if (scripted)
            {
                ::actor_handle_seat_attach(actor_index, unit_index, seat_index);
                actor->attachment_status = _vehicle_attachment_locked;
                actor->attached_seat_score = FLT_MAX;
                actor->attachment_locked_ticks = 0;
            }
            if (scripted)
                actor->vehicle_flags |= FLAG(_vehicle_memory_scripted_entry_bit);
            else
                actor->vehicle_flags &= ~FLAG(_vehicle_memory_scripted_entry_bit);
        }
    }
}

// @address 0x533e70 ?actor_attach_to_vehicle@@YAXJJ_N@Z
void actor_attach_to_vehicle(long actor_index, long vehicle_index, bool scripted)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (vehicle_index != actor->attached_vehicle_index) {
        float attach_delay = scripted ? ai_vehicles_force_attach_delay : ai_vehicles_attach_delay;
        long old_vehicle_index = actor->attached_vehicle_index;
        long old_seat_reservation_index = actor->attached_seat_unit_index;
        short old_seat_index = (short &)actor->attached_seat_index_unsigned;

        ai_vehicle_cancel_reservation(actor_index);
        if (actor->dynamic_firing_set_support_object_index == actor->attached_vehicle_index)
            actor_dynamic_firing_set_support_object(actor_index, -1);

        actor->attachment_recent_ticks = 0;
        actor->attachment_pending_ticks = (short)game_seconds_to_ticks_round(attach_delay);
        actor->attached_vehicle_index = vehicle_index;
        actor->attached_seat_unit_index = -1;
        (short &)actor->attached_seat_index_unsigned = -1;
        actor->vehicle_flags = 0;
        if (scripted)
            actor->vehicle_flags |= FLAG(_vehicle_memory_scripted_entry_bit);

        if (vehicle_index == -1) {
            if (actor->attachment_status >= _vehicle_attachment_recent)
                actor_handle_vehicle_detach(actor_index, old_vehicle_index, old_seat_reservation_index, old_seat_index);
            actor->attachment_status = _vehicle_attachment_none;
        } else {
            actor->attachment_status = _vehicle_attachment_pending;
            actor->attachment_failure_ticks = 0;
        }
    }
}

// @address 0x534110 ?ai_vehicle_choose_seat@@YA_NJ@Z
bool ai_vehicle_choose_seat(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    unit_seat_source seats[64];
    short seat_count = unit_get_all_seats(actor->attached_vehicle_index, seats, 64);
    seat_entry_info entry;
    bool found = ai_vehicle_find_seat(actor_index, actor->attached_vehicle_index, seats, seat_count, &entry);
    if (found) {
        actor_attach_to_seat(actor_index, entry.unit_index, entry.seat_index, entry.score, false);
    } else if ((unsigned short)(short &)actor->attached_seat_index_unsigned != 0xffff) {
        actor_attach_to_seat(actor_index, -1, -1, 0.0f, false);
    }
    return found;
}

// @address 0x5341c8 ?ai_vehicle_lock_actors@@YAXJW4e_game_team@@@Z
void ai_vehicle_lock_actors(long vehicle_index, e_game_team team_index)
{
    unit_seat_source seats[64];
    short seat_count = unit_get_all_seats(vehicle_index, seats, 64);
    for (short seat_index = 0; seat_index < seat_count; ++seat_index) {
        const unit_seat *seat = (const unit_seat *)seats[seat_index].seat;
        if (!ai_vehicles_flag_test_rotl(seat->flags, _unit_seat_boarding_bit)) {
            short local_seat = seats[seat_index].seat_index;
            long seat_unit_index = seats[seat_index].unit_index;
            long reservation = ::ai_vehicle_get_reservation(seat_unit_index, local_seat, team_index);
            if (reservation != -1) {
                actor_datum *reserved_actor = datum_get<actor_datum>(tls_actor_data(), reservation);
                if (reserved_actor->attachment_status == _vehicle_attachment_pending) {
                    actor_handle_seat_attach(reservation, seat_unit_index, local_seat);
                    short reserved_flags = reserved_actor->vehicle_flags;
                    reserved_actor->attachment_status = _vehicle_attachment_locked;
                    reserved_actor->attachment_locked_ticks = 0;
                    reserved_actor->vehicle_flags = reserved_flags & ~FLAG(_vehicle_memory_attach_failed_bit);
                }
            }
        }
    }
}

// @address 0x5342c0 ?ai_vehicle_check_seat@@YA_NJPAUseat_entry_info@@@Z
bool ai_vehicle_check_seat(long actor_index, seat_entry_info *seat_entry)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    memset(seat_entry, 0, sizeof(*seat_entry));
    if ((unsigned short)(short &)actor->attached_seat_index_unsigned != 0xffff)
        result = ::ai_vehicle_evaluate_seat(actor_index, actor->attached_seat_unit_index, (short &)actor->attached_seat_index_unsigned, false, seat_entry);
    return result;
}

// @address 0x534338 ai_vehicle_find_seat
// match: 0x534338: pointer __restrict qualifier prevents alias reload
extern "C" bool ai_vehicle_find_seat(long actor_index, long vehicle_unit_index, unit_seat_source *seat_array, short num_seats, seat_entry_info * __restrict info)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (actor->root_vehicle_index != -1) {
        if (actor->root_vehicle_index == vehicle_unit_index && actor->unit_index != -1) {
            vehicle_datum *unit = ai_vehicle_unit_get(actor->unit_index);
            info->preference = 1.0f;
            info->correct_facing = true;
            info->score = 1.0f;
            info->within_range = true;
            info->entry_facing = actor->facing_vector;
            info->could_fake = true;
            info->entry_point = actor->position.body_position;
            info->seat_index = unit->unit.parent_seat_index;
            info->unit_index = unit->object.parent_object_index;
            result = true;
        }
    } else {
        seat_entry_info best;
        best.preference = 0.0f;
        best.score = 0.0f;
        for (short i = 0; i < num_seats; ++i) {
            seat_entry_info candidate;
            const unit_seat *seat = (const unit_seat *)seat_array[i].seat;
            if (ai_vehicles_flag_test_rotl(seat->flags, _unit_seat_boarding_bit))
                continue;
            if (!::ai_vehicle_evaluate_seat(actor_index, seat_array[i].unit_index, seat_array[i].seat_index, false, &candidate))
                continue;
            if (candidate.preference <= 0.0f)
                continue;
            float candidate_score = candidate.score;
            if (candidate_score <= best.score)
                continue;
            if (candidate.preference < best.preference)
                continue;
            best = candidate;
            result = true;
        }
        if (result)
            *info = best;
    }
    return result;
}

// 0x51acf0
bool ai_vehicle_reserve_seat(long actor_index, long vehicle_index, long seat_index, float score)
{
    bool result = false;
    if (seat_index >= 0 && seat_index < 64) {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        vehicle_datum *vehicle = (vehicle_datum *)object_header_get(vehicle_index)->datum;
        bool ally = actor->team_index == _campaign_team_player || game_team_is_ally((e_game_team)actor->team_index, _campaign_team_player);
        long reserved = ::ai_vehicle_get_reservation(vehicle_index, seat_index, (e_game_team)actor->team_index);
        if (reserved != -1) {
            actor_datum *previous = datum_get<actor_datum>(tls_actor_data(), reserved);
            ai_vehicle_cancel_reservation(reserved);
            (short &)previous->attached_seat_index_unsigned = -1;
            previous->attached_seat_unit_index = -1;
            if (previous->attachment_status >= _vehicle_attachment_recent) {
                previous->attachment_status = _vehicle_attachment_recent;
                previous->vehicle_flags = previous->vehicle_flags & ~FLAG(_vehicle_memory_scripted_entry_bit);
                previous->attachment_recent_ticks = 0;
            }
        }
        result = true;
        vehicle->vehicle.reserved_seats[(!ally) * 64 + seat_index] = actor_index;
        actor->attached_seat_score = score;
        (short &)actor->attached_seat_index_unsigned = (short)seat_index;
        actor->attached_seat_unit_index = vehicle_index;
    }
    return result;
}

// 0x51ae28
bool ai_vehicle_cancel_reservation(long actor_index)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    short seat_index = (short &)actor->attached_seat_index_unsigned;
    if (seat_index >= 0 && seat_index < 64) {
        vehicle_datum *vehicle = (vehicle_datum *)object_header_get(actor->attached_seat_unit_index)->datum;
        bool ally = actor->team_index == _campaign_team_player || game_team_is_ally((e_game_team)actor->team_index, _campaign_team_player);
        vehicle->vehicle.reserved_seats[(!ally) * 64 + seat_index] = -1;
        result = true;
    }
    return result;
}



// @address 0x534518 ai_unit_get_seat_preference
float ai_unit_get_seat_preference(int unit_index, short seat_index, unsigned char driver_seat_filled, unsigned char other_actors_available, unsigned char scary_actors_present)
{
    object_header_datum *header = object_header_get(unit_index);
    object_datum *object = header->datum;
    unit_definition *definition = (unit_definition *)tag_get(0, object->definition_index);
    const unit_seat *seat = &((const unit_seat *)definition->seats.address)[seat_index];
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x534518: seat weights load off the k_real_constant_pool base held in r29 (literals: fr31 spill, savegpr 24->25)
    float base = k_real_constant_pool[200];
#else
    float base = 0.0f;
#endif
    if (vehicle_get_type(unit_index) == _vehicle_type_turret && ((unsigned char)((seat->flags >> _unit_seat_is_gunner_bit) & 1)) != 0)
#if defined(_XBOX) && !defined(__clang__)
        return k_real_constant_pool[2193];
#else
        return 9.0f;
#endif
    unsigned int flags = seat->flags;
    if (((unsigned char)((flags >> _unit_seat_is_driver_bit) & 1)) != 0) {
        if (object->object_type == _object_type_vehicle && ((unsigned char)((((const vehicle_definition *)definition)->flags >> _vehicle_ai_driver_enable_bit) & 1)) == 0)
            return base;
        if (((unsigned char)((flags >> _unit_seat_is_gunner_bit) & 1)) == 0 && other_actors_available == 0)
#if defined(_XBOX) && !defined(__clang__)
            return k_real_constant_pool[2102];
#else
            return 3.0f;
#endif
#if defined(_XBOX) && !defined(__clang__)
        return k_real_constant_pool[2074];
#else
        return 5.0f;
#endif
    }
    if (((unsigned char)((flags >> _unit_seat_is_gunner_bit) & 1)) != 0) {
        if (driver_seat_filled != 0) {
            if (scary_actors_present != 0)
#if defined(_XBOX) && !defined(__clang__)
                return k_real_constant_pool[8170];
#else
                return 4.0f;
#endif
#if defined(_XBOX) && !defined(__clang__)
            return k_real_constant_pool[405];
#else
            return 10.0f;
#endif
        }
        if (other_actors_available == 0)
            return base;
#if defined(_XBOX) && !defined(__clang__)
        return k_real_constant_pool[2102];
#else
        return 3.0f;
#endif
    }
    if (((unsigned char)((flags >> _unit_seat_boarding_bit) & 1)) == 0) {
        if (driver_seat_filled == 0)
            return base;
        if (scary_actors_present != 0)
#if defined(_XBOX) && !defined(__clang__)
            return k_real_constant_pool[624];
#else
            return 15.0f;
#endif
#if defined(_XBOX) && !defined(__clang__)
        return k_real_constant_pool[0];
#else
        return 1.0f;
#endif
    }
    return base;
}

// @address 0x534d68 ?ai_vehicle_get_reservation@@YAJJJW4e_game_team@@@Z
long ai_vehicle_get_reservation(long vehicle_index, long seat_index, enum e_game_team team_index)
{
    int result = -1;
    bool ally;
    if (((unsigned int)seat_index) <= 63)
    {
        ally = ((int)team_index) == _campaign_team_player || game_team_is_ally((e_game_team)((int)team_index), _campaign_team_player);
        vehicle_datum *vehicle = (vehicle_datum *)object_header_get(vehicle_index)->datum;
        result = vehicle->vehicle.reserved_seats[(!ally * 64) + ((unsigned int)seat_index)];
    }
    return result;
}

// @address 0x535290 ?ai_vehicle_seat_count@@YAFJ_N@Z
short ai_vehicle_seat_count(long vehicle_index, bool include_boarding_seats)
{
  short count = 0;
  short entry_count = 0;
  unit_seat_source entries[64];

  ::unit_get_all_seats_internal(vehicle_index, (unit_seat_source *)entries, (short *)(&entry_count), 64, false);
  for (short i = 0; i < entry_count; i++) {
    bool flag = (*(unsigned int *)entries[i].seat >> _unit_seat_boarding_bit) & 1;
    if (!flag)
      count++;
  }
  return count;
}

// @address 0x534e08 ?ai_vehicle_handle_allegiance_change@@YAXJ@Z
void ai_vehicle_handle_allegiance_change(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if ((unsigned short)(short &)actor->attached_seat_index_unsigned != 0xffff) {
        bool ally = actor->team_index == _campaign_team_player || game_team_is_ally((e_game_team)actor->team_index, _campaign_team_player);
        short seat_index = (short &)actor->attached_seat_index_unsigned;
        long unit_index = actor->attached_seat_unit_index;
        vehicle_datum *vehicle = (vehicle_datum *)ai_vehicle_unit_get(unit_index);
        long ally_reservation = vehicle->vehicle.reserved_seats[seat_index];
        long enemy_reservation = vehicle->vehicle.reserved_seats[seat_index + 64];
        bool cleared = false;
        if (ally_reservation == actor_index) {
            if (!ally) {
                vehicle->vehicle.reserved_seats[seat_index] = -1;
                cleared = true;
            }
        } else if (enemy_reservation == actor_index && ally) {
            vehicle->vehicle.reserved_seats[seat_index + 64] = -1;
            cleared = true;
        }
        if (cleared) {
            actor->attachment_status = _vehicle_attachment_pending;
            actor->vehicle_flags &= ~FLAG(_vehicle_memory_scripted_entry_bit);
            (short &)actor->attached_seat_index_unsigned = -1;
            actor->attached_seat_unit_index = -1;
            actor->attachment_recent_ticks = 0;
            actor->attachment_failure_ticks = 0;
            float attach_ticks = (float)tls_game_time_globals()->tick_rate * 0.5f;
            actor->attachment_pending_ticks = (short)(long)(attach_ticks + 0.5f);
        }
    }
}
// @address 0x534f70 ?ai_vehicle_seats_available@@YA_NJJ@Z
bool ai_vehicle_seats_available(long actor_index, long vehicle_index)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    unit_seat_source seats[64];
    short seat_count = unit_get_all_seats(vehicle_index, seats, 64);
    for (short seat_index = 0; seat_index < seat_count; ++seat_index) {
        const unit_seat *seat = (const unit_seat *)seats[seat_index].seat;
        if (!ai_vehicles_flag_test_rotl(seat->flags, _unit_seat_boarding_bit)) {
            short local_index = seats[seat_index].seat_index;
            long unit_index = seats[seat_index].unit_index;
            if (ai_unit_seat_allowed(actor_index, unit_index, local_index, (e_game_team)actor->team_index)) {
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x535328 ?ai_vehicle_get_num_reservations@@YAFJW4e_game_team@@_N@Z
short ai_vehicle_get_num_reservations(long vehicle_index, e_game_team team_index, bool locked)
{
    short count = 0;
    unit_seat_source seats[64];
    short seat_count = unit_get_all_seats(vehicle_index, seats, 64);
    for (short seat_index = 0; seat_index < seat_count; ++seat_index) {
        const unit_seat *seat = (const unit_seat *)seats[seat_index].seat;
        if (!ai_vehicles_flag_test_rotl(seat->flags, _unit_seat_boarding_bit)) {
            short seat_index_value = seats[seat_index].seat_index;
            long seat_unit_index = seats[seat_index].unit_index;
            long reservation = ::ai_vehicle_get_reservation(seat_unit_index, seat_index_value, team_index);
            if (reservation != -1)
                ++count;
        }
    }
    // match: 0x535328: value range assumption guides branch lowering
    __assume(team_index >= 0);
    return count;
}
// @address 0x535048 ?ai_vehicle_turret_valid_angle@@YA_NJJJ@Z
bool ai_vehicle_turret_valid_angle(long actor_index, long vehicle_index, long prop_ref_index)
{
    vehicle_datum *vehicle = ai_vehicle_unit_get(vehicle_index);
    const unit_definition *definition = ai_vehicle_definition_get(vehicle->object.definition_index);
    bool result = false;
    if (prop_ref_index != -1 && vehicle_get_type(vehicle_index) == _vehicle_type_turret) {
        if (ai_vehicle_flag_test(definition->flags, _unit_has_circular_aiming_angles_bit))
            result = true;
        else if (vehicle->object.parent_object_index != -1) {
            vehicle_datum *parent = ai_vehicle_unit_get(vehicle->object.parent_object_index);
            if (((1 << parent->object.object_type) & _object_mask_unit) != 0) {
                vehicle_datum *unit = parent;
                if (unit->unit.actor_index != -1 || unit->unit.motion_control_unit_index != -1)
                    result = true;
            }
        }
        if (!result) {
            const unit_seat *gunner_seat = 0;
            result = true;
            for (short seat_index = 0; seat_index < definition->seats.s_tag_block::count; ++seat_index) {
                const unit_seat *seat = &((unit_seat *)definition->seats.address)[seat_index];
                if (ai_vehicle_flag_test(seat->flags, _unit_seat_is_gunner_bit))
                    gunner_seat = seat;
            }
            if (gunner_seat) {
                prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), prop_ref_index);
                prop_state *state = prop_state_get(prop_ref);
                real_point3d origin;
                object_get_origin(vehicle_index, &origin);
                real_vector3d forward;
                ::object_get_orientation(vehicle_index, &forward, 0);
                forward.k = 0.0f;
                if (normalize3d(&forward) > 0.0f) {
                    real_vector3d direction;
                    const real_point3d *target = &state->body_position;
                    const real_point3d * source = &origin;
                    vector_from_points3d(source, target, &direction);
                    direction.k = 0.0f;
                    if (normalize3d(&direction) > 0.0f) {
                        float angle = signed_angle_between_vectors2d(&forward.xy, &direction.xy);
                        if (angle <= gunner_seat->yaw_minimum || angle > gunner_seat->yaw_maximum)
                            result = false;
                    }
                }
            }
        }
    }
    return result;
}

// the driver's seat reservation; the image places it under its record's symbol
// @address 0x535228 ?ai_vehicle_get_driver@@YAJJW4e_game_team@@@Z
long ai_vehicle_get_driver(long vehicle_index, enum e_game_team team_index)
{
    int result = -1;
    long seat_object = -1;
    int vehicle = ai_get_root_vehicle(vehicle_index);
    short seat = vehicle_get_driver_seat(vehicle, &seat_object);
    if (seat_object != -1)
        result = ::ai_vehicle_get_reservation(seat_object, seat, (e_game_team)((int)team_index));
    return result;
}



// This delta intentionally swaps x and y; only its magnitude is used.
static __forceinline real_vector3d *ai_vehicles_vector_from_points3d_swapped(const real_point3d *p0, const real_point3d *p1, real_vector3d *v)
{
    v->i = p1->y - p0->y;
    v->j = p1->x - p0->x;
    v->k = p1->z - p0->z;
    return v;
}
// @address 0xc5658 ai_vehicle_enterable
unsigned char ai_vehicle_enterable(unsigned short actor_index, int vehicle_index, float entry_distance, unsigned char check_distance)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    bool result = true;
    if (vehicle_is_flipped(vehicle_index)) {
        result = 0;
    } else if (check_distance) {
        real_point3d origin;
        real_vector3d delta;
        object_get_origin(vehicle_index, &origin);
        if (magnitude_squared3d(ai_vehicles_vector_from_points3d_swapped(&actor->position.body_position, &origin, &delta)) > entry_distance * entry_distance) {
            result = 0;
        } else {
            object_datum *object = object_header_get(vehicle_index)->datum;
            if (magnitude_squared3d(&object->translational_velocity) > k_ai_vehicle_maximum_pickup_speed_squared)
                result = 0;
        }
    }
    return result;
}


// @address 0xc5368 ?ai_vehicle_desirable@@YA_NJJ_N0@Z
bool ai_vehicle_desirable(long actor_index, long vehicle_index, bool check_turret, bool p3)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    vehicle_datum *vehicle = ai_vehicle_unit_get(vehicle_index);
    bool result = true;
    bool check_seats = p3;
    if (actor->root_vehicle_index == vehicle_index)
        check_seats = false;
    if (ai_vehicle_flag_test(vehicle->object.damage_flags, _object_dead_bit)) {
        result = false;
    } else if (ai_vehicle_occupied_by_enemy(vehicle_index, (e_game_team)actor->team_index)) {
        result = false;
    } else if (check_seats && !ai_vehicle_seats_available(actor_index, vehicle_index)) {
        result = false;
    } else if (check_turret && vehicle_get_type(vehicle_index) == _vehicle_type_turret
               && !ai_vehicle_turret_valid_angle(actor_index, vehicle_index, actor->target_prop_index)) {
        result = false;
    } else if (actor->squad_index != -1) {
        squad_datum *squad = datum_get<squad_datum>(tls_squad_data(), actor->squad_index);
        s_task *task = ::squad_get_task(squad);
        if (task != 0)
            result = (task->inhibitions & FLAG(_inhibit_vehicles_bit)) == 0;
    }
    return result;
}

// @address 0x533760 ?actor_handle_seat_attach@@YA_NJJF@Z
bool actor_handle_seat_attach(long actor_index, long parent_unit_index, short parent_seat_index)
{
    bool result = false;
    if (tls_actor_globals()->ai_initialized_for_map
        && object_header_get(parent_unit_index)->object_type == _object_type_vehicle) {
        bool is_driver = ::unit_seat_test_flag(parent_unit_index, parent_seat_index, _unit_seat_is_driver_bit);
        long root_vehicle_index = ai_get_root_vehicle(parent_unit_index);
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        vehicle_datum *vehicle = (vehicle_datum *)object_header_get(root_vehicle_index)->datum;
        result = true;
        if (actor->squad_limbo) {
            actor->squad_limbo = false;
        } else if (actor->squad_index != -1 && actor->prevehicle_squad_index == -1) {
            actor->prevehicle_squad_index = actor->squad_index;
        }
        if (actor->squad_index != vehicle->vehicle.squad_index) {
            if (vehicle_get_type(root_vehicle_index) != _vehicle_type_turret || vehicle->object.parent_object_index != -1) {
                bool compatible = is_driver;
                bool other_flag = false;
                if (!compatible) {
                    short driver_seat = ::unit_get_driver_seat(root_vehicle_index);
                    long reservation = ::ai_vehicle_get_reservation(root_vehicle_index, driver_seat, (e_game_team)actor->team_index);
                    if (reservation != -1
                        && datum_get<actor_datum>(tls_actor_data(), reservation)->attachment_status >= _vehicle_attachment_locked)
                        compatible = true;
                }
                if (!compatible) {
                    long driver_index = vehicle->unit.motion_control_unit_index;
                    if (driver_index != -1) {
                        unit_datum *driver = (unit_datum *)ai_vehicle_unit_get(driver_index);
                        if (driver->unit.player_index != -1
                            && !(unsigned char)game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)driver->unit.team_index)) {
                            compatible = true;
                            other_flag = true;
                        }
                    }
                }
                if (compatible) {
                    squad_datum *squad = 0;
                    if (vehicle->vehicle.squad_index != -1)
                        squad = datum_get<squad_datum>(tls_squad_data(), vehicle->vehicle.squad_index);
                    if (squad != 0
                        && !(unsigned char)game_team_is_enemy((e_game_team)squad->team_index, (e_game_team)actor->team_index)) {
                        actor_change_squad(actor_index, (short)vehicle->vehicle.squad_index);
                    } else if (is_driver) {
                        if (actor->squad_index == -1 && actor->prevehicle_squad_index != -1)
                            actor_change_squad(actor_index, (short)actor->prevehicle_squad_index);
                        if (actor->squad_index != -1)
                            squad_vehicle_change_squad(root_vehicle_index, actor->squad_index);
                    } else if (!other_flag) {
                        if (squad == 0)
                            actor_change_squad(actor_index, -1);
                        else
                            result = false;
                    }
                }
            }
        }
        if (result) {
            actor->recent_seat_index = -1;
            actor->recent_vehicle_index = -1;
            actor->recent_vehicle_exit_ticks = -1;
            actor->disallow_vehicle_exit_ticks = (short)(long)((float)tls_game_time_globals()->tick_rate * 10.0f + 0.5f);
            if (is_driver) {
                unit_seat_source seats[64];
                short seat_count = unit_get_all_seats(root_vehicle_index, seats, 64);
                for (short i = 0; i < seat_count; ++i) {
                    const unit_seat *seat = (const unit_seat *)seats[i].seat;
                    if (!ai_vehicles_flag_test_rotl(seat->flags, _unit_seat_boarding_bit)) {
                        short local_seat = seats[i].seat_index;
                        long seat_unit_index = seats[i].unit_index;
                        long reservation = ::ai_vehicle_get_reservation(seat_unit_index, local_seat, (e_game_team)actor->team_index);
                        if (reservation != -1) {
                            actor_datum *reserved = datum_get<actor_datum>(tls_actor_data(), reservation);
                            if (reserved->attachment_status >= _vehicle_attachment_recent && reserved->squad_index != actor->squad_index)
                                actor_change_squad(reservation, (short)actor->squad_index);
                        }
                    }
                }
            }
        }
    }
    return result;
}




static __forceinline actor_datum *ai_vehicles_evaluate_actor_get(long index)
{
    return datum_get<actor_datum>(tls_actor_data(), index);
}

// @address 0x534848 ?ai_vehicle_evaluate_seat@@YA_NJJF_NPAUseat_entry_info@@@Z
bool ai_vehicle_evaluate_seat(long actor_index, long unit_index, short seat_index, bool airborne, seat_entry_info *info)
{
    actor_datum *actor = ai_vehicles_evaluate_actor_get(actor_index);
    // match: 0x534848: pointer __restrict qualifier prevents alias reload
    seat_entry_info *__restrict evaluation = (seat_entry_info *)info;
    bool result = false;
    if (ai_unit_seat_allowed(actor_index, unit_index, seat_index, (e_game_team)actor->team_index)) {
        real_point3d start, entrance;
        if (unit_get_best_seat_entrance_animation(actor->unit_index, unit_index, seat_index, &start, &entrance) != -1) {
            float score = 0.0f;
            float distance = 0.0f;
            long root = ai_get_root_vehicle(unit_index);
            short driver_seat = ::unit_get_driver_seat(root);
            bool disallowed = ai_unit_seat_disallowed(-1, root, driver_seat, (e_game_team)actor->team_index);
            bool reserved = ai_vehicle_get_num_reservations(root, (e_game_team)actor->team_index, false) > ((short &)actor->attached_seat_index_unsigned != -1);
            float preference = ai_unit_get_seat_preference(unit_index, seat_index, reserved || disallowed, reserved, false);
            if (airborne) {
                float y = entrance.y - actor->position.body_position.y;
                float z = entrance.z - actor->position.body_position.z;
                float x = entrance.x - actor->position.body_position.x;
                distance = sqrtf(x * x + (z * z + y * y));
            } else {
                float x = entrance.x - actor->position.body_position.x;
                float y = entrance.y - actor->position.body_position.y;
                distance = sqrtf(y * y + x * x);
            }
            score = ai_unit_get_seat_score(actor_index, unit_index, seat_index, distance, false);
            long reservation = ::ai_vehicle_get_reservation(unit_index, seat_index, (e_game_team)actor->team_index);
            actor_datum *reservation_actor = 0;
            if (reservation != -1 && reservation != actor_index)
                reservation_actor = ai_vehicles_evaluate_actor_get(reservation);
            if (reservation == -1 || reservation == actor_index
                || score >= reservation_actor->attached_seat_score - preference) {
                if (evaluation) {
                    real_vector3d approach;
                    approach.i = start.x - entrance.x;
                    approach.j = start.y - entrance.y;
                    approach.k = k_ai_vehicle_seat_zero;
                    if (normalize2d(&approach.xy) == k_ai_vehicle_seat_zero)
                        approach = actor->facing_vector;
                    float dot = dot_product2d(&approach.xy, &actor->facing_vector.xy);
                    evaluation->correct_facing = dot > k_ai_vehicle_seat_can_enter_dot;
                    evaluation->within_range = distance < k_ai_vehicle_seat_aligned_distance;
                    evaluation->could_fake = distance < k_ai_vehicle_seat_close_distance && dot > k_ai_vehicle_seat_zero;
                    evaluation->preference = preference;
                    evaluation->score = score + preference;
                    evaluation->entry_facing = approach;
                    evaluation->entry_point = entrance;
                    evaluation->seat_index = seat_index;
                    evaluation->unit_index = unit_index;
                }
                result = true;
            }
        }
    }
    return result;
}

// @address 0x5333b0 ai_player_handle_seat_entry
extern "C" void ai_player_handle_seat_entry(long player_index, long parent_unit_index, short parent_seat_index)
{
    if (tls_actor_globals()->ai_initialized_for_map
        && object_header_get(parent_unit_index)->object_type == _object_type_vehicle) {
        ai_player_state *state = ai_player_state_get(player_index);
        if (state) {
            state->recent_vehicle_ticks = 0;
            state->recent_vehicle_index = -1;
            state->recent_seat_index = -1;
        }
        if (!::unit_seat_test_flag(parent_unit_index, parent_seat_index, _unit_seat_boarding_bit)
            && !::unit_seat_test_flag(parent_unit_index, parent_seat_index, _unit_seat_is_driver_bit)
            && !::unit_seat_test_flag(parent_unit_index, parent_seat_index, _unit_seat_is_gunner_bit)) {
            c_dialogue_event event(_dialogue_vehicle_enter, datum_get<player_datum>(tls_player_data(), player_index)->unit_index,
                parent_unit_index, -1, -1, 0);
            ai_dialogue_event(&event);
        }
        unit_seat_source seats[64];
        long team = datum_get<player_datum>(tls_player_data(), player_index)->configuration.host.team_index;
        short count = unit_get_all_seats(ai_get_root_vehicle(parent_unit_index), seats, 64);
        for (short index = 0; index < count; ++index) {
            short local_index = seats[index].seat_index;
            long unit_index = seats[index].unit_index;
            if (!ai_vehicles_flag_test_rotl(((unit_seat *)seats[index].seat)->flags, _unit_seat_boarding_bit)) {
                long reservation = ::ai_vehicle_get_reservation(unit_index, local_index, (e_game_team)team);
                if (reservation != -1) {
                    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), reservation);
                    if (actor->attachment_status == _vehicle_attachment_recent)
                        actor->attachment_recent_ticks = (short)game_seconds_to_ticks_round(ai_vehicles_reservation_expire_delay);
                }
            }
        }
    }
}

// @address 0x5335d0 ?ai_player_handle_seat_exit@@YAXJJF@Z
void ai_player_handle_seat_exit(long player_index, long parent_unit_index, short parent_seat_index)
{
    if (tls_actor_globals()->ai_initialized_for_map
        && object_header_get(parent_unit_index)->object_type == _object_type_vehicle) {
        ai_player_state *state = ai_player_state_get(player_index);
        short player_slot = ai_vehicles_player_index_get(player_index);
        if (state) {
            state->recent_vehicle_index = parent_unit_index;
            state->recent_seat_index = parent_seat_index;
            state->recent_vehicle_ticks = (short)game_seconds_to_ticks_round(3.0f);
            c_multi_unit_passenger_iterator iterator;
            iterator.begin(parent_unit_index);
            while (iterator.next()) {
                long actor_index = ai_vehicle_unit_get(iterator.m_passenger_unit_index)->unit.actor_index;
                if (actor_index != -1) {
                    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
                    actor->player_index_interested_unsigned = player_slot;
                    actor->player_interested_ticks = (short)game_seconds_to_ticks_round(ai_vehicles_pickup_wait_delay);
                    actor->player_uninterested_ticks = 0;
                }
            }
        }
    }
}
// @address 0x5346a8 ?ai_unit_get_seat_score@@YAMJJFM_N@Z
float ai_unit_get_seat_score(long actor_index, long vehicle_index, short seat_index, float distance, bool immediate)
{
    float score = 0.0f;
    bool immediate_value = immediate;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    object_datum *vehicle = object_header_get(vehicle_index)->datum;
    unit_definition *definition = (unit_definition *)tag_get(0, vehicle->definition_index);
    unit_seat *seat = &((unit_seat *)definition->seats.address)[seat_index];
    if (immediate_value || distance <= 30.0f) {
        if (actor->attached_seat_unit_index == vehicle_index && (short &)actor->attached_seat_index_unsigned == seat_index)
            score += 100.0f;
        else if (actor->attached_vehicle_index == ai_get_root_vehicle(vehicle_index) && actor->attachment_status >= _vehicle_attachment_locked)
            return 0.0f;
        if (::actor_get_standing(actor_index) == _actor_standing_leader && unit_seat_test_flag(vehicle_index, seat_index, _unit_seat_leader_preference))
            score += 100.0f;
        if (immediate_value)
            score += 1.0f;
        else
            score += 10.0f / (distance + 1.0f);
        long unit_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->unit_index;
        bool scary_weapon = false;
        if (unit_index != -1)
            scary_weapon = unit_has_scary_weapon(unit_index);
        if (scary_weapon) {
            bool gunner_seat = (seat->flags >> _unit_seat_is_gunner_bit) & 1;
            bool driver_seat = (seat->flags >> _unit_seat_is_driver_bit) & 1;
            if (!gunner_seat && !driver_seat)
                score *= 5.0f;
            else
                score *= 0.1f;
        }
    }
    return score;
}
