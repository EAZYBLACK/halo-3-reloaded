// blamlibxbox/game_engine_ctf.obj: from the records 0x2e3498 0x2e34a8 0x2e3528 0x2e35f8 0x2e3748 0x2e3758 0x2e3830 0x2e3888 0x2e3900 0x2e39b0 0x2e3d08 0x2e3e78 0x2e3f48 0x2e3ff0 0x2e42a8 0x2e45a8 0x2e47b8 0x2e4828 0x2e4940 0x2e49a0 0x2e4a30 0x2e4b00 0x2e4b98 0x2e4d98 0x2e4f10 0x2e53c0 0x2e5438 0x2e5520 0x2e5600 0x2e5720 0x2e57c8 0x2e5a48 0x2e5ad0 0x2e5b78 0x2e5b90 0x2e5be8 0x2e5d00 0x2e5f20 0x2e5fb0 0x2e61a8 0x2e62a8 0x2e6390 0x2e6450 0x2e64e8 0x2e6580 0x2e6658 0x2e6748 0x2e6958 0x2e6ad8 0x2e6b68 0x2e6c68 0x2e6d50 0x2e6e48 0x2e6ee0 0x2e7020 0x2e70d0 0x2e7208 0x2e5db0 0x2e4f58
#include "items/item_types.h"
#include "cseries/bit_operations.h"
#include "math/random_math_range.h"
#include "memory/datum_index.h"
#include "memory/data_handle_access.h"
#include "game/game_results_storage_types.h"
#include "cseries/cseries_unicode.h"
#include "memory/tls_globals.h"
#include "interface/chud/chud_user_data_types.h"
#include "simulation/simulation_entity_types.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "game/game_results_event_carry_types.h"
#include "game/game_engine_kill_flags_types.h"
#include "cseries/cseries_types.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "cseries/cseries_wrapped.h"
#include "tag_files/tag_types.h"
#include "memory/data_types.h"
#include "game/game_results_team_statistics_types.h"
#include "game/game_results_team_data_types.h"
#include "objects/object_datum.h"
#include "game/game_time_types.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "items/multiplayer_weapon_tracker.h"
#include "objects/object_iterator.h"
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "game/game_globals_storage.h"
#include "units/units.h"
#include "game/game_engine_area_set.h"
#include "game/game_engine_ctf.h"
#include "game/game_engine_notifications.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/game_results.h"
#include "motor/action_system.h"
#include "game/game_engine_vip.h"
#include "objects/object_placement.h"
#include "networking/network_utilities.h"
#include "physics/collision_types.h"
#include "game/game_engine_default.h"
#include "game/game_engine_event_data.h"
#include "game/game_results_damage_statistic_types.h"
#include "game/game_results_damage_type_description_types.h"
#include "game/game_results_damage_statistics_types.h"
#include "game/game_results_player_vs_player_statistic_types.h"
#include "game/game_results_damage_breakdown_types.h"
#include "game/game_results_statistic_shared_types.h"
#include "cache/cache_files.h"
#include "game/game_results_statistics_types.h"
#include "game/player_mapping_types.h"
#include "cseries/cseries.h"
#include "game/game_engine_area_set_types.h"
#include "scenario/scenario_tag.h"
#include <string.h>
#include <stdlib.h>
#include "interface/chud/chud_navpoint_types.h"
#include "game/game_engine_spawn_influencer.h"
#include "game/game_engine_ctf_types.h"
#include "game/game_engine_ctf_variant.h"
#include "game/game_engine_base_variant.h"
#include "game/game_results_statistic_types.h"
#include "game/game_results_types.h"
#include "game/game_results_player_data.h"
#include "game/game_engine_team_inline.h"
#include "game/game_engine_area_initialization.h"
#include "game/player_in_game_iterator.h"
#include "cseries/crt_xdk.h"
#include "game/game_engine_interface_state_types.h"
#include "game/game_engine_ctf_externs.h"
#include "scenario/scenario.h"
#include "game/player_with_unit_iterator.h"
#include "game/game_engine_list.h"
#include "game/game_engine_slayer_events.h"
#include "physics/collisions.h"
#include "game/game_time_inline.h"
#include "game/game_globals.h"
#include "game/multiplayer_constants.h"
#include "game/universal_types.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_runtime_globals.h"
#include "game/game_engine_end_condition.h"
#include "memory/static_arrays.h"
#include <stddef.h>
#include "tag_files/string_ids.h"
#include "simulation/game_interface/simulation_game_engine_ctf.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "game/game_simulation_types.h"
#include "items/weapon_definitions.h"

// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x2fad08 ?get_defending_team_index@c_ctf_engine@@UBA?AW4e_game_team@@XZ
// @address 0x2fc410 ?team_flag_is_away@c_ctf_engine@@SA_NW4e_multiplayer_team_designator@@PAJ@Z

#ifndef GAME_ENGINE_CTF_UNIT_H
#define GAME_ENGINE_CTF_UNIT_H


#define UNIT_PAD(a, b) char pad_##a[(b) - (a)]
enum { k_ctf_flag_count = 9 };

/* ---- data arrays ---------------------------------------------------------- */

/* ---- c_area / c_area_set<c_area,3> (0x13c) -------------------------------- */

static __forceinline s_ctf_globals *ctf_globals_get() { return &game_engine_globals->ctf; }

struct s_ctf_weapon_definition { UNIT_PAD(0, 0x404); short multiplayer_weapon_type; };

class c_ctf_area_object_iterator : public c_object_iterator_base {
public:
    __forceinline void begin(unsigned long type_mask, unsigned long match_flags)
    {
        object_iterator_begin_internal(type_mask, 0, match_flags);
    }
    __forceinline bool next() { return object_iterator_next_with_match_flags_internal(); }
};

struct s_ctf_object_owner_data {
    UNIT_PAD(0, 0xa);
    unsigned short team_designator;
};

struct s_ctf_unit_index { long value; };




namespace {
struct s_ctf_object_datum {
    long definition_index;
    unsigned long object_flags;
    UNIT_PAD(0x8, 0x10);
    long parent_object_index;
    byte location;
    UNIT_PAD(0x15, 0x20);
    real_point3d position;
    UNIT_PAD(0x2c, 0x94);
    c_object_identifier identifier;
    UNIT_PAD(0x9c, 0x154);
    short multiplayer_data_offset;
    UNIT_PAD(0x156, 0x161);
    bool item_in_inventory;
    UNIT_PAD(0x162, 0x16c);
    long item_inventory_unit_index;
    UNIT_PAD(0x170, 0x17c);
    long unit_player_index;
    UNIT_PAD(0x180, 0x186);
    short multiplayer_weapon_identifier;
    UNIT_PAD(0x188, 0x246);
    word parent_seat_index;
    UNIT_PAD(0x248, 0x25a);
    signed char current_weapon;
    UNIT_PAD(0x25b, 0x260);
    long weapons[4];
};
}


static __forceinline long game_engine_next_active_team(long input_team_index)
{
    long result = -1;
    for (long i = input_team_index + 1; i < k_multiplayer_team_count; i++) {
        if (TEST_BIT(game_engine_globals->active_teams, i)) {
            result = i;
            break;
        }
    }
    return result;
}
#endif

static __forceinline s_ctf_object_datum *ctf_object_get(long object_index)
{
    return (s_ctf_object_datum *)((object_header_datum *)tls_object_header_data()->data)[datum_index_to_absolute_index(object_index)].datum;
}
static __forceinline player_datum *ctf_player_get(long player_index)
{
    return &((player_datum *)tls_player_data()->data)[datum_index_to_absolute_index(player_index)];
}
static __forceinline bool side_switch_ctf() { return (ctf_globals_get()->flags >> _ctf_shared_flag_single_object_gametype) & 1; }
static __forceinline bool neutral_flag_ctf() { return (ctf_globals_get()->flags >> _ctf_shared_flag_neutral_object_gametype) & 1; }
static __forceinline bool game_engine_ctf_is_predicted()
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}
/* the neutral flag (8) has no team */
static __forceinline long ctf_flag_identifier_to_team_index(short identifier)
{
    return identifier == 8 ? -1 : identifier;
}



static __forceinline long ctf_team_statistic_get(e_game_team team, long statistic)
{
    long value = -1;
    if (team >= 0 && (unsigned long)team < k_maximum_teams)
        value = g_current_game_results.statistics.team[team].statistics[statistic].value;
    return value;
}
static __forceinline long game_results_statistic_get_current(long player_absolute_index, e_game_team team_index, long statistic)
{
    long result = -1;
    if (g_game_results_globals.recording)
        result = ctf_team_statistic_get(team_index, statistic);
    return result;
}



template<typename T, unsigned int N>
static __forceinline T &ctf_array_element(T (&array)[N], long index)
{
    return array[index];
}


// @address 0x8e6418 ctf_variant
static const c_game_engine_ctf_variant *ctf_variant;

// @address 0x41660 ??_7c_ctf_engine@@6B@
// @address 0x7bd46c ?internal_ctf_engine@@3Vc_ctf_engine@@A
c_ctf_engine internal_ctf_engine;

// @address 0x55a910 ?get_type@c_ctf_engine@@UBAJXZ
long c_ctf_engine::get_type() const
{
    return _game_engine_type_ctf;
}

// @address 0x55a910 ?get_simulation_entity_type@c_ctf_engine@@UBA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_ctf_engine::get_simulation_entity_type() const
{
    return _simulation_entity_type_ctf_engine_globals;
}

// @address 0x1c3400 ?enable_lead_change_messages@c_ctf_engine@@UBA_NXZ
bool c_ctf_engine::enable_lead_change_messages() const
{
    return false;
}

// @address 0x2f8de0 ?get_sudden_death_time@c_ctf_engine@@UBAFXZ
short c_ctf_engine::get_sudden_death_time() const
{
    return ctf_variant->m_sudden_death_time;
}

// @address 0x2f8df0 ?initialize_object_data@c_ctf_engine@@UBAXJ@Z
void c_ctf_engine::initialize_object_data(long object_id) const
{
    ctf_array_element(ctf_globals_get()->flag_reset_timer, object_id) = -1;
    ctf_array_element(ctf_globals_get()->timeout_return_second_counter, object_id) = 0;
    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_reset_timers_bit));
    ctf_array_element(ctf_globals_get()->touch_return_timer, object_id) = -1;
    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_touch_return_timers_bit));
    ctf_array_element(ctf_globals_get()->flag_weapon_flags, object_id) = 0;
    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_flags_bit));
}

