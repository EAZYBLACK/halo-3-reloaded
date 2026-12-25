#ifndef NETWORKING_TOOLS_NETWORK_WEB_EVENTS_H
#define NETWORKING_TOOLS_NETWORK_WEB_EVENTS_H

// Functions defined in tu/networkinglibxbox/network_web_events.cpp that other units call.

struct s_network_web_event_cheating_local_player;
struct s_network_web_event_cheating_remote_player;
struct s_network_web_event_local_player;

extern "C" bool network_web_event_report_local_cheater(const s_network_web_event_cheating_local_player *cheating_local_player,const s_network_web_event_local_player *local_players,long local_player_count);
extern "C" bool network_web_event_report_remote_cheater(unsigned __int64 game_instance, const s_network_web_event_cheating_remote_player *cheating_remote_player,
    const s_network_web_event_local_player *local_players, long local_player_count);

#endif // NETWORKING_TOOLS_NETWORK_WEB_EVENTS_H
