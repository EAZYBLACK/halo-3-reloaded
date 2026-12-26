#include "networking/session/network_session_parameter_game_types.h"
#include "networking/session/network_session_parameters_generic_set.h"
// networkinglibxbox/life_cycle_handler_matchmaking_prepare_map.obj: from the records 0x3e9000 0x3e93b8 0x3e95f0 0x3e9730 0x3e9838 0x3e9920 0x3e9cd0 0x3e9ec0 0x3ea068 0x3ea270 0x3ea398 0x3ea4b0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/crt_xdk.h"
#include "networking/session/network_session_boot_reason_types.h"
#include "memory/static_arrays.h"
#include "game/map_variant.h"
#include "cseries/cseries.h"
#include "cseries/bit_operations.h"
// @address 0x402590 ?exit@c_life_cycle_state_handler_matchmaking_prepare_map@@UAAXPAVc_life_cycle_state_handler@@@Z
// @address 0x3b7480 ?is_host@c_network_session@@QBA_NXZ
// @address 0x4063d0 ?set@c_network_session_parameter_session_mode@@QAA_NW4e_network_session_mode@@@Z
// @address 0x429958 ?set@c_network_session_parameter_map_variant@@QAA_NPBVc_map_variant@@@Z
// @address 0x429c48 ?set@c_network_session_parameter_game_variant@@QAA_NPBVc_game_variant@@@Z
// @address 0x402c18 ?update_countdown@c_life_cycle_state_handler_matchmaking_prepare_map@@QAAXPAUs_replicated_life_cycle_matchmaking_progress_configuring_match@@@Z
#include <string.h>
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "networking/logic/network_join.h"
#include "networking/session/network_session.h"
#include "main/levels.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/online/online_url.h"
#include "networking/logic/life_cycle/life_cycle_handler_matchmaking_prepare_map.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "game/game_variant.h"
#include "networking/logic/network_join_queue_types.h"
#include "networking/network_configuration_types.h"

struct utf8;

#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"

#include "networking/logic/life_cycle/life_cycle_handler_types.h"

#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"
#include "networking/session/network_session_parameters.h"
#include "networking/network_time_types.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "game/multiplayer_game_hopper.h"
#include "networking/network_configuration.h"
#include "game/game_engine_base_variant.h"
#include "networking/online/online_service_record.h"
#if !defined(_XBOX) || defined(__clang__)
extern "C" void port_matchmaking_note_disband(const char *where, int line);
#define PORT_NOTE_DISBAND(where) port_matchmaking_note_disband(where, __LINE__),
#else
#define PORT_NOTE_DISBAND(where)
#endif


typedef unsigned short wchar;

// 0x3e95f0
e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_prepare_map::update_for_state_transition()
{
    c_life_cycle_state_manager *state_manager = m_manager;
    c_network_session *group = state_manager->m_group_session;
    c_network_session *squad = state_manager->m_active_squad_session;
    long transition = _life_cycle_state_transition_unhandled;
    switch (group->get_session_parameters()->m_parameters.session_mode.get()) {
    case _network_session_mode_matchmaking_choosing_game:
        transition = _life_cycle_state_transition_unchanged;
        break;
    case _network_session_mode_matchmaking_disbanding:
        if (((c_network_session *)squad)->is_host())
            squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_start);
        transition = _life_cycle_state_transition_unchanged;
        break;
    case _network_session_mode_in_game:
        state_manager->request_state_change(_life_cycle_state_in_match, 0, 0);
        transition = _life_cycle_state_transition_change_requested;
        break;
    }
    if (transition == _life_cycle_state_transition_unchanged) {
        transition = _life_cycle_state_transition_unhandled;
        switch (squad->get_session_parameters()->m_parameters.session_mode.get()) {
        case _network_session_mode_matchmaking_slave:
            transition = _life_cycle_state_transition_unchanged;
            break;
        case _network_session_mode_matchmaking_start:
            state_manager->request_state_change(_life_cycle_state_matchmaking_start, 12, k_default_matchmaking_start_data);
            transition = _life_cycle_state_transition_change_requested;
            break;
        }
    }
    return (e_life_cycle_state_transition_type)transition;
}

