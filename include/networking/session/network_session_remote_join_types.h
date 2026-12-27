#ifndef NETWORKING_SESSION_NETWORK_SESSION_REMOTE_JOIN_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_REMOTE_JOIN_TYPES_H

#include "networking/transport/transport_security_types.h"
#include "networking/session/network_session_class.h"
#include <stddef.h>

// The remote session join record is 104 bytes in total.
// The nonce sets the object's eight-byte alignment; security identifiers remain
// byte-aligned within the four-byte-packed record (identifier at +0x1c).
#pragma pack(push, 4)
// values of s_network_session_remote_session_join_data::join_target, s_networking_join_data::requested_group_to_leave
enum e_networking_join_destination_squad
{
    _join_destination_target = 0,
    _join_destination_group,
    k_join_destination_count
};

// values of s_network_session_remote_session_join_data::join_to, s_network_session_remote_session_join_data::join_from
enum e_networking_join_type
{
    _join_type_squad = 0,
    _join_type_group,
    k_join_type_count
};

// values of s_network_session_remote_session_join_data::join_state
enum e_networking_join_remote_state
{
    _join_remote_state_none = 0,
    _join_remote_state_party_start_join,
    _join_remote_state_party_join_host,
    _join_remote_state_party_join_clients,
    _join_remote_state_party_leave_old_squad,
    _join_remote_state_party_join_complete,
    _join_remote_state_leave_group,
    k_join_remote_state_count
};

struct __declspec(align(8)) s_network_session_remote_session_join_data
{
    long join_state;
    long join_from;
    long join_to;
    long join_target;
    unsigned __int64 join_nonce;
    long platform;
    s_transport_secure_identifier session_id;
    s_transport_secure_key session_key;
    s_transport_secure_address host_secure_address;
    e_network_session_class session_class;
    long join_result;
    bool join_to_public_slots;
};
#pragma pack(pop)

typedef char network_remote_join_size[(sizeof(s_network_session_remote_session_join_data) == 0x68) ? 1 : -1];
typedef char network_remote_join_alignment[(__alignof(s_network_session_remote_session_join_data) == 8) ? 1 : -1];
typedef char network_remote_join_join_nonce[(offsetof(s_network_session_remote_session_join_data, join_nonce) == 0x10) ? 1 : -1];
typedef char network_remote_join_platform[(offsetof(s_network_session_remote_session_join_data, platform) == 0x18) ? 1 : -1];
typedef char network_remote_join_session_id[(offsetof(s_network_session_remote_session_join_data, session_id) == 0x1c) ? 1 : -1];
typedef char network_remote_join_session_key[(offsetof(s_network_session_remote_session_join_data, session_key) == 0x24) ? 1 : -1];
typedef char network_remote_join_host_secure_address[(offsetof(s_network_session_remote_session_join_data, host_secure_address) == 0x34) ? 1 : -1];
typedef char network_remote_join_session_class[(offsetof(s_network_session_remote_session_join_data, session_class) == 0x58) ? 1 : -1];
typedef char network_remote_join_result[(offsetof(s_network_session_remote_session_join_data, join_result) == 0x5c) ? 1 : -1];
typedef char network_remote_join_friend[(offsetof(s_network_session_remote_session_join_data, join_to_public_slots) == 0x60) ? 1 : -1];

#endif // NETWORKING_SESSION_NETWORK_SESSION_REMOTE_JOIN_TYPES_H
