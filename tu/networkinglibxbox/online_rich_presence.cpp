// networkinglibxbox/online_rich_presence.obj: from the records 0x405aa8 0x405e80
// @flags /TP /O2 /Oc
#include "main/levels.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "interface/user_interface_matchmaking.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_interface_types.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "game/game_types.h"
#include "networking/online/online_rich_presence.h"
#include "interface/hopper_information_types.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session_membership_types.h"
#include "interface/gui_game_mode_types.h"
#include "memory/data_types.h"
#include "main/levels_globals.h"
#include "interface/controller_types.h"
#include "game/game_variant.h"
#include "networking/online/online_presence_accessors.h"
#include "interface/controller_inline.h"
extern "C" {
#include "networking/online/online_rich_presence_constants.h"
#include "cseries/crt_xdk.h"
#include "xbox/online_services.h"
// @address 0x75a7bc k_rich_presence_context_ids
unsigned long k_rich_presence_context_ids[6] = { 0x17, 0x1b, 0x1a, 0x1c, 0x1d, 0x8001 };
}

c_online_rich_presence_manager g_rich_presence_manager;


static __forceinline bool online_rich_presence_get_multiplayer_level(long map_id, s_level_datum *level)
{
    return levels_try_and_get_by_map_id(online_presence_multiplayer_levels(), map_id, level);
}
static __forceinline bool online_rich_presence_set_difficulty(c_online_rich_presence_manager::s_context_values *context)
{
    bool valid = false;
    switch (network_squad_session_get_campaign_difficulty()) {
    case _campaign_difficulty_level_easy: context->setting_campaign_difficulty = c_online_rich_presence_manager::_context_value_presence_setting_campaign_difficulty_easy; valid = true; break;
    case _campaign_difficulty_level_normal: context->setting_campaign_difficulty = c_online_rich_presence_manager::_context_value_presence_setting_campaign_difficulty_normal; valid = true; break;
    case _campaign_difficulty_level_hard: context->setting_campaign_difficulty = c_online_rich_presence_manager::_context_value_presence_setting_campaign_difficulty_heroic; valid = true; break;
    case _campaign_difficulty_level_impossible: context->setting_campaign_difficulty = c_online_rich_presence_manager::_context_value_presence_setting_campaign_difficulty_legendary; valid = true; break;
    }
    return valid;
}

static __forceinline bool online_rich_presence_user_is_guest(const short &user_index)
{
    bool guest = false;
    if (user_index >= 0)
    if (user_index < 4)
        guest = online_presence_user_slot(user_index).state == _network_session_interface_user_state_zombie;
    return guest;
}
static __forceinline bool online_rich_presence_in_squad_session(c_network_session **session)
{
    bool in_session = false;
    if (online_presence_life_cycle_globals().initialized) {
        if (!online_presence_life_cycle_globals().manager.m_active_squad_session->disconnected()) {
            *session = online_presence_life_cycle_globals().manager.m_active_squad_session;
            in_session = true;
        }
    }
    return in_session;
}
// @address 0x41c588 ?update@c_online_rich_presence_manager@@QAAXXZ
void c_online_rich_presence_manager::update()
{
    const bool initialized = online_presence_life_cycle_globals().initialized;
    bool in_session = false;
    c_network_session *session = 0;
    if (online_rich_presence_in_squad_session(&session))
        in_session = session != 0 && !session->leaving_session();
    if (in_session) {
        long state = _life_cycle_state_none;
        if (initialized)
            state = online_presence_life_cycle_globals().manager.m_current_state;
        switch (state) {
        case _life_cycle_state_pre_game:
        {
            long game_mode = ((long)::network_life_cycle_squad_session_get_ui_game_mode());
            for (long user = 0; user < k_number_of_controllers; ++user) {
                switch (game_mode) {
                case _gui_game_setup_mode_campaign: m_desired_context_values[user].setting_lobby = _context_value_presence_setting_lobby_campaign; break;
                case _gui_game_setup_mode_matchmaking: m_desired_context_values[user].setting_lobby = _context_value_presence_setting_lobby_matchmaking; break;
                case _gui_game_setup_mode_multiplayer: m_desired_context_values[user].setting_lobby = _context_value_presence_setting_lobby_customgames; break;
                case _gui_game_setup_mode_mapeditor: m_desired_context_values[user].setting_lobby = _context_value_presence_setting_lobby_mapeditor; break;
                case _gui_game_setup_mode_theater: m_desired_context_values[user].setting_lobby = _context_value_presence_setting_lobby_theater; break;
                }
                m_desired_context_values[user].presence = _context_value_presence_presence_lobby;
            }
            break;
        }
        case _life_cycle_state_start_game:
        case _life_cycle_state_in_game:
        case _life_cycle_state_end_game_write_stats:
        case _life_cycle_state_in_match:
        case _life_cycle_state_end_match_write_stats:
            set_presence_state_to_game();
            break;
        case _life_cycle_state_matchmaking_start:
        case _life_cycle_state_matchmaking_find_match_client:
        case _life_cycle_state_matchmaking_find_match:
        case _life_cycle_state_matchmaking_find_and_assemble_match:
        case _life_cycle_state_matchmaking_assemble_match:
        case _life_cycle_state_matchmaking_arbitration:
        case _life_cycle_state_matchmaking_select_host:
        case _life_cycle_state_matchmaking_prepare_map:
        case _life_cycle_state_post_match: {
            unsigned short hopper = network_squad_session_get_hopper();
            for (long user = 0; user < k_number_of_controllers; ++user) {
                s_hopper_information information;
                if (hopper != 0xffff &&
                    ::user_interface_matchmaking_get_hopper_information(hopper, &information) &&
                    information.presence_hopper_identifier != 0)
                {
                    m_desired_context_values[user].setting_matchmaking_hopper = information.presence_hopper_identifier;
                    m_desired_context_values[user].presence = _context_value_presence_presence_matchmaking_search;
                } else {
                    m_desired_context_values[user].presence = _context_value_presence_presence_matchmaking_search_no_name;
                }
            }
            break;
        }
        }
    } else {
        for (long user = 0; user < k_number_of_controllers; ++user)
            m_desired_context_values[user].presence = _context_value_presence_presence_main_menu;
    }
    for (long user = 0; user < k_number_of_controllers; ++user) {
        if (online_rich_presence_user_is_guest(controller_get(static_cast<e_controller_index>(user))->m_user_index))
            m_desired_context_values[user].presence = _context_value_presence_presence_controller_zombied;
    }
    if (GetTickCount() > m_last_change_time + 1000) {
        bool changed = false;
        long user = _controller0;
        s_context_values *current = m_desired_context_values;
        for (; user < k_number_of_controllers; ++user, ++current)
        {
            c_controller_interface *controller = controller_get(static_cast<e_controller_index>(user));
            long *values = &current->setting_lobby;
            if (controller->is_signed_in_to_live() ||
                (online_is_connected_to_live() && online_rich_presence_user_is_guest(controller->m_user_index))) {
                unsigned long *type = k_rich_presence_context_ids;
                for (long index = 0; index < 6; ++type, ++index) {
                    if (values[index] != values[index + 24] && values[index] != -1) {
                        XUserSetContextEx(user, *type, values[index], 0);
                        changed = true;
                        values[index + 24] = values[index];
                    }
                }
            } else {
                for (long index = 0; index < 6; ++index)
                    values[index + 24] = -1;
            }
        }
        if (changed)
            m_last_change_time = GetTickCount();
    }
}