static __forceinline void prepare_map_ustrnzcpy(wchar *dest, const wchar *source, int size)
{
    for (int i = 0; i <= size - 1; i++, source++) {
        if ((dest[i] = *source) == 0)
            break;
    }
    dest[size - 1] = 0;
}

void c_life_cycle_state_handler_matchmaking_prepare_map::get_progress(s_life_cycle_matchmaking_progress *progress_out)
{
    c_network_session *group_session = (c_network_session *)m_manager->m_group_session;
    c_network_session *squad_session = (c_network_session *)m_manager->m_active_squad_session;
    c_network_session_parameters *parameters = group_session->get_session_parameters();
    c_network_session_membership *membership = group_session->get_session_membership_for_update();
    if (parameters->m_parameters.matchmaking_progress.get_allowed() && parameters->m_parameters.matchmaking_hopper_list.get_allowed() &&
        parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        const s_replicated_life_cycle_matchmaking_progress *status = parameters->m_parameters.matchmaking_progress.get();
        if (status->progress_type == _life_cycle_matchmaking_progress_configuring_match)
        {
            progress_out->progress_type = _life_cycle_matchmaking_progress_configuring_match;
            progress_out->configuring_match = status->configuring_match;
            long local_peer_index = membership->local_peer_index();
            progress_out->ready_player_mask = 0;
            for (long player_index = membership->get_first_player(); player_index != NONE; player_index = membership->get_next_player(player_index))
            {
                s_network_session_player *player = membership->get_player(player_index);
                if (player->peer_index == local_peer_index)
                    SET_BIT(progress_out->ready_player_mask, player_index, player->player_data.client.desires_veto);
            }

            if (parameters->m_parameters.game_variant.get_allowed() && parameters->m_parameters.map_variant.get_allowed() &&
                parameters->m_parameters.map.get_allowed())
            {
                const c_game_variant *game_variant = parameters->m_parameters.game_variant.get();
                const c_map_variant *map_variant = parameters->m_parameters.map_variant.get();
                const s_network_session_parameter_map *lobby = parameters->m_parameters.map.get();
                progress_out->lobby_type = lobby->map_id;
                progress_out->game_engine_index = game_variant->m_game_engine_index;
                prepare_map_ustrnzcpy((wchar *)progress_out->game_variant_name, (const wchar *)game_variant->get_name(), 32);
                prepare_map_ustrnzcpy((wchar *)progress_out->map_variant_name, (const wchar *)map_variant->m_metadata.display_name, 32);
            }
            else
            {
                progress_out->game_engine_index = _game_engine_type_none;
                progress_out->lobby_type = NONE;
                memset(progress_out->game_variant_name, 0, sizeof(progress_out->game_variant_name));
                memset(progress_out->map_variant_name, 0, sizeof(progress_out->map_variant_name));
            }

            const s_network_session_matchmaking_hopper_list *hopper = parameters->m_parameters.matchmaking_hopper_list.get();
            const s_network_session_matchmaking_hopper *hopper_map = parameters->m_parameters.matchmaking_hopper.get();
            for (long map_index = 0; map_index < hopper->hopper_count; map_index++)
            {
                if (hopper->hoppers[map_index].hopper_identifier == hopper_map->hopper_identifier)
                {
                    ::utf8_string_to_wchar_string((utf8 const *)(const unsigned char *)hopper->hoppers[map_index].name,
                        (wchar_t *)(progress_out->hopper_name), 32, (long *)(NULL));
                    break;
                }
            }
            progress_out->hopper_is_ranked_value = hopper_map->is_ranked;
            progress_out->hopper_is_team_value = hopper_map->team_game;
            progress_out->current_squad_player_count = squad_session->get_session_membership()->get_player_count();
            progress_out->current_group_player_count = membership->get_player_count();
        }
    }
}


extern "C" {
// @address 0x8e64d8 network_time_globals
}

static __forceinline unsigned long prepare_map_network_time_get()
{
    if (network_time_globals.time_locked)
        return network_time_globals.time_locked_timestamp;
    return GetTickCount();
}

static __forceinline long prepare_map_network_time_since(unsigned long time)
{
    return (long)(prepare_map_network_time_get() - time);
}

