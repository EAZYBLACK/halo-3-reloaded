// blamlibxbox/game_engine_default.obj: from the records 0x2e0f20 0x2e0f78 0x2e1138 0x2e11d0 0x2e1300 0x2e16a8 0x2e1798 0x2e1a38 0x2e1a70 0x2e1a98 0x2e1bd8 0x2e1c00 0x2e1c60 0x2e1d18 0x2e1d20 0x2e1de8 0x2e1e50 0x2e1ef8 0x2e24f0 0x2e29a8 0x2e2a00 0x2e2cb8 0x2e2e28 0x2e2f50 0x2e3038 0x2e5cf0
#include "tag_files/string_ids.h"
#include "math/random_math_range.h"
#include "memory/data_absolute_index.h"
#include "game/game_results_storage_types.h"
#include "game/game_engine_waypoint_constants.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_variant_inline.h"
#include "scenario/scenario_game_globals.h"
#include "memory/data.h"
#include "camera/director.h"
#include "cseries/cseries_types.h"
#include "tag_files/tag_types.h"
#include "game/game_engine_kill_flags_types.h"
#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "memory/data_types.h"
#include "game/game_time_types.h"
#include "memory/bitstream.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "units/unit_types.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ppcintrinsics.h>
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "simulation/game_interface/simulation_game_engine_player_definitions.h"
#include "simulation/simulation.h"
#include "text/unicode.h"
#include "units/units.h"
#include "game/game_engine_team.h"
#include "game/game_engine_util.h"
#include "game/game_results.h"
#include "networking/online/voice_xenon.h"
#include "game/game_engine_sandbox.h"
#include "game/player_traits.h"
#include "game/player_configuration.h"
#include "memory/tls_data_arrays.h"
#include "memory/tls_globals.h"
#include "game/game_simulation_inline.h"
#include "interface/chud/chud.h"
#include "units/vehicle_utilities.h"
#include "game/game_globals.h"
#include "game/game_results_damage_statistic_types.h"
#include "game/team_scoring_method_types.h"
#include "game/game_results_damage_breakdown_types.h"
#include "game/statborg_entry_types.h"
#include "simulation/simulation_player_netdebug_data_types.h"
#include "cache/cache_files.h"
#include "networking/online/voice_interface_types.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "game/player_mapping_types.h"
#include "math/real_math_globals.h"
#include "units/unit_facing.h"
#include "game/game_engine_base_variant.h"
#include "game/game_globals_storage.h"
#include "interface/chud/chud_navpoint_types.h"
#include "game/game_engine_default.h"
#include "simulation/simulation_entity_types.h"
#include "game/game_engine_settings_definitions.h"
#include "game/multiplayer_runtime_globals.h"
#include "game/game_engine_default_helpers.h"
#include "game/player_in_game_iterator.h"
#include "game/game_engine_list.h"
#include "math/real_math_functions.h"
#include "main/levels.h"
#include "main/levels_globals.h"
#include "scenario/scenario.h"
#include "scenario/scenario_tag.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"
#include "game/game_achievements_types.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
#include "objects/damage_reporting_types.h"
#include "game/game_simulation_types.h"
// @flags /TP /O2
// @address 0x2f7520 ?team_is_enemy@c_game_engine@@UBA_NW4e_game_team@@0@Z
// @address 0x2f7660 ?score_header_string@c_game_engine@@UBAXPAV?$c_static_wchar_string@$0BAA@@@@Z
// @address 0x2f7370 ?assemble_baseline_traits_for_player@c_game_engine@@UBAXJPAVc_player_traits@@@Z
// @address 0x2f73a8 ?get_player_team_designator@c_game_engine@@UBA?AW4e_multiplayer_team_designator@@J@Z
// @address 0x289538 ?game_engine_team_index_to_team_designator@@YA?AW4e_multiplayer_team_designator@@W4e_game_team@@@Z
// @address 0x2f7730 ?get_message_chud_reference@c_game_engine@@UBAJXZ
// @address 0x2f82f0 ?build_global_baseline@c_game_engine@@UBAXPAUs_game_engine_state_data@@@Z
// @address 0x282870 ?get_player_state_index@c_game_engine@@UBAJJPA_N@Z
// @address 0x2f6870 ?get_score_to_win_round@c_game_engine@@UBAJXZ
// @address 0x2f75a8 game_engine_player_killed_player
// @address 0x2f8898 player_killed_player_check_for_respawn_time_growth
// @address 0x2f8980 player_killed_player_check_for_achievements

enum e_director_perspective;




struct s_game_engine_player_update_data
{
    unsigned char waypoint_action;
    long respawn_timer;
    real_point3d last_living_location;
    c_player_trait_shield_vitality shield_vitality;
    c_player_trait_weapons weapons;
    c_player_trait_movement movement;
    c_player_trait_appearance appearance;
    c_player_trait_sensors sensors;
    bool blocking_teleporter;
    short lives_remaining;
    long last_betrayer_absolute_index;
    unsigned short respawn_timer_seconds;
    bool vehicle_entrance_ban;
    bool active_in_game;
    bool sitting_out;
    short dead_camera_target_player_absolute_index;
    real_vector3d desired_aiming_vector;
    s_simulation_player_netdebug_data netdebug_data;
};

namespace {
}



namespace {

}






struct s_player_datum;

static __forceinline void default_player_iterator_begin(c_player_in_game_iterator *iterator)
{
    iterator->m_player_iterator.m_iterator.absolute_index = -1;
    iterator->m_player_iterator.m_iterator.index = -1;
    iterator->m_player_iterator.m_iterator.data = tls_player_data();
}
struct s_game_engine_globals;

namespace {

static __forceinline e_game_team default_team_increment(e_game_team &team)
{
    e_game_team previous_team = team;
    team = (e_game_team)(team + 1);
    return previous_team;
}
static __forceinline e_game_team default_team_index_from_designator(e_multiplayer_team_designator designator)
{
    return (e_game_team)((s_game_engine_globals *)tls_game_engine_globals())->team_designator_to_team_index[designator];
}
static __forceinline const c_game_variant *default_current_game_variant()
{
    game_options *options = &tls_game_globals()->options;
    return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}
static __forceinline player_datum *default_player_get(long player_index)
{
    return &((player_datum *)((s_data_array *)tls_player_data())->data)[(unsigned short)player_index];
}
static __forceinline void default_reset_player_respawn_timer(long player_index)
{
    long absolute_index = (unsigned short)player_index;
    ((player_datum *)((s_data_array *)tls_player_data())->data)[absolute_index].respawn_timer = 0;
    ((s_game_engine_globals *)tls_game_engine_globals())->player_navpoint_data[absolute_index].last_living_location_valid = 0;
    ::simulation_action_game_engine_player_update((short)absolute_index, FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit));
}
}

// 0x2e0f20
long c_game_engine::get_score_to_win_round() const
{
    long score_to_win = 0;
    if (current_game_variant())
        score_to_win = current_game_variant()->get_active_variant()->get_score_to_win_round();
    return score_to_win;
}



namespace {
static __forceinline const c_game_engine *default_current_game_engine()
{
    long index = tls_game_engine_globals()->game_engine_index;
    if (index < 1)
        return 0;
    if (index > 10)
        return 0;
    return game_engines[index];
}
static __forceinline c_game_statborg *default_game_engine_get_statborg()
{
    c_game_statborg *result = 0;
    if (default_current_game_engine())
        result = &tls_game_engine_globals()->stats;
    return result;
}
}

