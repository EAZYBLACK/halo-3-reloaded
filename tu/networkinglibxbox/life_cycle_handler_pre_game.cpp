// networkinglibxbox/life_cycle_handler_pre_game.obj: from the records 0x3df030 0x3df160 0x3df3e8 0x3df4f8 0x3df5b8 0x3df6b0 0x3dfa48 0x3e0b70 0x4113f0 0x3e0068
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/logic/life_cycle/life_cycle_state_transition_types.h"
#include "saved_games/game_state_xenon_types.h"
#include "networking/logic/network_leaderboard_globals_types.h"
#include "networking/logic/network_session_interface_globals.h"
#include "networking/session/network_session_interface_types.h"
#include "shell/shell.h"
#include "main/levels_globals.h"
#include "networking/logic/network_join_types.h"
#include "game/game_variant.h"
#include "networking/session/network_game_countdown_delayed_reason_types.h"
#include "game/player_types.h"
#include "game/game_types.h"
#include "cseries/cseries.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "game/multiplayer_game_hopper.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "networking/logic/network_join.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_parameters.h"
#include "saved_games/saved_film.h"
#include "networking/logic/life_cycle/life_cycle_handler_pre_game.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
#include "networking/session/network_session_types.h"
#include "interface/user_interface_error_manager.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/session/network_observer.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/life_cycle_handler_pre_game_services.h"
#include "networking/session/network_session_parameter_game_types.h"
#include "saved_games/saved_film_description.h"
#include "networking/session/session_game_start_error_types.h"
#include "game/hopper_configuration.h"
#include "networking/network_time_types.h"
#include "networking/network_time_access.h"
#include "cseries/crt_xdk.h"
#include "networking/session/network_session_parameter_specializations.h"
#include "game/multiplayer_game_hopper_playability.h"
#include "networking/session/network_session_parameters_generic_set.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/logic/life_cycle/life_cycle_session.h"
#include "tag_files/string_ids.h"
#include "game/game_engine_base_variant.h"
#include "saved_games/saved_film_category_types.h"
#include "networking/session/network_game_start_mode_types.h"
#include "interface/gui_game_mode_types.h"
// @address 0x4abc00 ?clear_error@c_gui_error_manager@@QAAXJW4e_controller_index@@PB_W@Z

enum e_network_game_start_mode;
class c_network_session;

// The most players one peer (one console's split screen) may bring to a campaign or a campaign film. The Xbox 360 game
// allows 2 and refuses more with error 18 (_session_game_start_error_too_many_local_players_for_coop). Co-op itself
// takes 4 players (g_network_configuration.maximum_players_in_coop, maximum_multiplayer_split_screen), and the rest of the game
// (campaign player slots 0-3, player views, HUD layouts, directors) takes 4 local users as multiplayer split screen
// does. The PC port lifts the cap to 4 with HALO3_COOP_4P=1 (port_coop_4p_enabled, port/sdk/xam/xam.c); unset, it is 2.
#if !defined(_XBOX) || defined(__clang__)
extern "C" int port_coop_4p_enabled(void);
#define LIFE_CYCLE_PRE_GAME_MAXIMUM_CAMPAIGN_LOCAL_PLAYERS (port_coop_4p_enabled() ? 4 : 2)
#else
#define LIFE_CYCLE_PRE_GAME_MAXIMUM_CAMPAIGN_LOCAL_PLAYERS 2
#endif


union s_pre_game_out_of_sync_storage {
    s_network_session_parameter_synchronous_out_of_sync parameter;
    unsigned short word;
};

// host_update_countdown callees


static __forceinline bool life_cycle_handler_pre_game_level_hidden(const s_level_datum *level)
{
    return ((level->flags >> _level_visible_in_ui) & 1) != 0;
}

// @address 0x3f98c8 ?clean_disallowed_parameters@c_life_cycle_state_handler_pre_game@@AAAXXZ
void c_life_cycle_state_handler_pre_game::clean_disallowed_parameters()
{
    c_network_session *state = get_manager()->get_active_squad_session();
    c_network_session_parameters::s_network_session_parameters_internal *parameters = &state->get_session_parameters()->m_parameters;
    if (!parameters->ui_game_mode.get_allowed())
        return;
    const e_gui_game_mode *allowed_data = 0;
    c_generic_network_session_parameter<e_gui_game_mode> *allowed_slot = (c_generic_network_session_parameter<e_gui_game_mode>
        *)&parameters->ui_game_mode;
    if (allowed_slot->m_flags & FLAG(_network_session_parameter_valid_bit))
        allowed_data = &allowed_slot->m_data;
    if (*allowed_data != 0)
        return;
    if ((parameters->map.m_flags & FLAG(_network_session_parameter_valid_bit)) == 0)
        return;
    if (parameters->map.change_request_allowed() == 0)
        return;
    s_network_session_parameter_map *request_data = 0;
    c_generic_network_session_parameter<s_network_session_parameter_map> *request_slot = &parameters->map;
    if (request_slot->m_flags & FLAG(_network_session_parameter_valid_bit))
        request_data = &request_slot->m_data;
    long map_id = request_data->map_id;
    s_level_datum level;
    if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &level) == 0)
        return;
    if (life_cycle_handler_pre_game_level_hidden(&level))
        return;
    s_network_session_parameter_map request;
    memset(&request, 0, sizeof(request));
    request.campaign_id = _campaign_id_default;
    request.map_id = _map_id_first;
    levels_get_path(_campaign_id_default, _map_id_first, request.scenario_path, sizeof(request.scenario_path));
    ((c_generic_network_session_parameter<s_network_session_parameter_map> *)&parameters->map)->request_change(&request);
}