// 0x3e9838
void c_life_cycle_state_handler_matchmaking_prepare_map::exit(c_life_cycle_state_handler *next_handler)
{
    c_life_cycle_state_manager *manager = m_manager;
    c_network_session *session = (c_network_session *)manager->m_active_squad_session;
    c_life_cycle_state_handler::exit(next_handler);
    if (session->is_host())
    {
        c_matchmaking_quality *quality = manager->get_matchmaking_quality();
        long prepare_map_time = prepare_map_network_time_since(m_prepare_map_start_time) / 1000;
        quality->set_prepare_map_time(prepare_map_time);
        if (next_handler->get_state() != _life_cycle_state_in_match)
        {
            c_network_session_parameters *parameters = session->get_session_parameters();
            if (parameters->m_parameters.matchmaking_abort_requested.get_allowed() && *parameters->m_parameters.matchmaking_abort_requested.get())
                quality->set_aborted();
            quality->set_left_prepare_map();
            ((c_matchmaking_quality *)quality)->submit_to_webstats();
        }
    }
}


namespace {
static __forceinline long prepare_map_map_variant_download_status()
{
    long status = _http_download_status_none;
    if (multiplayer_game_hopper_globals.map_variant_failed)
        status = _http_download_status_failed;
    else if (multiplayer_game_hopper_globals.map_variant_valid)
        status = _http_download_status_succeeded;
    else if (!multiplayer_game_hopper_globals.map_variant_downloader.get_url()->is_empty())
        status = _http_download_status_pending;
    return status;
}
}


#if !defined(_XBOX) || defined(__clang__)
extern "C" bool port_is_virtual_bot_player_id(const void *player_identifier);
#endif

// 0x3e9cd0
// @address 0x402a28 ?update_veto@c_life_cycle_state_handler_matchmaking_prepare_map@@AAAXPAUs_replicated_life_cycle_matchmaking_progress_configuring_match@@@Z
void c_life_cycle_state_handler_matchmaking_prepare_map::update_veto(s_replicated_life_cycle_matchmaking_progress_configuring_match *progress)
{
    c_life_cycle_state_manager *manager = m_manager;
    c_network_session *group = manager->m_group_session;
    if (group->is_host())
    {
        c_network_session_membership *membership = group->get_session_membership_for_update();
        long player_count = membership->m_shared_network_membership.player_count;
        progress->current_veto_count = 0;
#if !defined(_XBOX) || defined(__clang__)
        long human_veto_count = 0;
        for (long pi = membership->get_first_player(); pi != NONE; pi = membership->get_next_player(pi)) {
            const s_network_session_player *pl = membership->get_player(pi);
            if (!port_is_virtual_bot_player_id(&pl->player_identifier)) {
                human_veto_count++;
                if (pl->player_data.client.desires_veto)
                    progress->current_veto_count++;
            }
        }
        progress->max_veto_count = human_veto_count > 0 ? human_veto_count : player_count;
#else
        progress->max_veto_count = player_count;
        long player_index = membership->get_first_player();
        if (player_index != NONE)
        {
            do
            {
                if (membership->get_player(player_index)->player_data.client.desires_veto)
                    progress->current_veto_count++;
                player_index = membership->get_next_player(player_index);
            } while (player_index != NONE);
        }
#endif
        long countdown_start = m_countdown_start_time;
        bool time_enabled = network_time_globals.time_locked;
        long time;
        unsigned long network_time;
        if (time_enabled)
        {
            network_time = network_time_globals.time_locked_timestamp;
            time = network_time;
        }
        else
        {
            time = GetTickCount();
            network_time = network_time_globals.time_locked_timestamp;
            time_enabled = network_time_globals.time_locked;
        }
        long zero = 0;
        long seconds_remaining = g_network_configuration.prepare_map_veto_timer_seconds -
            (time - countdown_start) / 1000 + 1;
        const long *countdown = seconds_remaining < 0 ? &zero : &seconds_remaining;
        progress->countdown_timer = *countdown;
        if (*countdown == 0)
        {
            // TU2: the current game is copied into the matchmaking quality record whether or not it gets vetoed;
            // only m_vetoed depends on the vote.
            const s_game_hopper_picked_game_collection *games = NULL;
            const c_generic_network_session_parameter<s_game_hopper_picked_game_collection> *parameter =
                &group->get_session_parameters()->m_parameters.matchmaking_game_list;
            if (parameter->get_allowed())
                games = parameter->get();
            long game_index = progress->current_game_map_index;
            const s_game_hopper_picked_game *vetoed_game = &games->games[game_index];
            c_matchmaking_quality *quality = manager->get_matchmaking_quality();
            memcpy(&quality->m_vetoed_or_played_game, vetoed_game, sizeof(s_game_hopper_picked_game));
            if (progress->current_veto_count > progress->max_veto_count / 2)
            {
                quality->m_vetoed = true;
                long next_game_index = game_index + 1;
                if (next_game_index >= 4)
                    PORT_NOTE_DISBAND("prepare map") disband_group_session();
                else
                {
                    progress->current_game_map_index = next_game_index;
                    m_flags.m_storage = (unsigned char)(m_flags.m_storage | FLAG(_matchmaking_prepare_map_request_next_game_and_map_bit));
                }
                progress->state = _matchmaking_configuring_match_vetoed_loading;
            }
            else
            {
                long value;
                if (time_enabled)
                    value = network_time;
                else
                    value = GetTickCount();
                m_countdown_start_time = value;
                progress->state = _matchmaking_configuring_match_veto_failed_countdown;
            }
        }
    }
}
// 0x3e9ec0


