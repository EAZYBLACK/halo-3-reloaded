#include "networking/logic/network_search_types.h"
// networkinglibxbox/network_broadcast_search.obj: from the records 0x905f8 0x400d30 0x402988
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "shell/shell.h"
// @address 0x4196d0 ?network_broadcast_search_handle_reply@@YAXPBUtransport_address@@PBUs_network_message_broadcast_reply@@@Z
// @address 0x3e87e0 ?network_banhammer_controller_idle_for_too_long@@YA_NW4e_controller_index@@@Z
// @address 0xa04c8 ?network_broadcast_search_update@@YAXXZ
#include <string.h>
#include "networking/logic/network_broadcast_search.h"
#include "networking/transport/transport_address.h"
#include "networking/transport/transport_security.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/logic/network_banhammer_controller_types.h"
#include "networking/logic/network_banhammer.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/network_time_types.h"
// @address 0x8e64d8 network_time_globals
#include "cseries/crt_xdk.h"
#include "networking/messages/network_message_broadcast_reply.h"
#include "networking/messages/network_messages_out_of_band.h"
#include "networking/network_time_access.h"
#include "networking/network_time_since_access.h"
#include "networking/messages/network_message_gateway.h"
#include "networking/logic/network_broadcast_search_types.h"
#include "cseries/cseries.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
static s_network_broadcast_search_globals g_broadcast_search_globals;

void network_broadcast_search_dispose()
{
    memset(&g_broadcast_search_globals, 0, sizeof(g_broadcast_search_globals));
}

void network_broadcast_search_end()
{
    if (g_broadcast_search_globals.search_active)
        // match: 0x419ad0: spelled `= false`, the zero is hoisted into nonvolatile r28 and the frame grows 112->128B
        g_broadcast_search_globals.search_active = (bool)(_rotl(g_broadcast_search_globals.search_active & ~1u, 32) & 1);
}

static __forceinline void network_broadcast_search_session_expire(s_network_broadcast_search_globals *globals, s_available_session *session)
{
    memset(session, 0, sizeof(*session));
    globals->sessions_updated = true;
}
void network_broadcast_search_update()
{
    if (g_broadcast_search_globals.search_active) {
        if (network_time_since(g_broadcast_search_globals.last_broadcast_message_sent) > 2000) {
            transport_address address;
            s_network_message_broadcast_search message;
            memset(&message, 0, sizeof(message));
            address.address_length = 4;
            message.protocol_version = 7;
            address.address.ipv4_address = 0xffffffff;
            message.search_nonce = g_broadcast_search_globals.search_nonce;
            address.port = 1001;
            g_broadcast_search_globals.message_gateway->send_message_directed(&address, _network_message_broadcast_search, sizeof(message), &message);
            g_broadcast_search_globals.last_broadcast_message_sent = network_time_get();
        }
        for (long session_index = 0; session_index < g_broadcast_search_globals.maximum_session_count; ++session_index) {
            s_available_session *session = &g_broadcast_search_globals.session_storage[session_index];
            if (session->session_valid && network_time_since(session->last_update_timestamp) > 4000) {
                network_broadcast_search_session_expire(&g_broadcast_search_globals, session);
            }
        }
    }
}
bool network_banhammer_controller_idle_for_too_long(e_controller_index controller_index)
{
    s_network_banhammer_controller_data *controller = &g_network_banhammer_globals.controller_data[controller_index];
    bool idle_for_too_long = false;
    if ((controller->flags & FLAG(_network_banhammer_controller_valid_bit)) != 0 &&
        (network_time_since(controller->stick_input_changed_time) >= g_network_configuration.idle_controller_timeout_seconds * 1000 ||
         network_time_since(controller->button_input_changed_time) >= g_network_configuration.idle_controller_timeout_seconds * 1000))
    {
        idle_for_too_long = true;
    }
    return idle_for_too_long;
}

void network_broadcast_search_handle_reply(const transport_address *incoming_address, const s_network_message_broadcast_reply *message)
{
    if (g_broadcast_search_globals.search_active) {
        long existing_session_index = -1;
        long unused_session_index = -1;
        long replacement_session_index = -1;
        long session_index;
        for (session_index = 0; session_index < g_broadcast_search_globals.maximum_session_count; ++session_index) {
            s_available_session *session = &g_broadcast_search_globals.session_storage[session_index];
            if (!session->session_valid) {
                if (unused_session_index == -1)
                    unused_session_index = session_index;
            }
            else if (transport_secure_address_compare(
                         &session->status_data.game_details.secure_address, &((const s_network_squad_status_data *)&message->status_data)->game_details.secure_address))
            {
                existing_session_index = session_index;
                break;
            } else if (((const s_network_squad_status_data *)&message->status_data)->game_details.life_cycle_state != _life_cycle_state_none &&
                       ((const s_network_squad_status_data *)&message->status_data)->game_details.session_privacy_mode == _network_game_privacy_open &&
                       ((const s_network_squad_status_data *)&message->status_data)->game_details.life_cycle_state < session->status_data.game_details.life_cycle_state) {
                replacement_session_index = session_index;
            }
        }
        if (existing_session_index != -1)
            session_index = existing_session_index;
        else if (unused_session_index != -1)
            session_index = unused_session_index;
        else if (replacement_session_index != -1)
            session_index = replacement_session_index;
        else
            session_index = -1;
        if (session_index != -1) {
            s_available_session *session = &g_broadcast_search_globals.session_storage[session_index];
            if (session_index != existing_session_index)
                memset(session, 0, sizeof(*session));
            if (memcmp(&session->status_data, &message->status_data, sizeof(session->status_data)) != 0) {
                memcpy(&session->status_data, &message->status_data, sizeof(session->status_data));
                session->status_data_valid = true;
                g_broadcast_search_globals.sessions_updated = true;
            }
            session->session_valid = true;
            session->last_update_timestamp = network_time_get();
            session->connect_established = true;
        }
    }
}