class c_life_cycle_state_manager;
class c_network_session;
extern "C" {
// @address 0x8e64d8 network_time_globals
}
static __forceinline c_network_session_parameters::s_network_session_parameters_internal
    *life_cycle_handler_pre_game_get_session_parameters(c_network_session *session)
{
    return &session->get_session_parameters()->m_parameters;
}
static __forceinline long life_cycle_handler_pre_game_countdown_timer_get_valid_value(const c_network_session_parameter_countdown_timer *slot)
{
    long result = -1;
    if (slot->get_allowed() && slot->m_data.countdown_timer_running)
        result = slot->m_data.countdown_timer;
    return result;
}

static __forceinline e_network_session_mode life_cycle_handler_pre_game_session_mode_get_value(const
    c_network_session_parameter_session_mode *mode_parameter)
{
    e_network_session_mode mode = _network_session_mode_none;
    if (mode_parameter->get_allowed())
        mode = mode_parameter->m_data.session_mode;
    return mode;
}

static __forceinline e_network_session_mode life_cycle_handler_pre_game_squad_session_mode(const c_network_session *squad_session)
{
    return life_cycle_handler_pre_game_session_mode_get_value((const c_network_session_parameter_session_mode
        *)&squad_session->get_session_parameters()->m_parameters.session_mode);
}

// @address 0x3f7d88 ?update@c_life_cycle_state_handler_pre_game@@UAAXXZ
void c_life_cycle_state_handler_pre_game::update()
{
    c_network_session *squad_session = get_manager()->get_active_squad_session();
    if (((long)::network_squad_session_get_start_mode()) == _network_game_start_mode_matchmaking)
    {
        if (squad_session->is_host())
            matchmaking_host_update();
        matchmaking_update_required_files_for_hopper();
    }
    if (squad_session->is_leader())
        clean_disallowed_parameters();
    if (squad_session->is_host())
        squad_game_start_status_update();
    if (squad_session->get_session_parameters()->m_parameters.session_mode.get() == _network_session_mode_idle)
    {
        if (squad_session->is_leader())
            leader_update_countdown();
        if (squad_session->is_host())
            host_update_countdown();
    }
}

// @address 0x3f8250 ?exit@c_life_cycle_state_handler_pre_game@@UAAXPAVc_life_cycle_state_handler@@@Z
void c_life_cycle_state_handler_pre_game::exit(c_life_cycle_state_handler *handler)
{
    c_network_session *state = get_manager()->get_active_squad_session();
    state->m_enable_speculative_host_migration = false;
    if (((const c_network_session *)(state))->is_host()) {
        s_network_session_parameter_game_start_status request;
        memset(&request, 0, sizeof(request));
        request.game_start_status = _session_game_start_status_not_pregame;
        state->get_session_parameters()->m_parameters.game_start_status.set(&request);
    }
    ::network_squad_session_request_campaign_quit(_campaign_quit_reason_none, -1);
    g_gui_error_manager.clear_error(_string_id_gui_alert__player_quit_from_campaign_error, k_any_controller, 0);
    g_gui_error_manager.clear_error(_string_id_gui_alert__player_dropped_from_campaign_error, k_any_controller, 0);
}

struct s_network_leaderboard_globals;
struct s_networking_join_data;

static __forceinline void life_cycle_handler_pre_game_network_leaderboard_refresh(c_network_session *session)
{
    if (session->m_local_state != _network_session_state_none && session->m_session_type == _network_session_type_group) {
        session->m_disconnection_policy = _network_session_disconnection_allow;
        session->disconnect();
    }
}

static __forceinline void life_cycle_handler_pre_game_cache_file_map_clear_all_failures()
{
    network_leaderboard_globals.refresh_requested = 1;
    memset(cache_file_table_of_contents.failed_maps, 0, sizeof(cache_file_table_of_contents.failed_maps));
}

static __forceinline void life_cycle_handler_pre_game_session_interface_clear_peer_status_flags()
{
    ((s_network_session_interface_peer_properties *)&session_interface_globals)->flags = 0;
}

static __forceinline void life_cycle_handler_pre_game_set_join_queue_mode(e_network_join_queue_mode mode)
{
    e_network_join_queue_mode *join_queue_mode = &g_network_join_data.join_queue_mode;
    if (*join_queue_mode != mode)
        network_join_flush_join_queue();
    *join_queue_mode = mode;
}

// @address 0x3f8140 ?enter@c_life_cycle_state_handler_pre_game@@UAAXPAVc_life_cycle_state_handler@@JPAX@Z
void c_life_cycle_state_handler_pre_game::enter(c_life_cycle_state_handler *from_handler, long entry_data_size, void *entry_data)
{
    unsigned short cleared_out_of_sync[2];
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    c_life_cycle_state_handler::enter(from_handler, 0, 0);
    m_last_countdown_timer = -1;
    m_last_countdown_timestamp = 0;
    m_game_start_timestamp = 0;
    c_network_session *target_session = manager->get_target_session();
    life_cycle_handler_pre_game_network_leaderboard_refresh(target_session);
    life_cycle_handler_pre_game_cache_file_map_clear_all_failures();
    life_cycle_handler_pre_game_session_interface_clear_peer_status_flags();
    squad_session->m_enable_speculative_host_migration = true;
    if (squad_session->is_host()) {
        memset(cleared_out_of_sync, 0, sizeof(unsigned short));
        squad_session->get_session_parameters()->m_parameters.synchronous_out_of_sync.set((const
            s_network_session_parameter_synchronous_out_of_sync *)cleared_out_of_sync);
    }
    network_group_session_set_disable_host_election(_network_session_closed_not_closed);
    life_cycle_handler_pre_game_set_join_queue_mode(_network_join_open_to_join_squad);
}