template<typename t_type> static __forceinline const t_type &prepare_map_max(const t_type &a, const t_type &b)
{
    return a > b ? a : b;
}

static __forceinline long prepare_map_countdown_remaining(unsigned long start_time, const long &countdown)
{
    long elapsed = prepare_map_network_time_since(start_time) / 1000;
    long remaining = countdown - elapsed + 1;
    return prepare_map_max(0L, remaining);
}

void c_life_cycle_state_handler_matchmaking_prepare_map::update_countdown(s_replicated_life_cycle_matchmaking_progress_configuring_match *progress)
{
    c_network_session *group = m_manager->m_group_session;
    if (((const c_network_session *)group)->is_host())
    {
        switch (progress->state)
        {
        case _matchmaking_configuring_match_vetoed_countdown:
        {
            unsigned long start_time = m_countdown_start_time;
            progress->countdown_timer = prepare_map_countdown_remaining(start_time, g_network_configuration.prepare_map_vetoed_countdown_timer_seconds);
            break;
        }
        case _matchmaking_configuring_match_veto_failed_countdown:
        {
            unsigned long start_time = m_countdown_start_time;
            progress->countdown_timer = prepare_map_countdown_remaining(start_time, g_network_configuration.prepare_map_veto_failed_countdown_timer_seconds);
            break;
        }
        case _matchmaking_configuring_match_countdown:
        {
            unsigned long start_time = m_countdown_start_time;
            progress->countdown_timer = prepare_map_countdown_remaining(start_time, g_network_configuration.prepare_map_countdown_timer_seconds);
            break;
        }
        }
        if (progress->countdown_timer == 0)
            group->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_in_game);
    }
}

// @address 0x402fc8 life_cycle_state_handler_matchmaking_prepare_map_update_game_variant_download
extern "C" bool life_cycle_state_handler_matchmaking_prepare_map_update_game_variant_download(c_life_cycle_state_handler_matchmaking_prepare_map *handler)
{
    long status = _http_download_status_none;
    if (multiplayer_game_hopper_globals.game_variant_failed != 0)
        status = _http_download_status_failed;
    else if (multiplayer_game_hopper_globals.game_variant_valid != 0)
        status = _http_download_status_succeeded;
    else if (!multiplayer_game_hopper_globals.game_variant_downloader.get_url()->is_empty())
        status = _http_download_status_pending;
    bool result = false;
    if (status == _http_download_status_pending)
        result = true;
    else if (status == _http_download_status_succeeded)
    {
        c_network_session *group_session = (c_network_session *)handler->get_manager()->m_group_session;
        c_network_session_parameters *parameters = group_session->get_session_parameters();
        const s_network_session_matchmaking_hopper *hopper_map = parameters->m_parameters.matchmaking_hopper.get();
        if (hopper_map->team_game == (multiplayer_game_hopper_globals.game_variant.flags & FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit)) &&
            ((c_network_session_parameter_game_variant *)&parameters->m_parameters.game_variant)->set(&multiplayer_game_hopper_globals.game_variant))
        {
            result = true;
            handler->m_flags.m_storage |= FLAG(_matchmaking_prepare_map_game_variant_ready_bit);
        }
    }
    return result;
}