// @address 0x2f68c8 ?recompute_team_score@c_game_engine@@UBAXW4e_game_team@@JW4e_team_scoring_method@@@Z
void c_game_engine::recompute_team_score(e_game_team team_index, long player_adjustment, e_team_scoring_method scoring_method) const
{
    c_game_statborg *statborg = default_game_engine_get_statborg();
    long old_score = statborg->get_team_stat(team_index, _statborg_entry_round_score);
    if (scoring_method == _team_scoring_method_custom)
        return;
    long new_score;
    if (scoring_method == _team_scoring_method_sum) {
        new_score = old_score + player_adjustment;
    } else {
        new_score = scoring_method == _team_scoring_method_minimum ? 0x7fffffff : 0x80000000;
        c_player_in_game_iterator player_iterator;
        default_player_iterator_begin(&player_iterator);
        while (player_iterator.next()) {
            if (player_iterator.get_datum()->configuration.host.team_index == team_index) {
                short player_score = statborg->get_player_stat(player_iterator.get_index(), _statborg_entry_round_score);
                if (scoring_method == _team_scoring_method_minimum) {
                    if (new_score > player_score)
                        new_score = player_score;
                } else {
                    if (new_score <= player_score)
                        new_score = player_score;
                }
            }
        }
        if (new_score - player_adjustment != old_score)
            return;
    }
    if (new_score != old_score) {
        statborg->adjust_team_stat(team_index, _statborg_entry_round_score, (short)(new_score - old_score), _game_results_statistic_in_round_score);
        current_game_variant()->get_active_variant()->custom_team_score_stats(team_index, old_score, new_score);
    }
}

// @address 0x2f6b08 ?player_activated@c_game_engine@@UBAXJ@Z
void c_game_engine::player_activated(long player_index) const
{
    emit_game_start_event(player_index);
}



namespace {
static __forceinline unit_datum *default_object_get(long object_index)
{
    return (unit_datum *)(*datum_get<object_header_datum>(tls_object_header_data(), object_index)).datum;
}
static __forceinline real_point3d *default_point_from_line3d(const real_point3d *point, const real_vector3d *vector, float t,
    real_point3d *result)
{
    result->x = point->x + vector->i * t;
    result->y = point->y + vector->j * t;
    result->z = point->z + vector->k * t;
    return result;
}
static __forceinline e_voice_lifecycle default_voice_get_lifecycle()
{
    e_voice_lifecycle lifecycle = _voice_lifecycle_none;
    if (g_voice_interface_globals.initialized)
        lifecycle = g_voice_interface_globals.lifecycle;
    return lifecycle;
}
static __forceinline bool default_voice_lifecycle_in_game()
{
    bool in_game = false;
    if (g_voice_interface_globals.initialized) {
        e_voice_lifecycle lifecycle = default_voice_get_lifecycle();
        if (lifecycle > _voice_lifecycle_none && lifecycle <= _voice_lifecycle_in_game_team_only)
            in_game = true;
    }
    return in_game;
}
static __forceinline long default_game_time_get()
{
    return tls_game_time_globals()->time;
}
static __forceinline long default_game_seconds_integer_to_ticks(long seconds)
{
    return seconds * tls_game_time_globals()->tick_rate;
}
}

// @address 0x2f6c38 ?build_player_nav_point@c_game_engine@@UBA_NJJJ_NPAUs_chud_navpoint@@@Z
bool c_game_engine::build_player_nav_point(long user_index, long target_player_index, long named_player_index, bool name_only,
    s_chud_navpoint *navpoint) const
{
    long viewing_player_index = player_index_from_user_index_render(user_index);
    s_player_navpoint_data *waypoint = &((s_game_engine_globals *)tls_game_engine_globals())->player_navpoint_data[(unsigned short)target_player_index];
    bool result = true;
    player_datum *viewing_player = default_player_get(viewing_player_index);
    player_datum *player = default_player_get(target_player_index);
    c_static_wchar_string<4> name;
    bool enemy = team_is_enemy((e_game_team)viewing_player->configuration.host.team_index, (e_game_team)player->configuration.host.team_index);
    navpoint->flags = 0;
    navpoint->arrow_type = name_only ? -1 : (enemy ? _chud_navpoint_arrow_type_enemy : _chud_navpoint_arrow_type_player);
    navpoint->icon_type = -1;
    navpoint->color_type = enemy ? _chud_navpoint_color_type_enemy : _chud_navpoint_color_type_normal;
    navpoint->alpha = 1.0f;
    if (named_player_index != -1 && name_only) {
        long unit_index = player_get(tls_player_data(), named_player_index)->unit_index;
        if (unit_index != -1 && default_object_get(unit_index)->unit.active_camouflage > 0.9f)
            navpoint->alpha = 0.0f;
    }
    navpoint->navpoint_identifier = target_player_index;
    if (target_player_index == named_player_index)
        navpoint->flags |= FLAG(_chud_navpoint_name_bit);
    else
        navpoint->flags &= ~FLAG(_chud_navpoint_name_bit);
    if (enemy) {
        navpoint->navpoint_text[0] = 0;
    } else {
        ustrnzcpy_inline(name.get_buffer(), player->configuration.client.appearance.service_tag, 4);
        name.copy_to(navpoint->navpoint_text, 4);
    }
    if (player->unit_index != -1) {
        unit_get_head_position(player->unit_index, &navpoint->position_worldspace);
        default_point_from_line3d(&navpoint->position_worldspace, global_up3d, 0.05f, &navpoint->position_worldspace);
        if (!enemy) {
            if (default_voice_lifecycle_in_game() && voice_player_is_talking((unsigned short)target_player_index)) {
                navpoint->flags |= FLAG(_chud_navpoint_speaking_bit);
            } else {
                switch ((signed char)waypoint->current_navpoint_action) {
                case _player_navpoint_action_firing: navpoint->flags |= FLAG(_chud_navpoint_firing_bit); break;
                case _player_navpoint_action_talking: navpoint->flags |= FLAG(_chud_navpoint_speaking_bit); break;
                case _player_navpoint_action_taking_damage: navpoint->flags |= FLAG(_chud_navpoint_taking_damage_bit); break;
                default: goto nav_point_complete;
                }
            }
        }
    } else {
        if (waypoint->last_living_location_valid && waypoint->total_time_to_respawn_in_ticks) {
            navpoint->position_worldspace = waypoint->last_living_location;
        } else if (player->dead_unit_index != -1 &&
            default_game_time_get() - default_object_get(player->dead_unit_index)->unit.time_of_death < default_game_seconds_integer_to_ticks(3)) {
            unit_get_head_position(player->dead_unit_index, &navpoint->position_worldspace);
            default_point_from_line3d(&navpoint->position_worldspace, global_up3d, 0.05f, &navpoint->position_worldspace);
        } else {
            result = false;
        }
        if (!enemy) {
            navpoint->icon_type = _chud_navpoint_icon_type_dead_teammate;
            navpoint->color_type = _chud_navpoint_color_type_dead;
        }
    }
nav_point_complete:
    return result;
}

// @address 0x2f6fe0 ?should_draw_nav_point@c_game_engine@@UBA_NJJ@Z
bool c_game_engine::should_draw_nav_point(long user_index, long target_player_index) const
{
    long viewing_player_index = player_index_from_user_index_render(user_index);
    bool result = false;
    if (viewing_player_index != -1 && viewing_player_index != target_player_index) {
        const player_datum *viewing_player = player_get(tls_player_data(), viewing_player_index);
        const player_datum *player = player_get(tls_player_data(), target_player_index);
        bool friendly = !team_is_enemy((e_game_team)viewing_player->configuration.host.team_index,
            (e_game_team)player->configuration.host.team_index);
        result = (friendly || player->unit_index != -1) &&
            (player->player_traits.get_appearance_traits()->get_waypoint_setting() == _waypoint_all ||
             friendly && player->player_traits.get_appearance_traits()->get_waypoint_setting() == _waypoint_allies);
    }
    return result;
}