// @address 0x2f8e70 ?initialize_for_new_round@c_ctf_engine@@UBA_NXZ
bool c_ctf_engine::initialize_for_new_round() const
{
    for (long team = 0; team < 9; team++) {
        ctf_globals_get()->goal_areas_by_team_designator[team].initialize(_object_mask_ctf_area, FLAG(_multiplayer_object_ctf_flag_return_area_bit), (e_multiplayer_team_designator)team);
        ctf_globals_get()->spawn_areas_by_team_designator[team].initialize(_object_mask_ctf_area, FLAG(_multiplayer_object_ctf_flag_spawn_location_bit), (e_multiplayer_team_designator)team);
    }
    ctf_globals_get()->helper_flags &= ~FLAG(_shared_helper_sudden_death_bit);
    ctf_globals_get()->helper_flags &= ~FLAG(_shared_helper_sudden_death_grace_timeout_bit);
    ctf_globals_get()->sudden_death_ticks = 0;
    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
    ctf_globals_get()->object_returned_by_player = 0;
    return true;
}

void c_ctf_engine::dispose_from_old_map() const
{
    ctf_variant = 0;
}


// @address 0x2f8f40 ?initialize_for_new_map@c_ctf_engine@@UBA_NXZ
bool c_ctf_engine::initialize_for_new_map() const
{
    game_options *options = &tls_game_globals()->options;
    const c_game_variant *variant = options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
    variant->get_active_variant()->can_be_cast_to(_game_engine_type_ctf, (const void **)&ctf_variant);

    s_ctf_globals *globals = ctf_globals_get();
    if (globals != 0)
        game_engine_initialize_team_area_sets(globals->goal_areas_by_team_designator.begin());
    memset(globals, 0, sizeof(*globals));
    for (long i = 0; i < 9; i++)
        globals->flag_reset_timer[i] = -1;
    for (long i = 0; i < 9; i++)
        globals->touch_return_timer[i] = -1;
    for (long i = 0; i < 9; i++)
        globals->failure_event_timer[i] = -1;
    for (long i = 0; i < 9; i++)
        globals->player_emblem_for_flag[i] = -1;

    signed char game_type = (signed char)ctf_variant->m_game_type.get();
    if (game_type != 1) {
        if (game_type == 2)
            globals->flags |= FLAG(_ctf_shared_flag_neutral_object_gametype);
    } else {
        globals->flags |= FLAG(_ctf_shared_flag_single_object_gametype);
    }
    return true;
}

// @address 0x2f90a0 ?game_starting@c_ctf_engine@@UBAXXZ
void c_ctf_engine::game_starting() const
{
    if (game_engine_ctf_is_predicted())
        return;
    if (side_switch_ctf()) {
        ctf_globals_get()->defensive_team_index = (e_game_team)game_engine_next_active_team(-1);
        simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_defensive_team_bit));
    }
    create_all_flags();
    ctf_globals_get()->sudden_death_ticks = 0;
}

// @address 0x261080 ?game_engine_send_event@@YAXPAUs_game_engine_event_data@@@Z
// @address 0x2fc688 ?team_near_object@@YA_NJM_N@Z
static __forceinline void game_engine_ctf_initialize_event(long event_type, long type, s_game_engine_event_data *event_data)
{
    event_data->event_type = event_type;
    event_data->event = type;
    event_data->event_identifier = -1;
    event_data->audience_player_index = -1;
    event_data->cause_player_index = -1;
    event_data->cause_team_index = -1;
    event_data->effect_player_index = -1;
    event_data->effect_team_index = -1;
    event_data->event_quantity = 0;
    event_data->territory_index = -1;
}
static __forceinline void game_engine_ctf_set_event_cause_player_and_team(long player_index, s_game_engine_event_data *event_data)
{
    event_data->cause_player_index = player_index;
    event_data->cause_team_index = ctf_player_get(player_index)->configuration.host.team_index;
}
// @address 0x2f9178 ?emit_game_start_event@c_ctf_engine@@UBAXJ@Z
void c_ctf_engine::emit_game_start_event(long player_index) const
{
    s_game_engine_event_data event;
    game_engine_ctf_initialize_event(_game_engine_event_type_ctf, _game_engine_ctf_event_game_start, &event);
    event.audience_player_index = player_index;
    game_engine_send_event(&event);
}

static __forceinline e_game_team game_engine_ctf_flag_identifier_to_team_index(short identifier)
{
    if (identifier == 8)
        return _game_team_none;
    return (e_game_team)identifier;
}

// @address 0x2f91d0 ?emit_object_returned_event@c_ctf_engine@@UBAXJ_N@Z
void c_ctf_engine::emit_object_returned_event(long object_id, bool returned_by_player) const
{
    s_game_engine_event_data event;
    game_engine_ctf_initialize_event(_game_engine_event_type_ctf, (returned_by_player == false) + 4, &event);
    event.effect_team_index = game_engine_ctf_flag_identifier_to_team_index((short)object_id);
    game_engine_send_event(&event);
}

// @address 0x2f9248 ?player_activated@c_ctf_engine@@UBAXJ@Z
void c_ctf_engine::player_activated(long player_index) const
{
    player_datum *player = ctf_player_get(player_index);
    if (player->configuration.host.team_index >= 0 && player->configuration.host.team_index < k_multiplayer_team_count && game_engine_get_round() == 0) {
        emit_game_start_event(player_index);
        if (side_switch_ctf())
            side_switch_ctf_generate_side_event(player_index);
    }
}



static __forceinline long game_engine_ctf_current_weapon(const s_ctf_object_datum *unit)
{
    long weapon = NONE;
    if (unit->current_weapon != NONE)
        weapon = unit->weapons[unit->current_weapon];
    return weapon;
}
static __forceinline void game_engine_ctf_insert_score_event(long player_index, long identifier)
{
    if (g_game_results_globals.recording && !g_game_results_globals.recording_paused) {
        s_game_results_event event;
        memset(event.player_indices, 0, sizeof(event) - offsetof(s_game_results_event, player_indices));
        event.type = _game_results_event_type_score;
        event.player_indices[0] = (signed char)player_index;
        event.player_indices[1] = NONE;
        unsigned long seconds = (unsigned long)_time64(0);
        event.carry.type = _game_results_event_carry_type_flag;
        event.carry.weapon_index = identifier;
        event.carry.time = seconds - g_current_game_results.start_time;
        if (game_results_get_player_position(player_index, &event.carry.position))
            game_results_insert_event(&event);
    }
}
static __forceinline long game_engine_ctf_inventory_weapon(long unit_index, short slot)
{
    long weapon_index = NONE;
    if (slot != NONE)
        weapon_index = ctf_object_get(unit_index)->weapons[slot];
    return weapon_index;
}

// @address 0x2f92f8 ?process_player_holding_object@c_ctf_engine@@UBAXJJ@Z
void c_ctf_engine::process_player_holding_object(long player_index, long object_id) const
{
    long player_team = 0;
    player_datum *player = ctf_player_get(player_index);
    long weapon_index = game_engine_ctf_inventory_weapon(player->unit_index, ctf_object_get(player->unit_index)->current_weapon);
    e_multiplayer_team_designator team = game_engine_team_index_to_team_designator((e_game_team)player->configuration.host.team_index);
    s_ctf_globals *globals = ctf_globals_get();
    if (globals->goal_areas_by_team_designator[team].player_in_set(player_index, 0)) {
        bool can_score = true;
        if (((byte)ctf_variant->m_flags.m_storage) & FLAG(_flag_at_home_to_score_bit)) {
            player_team = player->configuration.host.team_index;
            if (game_engine_multiplayer_weapon_get((short)player_team))
                can_score = (globals->flag_weapon_flags[player_team] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit)) == 0;
            else
                can_score = false;
        }
        if (can_score) {
            e_game_team flag_team = game_engine_ctf_flag_identifier_to_team_index((short)object_id);
            game_engine_ctf_insert_score_event(player_index, object_id);
            player_score(player_index, flag_team);
            flag_reset(weapon_index, false);
            initialize_object_data(object_id);
            if (ctf_variant->m_respawn.get() != _respawn_normal) {
                c_player_in_game_iterator iterator;
                iterator.begin();
                while (iterator.next()) {
                    player_datum *other = iterator.get_datum();
                    if ((other->flags & FLAG(_player_left_game_bit)) == 0 && (other->flags & FLAG(_player_active_in_game_bit)) && other->unit_index == NONE) {
                        bool respawn = false;
                        switch (ctf_variant->m_respawn) {
                        case _respawn_on_friendly_capture: if (other->configuration.host.team_index == player->configuration.host.team_index) respawn = true; break;
                        case _respawn_on_enemy_capture: if (other->configuration.host.team_index != player->configuration.host.team_index) respawn = true; break;
                        case _respawn_on_any_capture: respawn = true; break;
                        }
                        if (respawn)
                            player_force_spawn(iterator.get_index());
                    }
                }
            }
        } else if ((word)globals->failure_event_timer[player->configuration.host.team_index] == 0xffff) {
            s_game_engine_event_data event;
            game_engine_ctf_initialize_event(_game_engine_event_type_ctf, _game_engine_ctf_event_flag_capture_faliure, &event);
            game_engine_ctf_set_event_cause_player_and_team(player_index, &event);
            event.effect_team_index = player->configuration.host.team_index;
            game_engine_send_event(&event);
            short ticks = tls_game_time_globals()->tick_rate;
            ctf_globals_get()->failure_event_timer[player->configuration.host.team_index] = ticks * 5;
        }
    }
}


// @address 0x2f97c0 ?update_flag_emblem@@YAXJ@Z
void update_flag_emblem(long weapon_index)
{
    int leading_player = -1;
    int leading_score = (int)0x80000000;
    c_player_in_game_iterator iterator;
    iterator.begin();
    int flag_team = ctf_object_get(weapon_index)->multiplayer_weapon_identifier;
    while ((unsigned char)iterator.next() != 0) {
        if (flag_team == 8 || iterator.get_datum()->configuration.host.team_index == flag_team) {
            int player_index = iterator.get_index();
            int player_score = game_engine_get_player_kills(player_index);
            if (player_score > leading_score) {
                leading_player = player_index;
                leading_score = player_score;
            }
        }
    }
    if ((unsigned int)flag_team <= 8)
        ctf_globals_get()->player_emblem_for_flag[flag_team] = leading_player;
}