// @address 0x4030f0 life_cycle_state_handler_matchmaking_prepare_map_update_map_variant_download
extern "C" bool life_cycle_state_handler_matchmaking_prepare_map_update_map_variant_download(c_life_cycle_state_handler_matchmaking_prepare_map *handler, long current_map_game_index)
{
    long status = prepare_map_map_variant_download_status();
    bool result = false;
    if (status == _http_download_status_pending)
        result = true;
    else if (status == _http_download_status_succeeded)
    {
        c_network_session *group_session = (c_network_session *)handler->get_manager()->m_group_session;
        c_network_session_parameters *parameters = group_session->get_session_parameters();
        const s_game_hopper_picked_game_collection *picked_games = parameters->m_parameters.matchmaking_game_list.get();
        if (parameters->m_parameters.map_variant.set(&multiplayer_game_hopper_globals.map_variant) &&
            picked_games->games[current_map_game_index].map_id == multiplayer_game_hopper_globals.map_variant.map_id)
        {
            handler->m_flags.m_storage |= FLAG(_matchmaking_prepare_map_map_variant_ready_bit);
            result = true;
        }
    }
    return result;
}

// @address 0x402488 ?enter@c_life_cycle_state_handler_matchmaking_prepare_map@@UAAXPAVc_life_cycle_state_handler@@JPAX@Z
void c_life_cycle_state_handler_matchmaking_prepare_map::enter(c_life_cycle_state_handler *previous, long entry_data_size, void *entry_data)
{
    c_life_cycle_state_handler::enter(previous, 0, 0);
    m_flags.m_storage = 0;
    m_prepare_map_start_time = prepare_map_network_time_get();
    m_countdown_start_time = prepare_map_network_time_get();
    m_loading_start_time = prepare_map_network_time_get();
    c_life_cycle_state_manager *owner = m_manager;
    c_network_session *group = (c_network_session *)owner->m_group_session;
    if (group->is_host())
    {
        m_flags.set(_matchmaking_prepare_map_initiated_as_host_bit, true);
        m_flags.set(_matchmaking_prepare_map_request_next_game_and_map_bit, true);
    }
    ::network_group_session_set_disable_host_election(_network_session_closed_matchmaking);
    if (g_network_join_data.join_queue_mode != _network_join_queue_closed_while_in_match)
        network_join_flush_join_queue();
    g_network_join_data.join_queue_mode = _network_join_queue_closed_while_in_match;
}


// @address 0x403208 ?update_game_and_map_download@c_life_cycle_state_handler_matchmaking_prepare_map@@AAAXPAUs_replicated_life_cycle_matchmaking_progress_configuring_match@@@Z
void c_life_cycle_state_handler_matchmaking_prepare_map::update_game_and_map_download(s_replicated_life_cycle_matchmaking_progress_configuring_match *progress)
{
    bool failed = false;
    bool complete = false;

    if (!flag_mask(_matchmaking_prepare_map_game_variant_ready_bit))
    {
        if (!life_cycle_state_handler_matchmaking_prepare_map_update_game_variant_download(this))
            failed = true;
    }
    if (!flag_mask(_matchmaking_prepare_map_map_variant_ready_bit))
    {
        if (!life_cycle_state_handler_matchmaking_prepare_map_update_map_variant_download((c_life_cycle_state_handler_matchmaking_prepare_map *)this, progress->current_game_map_index))
            failed = true;
    }

    if (!failed && flag_mask(_matchmaking_prepare_map_game_variant_ready_bit) &&
        flag_mask(_matchmaking_prepare_map_map_variant_ready_bit))
    {
        c_network_session *group_session = (c_network_session *)m_manager->m_group_session;
        c_network_session_parameters *parameters = group_session->get_session_parameters();
        const s_game_hopper_picked_game_collection *picked_games = parameters->m_parameters.matchmaking_game_list.get();
        s_network_session_parameter_map settings;
        memset(&settings, 0, sizeof(settings));
        settings.campaign_id = _campaign_id_none;
        settings.map_id = (e_map_id)picked_games->games[progress->current_game_map_index].map_id;
        levels_get_path(NONE, settings.map_id, settings.scenario_path, sizeof(settings.scenario_path));
        if (settings.scenario_path[0] == 0)
            failed = true;
        else if (!parameters->m_parameters.map.set(&settings))
            failed = true;
        else
            complete = true;
    }

    if (failed)
    {
        long next_game_index = progress->current_game_map_index + 1;
        if (next_game_index >= 4)
        {
            PORT_NOTE_DISBAND("prepare map") disband_group_session();
        }
        else
        {
            progress->current_game_map_index = next_game_index;
            flag_set(_matchmaking_prepare_map_request_next_game_and_map_bit, true);
        }
        flag_set(_matchmaking_prepare_map_downloading_files_bit, false);
    }
    else if (complete)
    {
        m_loading_start_time = prepare_map_network_time_get();
        flag_set(_matchmaking_prepare_map_downloading_files_bit, false);
    }
}

