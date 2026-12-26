// blamlibxbox/player_training.obj: from the records 0xa8508 0x118080 0x223c78 0x223d60 0x223dc8 0x223e18 0x223e88 0x223e90 0x223e98 0x2240a0 0x2242a0 0x224338 0x2243b8 0x225308 0x225d50 0x225eb8 0x225f78 0x2260d0 0x226170 0x226188
// @flags /TP /O2 /Oc
#include "items/weapon_part_index_types.h"
#include "interface/chud/chud_manager.h"
#include "game/player_training_tls.h"
#include "game/player_training_externs.h"
#include "units/unit_seat.h"
#include "game/game_time_inline.h"
#include "interface/chud/chud_messaging.h"
#include "game/game.h"
#include "interface/c_player_profile.h"
#include "interface/controller_types.h"
#include "memory/data_types.h"
#include "memory/bit_vectors.h"
#include "game/game_globals_storage.h"
#include "game/game_time_types.h"
#include "game/player_types.h"
#include "objects/object_datum.h"
#include "objects/damage_inline.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "cache/restricted_memory_regions.h"
#include "game/game_allegiance.h"
#include "objects/objects.h"
#include "game/player_training.h"
#include "game/player_mapping_types.h"
#include "interface/chud/chud.h"
#include "interface/user_interface_text.h"
#include "items/weapons.h"
#include "units/vehicles.h"
#include "units/vehicle_definitions.h"
#include "interface/chud/chud_globals_definitions.h"
#include "units/unit_types.h"
#include "game/players.h"
#include "networking/online/voice_xenon.h"
#include "units/units.h"
#include "game/game_results_damage_type_description_types.h"
#include "items/weapon_interface_magazine_state_types.h"
#include "game/game_results_damage_breakdown_types.h"
#include "game/game_results.h"
#include "cseries/cseries.h"
// @address 0x234910 ?player_training_profile_data_set_completion_count@@YAXPAUs_player_training_profile_data@@JJ@Z

struct player_action;
struct s_player_training_user;
struct s_player_training_entry_data;
struct s_player_training_state;
enum e_game_team;

#include <string.h>
#include <stdlib.h>
#include <ppcintrinsics.h>
#include <math.h>

#include "math/real_math.h"

#include "simulation/player_action.h"

#include "game/player_training_types.h"

#include "game/player_training_globals_types.h"

enum e_training_data_save
{
    _training_data_save_to_profile_only = 0,
    _training_data_save_to_profile_and_disk = 1
};

#include "cutscene/cinematic_globals_types.h"
#include "cutscene/cinematics.h"
#include "interface/chud/chud_motion_sensor.h"
#include "interface/chud/chud_user_data_types.h"
#include "units/unit_passenger_iterator_types.h"
#include "items/weapon_interface_state_types.h"
#include "units/unit_seat_flags.h"
#include "objects/damage_reporting_types.h"
#include "units/motor_enums.h"

namespace {
struct s_player_training_globals_publisher
{
    static __forceinline void publish(void *allocation)
    {
        player_training_globals = (s_player_training_globals *)allocation;
    }
};
}

// @address 0x1201ed4 player_training_globals
__declspec(thread) s_player_training_globals *player_training_globals;

#include "game/player_access.h"

#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_region_members.h"
#include "cache/restricted_memory_regions_inline.h"
#include "multithreading/thread_tls.h"
#include "game/game_globals_inline.h"
#include "text/unicode.h"

#include "memory/datum_index.h"
#include "objects/object_type_access.h"
#include "game/player_training_constants.h"

static __forceinline long player_mapping_get_input_user(long player_index)
{
    long absolute_player_index = datum_index_to_absolute_index(player_index);
    return player_mapping_globals->player_input_user_mapping[absolute_player_index];
}

__forceinline bool c_recent_actions::did_player_recently_perform_action(long action_index, long max_time_ago)
{
    long time = game_time_get();
    bool result = false;
    for (long i = 0; i < 4; i++)
    {
        if (m_recent_actions[i].action == action_index && time - m_recent_actions[i].time < max_time_ago)
        {
            result = true;
            break;
        }
    }
    return result;
}

__forceinline void c_hold_watcher::check_action(long input_user_index, const player_action *action)
{
    if (action->action_context.interaction.type != m_current_interaction_type || action->action_context.interaction.object_index != m_current_interaction_object_index)
    {
        m_current_interaction_type = action->action_context.interaction.type;
        m_current_interaction_object_index = action->action_context.interaction.object_index;
        m_current_interaction_flags = action->action_context.interaction.pick_up_flags;
        m_primary_hold_fails = 0;
        m_secondary_hold_fails = 0;
    }
    if (m_current_interaction_type == _player_interaction_pick_up_weapon || m_current_interaction_type == _player_interaction_touch_device || m_current_interaction_type == _player_interaction_evict_from_vehicle || m_current_interaction_type == _player_interaction_enter_vehicle || m_current_interaction_type == _player_interaction_board_vehicle)
    {
        if (action->action_flags & FLAG(_player_action_primary_release_bit))
            m_primary_hold_fails++;
    }
    if (m_current_interaction_type == _player_interaction_pick_up_weapon)
    {
        if (action->action_flags & FLAG(_player_action_secondary_release_bit))
            m_secondary_hold_fails++;
    }
}

// @address 0xb82e8 ?player_training_examine_action@@YAXJPBUplayer_action@@@Z
void player_training_examine_action(long player_index, struct player_action const * action)
{
    player_datum *player = player_get(player_index);
    long input_user_index = player_mapping_get_input_user(player_index);
    if (input_user_index != NONE)
    {
        s_player_training_user *entry_data = &((s_player_training_user *)player_training_globals)[input_user_index];
        memcpy(&entry_data->previous_action, &entry_data->current_action, sizeof(player_action));
        memcpy(&entry_data->current_action, action, sizeof(player_action));
        if (player->unit_index != NONE)
        {
            unit_datum *unit = ((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit));
            if (unit->unit.parent_seat_index == NONE && action->desired_weapon_set.weapon_indices[0] != NONE &&
                action->desired_weapon_set.weapon_indices[0] != unit->unit.desired_weapon_set.weapon_indices[0])
            {
                entry_data->recently_switched_weapons_count++;
                entry_data->recently_switched_weapons_timer = (unsigned char)(2 * game_tick_rate());
            }
        }
        entry_data->hold_watcher.check_action(input_user_index, action);
    }
}

static __forceinline bool player_training_profile_union_bits(unsigned long *dst, const unsigned long *src)
{
    bool changed = 0;
    for (long i = 0; i < 2; ++i) {
        unsigned long old = dst[i];
        dst[i] |= src[i];
        changed |= dst[i] != old;
    }
    for (long i = 0; i < 2; ++i) {
        unsigned long old = dst[i + 2];
        dst[i + 2] |= src[i + 2];
        changed |= dst[i + 2] != old;
    }
    return changed;
}
// @address 0x234828 player_training_profile_merge
extern "C" inline bool player_training_profile_merge(s_training_profile *dst, const s_training_profile *src)
{
    bool changed = player_training_profile_union_bits(dst->bits, src->bits);
    dst->bits[4] |= src->bits[4];
    dst->bits[5] |= src->bits[5];
    dst->bits[6] |= src->bits[6];
    dst->bits[7] |= src->bits[7];
    return changed;
}

void player_training_profile_data_set_completion_count(
    s_player_training_profile_data *data, long training_index, long completion_count)
{
    bool low_bit = (completion_count & 1) != 0;
    bool high_bit = (completion_count & 2) != 0;
    if (low_bit)
        data->training_blob_bitvector_low[training_index >> 5] |= 1 << (training_index & 31);
    else
        data->training_blob_bitvector_low[training_index >> 5] &= ~(1 << (training_index & 31));
    if (high_bit)
        data->training_blob_bitvector_high[training_index >> 5] |= 1 << (training_index & 31);
    else
        data->training_blob_bitvector_high[training_index >> 5] &= ~(1 << (training_index & 31));
}