void c_game_engine::assemble_baseline_traits_for_player(long player_index, c_player_traits *traits) const
{
    const c_game_variant *variant = current_game_variant();
    traits->set(&variant->base_player_traits, false);
}

e_multiplayer_team_designator c_game_engine::get_player_team_designator(long player_index) const
{
    const player_datum *player = player_get(tls_player_data(), player_index);
    return game_engine_team_index_to_team_designator((e_game_team)player->configuration.host.team_index);
}

// @address 0x2f73d0 ?get_defending_team_index@c_game_engine@@UBA?AW4e_game_team@@XZ
e_game_team c_game_engine::get_defending_team_index() const
{
    long team_count = 0;
    e_game_team teams[16];
    c_player_in_game_iterator player_iterator;
    default_player_iterator_begin(&player_iterator);
    while (player_iterator.next()) {
        if (player_iterator.get_datum()->configuration.host.team_index >= 0 && player_iterator.get_datum()->configuration.host.team_index < k_maximum_teams) {
            e_game_team team = (e_game_team)player_iterator.get_datum()->configuration.host.team_index;
            bool found = false;
            for (long team_index = 0; team_index < team_count; ++team_index) {
                if (teams[team_index] == team) {
                    found = true;
                    break;
                }
            }
            if (!found)
                teams[team_count++] = team;
        }
    }
    e_game_team defending_team = _game_team_none;
    if (team_count > 1) {
        defending_team = teams[random_range(tls_random_seed(), 0, (short)team_count)];
        if (defending_team == default_team_index_from_designator(_multiplayer_team_designator_defender)) {
            default_team_increment(defending_team);
            if (defending_team >= team_count)
                defending_team = _campaign_team_default;
        }
    }
    return defending_team;
}


bool c_game_engine::team_is_enemy(e_game_team our_team, e_game_team other_team) const
{
    bool enemy = our_team == _game_team_none || other_team == _game_team_none || our_team != other_team;
    return enemy;
}

// @address 0x2f7548 ?allow_weapon_pickup@c_game_engine@@UBA_NJJ@Z
bool c_game_engine::allow_weapon_pickup(long player_index, long weapon_index) const
{
    bool result = game_engine_in_round();
    if (result) {
        const player_datum *player = player_get(tls_player_data(), player_index);
        result = player->player_traits.get_weapons_traits()->get_weapon_pickup_allowed();
    }
    return result;
}

// @address 0x2f7660 ?score_header_string@c_game_engine@@UBAXPAV?$c_static_wchar_string@$0BAA@@@@Z
void c_game_engine::score_header_string(c_static_wchar_string<256> *static_wchar_string) const
{
    game_engine_get_universal_string(_string_id_global__mp_score, static_wchar_string);
}

long c_game_engine::get_message_chud_reference() const
{
    s_game_globals *globals = scenario_get_game_globals();
    s_multiplayer_globals_definition *multiplayer =
        (s_multiplayer_globals_definition *)global_tag_instances[(unsigned short)globals->multiplayer_globals.index].definition;
    s_multiplayer_runtime_globals_definition *runtime = (s_multiplayer_runtime_globals_definition *)multiplayer->runtime.address;
    return runtime->multiplayer_intro_message[get_type()].index;
}




void c_game_engine::build_global_baseline(s_game_engine_state_data *state_data) const
{
    memset(state_data, 0, sizeof(*state_data));
    memset(state_data->team_designator_to_team_index, 0xff,
        sizeof(state_data->team_designator_to_team_index));
}


namespace {
static __forceinline unsigned char default_global_status()
{
    return tls_game_engine_globals()->game_engine_has_handled_game_end;
}
}

// @address 0x2f8348 ?build_global_update@c_game_engine@@UBAXKPAKPAUs_game_engine_state_data@@@Z
void c_game_engine::build_global_update(unsigned long update_mask, unsigned long *actual_update_mask, s_game_engine_state_data *state_data) const
{
    if (update_mask & FLAG(_simulation_game_engine_update_team_mapping_bit)) {
        s_game_engine_globals *globals = (s_game_engine_globals *)game_engine_globals;
        if (state_data->initial_teams != globals->initial_teams ||
            state_data->valid_team_designators != globals->valid_team_designators ||
            state_data->valid_teams != globals->valid_teams ||
            state_data->active_teams != globals->active_teams ||
            state_data->ever_active_teams != globals->ever_active_teams ||
            memcmp(state_data->team_designator_to_team_index, &globals->team_designator_to_team_index[0], sizeof(state_data->team_designator_to_team_index))) {
            state_data->initial_teams = globals->initial_teams;
            state_data->valid_team_designators = globals->valid_team_designators;
            state_data->valid_teams = globals->valid_teams;
            state_data->active_teams = globals->active_teams;
            state_data->ever_active_teams = globals->ever_active_teams;
            memcpy(state_data->team_designator_to_team_index, &globals->team_designator_to_team_index[0], sizeof(state_data->team_designator_to_team_index));
            *actual_update_mask |= FLAG(_simulation_game_engine_update_team_mapping_bit);
        }
    }
    if (update_mask & FLAG(_simulation_game_engine_update_team_shared_lives_bit) && memcmp(state_data->shared_team_lives, &((s_game_engine_globals *)game_engine_globals )->shared_team_lives[0],
        sizeof(state_data->shared_team_lives))) {
        memcpy(state_data->shared_team_lives, &((s_game_engine_globals *)game_engine_globals )->shared_team_lives[0],
            sizeof(state_data->shared_team_lives));
        *actual_update_mask |= FLAG(_simulation_game_engine_update_team_shared_lives_bit);
    }
    if (update_mask & FLAG(_simulation_game_engine_update_current_state_bit) && state_data->current_state != ((s_game_engine_globals *)game_engine_globals)->current_state) {
        state_data->current_state = (unsigned char)((s_game_engine_globals *)game_engine_globals)->current_state;
        *actual_update_mask |= FLAG(_simulation_game_engine_update_current_state_bit);
    }
    if (update_mask & FLAG(_simulation_game_engine_update_game_finished_bit) && ((unsigned char)state_data->game_finished != 0) != default_global_status()) {
        state_data->game_finished = default_global_status() != 0;
        *actual_update_mask |= FLAG(_simulation_game_engine_update_game_finished_bit);
    }
    if (update_mask & FLAG(_simulation_game_engine_update_current_round_bit) && state_data->round_index != ((s_game_engine_globals *)game_engine_globals)->round_index) {
        state_data->round_index = ((s_game_engine_globals *)game_engine_globals)->round_index;
        *actual_update_mask |= FLAG(_simulation_game_engine_update_current_round_bit);
    }
    if (update_mask & FLAG(_simulation_game_engine_update_round_timer_bit) && state_data->round_timer != ((s_game_engine_globals *)game_engine_globals)->round_timer_in_seconds) {
        state_data->round_timer = ((s_game_engine_globals *)game_engine_globals)->round_timer_in_seconds;
        *actual_update_mask |= FLAG(_simulation_game_engine_update_round_timer_bit);
    }
}