// @address 0x41c960 ?set_presence_state_to_game@c_online_rich_presence_manager@@AAAXXZ
void c_online_rich_presence_manager::set_presence_state_to_game()
{
    long game_mode = ((long)::network_life_cycle_squad_session_get_ui_game_mode());
    for (long user = 0; user < k_number_of_controllers; ++user) {
        s_context_values *context = &m_desired_context_values[user];
        switch (game_mode) {
        case _gui_game_setup_mode_campaign:
            if (online_rich_presence_set_difficulty(context)) {
                long player_count = 0;
                if (network_squad_session_get_membership(0, 0, 0, 0, 0, 0, 0, &player_count, 0, 0) && player_count > 1)
                    context->presence = _context_value_presence_presence_in_game_campaign_coop;
                else
                    context->presence = _context_value_presence_presence_in_game_campaign;
            }
            break;
        case _gui_game_setup_mode_matchmaking: {
            unsigned short hopper = network_squad_session_get_hopper();
            s_hopper_information information;
            if (hopper != 0xffff && ::user_interface_matchmaking_get_hopper_information(hopper, &information) &&
                information.presence_hopper_identifier != 0)
            {
                context->setting_matchmaking_hopper = information.presence_hopper_identifier;
                context->presence = _context_value_presence_presence_in_game_matchmaking;
            } else {
                context->presence = _context_value_presence_presence_in_game_matchmaking_no_name;
            }
            break;
        }
        case _gui_game_setup_mode_multiplayer: {
            long engine = -1;
            const c_game_variant *variant = user_interface_game_settings_get_game_variant();
            if (variant) {
                switch (variant->m_game_engine_index) {
                case _game_engine_type_none: engine = -1; break;
                case _game_engine_type_ctf: engine = _context_value_presence_setting_multiplayer_game_engine_ctf; break;
                case _game_engine_type_slayer: engine = _context_value_presence_setting_multiplayer_game_engine_slayer; break;
                case _game_engine_type_oddball: engine = _context_value_presence_setting_multiplayer_game_engine_oddball; break;
                case _game_engine_type_king: engine = _context_value_presence_setting_multiplayer_game_engine_king; break;
                case _game_engine_type_sandbox: engine = _context_value_presence_setting_multiplayer_game_engine_sandbox; break;
                case _game_engine_type_vip: engine = _context_value_presence_setting_multiplayer_game_engine_vip; break;
                case _game_engine_type_juggernaut: engine = _context_value_presence_setting_multiplayer_game_engine_juggernaut; break;
                case _game_engine_type_territories: engine = _context_value_presence_setting_multiplayer_game_engine_territories; break;
                case _game_engine_type_assault: engine = _context_value_presence_setting_multiplayer_game_engine_assault; break;
                case _game_engine_type_infection: engine = _context_value_presence_setting_multiplayer_game_engine_infection; break;
                }
                context->multiplayer_game_engine = engine;
                context->presence = _context_value_presence_presence_in_game_customgames;
            }
            break;
        }
        case _gui_game_setup_mode_mapeditor: {
            long campaign = -1, map = -1;
            char name[128];
            s_level_datum level;
            ::network_squad_session_get_map((e_campaign_id *)&campaign, (e_map_id *)&map, (char *)(name));
            if (campaign == -1 && global_scenario &&
                online_rich_presence_get_multiplayer_level(global_scenario->map_id, &level)) {
                context->multiplayer_map = level.presence_context_id;
                context->presence = _context_value_presence_presence_in_game_mapeditor;
            }
            break;
        }
        case _gui_game_setup_mode_theater: context->presence = _context_value_presence_presence_in_game_theater; break;
        }
    }
}