static __forceinline s_networking_join_data *life_cycle_handler_pre_game_join_data() { return (s_networking_join_data *)(&g_network_join_data); }
// @address 0x3f8310 ?leader_update_countdown@c_life_cycle_state_handler_pre_game@@AAAXXZ
void c_life_cycle_state_handler_pre_game::leader_update_countdown()
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    c_network_session_parameters::s_network_session_parameters_internal *parameters =
        life_cycle_handler_pre_game_get_session_parameters(squad_session);
    long countdown = life_cycle_handler_pre_game_countdown_timer_get_valid_value((c_network_session_parameter_countdown_timer
        *)&parameters->countdown_timer);
    if (countdown != m_last_countdown_timer) {
        m_last_countdown_timestamp = network_time_get();
        m_last_countdown_timer = countdown;
    }
    if (countdown >= 0) {
        unsigned long last_update = m_last_countdown_timestamp;
        if (network_time_since_inline(last_update) >= 1000 && countdown > 0) {
            unsigned long now = network_time_get();
            long next = countdown - 1;
            m_last_countdown_timestamp = now;
            m_last_countdown_timer = next;
            ((c_network_session_parameter_countdown_timer *)&parameters->countdown_timer)->request_change(true, next,
                _network_game_countdown_delayed_reason_none,
                0);
        }
    }
}

// @address 0x3f8408 ?host_update_countdown@c_life_cycle_state_handler_pre_game@@AAAXXZ
void c_life_cycle_state_handler_pre_game::host_update_countdown()
{
    long countdown_value = -1;
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    c_network_session_parameters::s_network_session_parameters_internal *parameters =
        life_cycle_handler_pre_game_get_session_parameters(squad_session);
    c_network_session_parameter_countdown_timer *countdown = (c_network_session_parameter_countdown_timer *)&parameters->countdown_timer;
    bool proceed = false;
    c_network_session_membership *membership = squad_session->get_session_membership_for_update();
    long valid_value = life_cycle_handler_pre_game_countdown_timer_get_valid_value(countdown);
    countdown_value = valid_value;
    if (valid_value != -1) {
        if (!parameters->game_start_status.get_allowed()) proceed = true;
        else {
            const s_network_session_parameter_game_start_status *slot_values = parameters->game_start_status.get();
            if (slot_values->game_start_error != _session_game_start_error_none || slot_values->game_start_status == _session_game_start_status_error) proceed = true;
        }
    }
    if (!proceed && countdown_value != -1) {
        if (!parameters->start_mode.get_allowed()) proceed = true;
        else if (*parameters->start_mode.get() == 0) proceed = true;
    }
    if (!proceed && countdown_value == 0)
    {
        const e_network_game_start_mode *mode_ptr = parameters->start_mode.get();
        switch (*mode_ptr) {
        case _network_game_start_mode_custom_game: {
            bool map_ready = false;
            long map_ids[2];
            map_ids[0] = -1;
            map_ids[1] = -1;
            if (membership->m_shared_network_membership.update_number != -1 && membership->m_shared_network_membership.host_peer_index != -1)
                map_ready = (membership->m_local_peer_index == membership->m_shared_network_membership.host_peer_index);
            if (map_ready && membership->m_shared_network_membership.player_count == 1) {
                if (network_life_cycle_session_get_map((e_campaign_id *)&map_ids[0], (e_map_id *)&map_ids[1]) &&
                    map_ids[0] != -1 &&
                    !membership->is_player_valid(0)) {
                    unsigned long *valid_mask = membership->m_shared_network_membership.player_valid_flags.get_writeable_bits_direct();
                    long player_index = (membership)->get_first_player();
                    s_network_session_player *first_player = &membership->m_shared_network_membership.players[0];
                    memcpy(first_player, &membership->m_shared_network_membership.players[player_index], sizeof(*first_player));
                    memset(&membership->m_shared_network_membership.players[player_index], 0, sizeof(s_network_session_player));
                    long mask_index = player_index >> 5;
                    valid_mask[mask_index] = valid_mask[mask_index] & ~(1u << (player_index & 0x1f));
                    *valid_mask = *valid_mask | 1;
                    membership->m_shared_network_membership.peers[first_player->peer_index].user_player_indices[first_player->peer_user_index] = 0;
                }
            }
            squad_session->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_setup);
            break;
        }
        default: {
                const s_saved_film_description *film = (const s_saved_film_description *)parameters->saved_film.get();
                if (!saved_film_manager_film_valid(film->controller_index, film->film_path)) {
                    s_saved_film_description film_desc;
                    memset(&film_desc, 0, sizeof(film_desc));
                    film_desc.category = _saved_film_category_invalid;
                    film_desc.difficulty = _campaign_difficulty_level_normal;
                    film_desc.controller_index = -1;
                    network_squad_session_set_film(&film_desc);
                    proceed = true;
                    break;
                }
                if (life_cycle_handler_pre_game_join_data()->join_queue_mode != _network_join_closed_to_all_joins)
                    network_join_flush_join_queue();
                life_cycle_handler_pre_game_join_data()->join_queue_mode = _network_join_closed_to_all_joins;
                squad_session->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_setup);
                break;
        }
        case _network_game_start_mode_matchmaking: {
            ((c_network_session_parameter_countdown_timer *)countdown)->set(false, 0, _network_game_countdown_delayed_reason_none, NULL);
            if (squad_session->m_session_class != _network_session_class_xbox_live)
                break;
            unsigned short hopper_id = 0xffff;
            if (parameters->matchmaking_hopper.get_allowed()) {
                const unsigned short *hopper = &parameters->matchmaking_hopper.get()->hopper_identifier;
                hopper_id = *hopper;
            }
            if (multiplayer_game_is_playable(hopper_id, true, true, membership, NULL) != _session_game_start_error_none)
                break;
            squad_session->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_start);
            break;
        }
        }
    }
    if (proceed)
        ((c_network_session_parameter_countdown_timer *)countdown)->request_change(false, 0, _network_game_countdown_delayed_reason_none, NULL);
}