// @address 0x2f8600 ?apply_global_update@c_game_engine@@UBA_NKPBUs_game_engine_state_data@@@Z
bool c_game_engine::apply_global_update(unsigned long update_mask, const s_game_engine_state_data *state_data) const
{
    bool result = true;
    if (update_mask & FLAG(_simulation_game_engine_update_team_mapping_bit)) {
        s_game_engine_globals *globals = (s_game_engine_globals *)tls_game_engine_globals();
        globals->initial_teams = state_data->initial_teams;
        globals->valid_team_designators = state_data->valid_team_designators;
        globals->valid_teams = state_data->valid_teams;
        globals->active_teams = state_data->active_teams;
        globals->ever_active_teams = state_data->ever_active_teams;
        memcpy(&globals->team_designator_to_team_index[0], state_data->team_designator_to_team_index, sizeof(state_data->team_designator_to_team_index));
        game_engine_handle_new_team_mapping();
        game_results_notify_active_teams_changed();
    }
    if (update_mask & FLAG(_simulation_game_engine_update_team_shared_lives_bit))
        memcpy(&((s_game_engine_globals *)tls_game_engine_globals())->shared_team_lives[0], state_data->shared_team_lives,
            sizeof(state_data->shared_team_lives));
    if ((update_mask & FLAG(_simulation_game_engine_update_current_state_bit)) && ((s_game_engine_globals *)tls_game_engine_globals())->current_state != state_data->current_state)
    {
        game_engine_client_respond_to_new_state(state_data->current_state);
        ((s_game_engine_globals *)tls_game_engine_globals())->current_state = state_data->current_state;
    }
    if (update_mask & FLAG(_simulation_game_engine_update_game_finished_bit))
        game_finish();
    if (update_mask & FLAG(_simulation_game_engine_update_current_round_bit))
        ((s_game_engine_globals *)tls_game_engine_globals())->round_index = state_data->round_index;
    if (update_mask & FLAG(_simulation_game_engine_update_round_timer_bit))
        ((s_game_engine_globals *)tls_game_engine_globals())->round_timer_in_seconds = state_data->round_timer;
    return result;
}

// @address 0x2f8770 ?player_killed_player_perform_respawn_on_kill_check@@YAXJJ_NV?$c_flags@W4e_game_engine_kill_flags@@J$0BI@@@J@Z
void player_killed_player_perform_respawn_on_kill_check(long killing_player_index,
    long dead_player_index, bool friendly_fire, c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count)
{
    if (game_engine_has_teams() && (default_current_game_variant()->respawn_option_flags & FLAG(c_game_engine_respawn_options::_respawn_on_kills_bit)) && !friendly_fire) {
        player_datum *killer = default_player_get(killing_player_index);
        c_player_in_game_iterator player_iterator;
        default_player_iterator_begin(&player_iterator);
        while (player_iterator.next()) {
            player_datum *player = player_iterator.get_datum();
            if (player->unit_index == -1 && player->configuration.host.team_index == killer->configuration.host.team_index)
                default_reset_player_respawn_timer(player_iterator.get_index());
        }
    }
}


long c_game_engine::get_player_state_index(long player_index, bool *state_is_overridable) const
{
    *state_is_overridable = true;
    return -1;
}

// ---- 0x2e2f50 / 0x2e3038 / 0x2e1c60 (player_killed_player chain) ----
// data.h also defines this unit's private wchar string template.





namespace {
static __forceinline const c_game_variant *game_engine_default_current_variant()
{
    game_options *options = &tls_game_globals()->options;
    return options->game_mode == _game_mode_multiplayer ? &options->multiplayer_variant : 0;
}
static __forceinline long game_engine_default_seconds_to_ticks(float seconds)
{
    return (long)((float)((game_time_globals_definition *)tls_game_time_globals())->tick_rate * seconds + 0.5f);
}
}

// @address 0x2f8898 player_killed_player_check_for_respawn_time_growth
extern "C" void player_killed_player_check_for_respawn_time_growth(long killer, long victim, bool betrayal, c_flags<e_game_engine_kill_flags, long,
    24> flags, long damage)
{
    long ticks = game_engine_default_seconds_to_ticks((float)game_engine_default_current_variant()->respawn_growth_seconds);
    if (ticks > 0) {
        player_datum *p = datum_get<player_datum>(tls_player_data(), killer);
        p->respawn_penalty = p->respawn_penalty - ticks < 0 ? 0 : p->respawn_penalty - ticks;
        if (victim != -1) {
            long maximum = ticks * 5;
            p = datum_get<player_datum>(tls_player_data(), victim);
            p->respawn_penalty = p->respawn_penalty + ticks > maximum ? maximum : p->respawn_penalty + ticks;
        }
    }
}

// @address 0x2f8980 player_killed_player_check_for_achievements
extern "C" void player_killed_player_check_for_achievements(long killer, long object_index, long victim, bool betrayal, long flags, long damage)
{
    if (killer == victim || betrayal || killer == -1)
        return;
    player_datum *victim_player = &((player_datum *)tls_player_data()->data)[(unsigned short)victim];
    long root_index;
    long parent_index;
    long stat_91;
    if ((victim_player->flags & FLAG(_player_left_game_bit)) != 0)
        return;
    player_datum *killer_player = (player_datum *)datum_try_and_get(tls_player_data(), killer);
    unsigned long killer_index = (unsigned short)killer;
    if (!killer_player)
        killer_index = -1;
    if ((_rotl(flags, 32 - _game_engine_special_kill_collision_bit) & 1) != 0 && killer_player) {
        parent_index = killer_player->unit_index;
        long object_root;
        if (parent_index != -1) {
            s_data_array *object_headers = tls_object_header_data();
            do {
                root_index = parent_index;
                parent_index = ((object_datum *)datum_get<object_header_datum>(object_headers, parent_index)->datum)->parent_object_index;
            } while (parent_index != -1);
            object_root = root_index;
        } else {
            object_root = -1;
        }
        if (vehicle_is_type(object_root, _string_id_global__mongoose) != 0)
            game_grant_achievement_to_player(killer, _achievement_mongoose_splatter);
    }
    if ((flags & 0x1ff00) != 0 && killer_player) {
        long shifted_31a = killer_player->streak_damage_reporting_info[0] >> 2;
        if (shifted_31a == _damage_reporting_type_spartan_laser && ((killer_player->streak_damage_reporting_info[1] & ~3u) == (_damage_reporting_type_spartan_laser << 2)))
            game_grant_achievement_to_player(killer, shifted_31a + 13);
    }
    if ((_rotl(flags, 32 - _game_engine_special_kill_multikill_3_bit) & 1) != 0) {
        game_grant_achievement_to_player(killer, _achievement_triple_kill);
        if (killer_player) {
            long shifted_31a = killer_player->streak_damage_reporting_info[0] >> 2;
            long shifted_31b = killer_player->streak_damage_reporting_info[1] >> 2;
            if (shifted_31a == _damage_reporting_type_energy_blade && shifted_31b == _damage_reporting_type_energy_blade &&
                ((killer_player->streak_damage_reporting_info[2] & ~3u) == (_damage_reporting_type_energy_blade << 2)))
                game_grant_achievement_to_player(killer, shifted_31a + shifted_31b - 11);
        }
    }
    if ((_rotl(flags, 32 - _game_engine_special_kill_multikill_4_bit) & 1) != 0)
        game_grant_achievement_to_player(killer, _achievement_overkill);
    if ((_rotl(flags, 32 - _game_engine_special_kill_sticky_grenade_bit) & 1) != 0 && killer_index <= 15 && g_current_game_results.initialized &&
        g_current_game_results.players[killer_index].exists &&
        ((stat_91 = g_current_game_results.statistics.player[killer_index].values[91] >> 1) >= 5) && (stat_91 >= 5))
        game_grant_achievement_to_player(killer, _achievement_sticky_x5);
    if ((_rotl(flags, 32 - _game_engine_special_kill_5_in_a_row_bit) & 1) != 0 && killer_player) {
        long shifted_31a = killer_player->streak_damage_reporting_info[0] >> 2;
        long shifted_31b = killer_player->streak_damage_reporting_info[1] >> 2;
        long shifted_31c = killer_player->streak_damage_reporting_info[2] >> 2;
        long shifted_31d = killer_player->streak_damage_reporting_info[3] >> 2;
        long shifted_31e = killer_player->streak_damage_reporting_info[4] >> 2;
        if ((shifted_31a == _damage_reporting_type_melee || shifted_31a == _damage_reporting_type_flag ||
                shifted_31a == _damage_reporting_type_bomb || shifted_31a == _damage_reporting_type_ball)
            && (shifted_31b == _damage_reporting_type_melee || shifted_31b == _damage_reporting_type_flag ||
                shifted_31b == _damage_reporting_type_bomb || shifted_31b == _damage_reporting_type_ball)
            && (shifted_31c == _damage_reporting_type_melee || shifted_31c == _damage_reporting_type_flag ||
                shifted_31c == _damage_reporting_type_bomb || shifted_31c == _damage_reporting_type_ball)
            && (shifted_31d == _damage_reporting_type_melee || shifted_31d == _damage_reporting_type_flag ||
                shifted_31d == _damage_reporting_type_bomb || shifted_31d == _damage_reporting_type_ball)
            && (shifted_31e == _damage_reporting_type_melee || shifted_31e == _damage_reporting_type_flag ||
                shifted_31e == _damage_reporting_type_bomb || shifted_31e == _damage_reporting_type_ball))
            game_grant_achievement_to_player(killer, _achievement_melee_kill_x5);
    }
    if ((_rotl(flags, 32 - _game_engine_special_kill_10_in_a_row_bit) & 1) != 0)
        game_grant_achievement_to_player(killer, _achievement_kill_frenzy);
    if (((unsigned long)flags & 1) != 0 && killer_index <= 15) {
        long medal_count_a = -1;
        if (g_current_game_results.initialized && g_current_game_results.players[killer_index].exists)
            medal_count_a = g_current_game_results.statistics.player[killer_index].values[94] >> 1;
        long medal_count_b = -1;
        if (g_current_game_results.initialized && g_current_game_results.players[killer_index].exists)
            medal_count_b = g_current_game_results.statistics.player[killer_index].values[93] >> 1;
        if (medal_count_b + medal_count_a >= 5)
            game_grant_achievement_to_player(killer, _achievement_melee_kill_x5);
    }
    if ((_rotl(flags, 32 - _game_engine_special_kill_assassination_bit) & 1) != 0 && killer_index <= 15) {
        long medal_count_a = -1;
        if (g_current_game_results.initialized && g_current_game_results.players[killer_index].exists)
            medal_count_a = g_current_game_results.statistics.player[killer_index].values[94] >> 1;
        long medal_count_b = -1;
        if (g_current_game_results.initialized && g_current_game_results.players[killer_index].exists)
            medal_count_b = g_current_game_results.statistics.player[killer_index].values[93] >> 1;
        if (medal_count_b + medal_count_a >= 5)
            game_grant_achievement_to_player(killer, _achievement_melee_kill_x5);
    }
    if ((_rotl(flags, 32 - _game_engine_special_kill_headshot_bit) & 1) != 0 && killer_player
        && game_results_count_damage_statistic(killer_index, _game_results_damage_statistic_headshots, _game_results_damage_breakdown_type_any) >= 10)
        game_grant_achievement_to_player(killer, _achievement_headshot_kill_x10);
}