// @address 0x234978 ?player_training_initialize@@YAXXZ
void player_training_initialize()
{
    player_training_globals = (s_player_training_globals *)g_player_training_globals_allocator.reserve_memory(
        "player training globals", "globals", sizeof(s_player_training_globals), 0);
}

// @address 0x233de8 ?player_training_dispose@@YAXXZ
void player_training_dispose(void)
{
}

// @address 0x2349c8 ?player_training_initialize_for_new_map@@YAXXZ
void player_training_initialize_for_new_map()
{
    s_player_training_globals *globals = (s_player_training_globals *)player_training_globals;
    memset(globals, 0, sizeof(*globals));
    globals->player_training_enabled = true;
    for (long user_index = 0; user_index < 4; ++user_index)
        globals->users[user_index].current_active_training_index = -1;
    globals->scripted_training_string = _string_id_empty_string;
    globals->show_scripted_training_string = false;
}

// @address 0x234a38 ?player_training_dispose_from_old_map@@YAXXZ
void player_training_dispose_from_old_map()
{
    player_training_save_changes_to_profiles(_training_data_save_to_profile_and_disk);
    return;
    player_training_save_changes_to_profiles(_training_data_save_to_profile_only);
    return;
}

// @address 0x234a40 ?player_training_handle_saved_game@@YAXJ@Z
void player_training_handle_saved_game(long game_state_proc_flags)
{
    player_training_save_changes_to_profiles(_training_data_save_to_profile_only);
    return;
}

namespace {

static __forceinline long damage_reporting_info_get_modifier(unsigned char damage_reporting_info)
{
    return damage_reporting_info & 3;
}
static __forceinline long damage_reporting_type_get_breakdown_type(long type)
{
    long result = _game_results_damage_breakdown_type_none;
    if ((unsigned long)type <= _damage_reporting_type_elephant_turret)
        result = g_game_results_damage_type_descriptions[type].breakdown_type;
    return result;
}
}

struct cache_file_tag_instance;

static __forceinline long player_training_seconds_to_ticks(long seconds)
{
    return seconds * game_tick_rate();
}

static __forceinline long player_training_profile_data_get_completion_count(const s_player_training_profile_data *data, long training_index)
{
    long result = 0;
    bool low = (data->training_blob_bitvector_low[training_index >> 5] & (1 << (training_index & 31))) != 0;
    bool high = (data->training_blob_bitvector_high[training_index >> 5] & (1 << (training_index & 31))) != 0;
    result = low + (high ? 2 : 0);
    return result;
}

static __forceinline void player_training_profile_data_set_finished(s_player_training_profile_data *data, long training_index, long value)
{
    bool low = (value & 1) != 0;
    bool high = (value & 2) != 0;
    if (low)
        data->training_blob_bitvector_low[training_index >> 5] |= 1 << (training_index & 31);
    else
        data->training_blob_bitvector_low[training_index >> 5] &= ~(1 << (training_index & 31));
    if (high)
        data->training_blob_bitvector_high[training_index >> 5] |= 1 << (training_index & 31);
    else
        data->training_blob_bitvector_high[training_index >> 5] &= ~(1 << (training_index & 31));
}

struct s_chud_globals_definition;

static __forceinline unsigned long player_training_is_active(long input_user_index, long training_index)
{
    const unsigned long *bits = ((s_player_training_globals *)player_training_globals)->users[input_user_index].current_triggerable_training;
    return bits[training_index >> 5] & (1 << (training_index & 31));
}
static __forceinline long player_training_get_completion_count(long input_user_index, long training_index)
{
    long result = 0;
    if (input_user_index != NONE)
    {
        result = player_training_profile_data_get_completion_count(
            (const s_player_training_profile_data *)&((s_player_training_user *)player_training_globals)[input_user_index].user_profile_data, training_index);
    }
    return result;
}

static __forceinline long player_training_inventory_weapon(long unit_index, short weapon_slot)
{
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    long result = NONE;
    if (weapon_slot != NONE)
        result = unit->unit.weapon_object_indices[weapon_slot];
    return result;
}
static __forceinline long player_training_primary_weapon(const long &unit_index)
{
    return player_training_inventory_weapon(unit_index, ((unit_datum *)object_get_and_verify_type(unit_index,
        _object_mask_unit))->unit.current_weapon_index);
}
static __forceinline long player_training_secondary_weapon(const long &unit_index)
{
    return player_training_inventory_weapon(unit_index, ((unit_datum *)object_get_and_verify_type(unit_index,
        _object_mask_unit))->unit.current_weapon_set.weapon_indices[1]);
}
static __forceinline long player_training_primary_weapon_value(long unit_index)
{
    return player_training_inventory_weapon(unit_index, ((unit_datum *)object_get_and_verify_type(unit_index,
        _object_mask_unit))->unit.current_weapon_index);
}
static __forceinline long player_training_secondary_weapon_value(long unit_index)
{
    return player_training_inventory_weapon(unit_index, ((unit_datum *)object_get_and_verify_type(unit_index,
        _object_mask_unit))->unit.current_weapon_set.weapon_indices[1]);
}
static __forceinline float player_training_target_distance_squared(const real_point3d *a, const real_point3d *b)
{
    real_vector3d delta;
    return magnitude_squared3d(vector_from_points3d(a, b, &delta));
}