static __forceinline void prepare_map_start_loading_countdown(
    s_replicated_life_cycle_matchmaking_progress_configuring_match *progress, c_network_session_membership *membership,
    const s_network_session_matchmaking_hopper *hopper_map, long state)
{
    if (state == _matchmaking_configuring_match_loading)
    {
        if (hopper_map->veto_allowed)
        {
            if (progress->current_game_map_index >= 3)
                progress->state = _matchmaking_configuring_match_countdown;
            else
            {
                progress->state = _matchmaking_configuring_match_veto;
                progress->current_veto_count = 0;
                progress->max_veto_count = membership->get_player_count();
            }
        }
        else
            progress->state = _matchmaking_configuring_match_countdown;
    }
    else
        progress->state = _matchmaking_configuring_match_vetoed_countdown;
}

// @address 0x402678 ?update_loading@c_life_cycle_state_handler_matchmaking_prepare_map@@AAAXPAUs_replicated_life_cycle_matchmaking_progress_configuring_match@@@Z
// match: 0x402678: pointer __restrict qualifier prevents alias reload
void c_life_cycle_state_handler_matchmaking_prepare_map::update_loading(s_replicated_life_cycle_matchmaking_progress_configuring_match * __restrict progress)
{
    c_life_cycle_state_manager *manager = m_manager;
    c_network_session *group = (c_network_session *)manager->m_group_session;
    c_network_session_parameters *parameters = group->get_session_parameters();
    bool parameters_available = parameters->m_parameters.map.get_allowed() &&
        parameters->m_parameters.game_variant.get_allowed() && parameters->m_parameters.map_variant.get_allowed();
    if (group->is_host())
    {
        if (!parameters_available)
        {
            long next_game = progress->current_game_map_index + 1;
            if (next_game >= 4)
                PORT_NOTE_DISBAND("prepare map") disband_group_session();
            else
            {
                progress->current_game_map_index = next_game;
                flag_set(_matchmaking_prepare_map_request_next_game_and_map_bit, true);
            }
        }
        else if (!parameters->parameters_transmitted_to_peers(FLAG(_network_session_parameter_map)))
            progress->map_load_progress_percentage = 0;
        else
        {
            const s_network_session_parameter_map *lobby = parameters->m_parameters.map.get();
            c_network_session_membership *membership = group->get_session_membership_for_update();
            bool loaded = true;
            long percent = 100;
            unsigned long failed_peers = 0;
            for (long peer_index = membership->get_first_peer(); peer_index != NONE;
                 peer_index = membership->get_next_peer(peer_index))
            {
                const s_network_session_peer *peer = membership->get_peer(peer_index);
                if (peer->properties.peer_map_id != lobby->map_id)
                {
                    percent = 0;
                    loaded = false;
                    break;
                }
                switch (peer->properties.peer_map_status)
                {
                case _network_session_map_status_none:
                    percent = 0;
                    loaded = false;
                    break;
                case _network_session_map_status_failed:
                    failed_peers |= 1 << peer_index;
                    break;
                case _network_session_map_status_precaching:
                    if (percent > peer->properties.peer_map_progress_percentage)
                        percent = peer->properties.peer_map_progress_percentage;
                    loaded = false;
                    break;
                }
            }
            if (failed_peers)
            {
                if (!progress->encountered_load_failure)
                {
                    long next_game = progress->current_game_map_index + 1;
                    if (next_game >= 4)
                        PORT_NOTE_DISBAND("prepare map") disband_group_session();
                    else
                    {
                        progress->current_game_map_index = next_game;
                        flag_set(_matchmaking_prepare_map_request_next_game_and_map_bit, true);
                    }
                    progress->encountered_load_failure = true;
                    manager->m_primary_map_load_failure = true;
                }
                else
                {
                    manager->m_secondary_map_load_failure = true;
                    if (failed_peers & (1 << membership->local_peer_index()))
                    {
                        group->host_boot_machine(membership->local_peer_index(), _network_session_boot_failed_to_load_map);
                        PORT_NOTE_DISBAND("prepare map") disband_group_session();
                    }
                    else
                    {
                        for (long peer_index = membership->get_first_peer(); peer_index != NONE;
                             peer_index = membership->get_next_peer(peer_index))
                        {
                            if (failed_peers & (1 << peer_index))
                                group->host_boot_machine(peer_index, _network_session_boot_failed_to_load_map);
                        }
                    }
                }
            }
            else
            {
                const s_network_session_matchmaking_hopper *hopper_map = parameters->m_parameters.matchmaking_hopper.get();
                progress->map_load_progress_percentage = percent;
                if (loaded)
                {
                    long elapsed = prepare_map_network_time_since(m_loading_start_time) / 1000;
                    if (!parameters->parameters_transmitted_to_peers(FLAG(_network_session_parameter_game_variant) | FLAG(_network_session_parameter_map_variant)))
                        progress->map_load_progress_percentage = 99;
                    else if (elapsed > g_network_configuration.prepare_map_minimum_load_time_seconds)
                    {
                        unsigned long now = prepare_map_network_time_get();
                        long state = progress->state;
                        m_countdown_start_time = now;
                        prepare_map_start_loading_countdown(progress, membership, hopper_map, state);
                    }
                }
            }
        }
    }
}