// @address 0x2f9890 get_shared_hud_interface_state
extern "C" void get_shared_hud_interface_state(long player_index, game_engine_interface_state *interface_state)
{
    bool sudden_death = (ctf_globals_get()->helper_flags & FLAG(_shared_helper_sudden_death_bit)) != 0;
    if (sudden_death && (ctf_globals_get()->helper_flags & FLAG(_shared_helper_sudden_death_grace_timeout_bit)) == 0)
    {
        interface_state->in_sudden_death = true;
        if (static_cast<const c_ctf_engine *>(current_game_engine())->get_sudden_death_time() < 0)
            interface_state->timed_game = false;
        else if ((ctf_globals_get()->helper_flags & FLAG(_shared_helper_sudden_death_grace_timeout_bit)) != 0)
        {
            interface_state->in_sudden_death = false;
            interface_state->timed_game = true;
        }
    }
}





static __forceinline const s_multiplayer_constants *game_engine_ctf_get_constants()
{
    const cache_file_tag_instance *tags = global_tag_instances;
    const s_multiplayer_globals_definition *multiplayer_globals = (const s_multiplayer_globals_definition *)
        tags[datum_index_to_absolute_index(global_game_globals->multiplayer_globals_index)].definition;
    const s_multiplayer_runtime_globals_definition *runtime =
        (const s_multiplayer_runtime_globals_definition *)multiplayer_globals->runtime.address;
    return (const s_multiplayer_constants *)runtime->multiplayer_constants.address;
}
static __forceinline bool game_engine_ctf_object_is_outside_map(const s_ctf_object_datum *weapon)
{
    return (weapon->object_flags >> _active_goal_area_bit) & 1;
}


static __forceinline const s_multiplayer_universal_globals_definition *game_engine_ctf_get_universal()
{
    const cache_file_tag_instance *tags = global_tag_instances;
    const s_multiplayer_globals_definition *multiplayer_globals = (const s_multiplayer_globals_definition *)
        tags[datum_index_to_absolute_index(global_game_globals->multiplayer_globals_index)].definition;
    return (const s_multiplayer_universal_globals_definition *)multiplayer_globals->universal.address;
}

static __forceinline unsigned long game_engine_ctf_color_to_pixel32(const real_rgb_color *color)
{
    unsigned long red = (long)(color->red * 255.0f);
    unsigned long green = (long)(color->green * 255.0f);
    unsigned long blue = (long)(color->blue * 255.0f);
    return ((((0xff00 | red) << 8) | green) << 8) | blue;
}
// @address 0x2f9938 ?get_hud_interface_state@c_ctf_engine@@UBAXJPAUgame_engine_interface_state@@@Z
void c_ctf_engine::get_hud_interface_state(long player_index, game_engine_interface_state *interface_state) const
{
    long team = ctf_player_get(player_index)->configuration.host.team_index;
    const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)team);
    get_shared_hud_interface_state(player_index, interface_state);
    if (tracker) {
        const s_multiplayer_universal_globals_definition *universal = game_engine_ctf_get_universal();
        const s_multiplayer_constants *constants = game_engine_ctf_get_constants();
        real_point3d position;
        object_get_origin(tracker->weapon_index, &position);
        if (ctf_array_element(ctf_globals_get()->touch_return_timer, (short)team) > 0 &&
            player_within_distance_of_position(player_index, &position,
                constants->flag_reset_stop_distance * constants->flag_reset_stop_distance)) {
            c_static_wchar_string<256> text;
            string_list_get_normal_string(universal->multiplayer_text_index, _string_id_game_engine__returning_flag, &text);
            usnzprintf(interface_state->arming_meter_string, 64, text.get_string());
            interface_state->arming_meter_available = true;
            interface_state->arming_meter_fraction = (float)ctf_array_element(ctf_globals_get()->touch_return_timer, (short)team) /
                (float)(tls_game_time_globals()->tick_rate * ((short)ctf_variant->m_touch_return_time));
            real_rgb_color color = network_get_team_color((e_game_team)team);
            interface_state->arming_meter_color = game_engine_ctf_color_to_pixel32(&color);
        }
    }
    tracker = game_engine_multiplayer_weapon_get((short)team);
    if (tracker) {
        if (tracker->owner_player_index != NONE)
            interface_state->variant_custom_flags |= FLAG(game_engine_interface_state::_variant_custom_b_available_bit);
        else if (ctf_globals_get()->flag_weapon_flags[team] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit))
            interface_state->variant_custom_flags |= FLAG(game_engine_interface_state::_variant_custom_c_available_bit);
    }
    for (long identifier = 0; identifier < 9; identifier++) {
        const s_multiplayer_weapon_tracker *flag = game_engine_multiplayer_weapon_get((short)identifier);
        if (flag && flag->owner_player_index != NONE) {
            player_datum *carrier = ctf_player_get(flag->owner_player_index);
            if (carrier && carrier->configuration.host.team_index == team) {
                interface_state->variant_custom_flags |= FLAG(game_engine_interface_state::_variant_custom_a_available_bit);
                break;
            }
        }
    }
}

// @address 0x2f9bf0 ?update_object@c_ctf_engine@@UBA_NPBUs_multiplayer_weapon_tracker@@@Z
bool c_ctf_engine::update_object(const s_multiplayer_weapon_tracker *object_tracker) const
// match: 0x2f9bf0: value range assumption guides branch lowering
{ __assume(this != 0);
    long touch_return_ticks = ((short)ctf_variant->m_touch_return_time) * tls_game_time_globals()->tick_rate;
    long reset_timeout = ctf_variant->m_flag_reset_time;
    s_ctf_object_datum *weapon = ctf_object_get(object_tracker->weapon_index);
    long identifier = weapon->multiplayer_weapon_identifier;
    bool reset = false;
    if ((unsigned long)identifier <= 8) {
        bool carried = object_tracker->owner_player_index != NONE;
        bool at_home = (ctf_globals_get()->flag_weapon_flags[identifier] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit)) == 0;
        if (!game_engine_ctf_is_predicted()) {
            if (carried)
                game_results_insert_carry_event(object_tracker->owner_player_index, _game_results_event_carry_type_flag, object_tracker->multiplayer_weapon_identifier);
            if (carried || at_home) {
                if ((word)ctf_array_element(ctf_globals_get()->flag_reset_timer, identifier) != 0xffff) {
                    ctf_array_element(ctf_globals_get()->timeout_return_second_counter, identifier) = -1;
                    ctf_array_element(ctf_globals_get()->flag_reset_timer, identifier) = -1;
                    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_reset_timers_bit));
                }
            }
            if (!at_home) {
                if (touch_return_ticks >= 0) {
                    if (team_near_object(object_tracker->weapon_index,
                        game_engine_ctf_get_constants()->flag_reset_stop_distance, true) && !carried) {
                        ++ctf_array_element(ctf_globals_get()->touch_return_timer, identifier);
                        if (ctf_array_element(ctf_globals_get()->touch_return_timer, identifier) >= touch_return_ticks) {
                            ctf_globals_get()->object_returned_by_player = true;
                            reset = true;
                        }
                        simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_touch_return_timers_bit));
                    } else if (ctf_array_element(ctf_globals_get()->touch_return_timer, identifier) > 0) {
                        --ctf_array_element(ctf_globals_get()->touch_return_timer, identifier);
                        simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_touch_return_timers_bit));
                    }
                }
                if (!carried && reset_timeout > 0) {
                    ++ctf_array_element(ctf_globals_get()->timeout_return_second_counter, identifier);
                    if (ctf_array_element(ctf_globals_get()->timeout_return_second_counter, identifier) >= tls_game_time_globals()->tick_rate) {
                        if (ctf_array_element(ctf_globals_get()->flag_reset_timer, identifier) < 255)
                            ++ctf_array_element(ctf_globals_get()->flag_reset_timer, identifier);
                        simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_reset_timers_bit));
                        ctf_array_element(ctf_globals_get()->timeout_return_second_counter, identifier) = -1;
                        if (ctf_array_element(ctf_globals_get()->flag_reset_timer, identifier) >= reset_timeout)
                            reset = true;
                    }
                }
                if (reset && !game_engine_ctf_object_is_outside_map(weapon) && weapon->location == 0xff)
                    reset = false;
            }
            update_flag_emblem(object_tracker->weapon_index);
        }
    }
    if (ctf_array_element(ctf_globals_get()->failure_event_timer, identifier) > 0)
        --ctf_array_element(ctf_globals_get()->failure_event_timer, identifier);
    else
        ctf_array_element(ctf_globals_get()->failure_event_timer, identifier) = -1;
    return reset;
}

// @address 0x2fa100 ?object_get_emblem_player@c_ctf_engine@@UBAJJ@Z
long c_ctf_engine::object_get_emblem_player(long object_index) const
{
    long result = -1;
    s_ctf_object_datum *object = ctf_object_get(object_index);
    if ((1 << object->identifier.get_type() & _object_mask_weapon) != 0) {
        s_ctf_object_datum *weapon = object;
        if (weapon->multiplayer_weapon_identifier >= 0 && weapon->multiplayer_weapon_identifier < 9)
            result = ctf_globals_get()->player_emblem_for_flag[weapon->multiplayer_weapon_identifier];
    }
    return result;
}
// @address 0x2fa288 ?player_killed_player_get_kill_message@c_ctf_engine@@UBAJJJ_N@Z
long c_ctf_engine::player_killed_player_get_kill_message(long killing_player_index, long dead_player_index, bool friendly_fire) const
{
    int result = -1;
    if (killing_player_index != -1 && (int)dead_player_index != -1 && friendly_fire == 0 &&
        game_engine_get_carried_multiplayer_weapon_index((long)dead_player_index, _weapon_multiplayer_type_ctf_flag) != -1) {
        result = 0x28;
    }
    return result;
}