// @address 0x234f68 ?training_is_triggerable@@YA_NJJ@Z
bool training_is_triggerable(long input_user_index, long training_index)
{
    bool result = false;
    s_player_training_user *user = &((s_player_training_user *)player_training_globals)[input_user_index];
    long player_index = NONE;
    if (input_user_index != NONE)
        player_index = player_mapping_globals->input_user_player_mapping[input_user_index];
    s_player_training_entry_data *entry = 0;
    s_chud_globals_definition *definition = (s_chud_globals_definition *)chud_globals;
    if (definition && training_index >= 0 && training_index < definition->player_training_data.count)
        entry = &((s_player_training_entry_data *)definition->player_training_data.address)[training_index];
    if (player_index != NONE && entry && entry->display_string && !((entry->flags & FLAG(_player_training_not_in_multiplayer_bit)) && tls_game_globals()->options.game_mode == _game_mode_multiplayer))
    {
        long absolute_player_index = datum_index_to_absolute_index(player_index);
        player_datum *player = player_get(player_index);
        long output_user_index = player_get_first_output_user(player_index);
        if (player->unit_index != NONE)
        {
            unit_datum *unit = ((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit));
            bool enemies_nearby = false;
            if (output_user_index != NONE)
            {
                bool nearby_result = false;
                if ((unsigned long)output_user_index <= 3)
                    nearby_result = c_chud_manager::x_persistent_user_data[output_user_index].m_motion_sensor.enemies_nearby();
                enemies_nearby = nearby_result;
            }
            switch (training_index)
            {
            case _player_training_vehicle_look_stick:
                if (!inl_cinematic_in_progress() && unit->unit.parent_seat_index != NONE &&
                    unit->object.parent_object_index != NONE
                    && unit_in_driving_seat(player->unit_index, NONE, true))
                {
                    result = true;
                    if (!player_training_is_active(input_user_index, training_index))
                        user->look_stick.initialized = false;
                }
                break;
            case _player_training_vehicle_move_stick:
                if (!inl_cinematic_in_progress() && unit->unit.parent_seat_index != NONE &&
                    unit->object.parent_object_index != NONE
                    && unit_in_driving_seat(player->unit_index, NONE, true))
                {
                    result = true;
                    if (!player_training_is_active(input_user_index, training_index))
                        user->move_stick.initialized = false;
                }
                break;
            case _player_training_look_stick:
                if (!inl_cinematic_in_progress() && unit->object.parent_object_index == NONE)
                {
                    result = true;
                    if (user->current_active_training_index != _player_training_look_stick)
                        user->look_stick.initialized = false;
                }
                break;
            case _player_training_move_stick:
                if (!inl_cinematic_in_progress() && unit->object.parent_object_index == NONE)
                {
                    result = true;
                    if (user->current_active_training_index != _player_training_move_stick)
                        user->move_stick.initialized = false;
                }
                break;
            case _player_training_unzoom:
                {
                    if (player_training_get_completion_count(input_user_index, _player_training_zoom) == 0
                        && ((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit))->unit.current_zoom_level != NONE)
                        result = true;
                }
                break;
            case _player_training_look_stick_long:
                if (!inl_cinematic_in_progress() && training_is_completed(input_user_index, _player_training_look_stick) &&
                    unit->object.parent_object_index == NONE)
                {
                    result = true;
                    if (!player_training_is_active(input_user_index, training_index))
                        user->look_stick.initialized = false;
                }
                break;
            case _player_training_exit_stationary_vehicle_passenger:
                if (!inl_cinematic_in_progress())
                {
                    long parent_index = unit->object.parent_object_index;
                    if (parent_index != NONE && unit->unit.parent_seat_index != NONE)
                    {
                        unit_datum *parent = ((unit_datum *)object_get_and_verify_type(parent_index, _object_mask_unit));
                        vehicle_definition *vehicle =
                            (vehicle_definition *)global_tag_instances[datum_index_to_absolute_index(parent->object.definition_index)]
                                .definition;
                        unit_seat *seat = &vehicle->seats[unit->unit.parent_seat_index];
                        if (!(bool)(_rotl(seat->flags, 32 - _unit_seat_is_driver_bit) & 1) && !(bool)(_rotl(seat->flags, 32 - _unit_seat_is_gunner_bit) & 1) && !(bool)(_rotl(seat->flags,
                            32 - _unit_seat_boarding_bit) & 1))
                        {
                            bool driver_found = false;
                            unit_passenger_iterator iterator;
                            unsigned short absolute_parent_index = (unsigned short)parent_index;
                            iterator.passenger_unit_index = NONE;
                            iterator.passenger_seat_index = NONE;
                            iterator.unit_index = parent_index;
                            iterator.next_child_index = ((unit_datum *)object_get_and_verify_type(absolute_parent_index,
                                _object_mask_unit))->object.first_child_object_index;
                            while (unit_passenger_iterator_next(&iterator))
                            {
                                if (iterator.passenger_seat_index != NONE && iterator.passenger_unit_index != player->unit_index
                                    && (bool)(_rotl(vehicle->seats[iterator.passenger_seat_index].flags, 32 - _unit_seat_is_driver_bit) & 1))
                                {
                                    driver_found = true;
                                    break;
                                }
                            }
                            if (!driver_found)
                                result = true;
                        }
                    }
                }
                break;
            case _player_training_primary_trigger:
                if (player_training_primary_weapon_value(player->unit_index) != NONE && !enemies_nearby)
                    result = true;
                break;
            case _player_training_melee_attack:
                if ((player_training_primary_weapon_value(player->unit_index) != NONE && !enemies_nearby &&
                    training_is_completed(input_user_index, _player_training_primary_trigger))
                    || player_training_is_active(input_user_index, training_index))
                    result = true;
                break;
            case _player_training_flashlight:
                if (unit->unit.parent_seat_index == NONE)
                    result = (user->scripted_training & 1) != 0;
                break;
            case _player_training_crouch:
                result = (user->scripted_training & 2) != 0;
                break;
            case _player_training_stealth:
                result = (user->scripted_training & 4) != 0;
                break;
            case _player_training_equipment:
                {
                    const long &unit_index = player->unit_index;
                    if (unit->unit.parent_seat_index == NONE && player_training_secondary_weapon(unit_index) == NONE
                        && (((unit_datum *)object_get_and_verify_type(player->unit_index,
                            _object_mask_unit))->unit.equipment_object_index != NONE || player_training_is_active(input_user_index, training_index)))
                        result = true;
                }
                break;
            case _player_training_jump:
                result = (user->scripted_training & 16) != 0;
                break;
            case _player_training_grenades:
                if (unit->unit.parent_seat_index == NONE && player_training_secondary_weapon_value(player->unit_index) == NONE
                    && (user->recent_grenade_pickup_timer || player_training_is_active(input_user_index, training_index)))
                    result = true;
                break;
            case _player_training_team_chat:
                if (tls_game_globals()->options.game_mode == _game_mode_multiplayer || game_is_cooperative())
                {
                    long state;
                    long talking;
                    voice_get_local_player_hud_state(absolute_player_index, &state, &talking);
                    if (state == _voice_player_hud_configuration_push_to_talk)
                        result = true;
                }
                break;
            case _player_training_rear_melee:
                if (unit->object.parent_object_index == NONE && unit->unit.aim_assist_data.object_index != NONE)
                {
                    unit_datum *target = (unit_datum *)object_try_and_get_and_verify_type(unit->unit.aim_assist_data.object_index, ~0UL);
                    if (unit->unit.aim_assist_data.primary_autoaim_level >= 1.0f && target && ((1 << target->object.type) & _object_mask_biped)
                        && unit_unsuspecting(unit->unit.aim_assist_data.object_index, &unit->object.relative_position,
                            &unit->unit.aiming_vector)
                        && player_training_target_distance_squared(&unit->object.bounding_sphere_center, &target->object.bounding_sphere_center) < 4.0f)
                    {
                        user->rear_melee_activation_count++;
                        if ((unsigned char)user->rear_melee_activation_count > 5)
                            result = true;
                    }
                    else if (player_training_is_active(input_user_index, training_index))
                        result = true;
                    else
                        user->rear_melee_activation_count = 0;
                }
                break;
            case _player_training_zoom:
                if (!enemies_nearby && player_training_primary_weapon_value(player->unit_index) != NONE
                    && player_training_secondary_weapon(player->unit_index) == NONE &&
                        weapon_is_zoomable(player_training_primary_weapon(player->unit_index))
                    && weapon_rotate_zoom_level(player_training_primary_weapon(player->unit_index), 0) != NONE)
                {
                    result = true;
                    if (!player_training_is_active(input_user_index, training_index))
                        user->zoom.initialized = false;
                }
                break;
            case _player_training_board_vehicle:
                if (unit->unit.parent_seat_index == NONE)
                {
                    bool boardable = false;
                    if ((unsigned long)input_user_index <= 3)
                        boardable = c_chud_manager::x_persistent_user_data[input_user_index]
                            .m_motion_sensor.slow_moving_boardable_enemy_vehicles_nearby();
                    if (boardable || player_training_is_active(input_user_index, training_index))
                        result = true;
                }
                break;
            case _player_training_reload_when_safe:
                if (!enemies_nearby && player_training_primary_weapon(player->unit_index) != NONE)
                {
                    weapon_interface_state state;
                    weapon_build_weapon_interface_state(player_training_primary_weapon(player->unit_index), &state);
                    if (state.magazine_count > 0 && state.magazines[_weapon_magazine_primary].rounds_loaded_maximum != 0
                        && state.magazines[_weapon_magazine_primary].rounds_loaded * 2 <= state.magazines[_weapon_magazine_primary].rounds_loaded_maximum
                        && state.magazines[_weapon_magazine_primary].rounds_inventory_maximum != 0 && state.magazines[_weapon_magazine_primary].rounds_inventory > 0)
                        result = true;
                }
                break;
            case _player_training_reload_left_when_safe:
                if (!enemies_nearby && player_training_secondary_weapon(player->unit_index) != NONE)
                {
                    weapon_interface_state state;
                    weapon_build_weapon_interface_state(player_training_secondary_weapon(player->unit_index), &state);
                    if (state.magazine_count > 0 && state.magazines[_weapon_magazine_primary].rounds_loaded_maximum != 0
                        && state.magazines[_weapon_magazine_primary].rounds_loaded * 2 <= state.magazines[_weapon_magazine_primary].rounds_loaded_maximum
                        && state.magazines[_weapon_magazine_primary].rounds_inventory_maximum != 0 && state.magazines[_weapon_magazine_primary].rounds_inventory > 0)
                        result = true;
                }
                break;
            case _player_training_fire_both_weapons:
                if (player_training_secondary_weapon(player->unit_index) != NONE &&
                    weapon_can_be_fired(player_training_secondary_weapon(player->unit_index)))
                    result = true;
                break;
            case _player_training_ghost_guns:
            case _player_training_ghost_boost:
                if (unit_in_driving_seat(player->unit_index, _player_training_vehicle_type_ghost, false))
                    result = true;
                break;
            case _player_training_banshee_boost:
            case _player_training_banshee_bomb:
            case _player_training_banshee_trick:
                if (unit_in_driving_seat(player->unit_index, _player_training_vehicle_type_banshee, false))
                    result = true;
                break;
            case _player_training_warthog_slide:
                if (unit_in_driving_seat(player->unit_index, _player_training_vehicle_type_warthog, false))
                    result = true;
                break;
            case _player_training_low_shields_take_cover:
                if (player_training_is_active(input_user_index, training_index) ||
                    (unit->object.shield_vitality < 0.25f && !(bool)(_rotl(unit->object.damage_flags, 32 - _object_shield_charging_bit) & 1)))
                    result = true;
                break;
            case _player_training_shields_recharging_take_cover:
                if (player_training_is_active(input_user_index, training_index) ||
                    ((bool)(_rotl(unit->object.damage_flags, 32 - _object_shield_charging_bit) & 1) && unit->object.shield_vitality < 0.25f))
                    result = true;
                break;
            case _player_training_activate_device_hold:
                if (user->hold_watcher.action_type() == _player_interaction_touch_device && user->hold_watcher.hold_ticks() >= 3)
                    result = true;
                break;
            case _player_training_enter_vehicle_hold:
                if (user->hold_watcher.action_type() == _player_interaction_enter_vehicle && user->hold_watcher.hold_ticks() >= 3)
                {
                    unit_datum *vehicle = (unit_datum *)object_try_and_get_and_verify_type(user->hold_watcher.object_index(), _object_mask_vehicle);
                    if (vehicle &&
                        ((vehicle_definition *)global_tag_instances[datum_index_to_absolute_index(vehicle->object.definition_index)]
                                .definition)
                                ->physics.player_training_vehicle_type != _player_training_vehicle_type_none)
                        result = true;
                }
                break;
            case _player_training_weapon_swap_hold:
                if (user->hold_watcher.action_type() == _player_interaction_pick_up_weapon && ((user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_primary_add_bit)) ||
                    (user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_primary_swap_bit)))
                    && user->hold_watcher.hold_ticks() >= 3)
                    result = true;
                break;
            case _player_training_dual_wield_hold:
                if (user->hold_watcher.action_type() == _player_interaction_pick_up_weapon && ((user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_secondary_add_bit)) ||
                    (user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_secondary_swap_bit)))
                    && user->hold_watcher.secondary_hold_ticks() >= 3)
                    result = true;
                break;
            }
        }
    }
    return result;
}

