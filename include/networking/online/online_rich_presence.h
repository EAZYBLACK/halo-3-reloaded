#ifndef NETWORKING_ONLINE_ONLINE_RICH_PRESENCE_H
#define NETWORKING_ONLINE_ONLINE_RICH_PRESENCE_H

#include <stddef.h>

// Data defined in tu/networkinglibxbox/online_rich_presence.cpp that other units use.

class c_online_rich_presence_manager {
public:
    enum e_context_value_presence_setting_multiplayer_game_engine
    {
        _context_value_presence_setting_multiplayer_game_engine_none = -1,
        _context_value_presence_setting_multiplayer_game_engine_no_game_engine,
        _context_value_presence_setting_multiplayer_game_engine_ctf,
        _context_value_presence_setting_multiplayer_game_engine_slayer,
        _context_value_presence_setting_multiplayer_game_engine_oddball,
        _context_value_presence_setting_multiplayer_game_engine_king,
        _context_value_presence_setting_multiplayer_game_engine_sandbox,
        _context_value_presence_setting_multiplayer_game_engine_vip,
        _context_value_presence_setting_multiplayer_game_engine_juggernaut,
        _context_value_presence_setting_multiplayer_game_engine_territories,
        _context_value_presence_setting_multiplayer_game_engine_assault,
        _context_value_presence_setting_multiplayer_game_engine_infection
    };

    // values of c_online_rich_presence_manager::s_context_values::setting_campaign_difficulty
    enum e_context_value_presence_setting_campaign_difficulty
    {
        _context_value_presence_setting_campaign_difficulty_none = -1,
        _context_value_presence_setting_campaign_difficulty_easy,
        _context_value_presence_setting_campaign_difficulty_normal,
        _context_value_presence_setting_campaign_difficulty_heroic,
        _context_value_presence_setting_campaign_difficulty_legendary
    };

    // values of c_online_rich_presence_manager::s_context_values::setting_lobby
    enum e_context_value_presence_setting_lobby
    {
        _context_value_presence_setting_lobby_none = -1,
        _context_value_presence_setting_lobby_campaign,
        _context_value_presence_setting_lobby_matchmaking,
        _context_value_presence_setting_lobby_customgames,
        _context_value_presence_setting_lobby_mapeditor,
        _context_value_presence_setting_lobby_theater
    };

    // values of c_online_rich_presence_manager::s_context_values::presence
    enum e_context_value_presence_presence
    {
        _context_value_presence_presence_none = -1,
        _context_value_presence_presence_main_menu,
        _context_value_presence_presence_lobby,
        _context_value_presence_presence_matchmaking_search,
        _context_value_presence_presence_in_game_campaign,
        _context_value_presence_presence_in_game_campaign_coop,
        _context_value_presence_presence_in_game_matchmaking,
        _context_value_presence_presence_in_game_customgames,
        _context_value_presence_presence_in_game_mapeditor,
        _context_value_presence_presence_in_game_theater,
        _context_value_presence_presence_in_game_matchmaking_no_name,
        _context_value_presence_presence_matchmaking_search_no_name,
        _context_value_presence_presence_controller_zombied
    };

    struct s_context_values
    {
        long setting_lobby;
        long setting_campaign_difficulty;
        long setting_matchmaking_hopper;
        long multiplayer_game_engine;
        long multiplayer_map;
        long presence;
    };

    c_online_rich_presence_manager()
    {
        m_last_change_time = 0;
        long *current = &m_desired_context_values[0].setting_lobby;
        do {
            for (unsigned long context = 0; context < 6; ++context, ++current) {
                current[24] = -1;
                *current = -1;
            }
        // match: 0x71ff50: the end test compares the cursor addresses as signed integers.
        } while ((intptr_t)current < (intptr_t)&m_current_context_values[0].setting_lobby);
    }
    void update();
private:
    void set_presence_state_to_game();
    unsigned long m_last_change_time;
    s_context_values m_desired_context_values[4];
    s_context_values m_current_context_values[4];
};


extern c_online_rich_presence_manager g_rich_presence_manager;

#endif // NETWORKING_ONLINE_ONLINE_RICH_PRESENCE_H