static __forceinline void prepare_map_close_download_session(c_network_session *group)
{
    group->get_session_membership_for_update()->set_slot_counts(0, 0, false);
    group->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_disbanding);
}

// @address 0x402dc0 request_next_game_and_map
extern "C" void request_next_game_and_map(c_life_cycle_state_handler_matchmaking_prepare_map *handler, long collection_index)
{
    c_network_session_parameters *parameters = ((c_network_session *)handler->get_manager()->m_group_session)->get_session_parameters();
    const s_network_session_matchmaking_hopper *hopper_map = parameters->m_parameters.matchmaking_hopper.get();
    const s_game_hopper_picked_game_collection *picked_games = parameters->m_parameters.matchmaking_game_list.get();
    if (collection_index >= 0 && (unsigned long)collection_index < 4)
    {
        const s_game_hopper_picked_game *game = &picked_games->games[collection_index];
        c_url_string game_url;
        online_url_make_matchmaking_game_variant(&game_url, hopper_map->hopper_identifier, game->game_variant_name);
        multiplayer_game_hopper_globals.game_variant_downloader.set_url(&game_url);
        multiplayer_game_hopper_globals.game_variant_downloader.set_hash(&game->game_variant_hash);
        multiplayer_game_hopper_globals.game_variant_downloader.update();
        multiplayer_game_hopper_globals.game_variant_failed = false;
        multiplayer_game_hopper_globals.game_variant_valid = false;

        c_url_string map_url;
        online_url_make_matchmaking_map_variant(&map_url, hopper_map->hopper_identifier, game->map_variant_name);
        multiplayer_game_hopper_globals.map_variant_downloader.set_url(&map_url);
        multiplayer_game_hopper_globals.map_variant_downloader.set_hash(&game->map_variant_hash);
        multiplayer_game_hopper_globals.map_variant_downloader.update();
        multiplayer_game_hopper_globals.map_variant_failed = false;
        multiplayer_game_hopper_globals.map_variant_valid = false;
        handler->flag_set(_matchmaking_prepare_map_game_variant_ready_bit, false);
        handler->flag_set(_matchmaking_prepare_map_map_variant_ready_bit, false);
        handler->flag_set(_matchmaking_prepare_map_request_next_game_and_map_bit, false);
        handler->flag_set(_matchmaking_prepare_map_downloading_files_bit, true);
    }
    else
    {
        prepare_map_close_download_session(((c_network_session *)handler->get_manager()->m_group_session));
    }
}