static __forceinline short unit_get_zoom_level(long unit_index)
{
    return ((unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit))->unit.current_zoom_level;
}

// @address 0x235eb8 ?training_is_satisfied@@YA_NJJ@Z
bool training_is_satisfied(long input_user_index, long training_index)
{
    bool result = false;
    s_player_training_user *user = &((s_player_training_user *)player_training_globals)[input_user_index];
    long player_index = NONE;
    if (input_user_index != NONE)
        player_index = player_mapping_globals->input_user_player_mapping[input_user_index];
    if (player_index != NONE)
    {
        long absolute_player_index = datum_index_to_absolute_index(player_index);
        player_datum *player = player_get(player_index);
        if (player->unit_index != NONE)
        {
            unit_datum *unit = ((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit));
            switch (training_index)
            {
            case _player_training_vehicle_look_stick:
                if (user->current_active_training_index == _player_training_vehicle_look_stick)
                {
                    if (!user->look_stick.initialized)
                    {
                        user->look_stick.yaw = user->current_action.desired_facing_angles.yaw;
                        user->look_stick.pitch = user->current_action.desired_facing_angles.pitch;
                        user->look_stick.initialized = true;
                    }
                    else
                    {
                        float yaw = user->current_action.desired_facing_angles.yaw;
                        float pitch = user->current_action.desired_facing_angles.pitch;
                        float yaw_delta = yaw - user->look_stick.yaw;
                        float pitch_delta = pitch - user->look_stick.pitch;
                        float threshold = 0.17453292f;
                        if (yaw_delta > 3.1415927f)
                            yaw_delta -= 6.2831855f;
                        if (yaw_delta < -3.1415927f)
                            yaw_delta += 6.2831855f;
                        if (fabs(yaw_delta) > threshold || fabs(pitch_delta) > threshold)
                            result = true;
                    }
                }
                break;
            case _player_training_vehicle_move_stick:
                if (user->current_active_training_index == _player_training_vehicle_move_stick)
                {
                    if (!user->move_stick.initialized)
                    {
                        object_get_origin(player->unit_index, &user->move_stick.initial_origin);
                        user->move_stick.initialized = true;
                    }
                    else
                    {
                        float threshold = 0.25f;
                        real_point3d origin;
                        object_get_origin(player->unit_index, &origin);
                        if (distance_squared3d(&origin, &user->move_stick.initial_origin) > threshold)
                            result = true;
                    }
                }
                break;
            case _player_training_look_stick:
                if (user->current_active_training_index == _player_training_look_stick)
                {
                    if (!user->look_stick.initialized)
                    {
                        user->look_stick.yaw = user->current_action.desired_facing_angles.yaw;
                        user->look_stick.pitch = user->current_action.desired_facing_angles.pitch;
                        user->look_stick.initialized = true;
                    }
                    else
                    {
                        float yaw = user->current_action.desired_facing_angles.yaw;
                        float pitch = user->current_action.desired_facing_angles.pitch;
                        float yaw_delta = yaw - user->look_stick.yaw;
                        float pitch_delta = pitch - user->look_stick.pitch;
                        float threshold = 0.17453292f;
                        if (yaw_delta > 3.1415927f)
                            yaw_delta -= 6.2831855f;
                        if (yaw_delta < -3.1415927f)
                            yaw_delta += 6.2831855f;
                        if (fabs(yaw_delta) > threshold || fabs(pitch_delta) > threshold)
                            result = true;
                    }
                }
                break;
            case _player_training_move_stick:
                if (user->current_active_training_index == _player_training_move_stick)
                {
                    if (!user->move_stick.initialized)
                    {
                        user->move_stick.initial_origin = ((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit))->object.relative_position;
                        user->move_stick.initialized = true;
                    }
                    else
                    {
                        float threshold = 0.25f;
                        real_point3d origin = unit->object.relative_position;
                        if (distance_squared3d(&origin, &user->move_stick.initial_origin) > threshold)
                            result = true;
                    }
                }
                break;
            case _player_training_unzoom:
                if (unit_get_zoom_level(player->unit_index) == NONE)
                    result = true;
                break;
            case _player_training_look_stick_long:
                if (user->current_active_training_index == _player_training_look_stick_long)
                {
                    if (!user->look_stick.initialized)
                    {
                        user->look_stick.enough_left = false;
                        user->look_stick.enough_right = false;
                        user->look_stick.yaw = user->current_action.desired_facing_angles.yaw;
                        user->look_stick.initialized = true;
                    }
                    else
                    {
                        float yaw = user->current_action.desired_facing_angles.yaw;
                        float yaw_delta = yaw - user->look_stick.yaw;
                        float threshold = 0.34906584f;
                        if (yaw_delta > 3.1415927f)
                            yaw_delta -= 6.2831855f;
                        if (yaw_delta < -3.1415927f)
                            yaw_delta += 6.2831855f;
                        if (yaw_delta < -threshold)
                            user->look_stick.enough_left = true;
                        if (yaw_delta > threshold)
                            user->look_stick.enough_right = true;
                        if (user->look_stick.enough_right && user->look_stick.enough_left)
                            result = true;
                    }
                }
                break;
            case _player_training_exit_stationary_vehicle_passenger:
                if (user->recent_actions.did_player_recently_perform_action(_action_vehicle_exit, game_tick_rate()))
                    result = true;
                break;
            case _player_training_primary_trigger:
                if (user->recent_weapon_kill_timer > 0)
                {
                    result = true;
                    user->recent_weapon_kill_timer = 0;
                }
                break;
            case _player_training_melee_attack:
                if (user->recent_melee_kill_timer > 0)
                {
                    result = true;
                    user->recent_melee_kill_timer = 0;
                }
                break;
            case _player_training_flashlight:
                if ((user->current_action.control_flags & FLAG(_unit_control_vision_mode_bit)) != 0 || (bool)(_rotl(unit->unit.unit_flags, 32 - _unit_integrated_light_on_bit) & 1))
                {
                    result = true;
                    user->scripted_training &= ~FLAG(_scripted_training_flashlight_bit);
                }
                break;
            case _player_training_crouch:
                if ((user->current_action.control_flags & FLAG(_unit_control_crouch_modifier_bit)) != 0)
                {
                    result = true;
                    user->scripted_training &= ~FLAG(_scripted_training_crouch_bit);
                }
                break;
            case _player_training_stealth:
                if ((user->current_action.control_flags & FLAG(_unit_control_vision_mode_bit)) != 0)
                {
                    result = true;
                    user->scripted_training &= ~FLAG(_scripted_training_stealth_bit);
                }
                break;
            case _player_training_equipment:
                if ((user->current_action.control_flags & FLAG(_unit_control_use_equipment_bit)) != 0)
                {
                    result = true;
                    user->scripted_training &= ~FLAG(_scripted_training_equipment_bit);
                }
                break;
            case _player_training_jump:
                if ((user->current_action.control_flags & FLAG(_unit_control_jump_bit)) != 0)
                {
                    result = true;
                    user->scripted_training &= ~FLAG(_scripted_training_jump_bit);
                }
                break;
            case _player_training_grenades:
                if (user->recent_grenade_kill_timer > 0)
                {
                    result = true;
                    user->recent_grenade_kill_timer = 0;
                }
                break;
            case _player_training_rear_melee:
                if (user->recent_stealth_melee_kill_timer > 0)
                {
                    result = true;
                    user->recent_stealth_melee_kill_timer = 0;
                }
                break;
            case _player_training_vehicle_driving_long:
                break;
            case _player_training_team_chat:
                if (tls_game_globals()->options.game_mode == _game_mode_multiplayer || game_is_cooperative())
                {
                    long state;
                    long talking;
                    voice_get_local_player_hud_state(absolute_player_index, &state, &talking);
                    if (talking == _voice_player_hud_status_broadcasting_push_to_talk)
                        result = true;
                }
                break;
            case _player_training_zoom:
                if (user->current_active_training_index == _player_training_zoom)
                {
                    if (!user->zoom.initialized)
                    {
                        user->zoom.initialized = true;
                        user->zoom.zoom_ticks = 0;
                    }
                    else
                    {
                        if (unit_get_zoom_level(player->unit_index) != NONE)
                            user->zoom.zoom_ticks++;
                        else
                            user->zoom.zoom_ticks = 0;
                        if (user->zoom.zoom_ticks > game_tick_rate() / 2)
                            result = true;
                    }
                }
                break;
            case _player_training_board_vehicle:
                if (user->recent_actions.did_player_recently_perform_action(_action_vehicle_board, game_tick_rate()))
                    result = true;
                break;
            case _player_training_reload_when_safe:
                if (player_training_primary_weapon(player->unit_index) != NONE)
                {
                    weapon_interface_state state;
                    weapon_build_weapon_interface_state(player_training_primary_weapon(player->unit_index), &state);
                    if (state.magazine_count > 0 && state.magazines[_weapon_magazine_primary].rounds_loaded_maximum != 0
                        && state.magazines[_weapon_magazine_primary].rounds_loaded < state.magazines[_weapon_magazine_primary].rounds_loaded_maximum
                        && (unit->unit.control_flags & FLAG(_unit_control_reload_primary_bit)) != 0)
                        result = true;
                }
                break;
            case _player_training_reload_left_when_safe:
                if (player_training_secondary_weapon(player->unit_index) != NONE)
                {
                    weapon_interface_state state;
                    weapon_build_weapon_interface_state(player_training_secondary_weapon(player->unit_index), &state);
                    if (state.magazine_count > 0 && state.magazines[_weapon_magazine_primary].rounds_loaded_maximum != 0
                        && state.magazines[_weapon_magazine_primary].rounds_loaded < state.magazines[_weapon_magazine_primary].rounds_loaded_maximum
                        && (unit->unit.control_flags & FLAG(_unit_control_reload_secondary_bit)) != 0)
                        result = true;
                }
                break;
            case _player_training_fire_both_weapons:
                if ((user->current_action.control_flags & FLAG(_unit_control_secondary_weapon_primary_trigger_bit)) != 0)
                    result = true;
                break;
            case _player_training_ghost_guns:
                if ((user->current_action.control_flags & FLAG(_unit_control_primary_weapon_primary_trigger_bit)) != 0)
                    result = true;
                break;
            case _player_training_banshee_trick:
                if (unit_in_driving_seat(player->unit_index, _player_training_vehicle_type_banshee, false) && vehicle_is_running_trick(unit->object.parent_object_index))
                    result = true;
                break;
            case _player_training_banshee_bomb:
                if ((user->current_action.control_flags & FLAG(_unit_control_tertiary_weapon_bit)) != 0)
                    result = true;
                break;
            case _player_training_warthog_slide:
                if ((user->current_action.control_flags & FLAG(_unit_control_e_brake_bit)) != 0)
                    result = true;
                break;
            case _player_training_banshee_boost:
            case _player_training_ghost_boost:
                if ((user->current_action.control_flags & FLAG(_unit_control_boost_bit)) != 0)
                    result = true;
                break;
            case _player_training_low_shields_take_cover:
                if ((bool)(_rotl(((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit))->object.damage_flags, 32 - _object_shield_charging_bit) & 1))
                    result = true;
                break;
            case _player_training_shields_recharging_take_cover:
                if (((unit_datum *)object_get_and_verify_type(player->unit_index, _object_mask_unit))->object.shield_vitality >= 0.9999f)
                    result = true;
                break;
            case _player_training_activate_device_hold:
                if (user->recently_touched_device_timer > 0)
                    result = true;
                break;
            case _player_training_enter_vehicle_hold:
                if (user->recent_actions.did_player_recently_perform_action(_action_vehicle_enter, game_tick_rate()))
                    result = true;
                break;
            case _player_training_weapon_swap_hold:
                if (user->hold_watcher.action_type() == _player_interaction_pick_up_weapon
                    && ((user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_primary_add_bit)) != 0 ||
                        (user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_primary_swap_bit)) != 0)
                    && user->hold_watcher.hold_ticks() >= 3
                    && (user->current_action.action_flags & FLAG(_player_action_primary_held_bit)) != 0)
                    result = true;
                break;
            case _player_training_dual_wield_hold:
                if (user->hold_watcher.action_type() == _player_interaction_pick_up_weapon
                    && ((user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_secondary_add_bit)) != 0 ||
                        (user->hold_watcher.action_count() & FLAG(_player_pick_up_weapon_secondary_swap_bit)) != 0)
                    && (user->current_action.action_flags & FLAG(_player_action_secondary_held_bit)) != 0)
                    result = true;
                break;
            }
        }
    }
    return result;
}