// @address 0x2fa2e8 ?assemble_spawn_influencers_for_player@c_ctf_engine@@UBAXJPAUs_netgame_goal_influencer@@PAJ@Z
void c_ctf_engine::assemble_spawn_influencers_for_player(long player_index, s_netgame_goal_influencer *influencers,
    long *in_out_count) const
{
    *in_out_count = 0;
    for (long team = 0; team < 9; team++) {
        long weapon_index = -1;
        bool flag_is_away = team_flag_is_away((e_multiplayer_team_designator)team, &weapon_index);
        if (flag_is_away && weapon_index != -1) {
            influencers[*in_out_count].type = _spawn_influencer_type_ctf_flag_away;
            influencers[*in_out_count].object_index = weapon_index;
            *in_out_count = *in_out_count + 1;
            if (*in_out_count == 16)
                break;
        }
    }
}
// @address 0x2fa378 ?compare_teams@c_ctf_engine@@UBAJW4e_game_team@@0@Z
long c_ctf_engine::compare_teams(e_game_team team_a, e_game_team team_b) const
{
    long result = 0;
    if (::game_engine_is_team_active(team_a) && ::game_engine_is_team_active(team_b))
        result = game_results_statistic_get_current(-1, team_b, _game_results_statistic_ctf_flag_grabs) - game_results_statistic_get_current(-1, team_a, _game_results_statistic_ctf_flag_grabs);
    return result;
}
// @address 0x2fa448 ?multiplayer_weapon_register@c_ctf_engine@@UBAXJ@Z
static __forceinline void game_engine_ctf_flag_update_color(long weapon_index)
{
    s_ctf_object_datum *weapon = ctf_object_get(weapon_index);
    if (weapon->multiplayer_weapon_identifier != -1) {
        long team = (weapon->multiplayer_weapon_identifier >= 0 && weapon->multiplayer_weapon_identifier < k_multiplayer_team_count) ?
            weapon->multiplayer_weapon_identifier : -1;
        real_rgb_color color = network_get_team_color((e_game_team)team);
        object_set_base_change_color_by_index(weapon_index, _object_change_color_primary, &color);
    }
}

void c_ctf_engine::multiplayer_weapon_register(long weapon_index) const
{
    game_engine_ctf_flag_update_color(weapon_index);
}

static __forceinline short ctf_weapon_get_multiplayer_type(long weapon_index)
{
    const s_ctf_weapon_definition *definition =
        (const s_ctf_weapon_definition
            *)global_tag_instances[datum_index_to_absolute_index(ctf_object_get(weapon_index)->definition_index)].definition;
    return definition->multiplayer_weapon_type;
}
// @address 0x2fa4e0 ?multiplayer_weapon_picked_up@c_ctf_engine@@UBAXJJ@Z
void c_ctf_engine::multiplayer_weapon_picked_up(long weapon_index, long unit_index) const
{
    if (!game_engine_ctf_is_predicted() && ctf_weapon_get_multiplayer_type(weapon_index) == _weapon_multiplayer_type_ctf_flag) {
        s_ctf_object_datum *weapon = ctf_object_get(weapon_index);
        s_ctf_object_datum *unit = ctf_object_get(unit_index);
        long flag_index = weapon->multiplayer_weapon_identifier;
        if (flag_index != -1) {
            bool stolen = false;
            if (unit->unit_player_index != -1) {
                player_datum *player = ctf_player_get(unit->unit_player_index);
                if (!TEST_BIT(ctf_globals_get()->flag_weapon_flags[flag_index], _ctf_engine_flag_weapon_has_been_touched_bit)) {
                    game_results_statistic_increment(datum_index_to_absolute_index(unit->unit_player_index),
                        (e_game_team)player->configuration.host.team_index,
                        _game_results_statistic_ctf_flag_grabs, 1);
                    stolen = true;
                }
            }
            ctf_globals_get()->flag_weapon_flags[flag_index] |= FLAG(_ctf_engine_flag_weapon_has_been_touched_bit);
            simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_flags_bit));
            ctf_globals_get()->touch_return_timer[flag_index] = -1;
            simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_touch_return_timers_bit));
            if (flag_index >= 0 && flag_index < 9) {
                ctf_globals_get()->flag_reset_timer[flag_index] = -1;
                ctf_globals_get()->timeout_return_second_counter[flag_index] = 0;
                simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_reset_timers_bit));
            }
            if (unit->unit_player_index != -1 && flag_index >= 0 && flag_index < 9) {
                s_game_engine_event_data event_data;
                game_engine_ctf_initialize_event(_game_engine_event_type_ctf, stolen ? _game_engine_ctf_event_flag_grabbed_from_stand : _game_engine_ctf_event_flag_taken, &event_data);
                game_engine_ctf_set_event_cause_player_and_team(unit->unit_player_index, &event_data);
                event_data.effect_team_index = ctf_flag_identifier_to_team_index((short)flag_index);
                game_engine_send_event(&event_data);
            }
        }
    }
}
// @address 0x2fa6e0 ?multiplayer_weapon_dropped@c_ctf_engine@@UBAXJJ@Z
void c_ctf_engine::multiplayer_weapon_dropped(long weapon_index, long unit_index) const
{
    if (!game_engine_ctf_is_predicted() && ctf_weapon_get_multiplayer_type(weapon_index) == _weapon_multiplayer_type_ctf_flag) {
        s_ctf_object_datum *weapon = ctf_object_get(weapon_index);
        long flag_index = weapon->multiplayer_weapon_identifier;
        if (flag_index >= 0 && flag_index < 9) {
            s_ctf_object_datum *unit = ctf_object_get(unit_index);
            if (TEST_BIT(ctf_globals_get()->flag_weapon_flags[flag_index], _ctf_engine_flag_weapon_has_been_touched_bit)) {
                ctf_globals_get()->flag_reset_timer[flag_index] = -1;
                ctf_globals_get()->timeout_return_second_counter[flag_index] = 0;
            } else {
                ctf_globals_get()->flag_reset_timer[flag_index] = -1;
                ctf_globals_get()->timeout_return_second_counter[flag_index] = 0;
            }
            simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_reset_timers_bit));
            if (unit->unit_player_index != -1 && !TEST_BIT(ctf_globals_get()->helper_flags, _shared_helper_suppress_flag_dropped_message_bit)) {
                s_game_engine_event_data event_data;
                game_engine_ctf_initialize_event(_game_engine_event_type_ctf, _game_engine_ctf_event_flag_dropped, &event_data);
                game_engine_ctf_set_event_cause_player_and_team(unit->unit_player_index, &event_data);
                event_data.effect_team_index = ctf_flag_identifier_to_team_index((short)flag_index);
                game_engine_send_event(&event_data);
            }
        }
    }
}
// @address 0x2fa858 ?sudden_death_proximity_check@c_ctf_engine@@UBA_NJM@Z
bool c_ctf_engine::sudden_death_proximity_check(long weapon_index, float radius) const
{
    bool result = false;
    bool (*near_object)(long, float, bool) = team_near_object;
    if (near_object(weapon_index, radius, false))
        result = true;
    return result;
}
e_game_team c_ctf_engine::get_defending_team_index() const
{
    e_game_team result = _game_team_none;
    if (global_scenario->flags & FLAG(_scenario_symmetrical_multiplayer_map_bit))
        result = (e_game_team)game_engine_next_active_team(-1);
    else
        result = (e_game_team)ctf_globals_get()->defensive_team_index;
    return result;
}
// @address 0x2fad80 ?static_spawn_zone_is_valid_for_player@c_ctf_engine@@UBA_NJPBUs_static_spawn_zone@@@Z
bool c_ctf_engine::static_spawn_zone_is_valid_for_player(long player_index, const s_static_spawn_zone *spawn_zone) const
{
    bool result = true;
    if ((spawn_zone->flags & FLAG(_static_spawn_zone_disabled_if_flag_home_bit)) != 0 || (spawn_zone->flags & FLAG(_static_spawn_zone_disabled_if_flag_away_bit)) != 0) {
        player_datum *player = ctf_player_get(player_index);
        long team_index = side_switch_ctf() ? ctf_globals_get()->defensive_team_index : player->configuration.host.team_index;
        const s_multiplayer_weapon_tracker *weapon = game_engine_multiplayer_weapon_get((short)team_index);
        if (weapon != 0) {
            bool at_home = (ctf_globals_get()->flag_weapon_flags[team_index] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit)) == 0;
            if (((spawn_zone->flags & FLAG(_static_spawn_zone_disabled_if_flag_home_bit)) != 0 && at_home) ||
                ((spawn_zone->flags & FLAG(_static_spawn_zone_disabled_if_flag_away_bit)) != 0 && !at_home))
                result = false;
        }
    }
    return result;
}
static __forceinline long ctf_object_get_ultimate_parent(long object_index)
{
    long ultimate_parent_index = NONE;
    while (object_index != NONE)
    {
        ultimate_parent_index = object_index;
        object_index = ctf_object_get(object_index)->parent_object_index;
    }
    return ultimate_parent_index;
}
// @address 0x2fae68 ?allow_weapon_pickup@c_ctf_engine@@UBA_NJJ@Z
bool c_ctf_engine::allow_weapon_pickup(long player_index, long weapon_index) const
{
    bool result = true;
    if (ctf_weapon_get_multiplayer_type(weapon_index) != _weapon_multiplayer_type_ctf_flag)
        result = c_game_engine::allow_weapon_pickup(player_index, weapon_index);
    if (result && player_index != NONE && weapon_index != NONE) {
        long identifier = ctf_object_get(weapon_index)->multiplayer_weapon_identifier;
        if (ctf_weapon_get_multiplayer_type(weapon_index) == _weapon_multiplayer_type_ctf_flag) {
            if (identifier != NONE && identifier != 8 && identifier == ctf_player_get(player_index)->configuration.host.team_index)
                result = false;
        }
    }
    return result;
}

