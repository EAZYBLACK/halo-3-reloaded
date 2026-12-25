#ifndef NETWORKING_SESSION_SESSION_NETWORK_MESSAGE_TYPES_H
#define NETWORKING_SESSION_SESSION_NETWORK_MESSAGE_TYPES_H

enum e_session_network_message
{
    _network_message_network_interface_guide_opened = 0,
    _network_message_network_interface_guide_closed = 1,
    _network_message_network_interface_connected = 2,
    _network_message_network_interface_connection_lost = 3,
    _network_message_connected_to_live = 4,
    _network_message_lost_connection_to_live = 5,
    _network_message_all_players_signed_out = 6,
    k_session_network_message_count
};

#endif // NETWORKING_SESSION_SESSION_NETWORK_MESSAGE_TYPES_H