static __forceinline void prepare_map_get_state_from_progress(
    c_life_cycle_state_handler_matchmaking_prepare_map *handler, s_replicated_life_cycle_matchmaking_progress_configuring_match *progress_out)
{
    c_network_session *group = (c_network_session *)handler->get_manager()->m_group_session;
    c_network_session_parameters *parameters = group->get_session_parameters();
    if (parameters->m_parameters.matchmaking_progress.get_allowed())
    {
        const s_replicated_life_cycle_matchmaking_progress *status = parameters->m_parameters.matchmaking_progress.get();
        if (status->progress_type == _life_cycle_matchmaking_progress_configuring_match)
            *progress_out = status->configuring_match;
    }
}

static __forceinline void prepare_map_update_progress(c_life_cycle_state_handler_matchmaking_prepare_map *handler,
    const s_replicated_life_cycle_matchmaking_progress_configuring_match *progress_in)
{
    s_replicated_life_cycle_matchmaking_progress status;
    memset(&status, 0, sizeof(status));
    status.progress_type = _life_cycle_matchmaking_progress_configuring_match;
    status.configuring_match = *progress_in;
    c_network_session *group = (c_network_session *)handler->get_manager()->m_group_session;
    group->get_session_parameters()->m_parameters.matchmaking_progress.set(&status);
}

static __forceinline bool prepare_map_flag_test(unsigned char flags, long bit)
{
    bool result = (bool)((flags >> bit) & 1);
    return result;
}

// @address 0x402110 ?update@c_life_cycle_state_handler_matchmaking_prepare_map@@UAAXXZ
void c_life_cycle_state_handler_matchmaking_prepare_map::update()
{
    s_replicated_life_cycle_matchmaking_progress_configuring_match progress = {};
    c_life_cycle_state_manager *manager = m_manager;
    c_network_session *group = (c_network_session *)manager->m_group_session;
    prepare_map_get_state_from_progress(this, &progress);
    if (group->is_host())
    {
        // match: 0x402110: pointer __restrict qualifier prevents alias reload
        t_flags *__restrict flags = &m_flags;
        if (!prepare_map_flag_test(flags->m_storage, _matchmaking_prepare_map_downloading_files_bit) &&
            !prepare_map_flag_test(flags->m_storage, _matchmaking_prepare_map_request_next_game_and_map_bit) &&
            group->is_host() && group->get_session_membership()->all_peers_established())
        {
            if (!prepare_map_flag_test(flags->m_storage, _matchmaking_prepare_map_initiated_as_host_bit))
            {
                m_flags.set(_matchmaking_prepare_map_initiated_as_host_bit, true);
                m_countdown_start_time = prepare_map_network_time_get();
            }
            switch (progress.state)
            {
            case _matchmaking_configuring_match_loading:
            case _matchmaking_configuring_match_vetoed_loading:
                update_loading(&progress);
                break;
            case _matchmaking_configuring_match_veto:
                update_veto(&progress);
                break;
            case _matchmaking_configuring_match_countdown:
            case _matchmaking_configuring_match_veto_failed_countdown:
            case _matchmaking_configuring_match_vetoed_countdown:
                update_countdown(&progress);
                break;
            default:
                // match: 0x402110: unreachable hint omits dead branch check
                __assume(0);
            }
        }
        if (flag_test(_matchmaking_prepare_map_request_next_game_and_map_bit))
            request_next_game_and_map(this, progress.current_game_map_index);
        if (flag_test(_matchmaking_prepare_map_downloading_files_bit))
            update_game_and_map_download(&progress);
        prepare_map_update_progress(this, &progress);
    }
}