// @address 0x2faf48 ?player_is_helping_flag_carrier@@YA_NJ@Z
bool player_is_helping_flag_carrier(long player_index)
{
    player_datum *player = ctf_player_get(player_index);
    bool helping = false;
    if (player->unit_index != NONE)
    {
        long ultimate_parent_index = ctf_object_get_ultimate_parent(player->unit_index);
        if (ultimate_parent_index != player->unit_index)
        {
            c_player_with_unit_iterator iterator;
            iterator.begin();
            while (iterator.next())
            {
                if (iterator.get_index() != player_index &&
                    iterator.get_datum()->configuration.host.team_index == player->configuration.host.team_index &&
                    game_engine_get_carried_multiplayer_weapon_index(iterator.get_index(), _weapon_multiplayer_type_ctf_flag) != NONE &&
                    iterator.get_datum()->unit_index != NONE &&
                    ctf_object_get_ultimate_parent(iterator.get_datum()->unit_index) == ultimate_parent_index)
                {
                    helping = true;
                }
            }
        }
    }
    return helping;
}
// @address 0x2fb068 team_has_object
extern "C" bool team_has_object(long team_index)
{
    bool result = false;
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        if (iterator.get_datum()->configuration.host.team_index == team_index &&
            game_engine_get_carried_multiplayer_weapon_index(iterator.get_index(), _weapon_multiplayer_type_ctf_flag) != NONE)
        {
            result = true;
            break;
        }
    }
    return result;
}
static __forceinline bool ctf_player_has_flag(long player_index)
{
    return game_engine_get_carried_multiplayer_weapon_index(player_index, _weapon_multiplayer_type_ctf_flag) != NONE;
}

static __forceinline long ctf_player_index_from_user_index(long user_index)
{
    long player_index = NONE;
    if (user_index != NONE)
        player_index = tls_player_mapping_globals()->output_user_player_mapping[user_index];
    return player_index;
}



static __forceinline void ctf_chud_submit_navpoint(long user_index, s_chud_navpoint *navpoint)
{
    if ((unsigned long)user_index <= 3)
        chud_persistent_user_data()[user_index].m_navpoint_manager.submit_navpoint(navpoint);
}
static __forceinline void ctf_engine_build_goal_nav_point(s_chud_navpoint *navpoint, long object_index, bool has_flag,
    const real_point3d *position)
{
    navpoint->navpoint_identifier = object_index;
    navpoint->flags = (FLAG(_chud_navpoint_draw_offscreen_bit) | FLAG(_chud_navpoint_show_on_motion_sensor_bit) | FLAG(_chud_navpoint_can_display_distance_bit));
    navpoint->arrow_type = _chud_navpoint_arrow_type_objective;
    navpoint->icon_type = -1;
    navpoint->alpha = 1.0f;
    navpoint->color_type = !has_flag;
    navpoint->navpoint_text[0] = 0;
    navpoint->position_worldspace = *position;
}

// @address 0x2fb110 ?submit_nav_points@c_ctf_engine@@UBAXJJ@Z
void c_ctf_engine::submit_nav_points(long user_index, long named_player_index) const
{
    c_game_engine::submit_nav_points(user_index, named_player_index);

    s_chud_navpoint navpoint;
    long player_index = ctf_player_index_from_user_index(user_index);
    player_datum *player = ctf_player_get(player_index);
    bool has_flag = player_is_helping_flag_carrier(player_index) || ctf_player_has_flag(player_index);

    if (team_has_object(player->configuration.host.team_index) && game_engine_in_round())
    {
        e_multiplayer_team_designator team_designator =
            game_engine_team_index_to_team_designator((e_game_team)player->configuration.host.team_index);
        if (team_designator != _multiplayer_team_designator_neutral)
        {
            c_area_set<c_area, 3> *goal_areas = &ctf_globals_get()->goal_areas_by_team_designator[team_designator];
            for (c_area *area = goal_areas->begin(); area != goal_areas->end(); ++area)
            {
                const real_point3d *center = &area->m_boundary_data.boundary_transform.position;
                ctf_engine_build_goal_nav_point(&navpoint, area->m_object_index, has_flag, center);
                ctf_chud_submit_navpoint(user_index, &navpoint);
            }
        }
    }

    if (game_engine_in_round())
    {
        for (long team_index = 0; team_index < k_multiplayer_team_count; ++team_index)
        {
            const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)team_index);
            if (tracker != 0 && tracker->owner_player_index == NONE)
            {
                bool at_home = (ctf_globals_get()->flag_weapon_flags[team_index] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit)) == 0;
                bool enemy_team = team_index != player->configuration.host.team_index;
                if (enemy_team || !at_home || side_switch_ctf())
                {
                    if (ctf_engine_build_flag_nav_point(&navpoint, tracker->weapon_index, true, enemy_team, at_home))
                    {
                        ctf_chud_submit_navpoint(user_index, &navpoint);
                    }
                }
            }
        }
    }
}

// @address 0x2fb390 ?build_player_nav_point@c_ctf_engine@@UBA_NJJJ_NPAUs_chud_navpoint@@@Z
bool c_ctf_engine::build_player_nav_point(long user_index, long target_player_index, long named_player_index, bool name_only,
    s_chud_navpoint *navpoint) const
{
    bool result = c_game_engine::build_player_nav_point(user_index, target_player_index, named_player_index, name_only, navpoint);
    if (result && ctf_player_has_flag(target_player_index))
    {
        navpoint->icon_type = _chud_navpoint_icon_type_flag;
        if (navpoint->arrow_type == -1)
        {
            navpoint->arrow_type = _chud_navpoint_arrow_type_enemy;
        }
        navpoint->flags |= FLAG(_chud_navpoint_draw_offscreen_bit);
    }
    return result;
}

// @address 0x2fb418 ?prepare_for_new_state@c_ctf_engine@@UBAXJ@Z
void c_ctf_engine::prepare_for_new_state(long new_state) const
{
    if (new_state == _game_engine_state_in_round) {
        long team = game_engine_next_active_team((e_game_team)ctf_globals_get()->defensive_team_index);
        if (team == -1)
            team = game_engine_next_active_team(-1);
        if (team == -1 && ctf_globals_get()->defensive_team_index != -1)
            team = ctf_globals_get()->defensive_team_index;
        if (game_engine_get_round() != 0)
            side_switch_ctf_switch_sides((e_game_team)team);
    }
}

// @address 0x2fb4c0 ?test_flag@c_ctf_engine@@UBA_NJ@Z
bool c_ctf_engine::test_flag(long flag) const
{
    bool result = false;
    long tested_flag = flag;
    if (tested_flag == 0)
        result = true;
    return result;
}

// @address 0x2fb4d8 ?apply_game_engine_traits_for_player@c_ctf_engine@@UBAXJPAVc_player_traits@@@Z
void c_ctf_engine::apply_game_engine_traits_for_player(long player_index, c_player_traits *traits) const
{
    if (ctf_player_has_flag(player_index))
    {
        traits->set(ctf_variant->get_carrier_traits(), false);
    }
}

// @address 0x2fb530 ?validate_team_designator_for_new_map@c_ctf_engine@@UBA_NW4e_multiplayer_team_designator@@@Z
bool c_ctf_engine::validate_team_designator_for_new_map(e_multiplayer_team_designator team_designator_index) const
{
    if (!ctf_globals_get()->goal_areas_by_team_designator[team_designator_index].exist())
        ctf_globals_get()->goal_areas_by_team_designator[team_designator_index].initialize(_object_mask_ctf_area, FLAG(_multiplayer_object_ctf_flag_spawn_location_bit), team_designator_index);
    if (!ctf_globals_get()->spawn_areas_by_team_designator[team_designator_index].exist())
        ctf_globals_get()->spawn_areas_by_team_designator[team_designator_index].initialize(_object_mask_ctf_area, FLAG(_multiplayer_object_ctf_flag_return_area_bit), team_designator_index);
    return ctf_globals_get()->spawn_areas_by_team_designator[team_designator_index].exist()
        || ctf_globals_get()->goal_areas_by_team_designator[team_designator_index].exist();
}

extern "C" {
}
// @address 0x2fb638 get_flag_spawn_position
// match: 0x2fb638: __restrict loads the area point's y and z before storing y to out_position (lwz r8/r10, then stw)
extern "C" unsigned char get_flag_spawn_position(int team_designator, real_point3d *__restrict out_position, c_area **out_area)
{
    c_area_set<c_area, 3> *areas = &ctf_globals_get()->spawn_areas_by_team_designator[team_designator];
    bool result = false;
    long count = areas->get_area_count();
    bool valid = count > 0;
    if (valid) {
        short index = (short)(((random_seed_next(tls_random_seed()) >> 16) * (short)count) >> 16);
        c_area *point = &(*areas)[index];
        *out_position = point->m_boundary_data.boundary_transform.position;
        if (out_area)
            *out_area = point;
        result = 1;
    }
    return result;
}
static __forceinline const c_ctf_engine *ctf_current_game_engine()
{
    if (game_engine_globals->game_engine_index >= _game_engine_type_ctf && game_engine_globals->game_engine_index <= _game_engine_type_infection)
        return static_cast<const c_ctf_engine *>(game_engines[game_engine_globals->game_engine_index]);
    return 0;
}
// @address 0x2fb858 ?create_all_flags@@YAXXZ
void create_all_flags(void)
{
    for (long flag_index = 0; flag_index < 9; flag_index++) {
        if (ctf_current_game_engine()->object_should_exist(flag_index))
            create_flag(flag_index);
    }
}

static __forceinline bool ctf_flag_should_exist(long flag_index)
{
    return ctf_current_game_engine()->object_should_exist(flag_index);
}

// @address 0x2fb8e8 ?ensure_all_flags_exist@@YA_NXZ
bool ensure_all_flags_exist(void)
{
    bool result = true;
    long flag_object_indices[9];
    memset(flag_object_indices, -1, sizeof(flag_object_indices));
    long weapons_to_delete[8];
    long weapon_to_delete_count = 0;
    for (long weapon_tracker_index = 0; weapon_tracker_index < game_engine_globals->multiplayer_weapon_count; weapon_tracker_index++) {
        long weapon_index = game_engine_globals->multiplayer_weapons[weapon_tracker_index].weapon_index;
        s_ctf_object_datum *weapon = ctf_object_get(weapon_index);
        bool delete_weapon = true;
        if (ctf_flag_should_exist(weapon->multiplayer_weapon_identifier)) {
            if (flag_object_indices[weapon->multiplayer_weapon_identifier] == NONE) {
                delete_weapon = false;
                flag_object_indices[weapon->multiplayer_weapon_identifier] = weapon_index;
            }
            else {
                result = false;
            }
        }
        else {
            result = false;
        }
        if (delete_weapon)
            weapons_to_delete[weapon_to_delete_count++] = weapon_index;
    }
    for (long delete_index = 0; delete_index < weapon_to_delete_count; delete_index++) {
        game_engine_multiplayer_weapon_deregister(weapons_to_delete[delete_index]);
        object_delete(weapons_to_delete[delete_index]);
    }
    for (long flag_index = 0; flag_index < 9; flag_index++) {
        if (ctf_flag_should_exist(flag_index) && flag_object_indices[flag_index] == NONE) {
            create_flag(flag_index);
            result = false;
        }
    }
    return result;
}

