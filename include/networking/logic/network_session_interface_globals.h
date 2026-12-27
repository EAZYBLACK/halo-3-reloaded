#ifndef NETWORKING_LOGIC_NETWORK_SESSION_INTERFACE_GLOBALS_H
#define NETWORKING_LOGIC_NETWORK_SESSION_INTERFACE_GLOBALS_H

#include "networking/online/online_url_version.h"
#include "saved_games/saved_film_description.h"
#include "shell/utility_drive.h"

extern "C" {
extern long g_network_frame_rate_update_time;
extern bool g_online_is_connected_to_live;
extern bool g_last_network_map_failed_to_load_for_non_matchmaking;
extern long g_last_network_map;
}

struct s_network_life_cycle_globals;
#include "networking/session/network_session_interface_types.h"

#include "networking/session/network_session_interface_globals_types.h"
extern "C" {
extern s_network_life_cycle_globals g_network_life_cycle_globals;
}

static __forceinline bool network_session_interface_has_gamestate_bonus()
{
    return g_utility_drive_mounted;
}

static __forceinline long network_session_interface_get_online_url_version()
{
    return g_online_url_hopper_directory_key;
}

#endif // NETWORKING_LOGIC_NETWORK_SESSION_INTERFACE_GLOBALS_H
