#ifndef NETWORKING_SESSION_NETWORK_SESSION_PEER_STATE_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_PEER_STATE_TYPES_H

enum e_network_session_peer_state
{
    _network_session_peer_state_none = 0,
    _network_session_peer_state_rejoining,
    _network_session_peer_state_reserved,
    _network_session_peer_state_disconnected,
    _network_session_peer_state_connected,
    _network_session_peer_state_joining,
    _network_session_peer_state_joined,
    _network_session_peer_state_waiting,
    _network_session_peer_state_established,
    k_network_session_peer_state_count
};

#endif // NETWORKING_SESSION_NETWORK_SESSION_PEER_STATE_TYPES_H
