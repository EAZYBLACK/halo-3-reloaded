#ifndef NETWORKING_LOGIC_CHEATING_PLAYER_TYPES_H
#define NETWORKING_LOGIC_CHEATING_PLAYER_TYPES_H

#include "networking/logic/local_player_types.h"

struct s_network_web_event_cheating_local_player
{
    s_network_web_event_local_player local_player;
    unsigned long cheat_flags;
};

struct s_network_web_event_cheating_remote_player
{
    unsigned __int64 machine_id;
    s_network_web_event_player remote_player;
    unsigned long cheat_flags;
};

typedef char cheating_local_player_size[(sizeof(s_network_web_event_cheating_local_player) == 56) ? 1 : -1];
typedef char cheating_remote_player_size[(sizeof(s_network_web_event_cheating_remote_player) == 56) ? 1 : -1];

#endif // NETWORKING_LOGIC_CHEATING_PLAYER_TYPES_H