// @address 0x427ef8 ?set@c_network_session_parameter_game_start_status@@QAA_NPBUs_network_session_parameter_game_start_status@@@Z
// match: 0x427ef8: __restrict lets the m_flags load (lwz 0x28) schedule before the 12-byte m_data copy instead of reloading after it
bool c_network_session_parameter_game_start_status::set(const s_network_session_parameter_game_start_status *__restrict game_status)
{
    bool result = false;
    if (set_allowed()) {
        if (memcmp(game_status, &m_data, sizeof(m_data)) != 0 || !get_allowed()) {
            m_data = *game_status;
            set_update_required();
        }
        result = true;
    }
    return result;
}

// @address 0x3f7eb8 ?update_for_state_transition@c_life_cycle_state_handler_pre_game@@UAA?AW4e_life_cycle_state_transition_type@@XZ
e_life_cycle_state_transition_type c_life_cycle_state_handler_pre_game::update_for_state_transition()
{
    e_life_cycle_state_transition_type transition = _life_cycle_state_transition_unhandled;
    e_network_session_mode session_mode;
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    session_mode = life_cycle_handler_pre_game_squad_session_mode(squad_session);
    switch (session_mode)
    {
    case _network_session_mode_end_game:
        manager->request_state_change(_life_cycle_state_end_game_write_stats, 0, NULL);
        transition = _life_cycle_state_transition_change_requested;
        break;
    case _network_session_mode_setup:
    case _network_session_mode_in_game:
    {
        const c_network_session_parameters::s_network_session_parameters_internal *parameters =
            &squad_session->get_session_parameters()->m_parameters;
        if (parameters->map.get_allowed())
        {
        const s_network_session_parameter_map *lobby = parameters->map.get();
        bool disconnect = false;
        if (lobby->map_id == NONE)
        {
            disconnect = true;
        }
        else if (!lobby->scenario_path[0])
        {
            disconnect = true;
        }
        else
        {
            bool joining = false;
            bool failed = false;
            const s_network_session_peer *local_peer = squad_session->get_session_membership()->get_local_peer();
            if (local_peer->properties.peer_map_id == lobby->map_id)
            {
                switch (local_peer->properties.peer_map_status)
                {
                case _network_session_map_status_none:
                case _network_session_map_status_precaching:
                    break;
                case _network_session_map_status_precached:
                case _network_session_map_status_loaded:
                    joining = true;
                    break;
                default:
                    failed = true;
                    break;
                }
            }
            if (joining && render_is_loading_complete(1))
            {
                transition = _life_cycle_state_transition_change_requested;
                manager->request_state_change(_life_cycle_state_start_game, 0, NULL);
            }
            else if (failed)
            {
                disconnect = true;
            }
            else
            {
                transition = _life_cycle_state_transition_unchanged;
            }
        }
        if (disconnect)
            squad_session->initiate_leave_protocol(false);
        }
        else
        {
            transition = _life_cycle_state_transition_unchanged;
        }
        break;
    }
    case _network_session_mode_idle:
        transition = _life_cycle_state_transition_unchanged;
        break;
    case _network_session_mode_matchmaking_start:
    case _network_session_mode_matchmaking_searching:
    case _network_session_mode_matchmaking_slave:
        manager->request_state_change(_life_cycle_state_matchmaking_start, sizeof(k_default_matchmaking_start_data),
            k_default_matchmaking_start_data);
        transition = _life_cycle_state_transition_change_requested;
        break;
    }
    return transition;
}

static __forceinline const short *life_cycle_handler_pre_game_requested_hopper_get(const c_generic_network_session_parameter<short> *parameter)
{
    const short *result = NULL;
    if (parameter->get_allowed())
        result = parameter->get();
    return result;
}

static __forceinline unsigned short life_cycle_handler_pre_game_get_current_hopper_identifier()
{
    unsigned short result = 0xFFFF;
    if (multiplayer_game_hopper_globals.current_hopper_configuration != NULL)
        result = multiplayer_game_hopper_globals.current_hopper_configuration->get_hopper_identifier();
    return result;
}

static __forceinline const c_hopper_configuration *life_cycle_handler_pre_game_get_current_hopper_configuration()
{
    return multiplayer_game_hopper_globals.current_hopper_configuration;
}

static __forceinline bool life_cycle_handler_pre_game_all_player_experience_ratings_are_set(const c_network_session_membership *membership)
{
    bool result = true;
    for (long player_index = (membership)->get_first_player(); player_index != NONE;
        player_index = (membership)->get_next_player(player_index))
    {
        if (!membership->m_shared_network_membership.players[player_index].player_data.host.global_stats_valid)
        {
            result = false;
            break;
        }
    }
    return result;
}

static __forceinline const s_network_session_matchmaking_hopper_custom_category *life_cycle_handler_pre_game_get_category_from_index(long
    category_index)
{
    const s_network_session_matchmaking_hopper_custom_category *result = NULL;
    if (category_index < multiplayer_game_hopper_globals.configuration_table.hopper_category_count)
        result = (const s_network_session_matchmaking_hopper_custom_category *)&multiplayer_game_hopper_globals.configuration_table.hopper_category[category_index];
    return result;
}