// @address 0x2f75a8 game_engine_player_killed_player
extern "C" void game_engine_player_killed_player(void *engine, long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire,
    c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count)
{
    if (killing_player_index != -1 && dead_player_index != -1 && killing_player_index != dead_player_index) {
        if (game_is_authoritative()) {
            player_killed_player_perform_respawn_on_kill_check(killing_player_index, dead_player_index, friendly_fire, special_kill_flags, consecutive_kill_count);
            player_killed_player_check_for_respawn_time_growth(killing_player_index, dead_player_index, friendly_fire, special_kill_flags, consecutive_kill_count);
            player_killed_player_check_for_achievements(killing_player_index, killing_object_index, dead_player_index, friendly_fire, special_kill_flags, consecutive_kill_count);
        }
    }
}






namespace {
static __forceinline real_vector3d *game_engine_default_copy_vector3d(const real_vector3d *source, real_vector3d *result)
{
    *result = *source;
    return result;
}
}

// @address 0x2f7798 ?build_player_baseline@c_game_engine@@UBAXFJPAX@Z
void c_game_engine::build_player_baseline(short player_absolute_index, long state_data_size, void *state_data) const
{
    s_simulation_game_engine_player_state_data *baseline = (s_simulation_game_engine_player_state_data *)state_data;
    baseline->waypoint_action = 0;
    baseline->respawn_timer = 0;
    memset(&baseline->last_living_location, 0, sizeof(baseline->last_living_location));
    baseline->player_traits.initialize();
    baseline->blocking_teleporter = 0;
    baseline->lives_remaining = 0;
    baseline->last_betrayer_absolute_index = -1;
    baseline->respawn_timer_seconds = 0;
    baseline->vehicle_entrance_ban = 0;
    baseline->active_in_game = 0;
    baseline->sitting_out = 0;
    baseline->dead_camera_target_player_absolute_index = -1;
    game_engine_default_copy_vector3d(&global_identity4x3->forward, &baseline->desired_aiming_vector);
    memset(&baseline->netdebug_data, 0, sizeof(baseline->netdebug_data));
}

// @address 0x2fd2d0 ?get_score_string@c_game_engine@@UBAXJPAV?$c_static_wchar_string@$0BAA@@@@Z
void c_game_engine::get_score_string(long score, c_static_wchar_string<256> *string) const
{
    string->print(L"%d", score);
}

// @address 0x2f6a70 ?validate_team_designator_for_new_map@c_game_engine@@UBA_NW4e_multiplayer_team_designator@@@Z
bool c_game_engine::validate_team_designator_for_new_map(e_multiplayer_team_designator team_designator) const
{
    s_level_datum datum;
    return !levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, global_scenario->map_id, &datum)
        || team_designator < datum.maximum_teams[get_type()];
}

// @address 0x2f7668 ?enable_lead_change_messages@c_game_engine@@UBA_NXZ
bool c_game_engine::enable_lead_change_messages() const
{
    bool result = true;
    if (game_engine_has_teams()) {
        for (long team = 0; team <= _multiplayer_team_last; team++) {
            if (game_engine_get_team_score((e_game_team)team) >= game_engine_get_score_to_win_round()) {
                result = false;
                break;
            }
        }
    } else {
        c_player_in_game_iterator iterator;
        default_player_iterator_begin(&iterator);
        while (iterator.next()) {
            if (game_engine_get_player_score(iterator.get_index()) >= game_engine_get_score_to_win_round()) {
                result = false;
                break;
            }
        }
    }
    return result;
}






static __forceinline bool game_engine_default_player_update_recharging(const player_datum *player)
{
    long setting = player->player_traits.m_weapons.m_recharging_grenades_setting;
    if (setting != 1)
        return false;
    else
        return true;
}
static __forceinline bool game_engine_default_player_update_has_teams()
{
    unsigned char result = game_engine_running() && (tls_game_engine_globals()->flags & FLAG(_game_engine_variant_has_teams_bit)) != 0;
    return result;
}

const real game_engine_default_player_update_half = 0.5f;
static __forceinline long game_engine_default_player_update_ticks(float seconds)
{
    return (long)((float)tls_game_time_globals()->tick_rate * seconds + game_engine_default_player_update_half);
}
static __forceinline s_game_globals *game_engine_default_player_update_get_globals()
{
    return (s_game_globals *)global_game_globals;
}