// counts one completion of a training; returns true when it is finished
// @address 0x236900 ?increment_training_completion@@YA_NJPAUs_player_training_user@@PBUs_player_training_entry_data@@PAUs_player_training_state@@@Z
bool increment_training_completion(long training_index, struct s_player_training_user *_sym_p1,
    struct s_player_training_entry_data const *training_data, struct s_player_training_state *training_state)
{
    long completion_count = player_training_profile_data_get_completion_count(
        (s_player_training_profile_data *)&((s_player_training_user *)_sym_p1)->user_profile_data, training_index);
    bool result = false;
    if (!((const s_player_training_entry_data *)training_data)) {
        ((s_player_training_state *)training_state)->state = _player_training_state_postdisplay;
        ((s_player_training_state *)training_state)->timer = (short)player_training_seconds_to_ticks(5);
    }
    else if (((const s_player_training_entry_data *)training_data)->display_count == 0 ||
        ((const s_player_training_entry_data *)training_data)->display_count > 3)
    {
        ((s_player_training_state *)training_state)->state = _player_training_state_postdisplay;
        ((s_player_training_state *)training_state)->timer = (short)player_training_seconds_to_ticks(((const s_player_training_entry_data *)training_data)->redisplay_delay);
    } else if (completion_count + 1 >= ((const s_player_training_entry_data *)training_data)->display_count) {
        result = true;
        ((s_player_training_state *)training_state)->state = _player_training_state_complete;
        ((s_player_training_state *)training_state)->timer = 0;
        player_training_profile_data_set_finished((s_player_training_profile_data *)&((s_player_training_user *)_sym_p1)->user_profile_data, training_index, 3);
    } else {
        ((s_player_training_state *)training_state)->state = _player_training_state_postdisplay;
        ((s_player_training_state *)training_state)->timer = (short)player_training_seconds_to_ticks(((const s_player_training_entry_data *)training_data)->redisplay_delay);
        player_training_profile_data_set_completion_count(
            (s_player_training_profile_data *)&((s_player_training_user *)_sym_p1)->user_profile_data, training_index, completion_count + 1);
    }
    return result;
}