// @address 0x2fbae0 ?flag_reset@@YAXJ_N@Z
void flag_reset(long weapon_index, bool defused)
{
    s_ctf_object_datum *flag = ctf_object_get(weapon_index);
    long team_index = flag->multiplayer_weapon_identifier;
    if (team_index == NONE)
        return;
    e_multiplayer_team_designator team_designator = game_engine_team_index_to_team_designator((e_game_team)team_index);
    if (neutral_flag_ctf())
        team_designator = _multiplayer_team_designator_neutral;
    c_area *spawn_point;
    real_point3d spawn_position;
    if (get_flag_spawn_position(team_designator, &spawn_position, &spawn_point)) {
        if (flag->parent_object_index != NONE)
            object_detach(weapon_index);
        ctf_globals_get()->helper_flags |= FLAG(_shared_helper_suppress_flag_dropped_message_bit);
        game_engine_multiplayer_weapon_reset(weapon_index, &spawn_position);
        ctf_globals_get()->helper_flags &= ~FLAG(_shared_helper_suppress_flag_dropped_message_bit);
        object_attach_to_marker(spawn_point->get_object_index(), _string_id_game_engine__spawn, weapon_index, _string_id_game_engine__spawn);
        ::simulation_action_object_update(weapon_index, FLAG(_simulation_object_update_parent_bit));
    }
}

// @address 0x2fbbe0 ?player_score@@YAXJW4e_game_team@@@Z
void player_score(long player_index, e_game_team scored_upon_team_index)
{
    if (::game_engine_adjust_player_score(player_index, 1)) {
        game_results_statistic_increment(datum_index_to_absolute_index(player_index),
            (e_game_team)ctf_player_get(player_index)->configuration.host.team_index,
            _game_results_statistic_ctf_flag_scores, 1);
        int medal_data = 0;
        ::game_engine_award_medal(_game_results_medal_ctf_flag_captured, datum_index_to_absolute_index(player_index), player_index, NONE, (int *)(&medal_data));
    }
    s_game_engine_event_data event;
    game_engine_ctf_initialize_event(_game_engine_event_type_ctf, _game_engine_ctf_event_flag_captured, &event);
    event.cause_player_index = player_index;
    event.cause_team_index = ctf_player_get(player_index)->configuration.host.team_index;
    event.effect_team_index = scored_upon_team_index;
    game_engine_send_event(&event);
}

// @address 0x2fbcc8 ?side_switch_ctf_generate_side_event@@YAXJ@Z
void side_switch_ctf_generate_side_event(long audience_player_index)
{
    if (!game_engine_ctf_is_predicted() && side_switch_ctf()) {
        s_game_engine_event_data event_data;
        game_engine_ctf_initialize_event(_game_engine_event_type_ctf, _game_engine_ctf_event_flag_new_defensive_team, &event_data);
        event_data.cause_team_index = ctf_globals_get()->defensive_team_index;
        event_data.audience_player_index = audience_player_index;
        game_engine_send_event(&event_data);
    }
}

// @address 0x2fbd88 ?side_switch_ctf_switch_sides@@YAXW4e_game_team@@@Z
void side_switch_ctf_switch_sides(e_game_team new_defensive_team_index)
{
    if (!game_engine_ctf_is_predicted())
        game_engine_multiplayer_weapons_delete_all();
    ctf_globals_get()->defensive_team_index = new_defensive_team_index;
    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_defensive_team_bit));
    if (!game_engine_ctf_is_predicted()) {
        game_engine_build_valid_team_mapping();
        side_switch_ctf_generate_side_event(-1);
        create_all_flags();
    }
}

// @address 0x2fbe20 ?promote_to_simulation_authority@c_ctf_engine@@UBAXXZ
void c_ctf_engine::promote_to_simulation_authority() const
{
    for (long team = 0; team < 9; team++) {
        ctf_globals_get()->goal_areas_by_team_designator[team].initialize(_object_mask_ctf_area, FLAG(_multiplayer_object_ctf_flag_return_area_bit), (e_multiplayer_team_designator)team);
        ctf_globals_get()->spawn_areas_by_team_designator[team].initialize(_object_mask_ctf_area, FLAG(_multiplayer_object_ctf_flag_spawn_location_bit), (e_multiplayer_team_designator)team);
    }
    verify_state();
}

// @address 0x2fbeb8?recover_state_before_promotion@c_ctf_engine@@UBAXXZ
void c_ctf_engine::recover_state_before_promotion() const
{
    if (side_switch_ctf() && game_engine_globals->round_index > 0) {
        e_game_team defending_team = (e_game_team)game_engine_next_active_team(-1);
        for (long round = 0; round < game_engine_globals->round_index; round++) {
            defending_team = game_engine_next_active_team(defending_team);
            if (defending_team == _game_team_none)
                defending_team = game_engine_next_active_team(_game_team_none);
        }
        ctf_globals_get()->defensive_team_index = defending_team;
        simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_defensive_team_bit));
    }
}

// @address 0x2fbf90 ?build_simulation_baseline@c_ctf_engine@@UBAXJPAX@Z
void c_ctf_engine::build_simulation_baseline(long state_data_size, void *state_data) const
{
    s_ctf_engine_state_data *state = (s_ctf_engine_state_data *)state_data;
    memset(state, 0, sizeof(s_ctf_engine_state_data));
    build_global_baseline((s_game_engine_state_data *)state);
    state->defensive_team_index = (e_game_team)game_engine_next_active_team(-1);
    memset(state->flag_reset_timers, -1, sizeof(state->flag_reset_timers));
    memset(state->touch_return_timers, -1, sizeof(state->touch_return_timers));
    memset(state->absolute_player_that_placed_bomb, -1, sizeof(state->absolute_player_that_placed_bomb));
}
// @address 0x2fc080 ?build_simulation_update@c_ctf_engine@@UBAXPAKJPAX@Z
void c_ctf_engine::build_simulation_update(unsigned long *update_mask, long state_data_size, void *state_data) const
{
    s_ctf_engine_state_data *state = (s_ctf_engine_state_data *)state_data;
    unsigned long changed = 0;
    unsigned long base_flags = *update_mask & k_simulation_game_engine_update_mask;
    if (base_flags != 0)
        build_global_update(base_flags, &changed, (s_game_engine_state_data *)state);
    if ((*update_mask & FLAG(_simulation_ctf_update_defensive_team_bit)) != 0) {
        if (state->defensive_team_index != ctf_globals_get()->defensive_team_index) {
            state->defensive_team_index = ctf_globals_get()->defensive_team_index;
            changed |= FLAG(_simulation_ctf_update_defensive_team_bit);
        }
    }
    if ((*update_mask & FLAG(_simulation_ctf_update_flag_reset_timers_bit)) != 0) {
        for (long team = 0; team < 9; team++) {
            if (state->flag_reset_timers[team] != ctf_globals_get()->flag_reset_timer[team]) {
                state->flag_reset_timers[team] = ctf_globals_get()->flag_reset_timer[team];
                changed |= FLAG(_simulation_ctf_update_flag_reset_timers_bit);
            }
        }
    }
    if ((*update_mask & FLAG(_simulation_ctf_update_touch_return_timers_bit)) != 0) {
        for (long team = 0; team < 9; team++) {
            if (state->touch_return_timers[team] != ctf_globals_get()->touch_return_timer[team]) {
                state->touch_return_timers[team] = ctf_globals_get()->touch_return_timer[team];
                changed |= FLAG(_simulation_ctf_update_touch_return_timers_bit);
            }
        }
    }
    if ((*update_mask & FLAG(_simulation_ctf_update_flag_flags_bit)) != 0) {
        for (long team = 0; team < 9; team++) {
            if (state->flag_weapon_flags[team] != ctf_globals_get()->flag_weapon_flags[team]) {
                state->flag_weapon_flags[team] = ctf_globals_get()->flag_weapon_flags[team];
                changed |= FLAG(_simulation_ctf_update_flag_flags_bit);
            }
        }
    }
    if ((*update_mask & FLAG(_simulation_ctf_update_helper_flags_bit)) != 0) {
        if (state->helper_flags != ctf_globals_get()->helper_flags) {
            state->helper_flags = ctf_globals_get()->helper_flags;
            changed |= FLAG(_simulation_ctf_update_helper_flags_bit);
        }
    }
    *update_mask = changed;
}
// @address 0x2fc290 ?apply_simulation_update@c_ctf_engine@@UBA_NKJPBX@Z
bool c_ctf_engine::apply_simulation_update(unsigned long update_mask, long state_data_size, const void *state_data) const
{
    const s_ctf_engine_state_data *state = (const s_ctf_engine_state_data *)state_data;
    bool success = true;
    unsigned long base_mask = update_mask & k_simulation_game_engine_update_mask;
    if (base_mask)
        success = success && apply_global_update(base_mask, (const s_game_engine_state_data *)state);
    if (update_mask & FLAG(_simulation_ctf_update_defensive_team_bit)) {
        if (ctf_globals_get()->defensive_team_index != state->defensive_team_index)
            side_switch_ctf_switch_sides((e_game_team)state->defensive_team_index);
    }
    if (update_mask & FLAG(_simulation_ctf_update_flag_reset_timers_bit)) {
        for (long team = 0; team < 9; team++)
            ctf_globals_get()->flag_reset_timer[team] = state->flag_reset_timers[team];
    }
    if (update_mask & FLAG(_simulation_ctf_update_touch_return_timers_bit)) {
        for (long team = 0; team < 9; team++)
            ctf_globals_get()->touch_return_timer[team] = state->touch_return_timers[team];
    }
    if (update_mask & FLAG(_simulation_ctf_update_flag_flags_bit)) {
        for (long team = 0; team < 9; team++)
            ctf_globals_get()->flag_weapon_flags[team] = state->flag_weapon_flags[team];
    }
    if (update_mask & FLAG(_simulation_ctf_update_helper_flags_bit))
        ctf_globals_get()->helper_flags = state->helper_flags;
    return success;
}
// match: 0x2fc410: __restrict issues the `*flag_weapon_index = -1` store ahead of the tracker table lwzx
bool c_ctf_engine::team_flag_is_away(e_multiplayer_team_designator team_designator, long *__restrict flag_weapon_index)
{
    bool result = false;
    long team_index = game_engine_team_designator_to_team_index(team_designator);
    *flag_weapon_index = -1;
    if (team_designator >= 0 && team_designator < _multiplayer_team_designator_invalid) {
        const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)team_index);
        if (tracker) {
            result = (ctf_globals_get()->flag_weapon_flags[team_index] & FLAG(_ctf_engine_flag_weapon_has_been_touched_bit)) != 0;
            *flag_weapon_index = tracker->weapon_index;
        }
    }
    return result;
}
// @address 0x2fc4a0 ?object_should_exist@c_ctf_engine@@UBA_NJ@Z
bool c_ctf_engine::object_should_exist(long object_id) const
{
    bool result = false;
    if (object_id >= 0 && object_id < 8) {
        if (!neutral_flag_ctf() && ::game_engine_is_team_active((e_game_team)object_id)) {
            if (side_switch_ctf())
                result = object_id == ctf_globals_get()->defensive_team_index;
            else
                result = true;
        }
    } else if (object_id == 8) {
        result = neutral_flag_ctf();
    }
    return result;
}