// @address 0x2f70d0 ?player_update@c_game_engine@@UBAXJ@Z
void c_game_engine::player_update(long player_index) const
{
    bool predicted = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        predicted = true;
    if (!predicted) {
        player_datum *player = ((player_datum *)((s_data_array *)tls_player_data())->data) + (unsigned short)player_index;
        if (player->unit_index != -1) {
            unit_datum *object =
                (unit_datum *)(*datum_get<object_header_datum>(tls_object_header_data(), player->unit_index)).datum;
            if (game_engine_default_player_update_recharging(player)) {
                long threshold = game_engine_default_player_update_ticks(5.0f);
                if (player->grenade_recharge_timer++ >= threshold) {
                    for (unsigned long index = 0; index < 3; index++) {
                        s_game_globals_grenade *entry = game_engine_default_player_update_get_globals()->grenades.count()
                            ? game_engine_default_player_update_get_globals()->grenades.begin() + index
                            : 0;
                        signed char grenade_count = object->unit.grenade_counts[index];
                        if (grenade_count < entry->maximum_count && grenade_count < 4) {
                            object->unit.grenade_counts[index] = grenade_count + 1;
                            ::simulation_action_object_update(player->unit_index, FLAG(_simulation_unit_update_grenade_counts_bit));
                            simulation_action_pickup_equipment(player->unit_index, entry->item.index);
                            long perspective = -1;
                            do {
                                if (player_index != -1)
                                    perspective = player_mapping_get_next_output_user(player_index, perspective);
                                if (perspective != -1) {
                                    chud_picked_up_grenade(perspective, entry->item.index);
                                }
                            } while (perspective != -1);
                        }
                    }
                    player->grenade_recharge_timer = 0;
                }
            }
            player->was_crouched = player->is_crouched;
            player->is_crouched = object->unit.crouch > game_engine_default_player_update_half;
            if (player->is_crouched != player->was_crouched)
                player_changed_crouch_state(player_index);
        }
    }
    player_datum *player = ((player_datum *)((s_data_array *)tls_player_data())->data) + (unsigned short)player_index;
    long team = game_engine_default_player_update_has_teams() ? player->configuration.host.team_index : -1;
    real_rgb_color colors[4];
    bool valid;
    game_engine_get_change_colors(player_index, &player->configuration.client.appearance, (e_game_team)team, colors, &valid);
    if ((signed char)valid) {
        long object_index = player->unit_index;
        if (object_index != -1)
            ::player_copy_object_appearance(player_index, object_index);
    }
}



namespace {
static __forceinline s_game_engine_globals *game_engine_default_waypoint_globals()
{
    return (s_game_engine_globals *)tls_game_engine_globals();
}
}