// @address 0x236a68 ?unit_in_driving_seat@@YA_NJJ_N@Z
bool unit_in_driving_seat(long unit_index, long desired_vehicle_type, bool any_valid_vehicle_type)
{
    unit_datum *unit = ((unit_datum *)object_get_and_verify_type(unit_index, _object_mask_unit));
    bool result = false;
    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE
        && ((1 << object_get_type(unit->object.parent_object_index)) & _object_mask_vehicle) != 0)
    {
        unit_datum *parent = ((unit_datum *)object_get_and_verify_type(unit->object.parent_object_index, _object_mask_vehicle));
        vehicle_definition *definition =
            (vehicle_definition *)global_tag_instances[datum_index_to_absolute_index(parent->object.definition_index)].definition;
        unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
        if ((bool)(_rotl(seat->flags, 32 - _unit_seat_is_driver_bit) & 1)
            && (definition->physics.player_training_vehicle_type == desired_vehicle_type || (any_valid_vehicle_type &&
                definition->physics.player_training_vehicle_type != _player_training_vehicle_type_none)))
            result = true;
    }
    return result;
}

// @address 0x236b28 ?player_training_notify_kill@@YAXJJE@Z
void player_training_notify_kill(long killing_player_index, long dead_object_index, unsigned char damage_reporting_info)
{
    long input_user_index = player_mapping_get_input_user(killing_player_index);
    unit_datum *object = ((unit_datum *)object_get_and_verify_type(dead_object_index, -1));
    if (input_user_index != -1 && ((1 << object->object.type) & _object_mask_unit) != 0) {
        player_datum *player = player_get(killing_player_index);
        unit_datum *unit = object;
        if ((unsigned char)::game_team_is_enemy((e_game_team)player->configuration.host.team_index, (e_game_team)unit->unit.team_index) != 0) {
            s_player_training_user *entry_data = &((s_player_training_user *)player_training_globals)[input_user_index];
            long damage_type = damage_reporting_info_get_type(damage_reporting_info);
            long modifier = damage_reporting_info_get_modifier(damage_reporting_info);
            long breakdown_type = damage_reporting_type_get_breakdown_type(damage_type);
            if (damage_type == _damage_reporting_type_melee && modifier == _damage_reporting_modifier_silent_melee_or_attached_damage)
                entry_data->recent_stealth_melee_kill_timer = (unsigned char)game_tick_rate();
            else if (breakdown_type == _game_results_damage_breakdown_type_grenade)
                entry_data->recent_grenade_kill_timer = (unsigned char)game_tick_rate();
            else if (breakdown_type == _game_results_damage_breakdown_type_melee)
                entry_data->recent_melee_kill_timer = (unsigned char)game_tick_rate();
            else if (breakdown_type == _game_results_damage_breakdown_type_weapon)
                entry_data->recent_weapon_kill_timer = (unsigned char)game_tick_rate();
        }
    }
}

