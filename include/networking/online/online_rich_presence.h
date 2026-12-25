#ifndef NETWORKING_ONLINE_ONLINE_RICH_PRESENCE_H
#define NETWORKING_ONLINE_ONLINE_RICH_PRESENCE_H

#include <stddef.h>

// Data defined in tu/networkinglibxbox/online_rich_presence.cpp that other units use.

class c_online_rich_presence_manager {
public:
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