// @address 0x2f7840 ?build_player_update@c_game_engine@@UBAXFPAKJPAX@Z
void c_game_engine::build_player_update(short player_absolute_index, unsigned long *update_mask, long state_data_size, void *state_data) const
{
    player_datum *player = (player_datum *)datum_try_and_get_absolute(tls_player_data(), player_absolute_index);
    s_game_engine_player_update_data *update = (s_game_engine_player_update_data *)state_data;
    unsigned long result_mask = 0;
    if (player) {
        long player_datum_index = datum_absolute_index_to_index(tls_player_data(), player_absolute_index);
        long respawn_timer_ticks = game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].total_time_to_respawn_in_ticks;
        unsigned char waypoint_state = game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].current_navpoint_action;
        s_player_navpoint_data *waypoint = &game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index];
        real_point3d waypoint_position = waypoint->last_living_location;
        bool alive = player->telefrag_timer > 0;
        short lives_remaining = player->remaining_lives;
        long last_betrayer;
        if (player->last_betrayer_player_index == -1)
            last_betrayer = -1;
        else
            last_betrayer = (unsigned short)player->last_betrayer_player_index;
        if (*update_mask & FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit)) {
            update->respawn_timer = respawn_timer_ticks;
            update->last_living_location = waypoint_position;
            result_mask |= FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit);
        }
        if (*update_mask & FLAG(_simulation_game_engine_player_update_shield_traits_bit)) {
            if (!update->shield_vitality.equivalent(&player->player_traits.m_shield_vitality)) {
                update->shield_vitality.set(&player->player_traits.m_shield_vitality, false);
                result_mask |= FLAG(_simulation_game_engine_player_update_shield_traits_bit);
            }
        }
        if (*update_mask & FLAG(_simulation_game_engine_player_update_weapon_traits_bit)) {
            if (!update->weapons.equivalent(&player->player_traits.m_weapons)) {
                update->weapons.set(&player->player_traits.m_weapons, false);
                result_mask |= FLAG(_simulation_game_engine_player_update_weapon_traits_bit);
            }
        }
        if (*update_mask & FLAG(_simulation_game_engine_player_update_movement_traits_bit)) {
            if (!update->movement.equivalent(&player->player_traits.m_movement)) {
                update->movement.set(&player->player_traits.m_movement, false);
                result_mask |= FLAG(_simulation_game_engine_player_update_movement_traits_bit);
            }
        }
        if (*update_mask & FLAG(_simulation_game_engine_player_update_appearance_traits_bit)) {
            if (!update->appearance.equivalent(&player->player_traits.m_appearance)) {
                update->appearance.set(&player->player_traits.m_appearance, false);
                result_mask |= FLAG(_simulation_game_engine_player_update_appearance_traits_bit);
            }
        }
        if (*update_mask & FLAG(_simulation_game_engine_player_update_sensor_traits_bit)) {
            if (!update->sensors.equivalent(&player->player_traits.m_sensors)) {
                update->sensors.set(&player->player_traits.m_sensors, false);
                result_mask |= FLAG(_simulation_game_engine_player_update_sensor_traits_bit);
            }
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_waypoint_action_bit)) && (signed char)update->waypoint_action != (signed char)waypoint_state) {
            result_mask |= FLAG(_simulation_game_engine_player_update_waypoint_action_bit);
            update->waypoint_action = waypoint_state;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_blocking_teleporter_bit)) && update->blocking_teleporter != alive) {
            result_mask |= FLAG(_simulation_game_engine_player_update_blocking_teleporter_bit);
            update->blocking_teleporter = alive;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_network_debug_bit)) && simulation_update_player_netdebug_data(player_datum_index, &update->netdebug_data)) {
            game_engine_default_waypoint_globals()->player_netdebug_data[player_absolute_index] = update->netdebug_data;
            result_mask |= FLAG(_simulation_game_engine_player_update_network_debug_bit);
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_lives_remaining_bit)) && update->lives_remaining != lives_remaining) {
            result_mask |= FLAG(_simulation_game_engine_player_update_lives_remaining_bit);
            update->lives_remaining = lives_remaining;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_last_betrayer_bit)) && update->last_betrayer_absolute_index != last_betrayer) {
            result_mask |= FLAG(_simulation_game_engine_player_update_last_betrayer_bit);
            update->last_betrayer_absolute_index = last_betrayer;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_respawn_timer_bit)) && update->respawn_timer_seconds != player->respawn_timer_seconds) {
            result_mask |= FLAG(_simulation_game_engine_player_update_respawn_timer_bit);
            update->respawn_timer_seconds = player->respawn_timer_seconds;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_vehicle_entrance_ban_bit)) && update->vehicle_entrance_ban != ((player->flags >> _player_vehicle_entrance_ban_bit) & 1)) {
            result_mask |= FLAG(_simulation_game_engine_player_update_vehicle_entrance_ban_bit);
            update->vehicle_entrance_ban = (player->flags >> _player_vehicle_entrance_ban_bit) & 1;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_active_in_game_bit)) && update->active_in_game != ((player->flags & FLAG(_player_active_in_game_bit)) != 0)) {
            result_mask |= FLAG(_simulation_game_engine_player_update_active_in_game_bit);
            update->active_in_game = (player->flags & FLAG(_player_active_in_game_bit)) != 0;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_sitting_out_bit)) && update->sitting_out != ((player->flags >> _player_sitting_out_bit) & 1)) {
            result_mask |= FLAG(_simulation_game_engine_player_update_sitting_out_bit);
            update->sitting_out = (player->flags >> _player_sitting_out_bit) & 1;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_desired_respawn_bit)) &&
            update->dead_camera_target_player_absolute_index != (player->dead_camera_target_player_index & 0xffff)) {
            result_mask |= FLAG(_simulation_game_engine_player_update_desired_respawn_bit);
            update->dead_camera_target_player_absolute_index = (short)player->dead_camera_target_player_index;
        }
        if ((*update_mask & FLAG(_simulation_game_engine_player_update_player_control_aiming_bit)) && player->unit_index != -1) {
            update->desired_aiming_vector = default_object_get(player->unit_index)->unit.desired_aiming_vector;
            normalize3d(&update->desired_aiming_vector);
            result_mask |= FLAG(_simulation_game_engine_player_update_player_control_aiming_bit);
        }
    }
    *update_mask = result_mask;
}
// @address 0x2f7e38 ?apply_player_update@c_game_engine@@UBA_NFKJPBX@Z
bool c_game_engine::apply_player_update(short player_absolute_index, unsigned long update_mask, long state_data_size, const void *state_data) const
{
    const s_game_engine_player_update_data *update = (const s_game_engine_player_update_data *)state_data;
    player_datum *player = (player_datum *)datum_try_and_get_absolute(tls_player_data(), player_absolute_index);
    bool result = false;
    if (player) {
        if (update_mask & FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit)) {
            player->respawn_timer = update->respawn_timer;
            game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].total_time_to_respawn_in_ticks = (short)update->respawn_timer;
            game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].current_time_to_respawn_in_ticks = (short)update->respawn_timer;
            game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].last_living_location = update->last_living_location;
            if (fabs(game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].last_living_location.x) < 0.0001f &&
                fabs(game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].last_living_location.y) < 0.0001f &&
                fabs(game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].last_living_location.z - global_invalid_dead_point.z) < 0.0001f)
                game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].last_living_location_valid = false;
            else
                game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].last_living_location_valid = true;
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_shield_traits_bit))
            player->player_traits.m_shield_vitality.set(&update->shield_vitality, false);
        if (update_mask & FLAG(_simulation_game_engine_player_update_weapon_traits_bit))
            player->player_traits.m_weapons.set(&update->weapons, false);
        if (update_mask & FLAG(_simulation_game_engine_player_update_movement_traits_bit))
            player->player_traits.m_movement.set(&update->movement, false);
        if (update_mask & FLAG(_simulation_game_engine_player_update_appearance_traits_bit))
            player->player_traits.m_appearance.set(&update->appearance, false);
        if (update_mask & FLAG(_simulation_game_engine_player_update_sensor_traits_bit))
            player->player_traits.m_sensors.set(&update->sensors, false);
        if (update_mask & FLAG(_simulation_game_engine_player_update_waypoint_action_bit))
            game_engine_default_waypoint_globals()->player_navpoint_data[player_absolute_index].current_navpoint_action = update->waypoint_action;
        if (update_mask & FLAG(_simulation_game_engine_player_update_blocking_teleporter_bit)) {
            if (update->blocking_teleporter)
                player->flags |= FLAG(_player_blocking_teleporter_bit);
            else
                player->flags &= ~FLAG(_player_blocking_teleporter_bit);
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_network_debug_bit)) {
            game_engine_default_waypoint_globals()->player_netdebug_data[player_absolute_index] = update->netdebug_data;
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_lives_remaining_bit))
            player->remaining_lives = update->lives_remaining;
        if (update_mask & FLAG(_simulation_game_engine_player_update_last_betrayer_bit)) {
            player_datum *other = (player_datum *)datum_try_and_get_absolute(tls_player_data(), update->last_betrayer_absolute_index);
            long index = -1;
            if (other)
                index = datum_absolute_index_to_index(tls_player_data(), update->last_betrayer_absolute_index);
            player->last_betrayer_player_index = index;
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_respawn_timer_bit))
            player->respawn_timer_seconds = update->respawn_timer_seconds;
        if (update_mask & FLAG(_simulation_game_engine_player_update_vehicle_entrance_ban_bit)) {
            if (update->vehicle_entrance_ban)
                player->flags |= FLAG(_player_vehicle_entrance_ban_bit);
            else
                player->flags &= ~FLAG(_player_vehicle_entrance_ban_bit);
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_active_in_game_bit)) {
            if (update->active_in_game)
                player->flags |= FLAG(_player_active_in_game_bit);
            else
                player->flags &= ~FLAG(_player_active_in_game_bit);
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_sitting_out_bit)) {
            if (update->sitting_out)
                player->flags |= FLAG(_player_sitting_out_bit);
            else
                player->flags &= ~FLAG(_player_sitting_out_bit);
        }
        if (update_mask & FLAG(_simulation_game_engine_player_update_desired_respawn_bit))
            player->dead_camera_target_player_index = datum_absolute_index_to_index(tls_player_data(), update->dead_camera_target_player_absolute_index);
        if (update_mask & FLAG(_simulation_game_engine_player_update_player_control_aiming_bit)) {
            long player_datum_index = datum_absolute_index_to_index(tls_player_data(), player_absolute_index);
            long unit_index = player->unit_index;
            long user_index = tls_player_mapping_globals()->player_input_user_mapping[datum_index_to_absolute_index(player_datum_index)];
            if (unit_index != -1) {
                long control_unit_index = unit_index;
                if (game_engine_is_player_in_edit_mode(player_datum_index, 0, 0)) {
                    control_unit_index = game_engine_sandbox_get_player_chief_biped_unit_index(player_datum_index);
                    if (control_unit_index == -1)
                        control_unit_index = player->unit_index;
                }
                unit_set_aiming_vectors(control_unit_index, &update->desired_aiming_vector, &update->desired_aiming_vector);
            }
            if (user_index != -1)
                player_control_set_facing(user_index, &update->desired_aiming_vector);
        }
        result = true;
    }
    return result;
}

// @address 0x1c3400 ?get_type@c_game_engine@@UBAJXZ
long c_game_engine::get_type() const
{
    return _game_engine_type_none;
}

// @address 0x233de8 ?get_hud_interface_state@c_game_engine@@UBAXJPAUgame_engine_interface_state@@@Z
void c_game_engine::get_hud_interface_state(long player_index, game_engine_interface_state *interface_state) const
{
}

// @address 0x55a910 ?initialize_for_new_map@c_game_engine@@UBA_NXZ
bool c_game_engine::initialize_for_new_map() const
{
    return true;
}

// @address 0x233de8 ?dispose_from_old_map@c_game_engine@@UBAXXZ
void c_game_engine::dispose_from_old_map() const
{
}

// @address 0x55a910 ?initialize_for_new_round@c_game_engine@@UBA_NXZ
bool c_game_engine::initialize_for_new_round() const
{
    return true;
}

// @address 0x233de8 ?stats_reset_for_round_switch@c_game_engine@@UBAXXZ
void c_game_engine::stats_reset_for_round_switch() const
{
}

// @address 0x233de8 ?player_added@c_game_engine@@UBAXJ@Z
void c_game_engine::player_added(long player_index) const
{
}

// @address 0x233de8 ?player_left@c_game_engine@@UBAXJ@Z
void c_game_engine::player_left(long player_index) const
{
}

// @address 0x233de8 ?player_rejoined@c_game_engine@@UBAXJ@Z
void c_game_engine::player_rejoined(long player_index) const
{
}

// @address 0x233de8 ?player_changed_indices@c_game_engine@@UBAXJJ@Z
void c_game_engine::player_changed_indices(long player_old_index, long player_new_index) const
{
}

// @address 0x233de8 ?player_changed_teams@c_game_engine@@UBAXJ@Z
void c_game_engine::player_changed_teams(long player_index) const
{
}

// @address 0x233de8 ?player_just_spawned@c_game_engine@@UBAXJ@Z
void c_game_engine::player_just_spawned(long player_index) const
{
}