typedef unsigned int uint;
class c_restricted_memory;
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),&__tls_set_g_player_training_globals_allocator>::
reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x236c80: folding alignment_bits to 0 keeps li r7,0 in the add_member argument setup
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_add_member<s_player_training_globals_publisher>(k_game_state_shared_region, name, type, size, alignment_bits,
        __tls_set_g_player_training_globals_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

// @address 0x236d20 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_training_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),&__tls_set_g_player_training_globals_allocator>::
allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// @address 0x236d38 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_player_training_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),&__tls_set_g_player_training_globals_allocator>::
deallocate(void *allocation)
{
    int value = m_member_index;
    player_training_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

static __forceinline long player_training_first_input_user(void)
{
    long result = NONE;
    for (long input_user_index = 0; input_user_index < 4; input_user_index++) {
        if (player_mapping_globals->input_user_player_mapping[input_user_index] != NONE) {
            result = input_user_index;
            break;
        }
    }
    return result;
}

// @address 0x234e50 player_training_activate_internal
void player_training_activate_internal(int training_index)
{
    long input_user_index = player_training_first_input_user();
    if (input_user_index != NONE) {
        s_player_training_globals *globals = (s_player_training_globals *)player_training_globals;
        int mask = 1 << training_index;
        do {
            globals->users[input_user_index].scripted_training |= mask;
            input_user_index = players_get_next_user_with_player(input_user_index);
        } while (input_user_index != NONE);
    }
}

// @address 0x234ee8 ?training_is_completed@@YA_NJJ@Z
bool training_is_completed(long user_index, long training_index)
{
    bool result = false;
    if (user_index != -1) {
        s_player_training_profile_data *bits = &((s_player_training_user *)player_training_globals)[user_index].user_profile_data.completion;
        long state = (bit_vector_test(bits->training_blob_bitvector_high, training_index) ? 2 : 0) + (bit_vector_test(bits->training_blob_bitvector_low,
            training_index) ? 1 : 0);
        result = state == 3;
    }
    return result;
}

struct c_controller_interface;

// @address 0x234a48 ?player_training_update_players_from_profiles@@YAXXZ
void player_training_update_players_from_profiles(void)
{
    s_player_mapping_globals *users = player_mapping_globals;
    for (long user = player_training_first_input_user(); user != -1; user = players_get_next_user_with_player(user)) {
        long player = -1;
        if (user != -1)
            player = users->input_user_player_mapping[user];
        unsigned long controller_index = users->player_input_controller_mapping[(unsigned short)player];
        if (controller_index <= _controller3) {
            c_controller_interface *controller = &controller_globals().controller[controller_index];
            c_player_profile_interface *profile = controller->get_player_profile_interface();
            unsigned __int64 identifier;
            unsigned __int64 empty_identifier;
            memset(&empty_identifier, 0, sizeof(empty_identifier));
            s_training_profile data;
            data.completion = profile->m_training_data;
            ((const c_controller_interface *)controller)
                ->get_player_identifier(((s_player_identifier *)&identifier));
            if (memcmp(&empty_identifier, &identifier, sizeof(identifier)) == 0) {
                memset(&((s_player_training_user *)player_training_globals)[user].user_profile_data, 0, sizeof(s_training_profile));
                ((s_player_training_user *)player_training_globals)[user].training_is_dirty_and_should_be_saved_to_disk_on_map_dispose = false;
            } else {
                s_player_training_user *training = &((s_player_training_user *)player_training_globals)[user];
                if (memcmp(&identifier, &training->training_player_identifier, sizeof(identifier)) == 0) {
                    player_training_profile_merge(&training->user_profile_data, &data);
                } else {
                    training->training_player_identifier = identifier;
                    memset(&training->user_profile_data, 0, sizeof(s_training_profile));
                    player_training_profile_merge(&training->user_profile_data, &data);
                    training->training_is_dirty_and_should_be_saved_to_disk_on_map_dispose = false;
                    for (long i = 0; i < k_player_training_count; ++i) {
                        s_player_training_state *entry = &training->training_state[i];
                        entry->timer = 0;
                        entry->state = training_is_completed(user, i) ? _player_training_state_complete : _player_training_state_idle;
                    }
                }
            }
        }
    }
}

// @address 0x234c50 ?player_training_save_changes_to_profiles@@YAXW4e_training_data_save@@@Z
void player_training_save_changes_to_profiles(e_training_data_save save_type)
{
    ::player_training_update_players_from_profiles();
    for (long user = player_training_first_input_user(); user != NONE; user = players_get_next_user_with_player(user)) {
        long player = -1;
        if (user != -1)
            player = player_mapping_globals->input_user_player_mapping[user];
        long controller_index = player_mapping_globals->player_input_controller_mapping[(unsigned short)player];
        if (controller_index < 0 || controller_index >= k_number_of_controllers)
            continue;
        c_controller_interface *controller = &controller_globals().controller[controller_index];
        c_player_profile_interface *profile = controller->get_player_profile_interface();
        bool dirty = false;
        unsigned __int64 identifier;
        unsigned __int64 empty_identifier;
        memset(&empty_identifier, 0, sizeof(empty_identifier));
        s_training_profile data;
        memcpy(&data, &profile->m_training_data, sizeof(data));
        ((const c_controller_interface *)controller)
            ->get_player_identifier(((s_player_identifier *)&identifier));
        if (memcmp(&empty_identifier, &identifier, sizeof(identifier)) != 0) {
            s_player_training_user *training = &((s_player_training_user *)player_training_globals)[user];
            if (memcmp(&identifier, &training->training_player_identifier, sizeof(identifier)) == 0 && player_training_profile_merge(&data,
                &training->user_profile_data)) {
                dirty = true;
                training->training_is_dirty_and_should_be_saved_to_disk_on_map_dispose = true;
            }
        }
        if (save_type == _training_data_save_to_profile_only) {
            if (dirty)
                ((c_player_profile_interface *)profile)->set_training_data((const s_player_training_profile_data *)&data, true);
        } else if (((s_player_training_user *)player_training_globals)[user].training_is_dirty_and_should_be_saved_to_disk_on_map_dispose) {
            ((c_player_profile_interface *)profile)->set_training_data((const s_player_training_profile_data *)&data, true);
            ((s_player_training_user *)player_training_globals)[user].training_is_dirty_and_should_be_saved_to_disk_on_map_dispose = false;
        }
    }
}

// --- player_training_update_player support -----------------------------------
template<long k_maximum_count> class c_static_wchar_string;

static __forceinline short game_difficulty_level_get()
{
    return tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_difficulty : _campaign_difficulty_level_normal;
}

static __forceinline s_player_training_entry_data *get_player_training_entry_data(long training_index)
{
    s_player_training_entry_data *result = 0;
    if (chud_globals && training_index >= 0 && training_index < ((s_chud_globals_definition *)chud_globals)->player_training_data.count)
        result = (s_player_training_entry_data *)tag_block_get_element_with_size(
            &((s_chud_globals_definition *)chud_globals)->player_training_data, training_index, sizeof(s_player_training_entry_data));
    return result;
}

static __forceinline void chud_clear_player_training_text(long input_user_index)
{
    if ((unsigned long)input_user_index <= 3)
        c_chud_manager::x_persistent_user_data[input_user_index].m_shared_data.player_training_available = 0;
}

// @address 0x127f48 ?player_training_update_player@@YAXJ@Z
void player_training_update_player(long player_index)
{
    long input_user_index = player_mapping_get_input_user(player_index);
    bool campaign = game_is_campaign()
        && (game_difficulty_level_get() == _campaign_difficulty_level_impossible || game_difficulty_level_get() == _campaign_difficulty_level_hard);
    if (input_user_index != NONE && ((s_player_training_globals *)player_training_globals)->player_training_enabled)
    {
        s_player_training_user *user = &((s_player_training_globals *)player_training_globals)->users[input_user_index];
        long selected_index = user->current_active_training_index;
        bool has_active_training = false;
        if (selected_index != NONE)
        {
            s_player_training_state *state = &user->training_state[selected_index];
            switch (state->state)
            {
            case _player_training_state_triggered_display:
            case _player_training_state_untriggered_display:
                has_active_training = true;
                break;
            }
        }

        if (user->recently_touched_device_timer != 0)
            user->recently_touched_device_timer--;
        if (user->recently_switched_weapons_timer != 0)
        {
            user->recently_switched_weapons_timer--;
            if (user->recently_switched_weapons_timer == 0)
                user->recently_switched_weapons_count = 0;
        }
        if (user->recent_grenade_kill_timer != 0)
            user->recent_grenade_kill_timer--;
        if (user->recent_melee_kill_timer != 0)
            user->recent_melee_kill_timer--;
        if (user->recent_stealth_melee_kill_timer != 0)
            user->recent_stealth_melee_kill_timer--;
        if (user->recent_weapon_kill_timer != 0)
            user->recent_weapon_kill_timer--;
        if (user->recent_grenade_pickup_timer != 0)
            user->recent_grenade_pickup_timer--;
        if (user->recent_equipment_pickup_timer != 0)
            user->recent_equipment_pickup_timer--;

        for (long i = 0; i < k_player_training_count; i++)
        {
            s_player_training_state *state = &user->training_state[i];
            bool active = false;
            switch (state->state)
            {
            case _player_training_state_idle:
                if (training_is_triggerable(input_user_index, i))
                    active = true;
                break;
            case _player_training_state_triggered_predisplay:
            case _player_training_state_triggered_display:
                active = true;
                break;
            case _player_training_state_postdisplay:
                state->timer--;
                if (state->timer <= 0)
                {
                    state->timer = 0;
                    state->state = _player_training_state_idle;
                }
                break;
            }
            long bit_index = i & 31;
            if (active)
                user->current_triggerable_training[i >> 5] |= 1 << bit_index;
            else
                user->current_triggerable_training[i >> 5] &= ~(1 << bit_index);
        }

        if (!has_active_training)
        {
            bool found = false;
            for (long i = 0; i < k_player_training_count; i++)
            {
                if ((user->current_triggerable_training[i >> 5] & (1 << (i & 31))) != 0)
                {
                    if (!found)
                    {
                        found = true;
                        selected_index = i;
                        continue;
                    }
                    bool eligible = false;
                    switch (i)
                    {
                    case _player_training_activate_device_hold: case _player_training_enter_vehicle_hold:
                    case _player_training_weapon_swap_hold: case _player_training_dual_wield_hold:
                    case _player_training_fire_both_weapons:
                    case _player_training_unzoom: case _player_training_rear_melee: case _player_training_board_vehicle:
                    case _player_training_shields_recharging_take_cover: case _player_training_low_shields_take_cover:
                        eligible = true;
                        break;
                    }
                    if (!eligible)
                        continue;
                    selected_index = i;
                }
            }
        }

        if (selected_index != NONE)
        {
            s_player_training_entry_data *entry = get_player_training_entry_data(selected_index);
            s_player_training_state *state = &user->training_state[selected_index];
            if (selected_index != user->current_active_training_index)
            {
                if (user->current_active_training_index != NONE)
                {
                    s_player_training_state *previous_state = &user->training_state[user->current_active_training_index];
                    previous_state->timer = 0;
                    previous_state->state = _player_training_state_idle;
                }
                user->current_active_training_index = selected_index;
                user->current_active_training_display_time = 0;
            }

            switch (state->state)
            {
            case _player_training_state_idle:
                state->state = _player_training_state_triggered_predisplay;
                state->timer = (short)(entry ? game_seconds_to_ticks_round(entry->display_delay) : 0);
                break;
            case _player_training_state_triggered_predisplay:
                if (training_is_satisfied(input_user_index, selected_index))
                {
                    increment_training_completion(selected_index, (s_player_training_user *)user,
                        (const s_player_training_entry_data *)entry, (s_player_training_state *)state);
                    user->current_active_training_index = NONE;
                }
                else if (training_is_triggerable(input_user_index, selected_index))
                {
                    state->timer--;
                    if (state->timer <= 0)
                    {
                        state->state = _player_training_state_triggered_display;
                        state->timer = 0;
                    }
                }
                else
                {
                    state->state = _player_training_state_idle;
                    state->timer = 0;
                    user->current_active_training_index = NONE;
                }
                break;
            case _player_training_state_triggered_display:
                user->current_active_training_display_time++;
                if (training_is_satisfied(input_user_index, selected_index))
                {
                    increment_training_completion(selected_index, (s_player_training_user *)user,
                        (const s_player_training_entry_data *)entry, (s_player_training_state *)state);
                    user->current_active_training_index = NONE;
                    user->current_active_training_display_time = 0;
                }
                else if (!training_is_triggerable(input_user_index, selected_index))
                {
                    state->state = _player_training_state_untriggered_display;
                    state->timer = (short)(entry ? player_training_seconds_to_ticks(entry->disappear_delay) : 0);
                }
                break;
            case _player_training_state_untriggered_display:
                user->current_active_training_display_time++;
                if (training_is_satisfied(input_user_index, selected_index))
                {
                    increment_training_completion(selected_index, (s_player_training_user *)user,
                        (const s_player_training_entry_data *)entry, (s_player_training_state *)state);
                    user->current_active_training_index = NONE;
                    user->current_active_training_display_time = 0;
                }
                else if (training_is_triggerable(input_user_index, selected_index))
                {
                    state->state = _player_training_state_triggered_display;
                    state->timer = 0;
                }
                else
                {
                    state->timer--;
                    if (state->timer <= 0)
                    {
                        state->timer = 0;
                        state->state = _player_training_state_idle;
                        user->current_active_training_index = NONE;
                        user->current_active_training_display_time = 0;
                    }
                }
                break;
            case _player_training_state_postdisplay:
                state->timer--;
                if (state->timer <= 0)
                {
                    state->timer = 0;
                    state->state = _player_training_state_idle;
                }
                break;
            }
        }

        for (long training_index = 0; training_index < k_player_training_count; training_index++)
        {
            if (training_index != user->current_active_training_index
                && training_is_completed(input_user_index, training_index) == 0)
            {
                bool eligible = false;
                switch (training_index)
                {
                case _player_training_fire_both_weapons: case _player_training_primary_trigger: case _player_training_grenades:
                case _player_training_melee_attack: case _player_training_rear_melee: case _player_training_reload_when_safe:
                case _player_training_team_chat: case _player_training_equipment:
                    eligible = true;
                    break;
                }
                if (eligible && training_is_satisfied(input_user_index, training_index))
                {
                    s_player_training_entry_data *entry = get_player_training_entry_data(training_index);
                    s_player_training_state *state = &user->training_state[training_index];
                    increment_training_completion(training_index, (s_player_training_user *)user,
                        (const s_player_training_entry_data *)entry, (s_player_training_state *)state);
                }
            }
        }
    }

    if (input_user_index != NONE && !campaign)
    {
        s_player_training_globals *globals = (s_player_training_globals *)player_training_globals;
        if (globals->player_training_enabled)
        {
            bool has_text = false;
            wchar_t buffer[256];
            buffer[0] = 0;
            long string_index = _string_id_empty_string;
            if (globals->show_scripted_training_string && globals->scripted_training_string != _string_id_empty_string && globals->scripted_training_string != NONE)
            {
                has_text = true;
                string_index = globals->scripted_training_string;
            }
            else if (globals->users[input_user_index].current_active_training_index != NONE)
            {
                s_player_training_state *state = &globals->users[input_user_index].training_state[globals->users[input_user_index].current_active_training_index];
                if (state->state == _player_training_state_triggered_display || state->state == _player_training_state_untriggered_display)
                {
                    s_player_training_entry_data *entry = get_player_training_entry_data(globals->users[input_user_index].current_active_training_index);
                    if (entry)
                    {
                        if (entry->maximum_display_time == 0 || entry->maximum_display_time * game_tick_rate() > globals->users[input_user_index].current_active_training_display_time)
                        {
                            has_text = true;
                            long text_result = _string_id_empty_string;
                            s_player_training_entry_data *text_entry =
                                get_player_training_entry_data(globals->users[input_user_index].current_active_training_index);
                            if (text_entry)
                                text_result = text_entry->display_string;
                            string_index = text_result;
                        }
                    }
                }
            }

            if (has_text)
            {
                wchar_t message[256];
                message[0] = 0;
                chud_get_string(input_user_index, string_index, (c_static_wchar_string<256> *)message);
                ustrnzcpy_inline(buffer, message, 256);
                user_interface_parse_string(input_user_index, buffer, 256);
            }

            if (has_text && buffer[0] != 0)
                chud_set_player_training_text(input_user_index, buffer);
            else
                chud_clear_player_training_text(input_user_index);
        }
        else
        {
            chud_clear_player_training_text(input_user_index);
        }
    }
    else
    {
        chud_clear_player_training_text(input_user_index);
    }
}

typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_player_training_globals_allocator> t_player_training_globals_allocator;
t_player_training_globals_allocator g_player_training_globals_allocator;