static __forceinline void game_engine_ctf_item_get_position_even_if_in_inventory(long item_index, real_point3d *position)
{
    item_datum *item = (item_datum *)ctf_object_get(item_index);
    if (item->inventory_state)
        unit_get_head_position(item->inventory_unit_index, position);
    else
        *position = item->object.bounding_sphere_center;
}

// @address 0x2fc5a0 ?ctf_engine_build_flag_nav_point@@YA_NPAUs_chud_navpoint@@J_N11@Z
bool ctf_engine_build_flag_nav_point(s_chud_navpoint *navpoint, long weapon_index, bool is_flag, bool enemy_flag, bool at_home)
{
    navpoint->flags = (FLAG(_chud_navpoint_draw_offscreen_bit) | FLAG(_chud_navpoint_show_on_motion_sensor_bit) | FLAG(_chud_navpoint_can_display_distance_bit));
    navpoint->navpoint_identifier = weapon_index;
    navpoint->arrow_type = _chud_navpoint_arrow_type_objective;
    navpoint->icon_type = is_flag ? _chud_navpoint_icon_type_flag : _chud_navpoint_icon_type_bomb;
    navpoint->color_type = enemy_flag ? _chud_navpoint_color_type_enemy : (at_home ? _chud_navpoint_color_type_neutral : _chud_navpoint_color_type_normal);
    navpoint->alpha = 1.0f;
    navpoint->navpoint_text[0] = 0;
    game_engine_ctf_item_get_position_even_if_in_inventory(weapon_index, &navpoint->position_worldspace);
    return true;
}


bool team_near_object(long object_index, float radius, bool check_friendly_team)
{
    bool result = false;
    long identifier = ctf_object_get(object_index)->multiplayer_weapon_identifier;
    if (identifier != -1) {
        float distance_squared = radius * radius;
        long team_index = ctf_flag_identifier_to_team_index((short)identifier);
        real_point3d position;
        object_get_origin(object_index, &position);
        c_player_with_unit_iterator iterator;
            iterator.begin();
        while (iterator.next()) {
            long player_team = iterator.get_datum()->configuration.host.team_index;
            if ((check_friendly_team && player_team == team_index) || (!check_friendly_team && player_team != team_index)) {
                if (player_within_distance_of_position(iterator.get_index(), &position, distance_squared)) {
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}

// @address 0x2fc780 player_within_distance_of_position
bool player_within_distance_of_position(long player_index, const real_point3d *position, float squared_distance)
{
    player_datum *player = ctf_player_get(player_index);
    bool result = false;
    long unit_index = player->unit_index;
    if (unit_index != -1) {
        real_point3d origin;
        object_get_origin(unit_index, &origin);
        if (distance_squared3d(&origin, position) < squared_distance)
            result = true;
    }
    return result;
}

// @address 0x2fc818 ?verify_state@c_ctf_engine@@UBA_NXZ
bool c_ctf_engine::verify_state() const
{
    bool result = ensure_all_flags_exist();
    for (long flag_index = 0; flag_index < 9; flag_index++) {
        const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)flag_index);
        if (tracker && tracker->weapon_index != NONE) {
            if (tracker->owner_player_index != NONE && tracker->owner_unit_index != NONE &&
                ctf_player_get(tracker->owner_player_index)->configuration.host.team_index == flag_index)
                action_submit(tracker->owner_unit_index, _action_primary_weapon_drop);
            if (!TEST_BIT(ctf_globals_get()->flag_weapon_flags[flag_index], _ctf_engine_flag_weapon_has_been_touched_bit)) {
                bool needs_update = false;
                if (tracker->owner_unit_index != NONE) {
                    needs_update = true;
                } else {
                    long parent_index = ctf_object_get(tracker->weapon_index)->parent_object_index;
                    if (parent_index == NONE || ctf_object_get(parent_index)->identifier.get_type() == _object_type_biped)
                        needs_update = true;
                }
                if (needs_update) {
                    SET_BIT(ctf_globals_get()->flag_weapon_flags[flag_index], _ctf_engine_flag_weapon_has_been_touched_bit, true);
                    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_flag_flags_bit));
                    result = false;
                }
            }
        }
    }
    return result;
}



static __forceinline s_ctf_object_datum *ctf_object_try_and_get_and_verify_type(long object_index, unsigned long type_mask)
{
    object_header_datum *header = (object_header_datum *)datum_try_and_get_inline(tls_object_header_data(), object_index);
    if (!header || !((1 << header->type) & type_mask))
        return 0;
    return (s_ctf_object_datum *)header->datum;
}
static __forceinline s_ctf_object_owner_data *game_engine_ctf_object_get_owner_data(long object_index)
{
    s_ctf_object_datum *object = ctf_object_try_and_get_and_verify_type(object_index, -1);
    if (object && object->multiplayer_data_offset != NONE)
        return (s_ctf_object_owner_data *)((char *)object + object->multiplayer_data_offset);
    return 0;
}
static __forceinline object_header_datum *game_engine_ctf_object_get_header(long object_index)
{
    return &((object_header_datum *)tls_object_header_data()->data)[datum_index_to_absolute_index(object_index)];
}

