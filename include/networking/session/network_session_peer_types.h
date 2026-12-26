#ifndef NETWORKING_SESSION_NETWORK_SESSION_PEER_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_PEER_TYPES_H

#include "cseries/cseries_wrapped.h"
#include "networking/transport/transport_security.h"

enum e_network_session_peer_state;
enum e_network_session_peer_properties_status_flags;

// s_network_session_peer_properties::connectivity (network_session_interface.cpp's names)
struct s_network_session_peer_connectivity
{
    unsigned short peer_to_peer_connectivity_mask;
    unsigned short peer_to_peer_probed_mask;
    long latency_minimum_msec;
    long latency_estimate_msec;
    long latency_maximum_msec;
};

// s_network_session_peer_properties::map_status (network_session_interface sets 0..4; "peer-map-status" is 3 bits)
enum e_network_session_map_status
{
    _network_session_map_status_none = 0,
    _network_session_map_status_failed,
    _network_session_map_status_precaching,
    _network_session_map_status_precached,
    _network_session_map_status_loaded,
    k_network_session_map_status_count
};

// What a peer says about itself, 0xc0 bytes (March 0xa8): it sends this to its host, and the host tells everyone
// else (set_peer_properties compares and copies it whole).
struct s_network_session_peer_properties
{
    wchar_t peer_name[16];                              // March set_peer_properties ustrcmp's it first
    wchar_t peer_session_name[32];
    unsigned long available_multiplayer_map_mask;
    long peer_map_id;
    long peer_map_status;
    long peer_map_progress_percentage;
    unsigned __int64 peer_game_instance;
    long ready_hopper_identifier;                        // (multiplayer_game_hopper: compared with the hopper, 0xffff is none)
    long game_start_error;                             // (multiplayer_game_hopper: the peer's hopper error)
    bool has_hard_drive;
    long peer_estimated_downstream_bandwidth_bps;
    long peer_estimated_upstream_bandwidth_bps;
    bool peer_upstream_estimate_is_reliable;
    long peer_nat_type;
    long connectivity_badness_rating;
    long host_badness_rating;
    long client_badness_rating;
    s_network_session_peer_connectivity peer_connectivity;
    long language;
    long determinism_version;
    long determinism_compatible_version;
    // starts cleared for each peer; 17 flags travel in the messages (March had 14)
    c_flags<e_network_session_peer_properties_status_flags, unsigned long, 17> flags;
};

struct s_network_session_peer
{
    s_transport_secure_address secure_address;
    e_network_session_peer_state peer_connection_state; // March get_peer_connection_state
    long network_version_number;
    unsigned long creation_timestamp;                 // March get_creation_timestamp
    s_network_session_peer_properties properties;
    unsigned __int64 party_nonce;                  // March set_peer_party_nonce (before the join nonce)
    unsigned __int64 join_nonce;                   // March set_join_nonce / get_join_nonce
    long player_count;
    long user_player_indices[4];                   // March get_player_from_peer, per user, NONE if none
};


typedef char network_session_peer_properties_size[(sizeof(s_network_session_peer_properties) == 0xc0) ? 1 : -1];
typedef char network_session_peer_size[(sizeof(s_network_session_peer) == 0x118) ? 1 : -1];

#endif