// @address 0x233de8 ?game_ending@c_game_engine@@UBAXXZ
void c_game_engine::game_ending() const
{
}

// @address 0x233de8 ?game_starting@c_game_engine@@UBAXXZ
void c_game_engine::game_starting() const
{
}

// @address 0x233de8 ?render@c_game_engine@@UBAXJ@Z
void c_game_engine::render(long player_index) const
{
}

// @address 0x233de8 ?render_debug@c_game_engine@@UBAXJ@Z
void c_game_engine::render_debug(long player_index) const
{
}

// @address 0x233de8 ?update@c_game_engine@@UBAXXZ
void c_game_engine::update() const
{
}

// @address 0x233de8 ?apply_game_engine_traits_for_player@c_game_engine@@UBAXJPAVc_player_traits@@@Z
void c_game_engine::apply_game_engine_traits_for_player(long player_index, c_player_traits *traits) const
{
    ASSERT(traits != NULL);
}

// @address 0x5f76e8 ?assemble_spawn_influencers_for_player@c_game_engine@@UBAXJPAUs_netgame_goal_influencer@@PAJ@Z
void c_game_engine::assemble_spawn_influencers_for_player(long player_index, s_netgame_goal_influencer *influencers, long *in_out_count) const
{
    *in_out_count = 0;
}

// @address 0x1c3400 ?compare_players@c_game_engine@@UBAJJJ@Z
long c_game_engine::compare_players(long player_index_a, long player_index_b) const
{
    return 0;
}

// @address 0x1c3400 ?compare_teams@c_game_engine@@UBAJW4e_game_team@@0@Z
long c_game_engine::compare_teams(e_game_team team_a, e_game_team team_b) const
{
    return 0;
}

// @address 0x1c3400 ?should_auto_pickup_weapon@c_game_engine@@UBA_NJJ@Z
bool c_game_engine::should_auto_pickup_weapon(long player_index, long weapon_index) const
{
    return false;
}

// @address 0x233de8 ?player_nearby_multiplayer_weapon@c_game_engine@@UBAXJJ@Z
void c_game_engine::player_nearby_multiplayer_weapon(long player_index, long weapon_index) const
{
}

// @address 0x1d10f0 ?object_get_emblem_player@c_game_engine@@UBAJJ@Z
long c_game_engine::object_get_emblem_player(long object_index) const
{
    return NONE;
}

// @address 0x2f7510 ?compute_object_function@c_game_engine@@UBAMJJ@Z
float c_game_engine::compute_object_function(long object_index, long function_name) const
{
    return 0.0f;
}

// @address 0x233de8 ?multiplayer_weapon_register@c_game_engine@@UBAXJ@Z
void c_game_engine::multiplayer_weapon_register(long weapon_index) const
{
}

// @address 0x233de8 ?multiplayer_weapon_deregister@c_game_engine@@UBAXJ@Z
void c_game_engine::multiplayer_weapon_deregister(long weapon_index) const
{
}

// @address 0x233de8 ?multiplayer_weapon_picked_up@c_game_engine@@UBAXJJ@Z
void c_game_engine::multiplayer_weapon_picked_up(long weapon_index, long unit_index) const
{
}

// @address 0x233de8 ?multiplayer_weapon_dropped@c_game_engine@@UBAXJJ@Z
void c_game_engine::multiplayer_weapon_dropped(long weapon_index, long unit_index) const
{
}

// @address 0x233de8 ?handle_deleted_object@c_game_engine@@UBAXJ@Z
void c_game_engine::handle_deleted_object(long object_index) const
{
}

// @address 0x1aa8b0 ?get_time_left_in_ticks@c_game_engine@@UBAJJ_N0@Z
long c_game_engine::get_time_left_in_ticks(long time_left, bool during_update, bool allow_overtime) const
{
    return time_left;
}

// @address 0x55a910 ?is_medal_allowed@c_game_engine@@UBA_NJ@Z
bool c_game_engine::is_medal_allowed(long medal) const
{
    return true;
}

// @address 0x233de8 ?player_damaged_player@c_game_engine@@UBAXJJJ_N@Z
void c_game_engine::player_damaged_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire) const
{
}

// @address 0x233de8 ?player_assisted_with_kill@c_game_engine@@UBAXJ@Z
void c_game_engine::player_assisted_with_kill(long assisting_player_index) const
{
}

// @address 0x1d10f0 ?player_killed_player_get_kill_message@c_game_engine@@UBAJJJ_N@Z
long c_game_engine::player_killed_player_get_kill_message(long killing_player_index, long dead_player_index, bool friendly_fire) const
{
    return NONE;
}

// @address 0x1c3400 ?test_flag@c_game_engine@@UBA_NJ@Z
bool c_game_engine::test_flag(long flag) const
{
    return false;
}

// @address 0x233de8 ?adjust_object_gravity@c_game_engine@@UBAXJPATreal_vector3d@@@Z
void c_game_engine::adjust_object_gravity(long object_index, real_vector3d *in_out_gravity) const
{
}

// @address 0x233de8 ?prepare_for_new_state@c_game_engine@@UBAXJ@Z
void c_game_engine::prepare_for_new_state(long new_state) const
{
}

// @address 0x1c3400 ?should_end_round@c_game_engine@@UBA_NPAJ@Z
bool c_game_engine::should_end_round(long *winner_index) const
{
    return false;
}

// @address 0x1c3400 ?should_purge_multiplayer_item@c_game_engine@@UBA_NJ@Z
bool c_game_engine::should_purge_multiplayer_item(long item_index) const
{
    return false;
}

// @address 0x233de8 ?player_hump@c_game_engine@@UBAXJ@Z
void c_game_engine::player_hump(long player_index) const
{
}

// @address 0x1d10f0 ?get_simulation_entity_type@c_game_engine@@UBA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_game_engine::get_simulation_entity_type() const
{
    return k_simulation_entity_type_none;
}

// @address 0x233de8 ?promote_to_simulation_authority@c_game_engine@@UBAXXZ
void c_game_engine::promote_to_simulation_authority() const
{
}

// @address 0x233de8 ?recover_state_before_promotion@c_game_engine@@UBAXXZ
void c_game_engine::recover_state_before_promotion() const
{
}

// @address 0x233de8 ?build_simulation_baseline@c_game_engine@@UBAXJPAX@Z
void c_game_engine::build_simulation_baseline(long state_data_size, void *state_data) const
{
}

// @address 0x1c3400 ?parse_multiplayer_string_token@c_game_engine@@UBAJJPB_WJPBUs_game_engine_event_data@@PA_WJ@Z
long c_game_engine::parse_multiplayer_string_token(long player_index, const wchar_t *token, long token_length,
                                                   const s_game_engine_event_data *event, wchar_t *destination, long available_characters_to_write) const
{
    return 0;
}

// @address 0x1c3400 ?handle_incoming_simulation_event@c_game_engine@@UBA_NW4e_simulation_event_type@@PBX@Z
bool c_game_engine::handle_incoming_simulation_event(e_simulation_event_type event_type, const void *payload) const
{
    return false;
}

// @address 0x55a910 ?enable_tied_leader_messages@c_game_engine@@UBA_NXZ
bool c_game_engine::enable_tied_leader_messages() const
{
    return true;
}

// @address 0x1d10f0 ?get_none_index@c_game_engine@@UBAJXZ
long c_game_engine::get_none_index() const
{
    return NONE;
}

// @address 0x233de8 ?player_changed_crouch_state@c_game_engine@@UBAXJ@Z
void c_game_engine::player_changed_crouch_state(long player_index) const
{
}

// @address 0x233de8 ?emit_game_start_event@c_game_engine@@UBAXJ@Z
void c_game_engine::emit_game_start_event(long player_index) const
{
}

// @address 0x1201e64 game_engine_globals