static __forceinline unsigned short life_cycle_handler_pre_game_get_hopper_identifier(long hopper_index)
{
    unsigned short result = 0xFFFF;
    if (hopper_index < multiplayer_game_hopper_globals.configuration_table.hopper_configuration_count)
    {
        result = multiplayer_game_hopper_globals.configuration_table.hopper_configurations[hopper_index].get_hopper_identifier();
        if (result == 0xFFFF)
            result = 0xFFFF;
    }
    return result;
}

template <typename t_type>
static __forceinline const t_type &life_cycle_handler_pre_game_min(const t_type &left, const t_type &right)
{
    return (right < left) ? right : left;
}

// @address 0x3f87a0 ?matchmaking_host_update@c_life_cycle_state_handler_pre_game@@AAAXXZ
void c_life_cycle_state_handler_pre_game::matchmaking_host_update()
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    const c_network_session_membership *membership = squad_session->get_session_membership();
    c_network_session_parameters::s_network_session_parameters_internal *parameters = &squad_session->get_session_parameters()->m_parameters;
    const s_network_session_matchmaking_hopper *session_hopper = NULL;
    const s_network_session_matchmaking_hopper_list *session_hopper_list = NULL;
    unsigned short requested_hopper_identifier = 0xFFFF;

    if (parameters->matchmaking_hopper.get_allowed())
        session_hopper = parameters->matchmaking_hopper.get();
    if (parameters->matchmaking_hopper_list.get_allowed())
        session_hopper_list = parameters->matchmaking_hopper_list.get();
    if (parameters->matchmaking_requested_hopper.get_allowed())
        requested_hopper_identifier = (unsigned short)*life_cycle_handler_pre_game_requested_hopper_get(&parameters->matchmaking_requested_hopper);

    unsigned short current_hopper_identifier = life_cycle_handler_pre_game_get_current_hopper_identifier();
    long load_status = multiplayer_game_hopper_catalog_load_status();

    if ((current_hopper_identifier == 0xFFFF || (requested_hopper_identifier != 0xFFFF
        && requested_hopper_identifier != current_hopper_identifier)) &&
        load_status == _network_files_load_complete)
    {
        short none_hopper = NONE;
        parameters->matchmaking_requested_hopper.set(&none_hopper);
        multiplayer_game_hopper_set_active_hopper_and_request_game_set(requested_hopper_identifier, true, membership);
        requested_hopper_identifier = life_cycle_handler_pre_game_get_current_hopper_identifier();
    }

    if (session_hopper == NULL || session_hopper->hopper_identifier != requested_hopper_identifier)
    {
        const c_hopper_configuration *hopper = life_cycle_handler_pre_game_get_current_hopper_configuration();
        s_network_session_matchmaking_hopper hopper_data;
        memset(&hopper_data, 0, sizeof(hopper_data));
        hopper_data.selection_time = (unsigned long)_time64(NULL);
        if (hopper != NULL)
        {
            hopper_data.hopper_identifier = hopper->get_hopper_identifier();
            hopper_data.xlast_index = (unsigned char)hopper->get_xlast_index();
            hopper_data.is_ranked = hopper->is_ranked();
            hopper_data.veto_allowed = hopper->is_veto_enabled();
            hopper_data.rematch_allowed = hopper->get_rematch_group_formation() != _rematch_group_disabled;
            hopper_data.rematch_countdown_timer = hopper->get_rematch_countdown_timer() + 1;
            hopper_data.team_game = hopper->is_team_based();
            hopper_data.draw_probability = hopper->get_trueskill_draw_probability();
            hopper_data.beta = hopper->get_scaled_trueskill_beta_performance_variation();
            hopper_data.tau = hopper->get_scaled_trueskill_tau_dynamics_factor();
            hopper_data.experience_base_increment = hopper->get_experience_points_per_win();
            hopper_data.experience_penalty_decrement = hopper->get_experience_penalty_per_drop();
            hopper_data.require_hosts_on_multiple_teams = hopper->require_hosts_on_multiple_teams();
            hopper_data.maximum_party_size = hopper->get_maximum_party_size();
            hopper_data.repeated_opponents_to_consider_for_penalty = hopper->get_repeated_opponents_to_consider_for_penalty();
            hopper_data.repeated_opponents_experience_threshold = hopper->get_repeated_opponents_experience_threshold();
            hopper_data.repeated_opponents_skill_throttle_start = hopper->get_repeated_opponents_skill_throttle_start();
            hopper_data.repeated_opponents_skill_throttle_stop = hopper->get_repeated_opponents_skill_throttle_stop();
            hopper_data.pre_match_voice_configuration = hopper->m_universal.pre_match_voice_configuration;
            hopper_data.in_match_voice_configuration = hopper->m_universal.in_match_voice_configuration;
            hopper_data.post_match_voice_configuration = hopper->m_universal.post_match_voice_configuration;
            hopper_data.restrict_open_channel = hopper->m_universal.restrict_open_channel;
        }
        else
        {
            hopper_data.hopper_identifier = 0xFFFF;
            hopper_data.xlast_index = 0;
            hopper_data.is_ranked = false;
            hopper_data.veto_allowed = false;
            hopper_data.rematch_allowed = false;
            hopper_data.team_game = false;
            hopper_data.draw_probability = 0;
            hopper_data.beta = 0.0f;
            hopper_data.tau = 0.0f;
            hopper_data.experience_base_increment = 0;
            hopper_data.experience_penalty_decrement = 0;
            hopper_data.require_hosts_on_multiple_teams = false;
            hopper_data.maximum_party_size = 1;
            hopper_data.rematch_countdown_timer = 0;
            hopper_data.repeated_opponents_to_consider_for_penalty = 0;
            hopper_data.repeated_opponents_experience_threshold = 0;
            hopper_data.repeated_opponents_skill_throttle_start = 0;
            hopper_data.repeated_opponents_skill_throttle_stop = 0;
        }
        parameters->matchmaking_hopper.set(&hopper_data);
    }

    if (load_status == _network_files_load_complete)
    {
        if (!life_cycle_handler_pre_game_all_player_experience_ratings_are_set(membership))
            load_status = _network_file_load_in_progress;
    }

    if (session_hopper_list == NULL ||
        session_hopper_list->hopper_load_status != load_status ||
        session_hopper_list->session_membership_version != membership->m_shared_network_membership.update_number)
    {
        s_network_session_matchmaking_hopper_list hopper_list;
        memset(&hopper_list, 0, sizeof(hopper_list));
        hopper_list.hopper_load_status = load_status;
        hopper_list.session_membership_version = membership->m_shared_network_membership.update_number;
        if (load_status == _network_files_load_complete)
        {
            s_network_session_matchmaking_hopper_for_list *hopper_entry = hopper_list.hoppers;
            const c_network_session_membership *session_membership = squad_session->get_session_membership();
            s_network_session_matchmaking_hopper_custom_category *category_entry = hopper_list.hopper_categories;
            for (long category_index = 0; category_index < NUMBEROF(hopper_list.hopper_categories); category_index++)
            {
                const s_network_session_matchmaking_hopper_custom_category *category =
                    life_cycle_handler_pre_game_get_category_from_index(category_index);
                if (category == NULL)
                    break;
                category_entry->category_identifier = category->category_identifier;
                memcpy(category_entry->name, category->name,
                    life_cycle_handler_pre_game_min<unsigned int>(sizeof(category_entry->name), strlen(category->name) + 1));
                category_entry->category_image_index = category->category_image_index;
                category_entry++;
                hopper_list.custom_category_count++;
            }
            for (long hopper_index = 0; hopper_index < NUMBEROF(hopper_list.hoppers); hopper_index++)
            {
                unsigned short hopper_identifier = life_cycle_handler_pre_game_get_hopper_identifier(hopper_index);
                if (hopper_identifier == 0xFFFF)
                    break;
                const c_hopper_configuration *hopper_configuration = multiplayer_game_hoppers_get_hopper_configuration(hopper_identifier);
                long hopper_category = hopper_configuration->get_hopper_category();
                hopper_entry->hopper_identifier = hopper_identifier;
                hopper_entry->category_identifier = (short)hopper_category;
                hopper_entry->presence_hopper_identifier = hopper_configuration->get_rich_presence_context_id();
                hopper_entry->hopper_image_index = hopper_configuration->get_image_index();
                hopper_entry->is_hopper_visible = multiplayer_game_hopper_is_hopper_visible(hopper_identifier, session_membership);
                hopper_entry->is_hopper_playable = multiplayer_game_is_playable(hopper_identifier, true, true, session_membership, NULL) ==
                    _session_game_start_error_none;
                hopper_entry->is_hopper_ranked = hopper_configuration->is_ranked();
                hopper_entry->has_xp_penalty = hopper_configuration->get_experience_penalty_per_drop() > 0;
                memcpy(hopper_entry->name, hopper_configuration->get_name(),
                    ((strlen(hopper_configuration->get_name()) + 1) > 32) ? 32 : (strlen(hopper_configuration->get_name()) + 1));
                if (hopper_entry->is_hopper_visible)
                    hopper_list.visible_category_mask |= FLAG(hopper_category);
                hopper_entry++;
                hopper_list.hopper_count++;
            }
        }
        parameters->matchmaking_hopper_list.set(&hopper_list);
    }
}

