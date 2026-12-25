// interfacelibxbox/user_interface_network_search.obj: from the records 0x4a0b18 0x4a0ba0
// @flags /TP /O2
#include "interface/user_interface_network_search.h"
#include "networking/logic/network_search.h"

#include "networking/logic/network_search_globals.h"
// @address 0x82be1c g_network_search_globals
// @address 0x8e69a5 g_user_interface_network_search_started
static __forceinline bool count_valid(short count)
{
    return count >= 0 && 1;
}
static __forceinline bool status_valid(const s_network_squad_status_data *status)
{
    short count = status->game_details.player_count;
    return count_valid(count) && count <= 16;
}

// ?user_interface_available_squads_iterate@@YAJJ@Z (0x4a0b18)
long user_interface_available_squads_iterate(long available_squad_index)
{
    long result = -1;
    if (g_user_interface_network_search_started) {
        long i = available_squad_index == -1 ? 0 : available_squad_index + 1;
        long count = g_network_search_globals.available_sessions_count;
        for (; i < count; i = i + 1) {
            if (network_search_session(i) != 0) {
                result = i;
                break;
            }
        }
    }
    return result;
}

const s_network_squad_status_data *user_interface_available_squad_get_status(long available_squad_index)
{
    s_network_squad_status_data *result = 0;
    if (g_user_interface_network_search_started) {
        s_available_session *session = (s_available_session *)network_search_session(available_squad_index);
        if (session) {
            s_network_squad_status_data *status = &session->status_data;
            if (status_valid(status))
                result = status;
        }
    }
    return (const s_network_squad_status_data *)result;
}
