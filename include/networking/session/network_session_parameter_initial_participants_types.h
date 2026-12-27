#ifndef NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_INITIAL_PARTICIPANTS_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_INITIAL_PARTICIPANTS_TYPES_H

#include "game/game_options.h"
#include <stddef.h>

struct s_network_session_parameter_initial_participants
{
    bool initial_participants_exist;
    game_machine_options initial_machines;
    game_player_options initial_players[16];
};
typedef char network_session_parameter_initial_participants_size[(sizeof(s_network_session_parameter_initial_participants) == 4848) ? 1 : -1];
typedef char network_session_parameter_initial_participants_machines[(offsetof(s_network_session_parameter_initial_participants,
    initial_machines) == 4) ? 1 : -1];
typedef char network_session_parameter_initial_participants_players[(offsetof(s_network_session_parameter_initial_participants,
    initial_players) == 112) ? 1 : -1];

#endif // NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_INITIAL_PARTICIPANTS_TYPES_H