static __forceinline void life_cycle_handler_pre_game_add_peer_players(const s_network_session_peer *peer, unsigned short *player_mask)
{
    for (long user_index = 0; user_index < 4; user_index++)
    {
        if (peer->user_player_indices[user_index] != NONE)
            *player_mask |= FLAG(peer->user_player_indices[user_index]);
    }
}

// @address 0x3f8dc0 ?squad_game_start_status_update@c_life_cycle_state_handler_pre_game@@AAAXXZ
void c_life_cycle_state_handler_pre_game::squad_game_start_status_update()
{
    c_network_session *squad_session = get_manager()->get_active_squad_session();
    const c_network_session_membership *membership = squad_session->get_session_membership();
    c_network_session_parameters::s_network_session_parameters_internal *parameters = &squad_session->get_session_parameters()->m_parameters;
    long host_peer_index = membership->m_shared_network_membership.host_peer_index;
    long leader_peer_index = membership->m_shared_network_membership.leader_peer_index;
    bool is_live = squad_session->m_session_class == _network_session_class_xbox_live;
    bool is_matchmaking = network_squad_session_get_start_mode() == _network_game_start_mode_matchmaking;
    bool map_precaching = false;
    unsigned short hopper_identifier = 0xFFFF;
    e_campaign_id campaign_id = _campaign_id_none;
    e_map_id map_id = _map_id_none;
    const s_network_session_parameter_game_start_status *current_status = NULL;
    unsigned long peer_mismatch_mask = 0;
    unsigned long host_player_mask = 0;
    unsigned long guest_mask = 0;
    unsigned long non_content_creator_mask = 0;

    if (parameters->game_start_status.get_allowed())
        current_status = parameters->game_start_status.get();

    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (!membership->is_player_valid(player_index))
            continue;
        const s_network_session_player *player = &membership->m_shared_network_membership.players[player_index];
        if (!network_join_is_any_join_in_progress() && !membership->m_shared_network_membership.peers[player->peer_index].properties.has_hard_drive)
            peer_mismatch_mask |= FLAG(player_index);
        if (!network_join_is_any_join_in_progress() && !player->player_data.client.is_controller_attached)
            non_content_creator_mask |= FLAG(player_index);
        if (player->peer_index == host_peer_index && player->peer_index != leader_peer_index && !host_player_mask)
            host_player_mask = FLAG(player_index);
        if (!player->player_data.client.is_user_created_content_allowed)
            guest_mask |= FLAG(player_index);
    }

    s_network_session_parameter_game_start_status status;
    memset(&status, 0, sizeof(status));
    if (is_matchmaking)
        hopper_identifier = life_cycle_handler_pre_game_get_current_hopper_identifier();
    if (is_live && !online_is_connected_to_live())
        status.game_start_error = _session_game_start_error_must_be_connected_to_live_in_live_lobby;

    if (non_content_creator_mask)
    {
        status.game_start_error = _session_game_start_error_user_controller_not_attached;
        status.player_error_mask = (unsigned short)non_content_creator_mask;
    }
    else if (status.game_start_error == _session_game_start_error_none)
    {
        status.game_start_error = multiplayer_game_is_playable(hopper_identifier, is_live, is_matchmaking, membership, &status.player_error_mask);
        if (status.game_start_error == _session_game_start_error_none)
        {
            const s_network_session_matchmaking_hopper_list *hopper_list;
            if (is_live && is_matchmaking && ((hopper_list = parameters->matchmaking_hopper_list.get()) == NULL ||
                hopper_list->hopper_load_status != _network_files_load_complete))
            {
                status.game_start_error = _session_game_start_match_error_hopper_specific_file_pending;
            }
            else if (network_squad_session_get_start_mode() == _network_game_start_mode_none)
            {
                status.game_start_error = _session_game_start_error_no_map_selected;
            }
            else if (network_squad_session_get_start_mode() == _network_game_start_mode_film)
            {
                const s_saved_film_description *film = user_interface_game_settings_get_film();
                long maximum_theater_player_count = g_network_configuration.networked_playback_maximum_player_count;
                if (!network_join_is_any_join_in_progress() && guest_mask)
                {
                    status.game_start_error = _session_game_start_error_user_content_not_permitted;
                    status.player_error_mask = (unsigned short)guest_mask;
                }
                else if (membership->m_shared_network_membership.peer_count > 1
                    && membership->m_shared_network_membership.player_count > maximum_theater_player_count)
                {
                    status.game_start_error = _session_game_start_error_theater_too_many_players;
                }
                else if (!network_join_is_any_join_in_progress() && peer_mismatch_mask)
                {
                    status.game_start_error = _session_game_start_error_theater_must_have_hard_drive;
                    status.player_error_mask = (unsigned short)peer_mismatch_mask;
                }
                else if (host_peer_index != leader_peer_index)
                {
                    status.game_start_error = _session_game_start_error_theater_leader_must_be_host;
                    status.player_error_mask = (unsigned short)host_player_mask;
                }
                else
                {
                    if (film != NULL && film->category != _saved_film_category_none)
                    {
                        if (film->category == _saved_film_category_invalid ||
                            !user_interface_session_parameters_are_valid_for_ui_game_mode(squad_session->get_session_parameters()))
                            status.game_start_error = _session_game_start_error_invalid_film_selected;
                    }
                    else
                    {
                        status.game_start_error = _session_game_start_error_no_film_selected;
                    }
                    if (status.game_start_error == _session_game_start_error_none && film->campaign_id != _campaign_id_none)
                    {
                        for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index =
                            membership->get_next_peer(peer_index))
                        {
                            const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
                            if (peer->player_count > LIFE_CYCLE_PRE_GAME_MAXIMUM_CAMPAIGN_LOCAL_PLAYERS)
                            {
                                status.game_start_error = _session_game_start_error_too_many_local_players_for_coop;
                                life_cycle_handler_pre_game_add_peer_players(peer, &status.player_error_mask);
                            }
                        }
                    }
                    if (status.game_start_error == _session_game_start_error_none && !network_join_is_any_join_in_progress() && parameters->saved_film_game_options.get_allowed())
                    {
                        long determinism_version = ((const
                            c_generic_network_session_parameter<s_network_session_parameter_saved_film_game_options>
                                *)&parameters->saved_film_game_options)->get()->options.determinism_version;
                        unsigned long incompatible_mask = 0;
                        for (long player_index = membership->get_first_player(); player_index != NONE; player_index =
                            membership->get_next_player(player_index))
                        {
                            const s_network_session_peer *peer =
                                &membership->m_shared_network_membership.peers[membership->m_shared_network_membership.players[player_index].peer_index];
                            if (determinism_version < peer->properties.determinism_compatible_version ||
                                determinism_version > peer->properties.determinism_version)
                                incompatible_mask |= FLAG(player_index);
                        }
                        if (incompatible_mask)
                        {
                            status.game_start_error = _session_game_start_error_theater_all_players_not_compatible_with_film;
                            status.player_error_mask = (unsigned short)incompatible_mask;
                        }
                    }
                }
            }
            else if (!is_matchmaking)
            {
                if (!network_life_cycle_session_get_map(&campaign_id, &map_id))
                {
                    status.game_start_error = _session_game_start_error_no_map_selected;
                }
                else
                {
                    if (guest_mask)
                    {
                        const c_map_variant *ui_map_variant = (const c_map_variant *)user_interface_game_settings_get_map_variant();
                        if (ui_map_variant != NULL && !ui_map_variant->m_built_in)
                        {
                            status.game_start_error = _session_game_start_error_user_content_not_permitted;
                            status.player_error_mask = (unsigned short)guest_mask;
                        }
                    }
                    if (status.game_start_error == _session_game_start_error_none)
                    {
                        if (campaign_id != _campaign_id_none)
                        {
                            if (!network_join_is_any_join_in_progress() && membership->m_shared_network_membership.peer_count > 1 &&
                                !g_network_configuration.allow_no_hdd_network_coop)
                            {
                                for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index =
                                    membership->get_next_peer(peer_index))
                                {
                                    const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
                                    if (!peer->properties.has_hard_drive)
                                    {
                                        status.game_start_error = _session_game_start_error_coop_player_missing_hdd;
                                        life_cycle_handler_pre_game_add_peer_players(peer, &status.player_error_mask);
                                    }
                                }
                            }
                            if (status.game_start_error == _session_game_start_error_none && !network_join_is_any_join_in_progress() &&
                                membership->m_shared_network_membership.peer_count > 1 && g_network_configuration.allow_matched_hdd_network_coop)
                            {
                                unsigned char host_property =
                                    membership->m_shared_network_membership.peers[membership->m_shared_network_membership.host_peer_index]
                                        .properties.has_hard_drive;
                                for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index =
                                    membership->get_next_peer(peer_index))
                                {
                                    const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
                                    if (peer->properties.has_hard_drive != host_property)
                                    {
                                        status.game_start_error = _session_game_start_error_coop_player_hdd_mismatch;
                                        life_cycle_handler_pre_game_add_peer_players(peer, &status.player_error_mask);
                                    }
                                }
                            }
                            long player_count = membership->m_shared_network_membership.player_count;
                            for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index =
                                membership->get_next_peer(peer_index))
                            {
                                const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
                                if (peer->player_count > LIFE_CYCLE_PRE_GAME_MAXIMUM_CAMPAIGN_LOCAL_PLAYERS)
                                {
                                    status.game_start_error = _session_game_start_error_too_many_local_players_for_coop;
                                    life_cycle_handler_pre_game_add_peer_players(peer, &status.player_error_mask);
                                }
                            }
                            if (status.game_start_error == _session_game_start_error_none)
                            {
                                if (player_count < 0 || player_count > g_network_configuration.maximum_players_in_coop)
                                    status.game_start_error = _session_game_start_error_too_many_players_for_network_coop;
                                else if (!network_join_is_any_join_in_progress() &&
                                    network_session_membership_get_compatible_determinism_version_from_peers(membership) == NONE)
                                    status.game_start_error = _session_game_start_error_players_incompatible_for_network_coop;
                            }
                        }
                        else
                        {
                            const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
                            if (game_variant != NULL && TEST_BIT(game_variant->flags, c_game_engine_miscellaneous_options::_teams_enabled_bit))
                            {
                                unsigned long team_mask = 0;
                                long team_count = 0;
                                long maximum_teams = 8;
                                s_level_datum level;
                                if (levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &level))
                                {
                                    long game_engine_index = game_variant->m_game_engine_index;
                                    if ((game_engine_index >= _game_engine_type_ctf ? game_engine_index <= _game_engine_type_infection : false))
                                    {
                                        maximum_teams = level.maximum_teams[game_engine_index];
                                        if (maximum_teams <= 1)
                                            maximum_teams = 1;
                                    }
                                }
                                for (long player_index = membership->get_first_player(); player_index != NONE;
                                    player_index = membership->get_next_player(player_index))
                                {
                                    long team_index = membership->m_shared_network_membership.players[player_index].player_data.host.team_index;
                                    if ((team_index >= 0 ? team_index < k_maximum_teams : false) && (team_mask & FLAG(team_index)) == 0)
                                    {
                                        team_mask |= FLAG(team_index);
                                        team_count++;
                                    }
                                }
                                if (team_count > maximum_teams)
                                    status.game_start_error = _session_game_start_error_too_many_teams;
                            }
                            if (parameters->ui_game_mode.get_allowed() && *parameters->ui_game_mode.get() == _gui_game_setup_mode_mapeditor &&
                                membership->m_shared_network_membership.player_count > g_network_configuration.maximum_players_in_forge)
                            {
                                status.game_start_error = _session_game_start_error_forge_too_many_players;
                            }
                        }
                    }
                }
            }
        }
    }

    if (!is_matchmaking && status.game_start_error == _session_game_start_error_none && !network_join_is_any_join_in_progress())
    {
        if (!network_life_cycle_session_get_map(&campaign_id, &map_id))
        {
            status.game_start_error = _session_game_start_error_no_map_selected;
        }
        else if (map_id == _map_id_none)
        {
            status.game_start_error = _session_game_start_error_no_map_selected;
        }
        else
        {
            long progress = 0;
            unsigned long player_mask = 0;
            switch (network_life_cycle_session_get_global_map_precache_status(map_id, &progress, &player_mask, 0))
            {
            case _network_session_map_status_failed:
                status.game_start_error = _session_game_start_error_map_load_failure;
                status.player_error_mask = (unsigned short)player_mask;
                break;
            case _network_session_map_status_none:
            case _network_session_map_status_precaching:
                map_precaching = true;
                status.player_error_mask = 0;
                status.game_start_error = _session_game_start_error_map_load_precaching;
            case _network_session_map_status_precached:
            case _network_session_map_status_loaded:
                status.map_load_progress = (short)PIN(progress, 0, 100);
                break;
            }
        }
    }

    if (status.game_start_error != _session_game_start_error_none)
        status.game_start_status = _session_game_start_status_error;
    else if (map_precaching)
        status.game_start_status = _session_game_start_status_loading;
    else if (network_join_is_any_join_in_progress())
        status.game_start_status = _session_game_start_status_join_in_progress;
    else
        status.game_start_status = network_squad_session_get_countdown_timer() >= 0 ? _session_game_start_status_countdown : _session_game_start_status_ready;

    if (current_status == NULL || memcmp(current_status, &status, sizeof(status)) != 0)
        parameters->game_start_status.set(&status);
}