// @address 0x2fc958 player_in_enemy_area
extern "C" bool player_in_enemy_area(long player_index, c_area **area)
{
    bool result = false;
    long team_index = ctf_player_get(player_index)->configuration.host.team_index;
    e_multiplayer_team_designator team_designator = game_engine_team_index_to_team_designator((e_game_team)team_index);
    for (long team = 0; team < 9; team++) {
        if (team != team_designator && team != _multiplayer_team_designator_neutral) {
            if (ctf_globals_get()->goal_areas_by_team_designator[team].player_in_set(player_index, area)) {
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x2fca08 ?initialize@?$c_area_set@Vc_area@@$02@@QAAXJJW4e_multiplayer_team_designator@@@Z
template <typename t_area_type, long k_area_count>
void c_area_set<t_area_type, k_area_count>::initialize(long type_flags, long area_flags, e_multiplayer_team_designator team_designator)
{
    m_team_designator = team_designator;
    m_area_type_flags = _object_mask_ctf_area;
    m_area_iteration_match_flags = area_flags;
    update_areas();
    if (!game_engine_ctf_is_predicted()) {
        t_area_type *selected_area = find_selected_area();
        if (selected_area)
            selected_area->set_selected(false);
    }
}

static __forceinline long game_engine_ctf_area_get_object_index(const c_area &area) { return area.m_object_index; }
static __forceinline void game_engine_ctf_area_set_object_index(c_area &area, long index) { area.m_object_index = index; }
static __forceinline void game_engine_ctf_area_calculate_boundary_geometry(c_area &area)
{
    unsigned __int64 wide = (unsigned int)area.m_object_index;
    if ((int)wide != -1)
        multiplayer_object_calculate_boundary_geometry((int)wide, &area, 0);
}

// @address 0x2fcb40 ?update_areas@?$c_area_set@Vc_area@@$02@@IAAXXZ
template <typename t_area_type, long k_area_count>
void c_area_set<t_area_type, k_area_count>::update_areas()
{
    long handles[20];
    t_area_type temporary;
    c_ctf_area_object_iterator iterator;
    long count = 0;

    iterator.begin(m_area_type_flags, m_area_iteration_match_flags);
    while (iterator.next() && count < 20) {
        long object_index = iterator.get_index();
        s_ctf_object_owner_data *owner_data = game_engine_ctf_object_get_owner_data(object_index);
        if (!TEST_BIT(game_engine_ctf_object_get_header(object_index)->flags, _object_header_being_deleted_bit)) {
            if (!owner_data || owner_data->team_designator == m_team_designator)
                handles[count++] = object_index;
        }
    }
    qsort(handles, count, sizeof(long), c_area_set_compare_by_order_index);
    if (count > k_area_count)
        count = k_area_count;
    for (long i = 0; i < count; i++) {
        long object_index = handles[i];
        if (game_engine_ctf_area_get_object_index(m_areas[i]) != object_index) {
            memcpy(&temporary, &m_areas[i], sizeof(t_area_type));
            for (long j = i; j < m_area_count; j++) {
                if (game_engine_ctf_area_get_object_index(m_areas[j]) == object_index) {
                    memcpy(&m_areas[i], &m_areas[j], sizeof(t_area_type));
                    memcpy(&m_areas[j], &temporary, sizeof(t_area_type));
                    break;
                }
            }
        }
        game_engine_ctf_area_set_object_index(m_areas[i], object_index);
        game_engine_ctf_area_calculate_boundary_geometry(m_areas[i]);
    }
    m_area_count = count;
}

template void c_area_set<c_area, 3>::initialize(long, long, e_multiplayer_team_designator);
template void c_area_set<c_area, 3>::update_areas();

// @address 0x2f9ef0 ?update@c_ctf_engine@@UBAXXZ
void c_ctf_engine::update() const
{
    if (game_engine_in_round()) {
        for (long i = 0; i < 9; i++) {
            ctf_globals_get()->goal_areas_by_team_designator[i].update_areas();
            ctf_globals_get()->spawn_areas_by_team_designator[i].update_areas();
        }
        if (!game_engine_ctf_is_predicted())
            verify_state();
        for (long flag_index = 0; flag_index < 9; flag_index++) {
            const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get((short)flag_index);
            if (tracker) {
                bool needs_reset = update_object(tracker);
                if (!game_is_predicted() && (game_engine_game_object_has_fallen_too_far(tracker->weapon_index) || needs_reset)) {
                    if (!ctf_globals_get()->suppress_reset_message) {
                        emit_object_returned_event(flag_index, ctf_globals_get()->object_returned_by_player);
                        ctf_globals_get()->object_returned_by_player = 0;
                    } else {
                        ctf_globals_get()->suppress_reset_message = 0;
                    }
                    flag_reset(tracker->weapon_index, false);
                    initialize_object_data(flag_index);
                }
            }
        }
        if (!game_engine_ctf_is_predicted() && side_switch_ctf() &&
            ctf_globals_get()->defensive_team_index >= 0 && ctf_globals_get()->defensive_team_index < k_multiplayer_team_count &&
            !::game_engine_is_team_active((e_game_team)ctf_globals_get()->defensive_team_index))
            game_engine_end_round_with_winner(-1, false, _game_engine_round_end_ctf_sides);
    }
}



// @address 0x2fa170 ?player_killed_player@c_ctf_engine@@UBAXJJJ_NV?$c_flags@W4e_game_engine_kill_flags@@J$0BI@@@J@Z
void c_ctf_engine::player_killed_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire,
    c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count) const
{
    bool is_betrayal = friendly_fire;
    long victim_index = dead_player_index;
    game_engine_player_killed_player(this, killing_player_index, killing_object_index, victim_index, is_betrayal, special_kill_flags, consecutive_kill_count);
    if (killing_player_index != -1 && victim_index != -1 && !is_betrayal) {
        if (game_engine_get_carried_multiplayer_weapon_index(victim_index, _weapon_multiplayer_type_ctf_flag) != -1) {
            long killer_absolute_index = datum_index_to_absolute_index(killing_player_index);
            if (killing_player_index != victim_index) {
                game_results_statistic_increment(killer_absolute_index,
                    (e_game_team)((player_datum *)tls_player_data()->data)[killer_absolute_index].configuration.host.team_index,
                    _game_results_statistic_ctf_flag_carrier_kills, 1);
                if (get_type() == _game_engine_type_ctf) {
                    int time_message_data = 0;
                    ::game_engine_award_medal(_game_results_medal_ctf_flag_player_kill_carrier, killer_absolute_index, killing_player_index, victim_index,
                        (int *)(&time_message_data));
                }
            }
        }
        if (game_engine_get_carried_multiplayer_weapon_index(killing_player_index, _weapon_multiplayer_type_ctf_flag) != -1) {
            if (get_type() == _game_engine_type_ctf) {
                int time_message_data = 0;
                ::game_engine_award_medal(_game_results_medal_ctf_flag_carrier_kill_player, (unsigned short)killing_player_index, killing_player_index,
                    victim_index, (int *)(&time_message_data));
            }
        }
    }
}

static __forceinline bool ctf_game_is_finished() { return tls_game_globals()->game_finished; }


static __forceinline s_ctf_object_datum *ctf_unit_get(long unit_index)
{
    return (s_ctf_object_datum *)((object_header_datum *)tls_object_header_data()->data)[(word)unit_index].datum;
}
static __forceinline s_ctf_unit_index ctf_player_unit_get(const player_datum *player)
{
    return *(const s_ctf_unit_index *)&player->unit_index;
}
static __forceinline long ctf_unit_inventory_get_weapon(long unit_index, short inventory_index)
{
    long weapon_index = NONE;
    if (inventory_index != NONE)
        weapon_index = ctf_unit_get(unit_index)->weapons[inventory_index];
    return weapon_index;
}
// @address 0x2f9650 ?player_update@c_ctf_engine@@UBAXJ@Z
void c_ctf_engine::player_update(long player_index) const
{
    c_game_engine::player_update(player_index);
    if (!game_engine_ctf_is_predicted() && game_engine_in_round() && !ctf_game_is_finished()) {
        player_datum *player = ctf_player_get(player_index);
        if (player->unit_index != NONE) {
            s_ctf_object_datum *unit = ctf_object_get(player->unit_index);
            s_ctf_unit_index unit_index = ctf_player_unit_get(player);
            long weapon_index = ctf_unit_inventory_get_weapon(unit_index.value, ctf_unit_get(unit_index.value)->current_weapon);
            if (unit->parent_seat_index == 0xffff && weapon_index != NONE && (short)weapon_index != NONE &&
                ctf_weapon_get_multiplayer_type(weapon_index) == _weapon_multiplayer_type_ctf_flag) {
                long identifier = ctf_object_get(weapon_index)->multiplayer_weapon_identifier;
                if (identifier != NONE)
                    process_player_holding_object(player_index, identifier);
            }
        }
    }
}

struct s_damage_owner;

// @address 0x2fb6e8 ?create_flag@@YAXJ@Z
void create_flag(long flag_identifier)
{
    ctf_current_game_engine()->initialize_object_data(flag_identifier);
    e_multiplayer_team_designator team_designator = game_engine_team_index_to_team_designator((e_game_team)flag_identifier);
    if (neutral_flag_ctf())
        team_designator = _multiplayer_team_designator_neutral;
    c_area *spawn_point;
    real_point3d spawn_position;
    if (get_flag_spawn_position(team_designator, &spawn_position, &spawn_point)) {
        object_placement_data placement;
        long definition_index = ctf_current_game_engine()->get_object_definition_index();
        object_placement_data_new(&placement, definition_index, NONE, 0);
        placement.position = spawn_position;
        long flag_object_index = object_new(&placement);
        if (flag_object_index != NONE)
            simulation_action_object_create(flag_object_index);
        object_attach_to_marker(spawn_point->get_object_index(), _string_id_game_engine__spawn, flag_object_index, _string_id_game_engine__spawn);
        simulation_action_object_update(flag_object_index, FLAG(_simulation_object_update_parent_bit));
        if (flag_object_index != NONE)
            game_engine_multiplayer_weapon_register(flag_object_index, (short)flag_identifier);
    }
}
// match: 0x2fa8a0: retain the shared timer view's base address calculation.

// @address 0x2fa8a0 ?get_time_left_in_ticks@c_ctf_engine@@UBAJJ_N0@Z
long c_ctf_engine::get_time_left_in_ticks(long time, bool during_update, bool allow_overtime) const
{
    long time_left = time;
    if (allow_overtime && (ctf_globals_get()->sudden_death_ticks != 0 || time == 1) && get_sudden_death_time() != 0)
    {
        bool contested = false;
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            long player_index = iterator.get_index();
            if (game_engine_get_carried_multiplayer_weapon_index(player_index, _weapon_multiplayer_type_ctf_flag) != -1)
            {
                contested = true;
                break;
            }
            player_datum *player = ctf_player_get(player_index);
            long team_index = player->configuration.host.team_index;
            const s_game_globals *game_globals = global_game_globals;
            const cache_file_tag_instance *tags = global_tag_instances;
            const s_multiplayer_globals_definition *multiplayer_globals = (const s_multiplayer_globals_definition *)
                tags[datum_index_to_absolute_index(game_globals->multiplayer_globals_index)].definition;
            const s_multiplayer_runtime_globals_definition *runtime =
                (const s_multiplayer_runtime_globals_definition *)multiplayer_globals->runtime.address;
            const s_multiplayer_constants *constants = (const s_multiplayer_constants *)runtime->multiplayer_constants.address;
            if (team_index >= 0 && team_index < 8)
            {
                short team;
                if (neutral_flag_ctf())
                    team = 8;
                else
                    team = (short)team_index;
                const s_multiplayer_weapon_tracker *tracker = game_engine_multiplayer_weapon_get(team);
                if (tracker)
                {
                    if (sudden_death_proximity_check(tracker->weapon_index, constants->flag_contest_inner_radius))
                    {
                        contested = true;
                        break;
                    }
                    real_point3d flag_position;
                    object_get_origin(tracker->weapon_index, &flag_position);
                    if (player->unit_index != -1)
                    {
                        real_point3d player_position;
                        object_get_origin(player->unit_index, &player_position);
                        collision_result collision;
                        if (sudden_death_proximity_check(tracker->weapon_index, constants->flag_contest_outer_radius))
                        {
                            s_collision_test_flags flags = { 9, 0x181 };
                            if (collision_test_line(flags, &player_position, &flag_position, player->unit_index,
                                tracker->weapon_index, &collision))
                            {
                                contested = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (contested)
        {
            if (get_sudden_death_time() < 0)
            {
                time_left = game_tick_rate() * 5;
                ctf_globals_get()->sudden_death_ticks = time_left;
                SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_bit, true);
                SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_grace_timeout_bit, false);
                simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
            }
            else
            {
                bool active = TEST_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_bit);
                SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_grace_timeout_bit, false);
                simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
                if (active)
                {
                    if (ctf_globals_get()->sudden_death_ticks > 0)
                    {
                        if (during_update)
                            ctf_globals_get()->sudden_death_ticks--;
                    }
                    else
                    {
                        SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_bit, false);
                        simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
                    }
                    time_left = ctf_globals_get()->sudden_death_ticks;
                }
                else if (time != 0)
                {
                    SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_bit, true);
                    simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
                    ctf_globals_get()->sudden_death_ticks =
                        static_cast<const c_ctf_engine *>(current_game_engine())->get_sudden_death_time() * game_tick_rate();
                    time_left = ctf_globals_get()->sudden_death_ticks;
                }
            }
        }
        else if (TEST_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_bit))
        {
            if (!TEST_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_grace_timeout_bit))
            {
                ctf_globals_get()->grace_period_ticks = (6 * game_tick_rate()) - 1;
                SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_grace_timeout_bit, true);
                simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
            }
            else if (ctf_globals_get()->grace_period_ticks > 0)
            {
                if (during_update)
                    ctf_globals_get()->grace_period_ticks--;
            }
            else
            {
                SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_bit, false);
                SET_BIT(ctf_globals_get()->helper_flags, _shared_helper_sudden_death_grace_timeout_bit, false);
                simulation_action_game_engine_globals_update(FLAG(_simulation_ctf_update_helper_flags_bit));
            }
            time_left = ctf_globals_get()->grace_period_ticks;
        }
    }
    return time_left;
}
