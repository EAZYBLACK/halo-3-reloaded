#ifndef NETWORKING_ONLINE_ONLINE_SESSION_TYPES_H
#define NETWORKING_ONLINE_ONLINE_SESSION_TYPES_H

#include <stddef.h>
#include "cseries/cseries_wrapped.h"
#include "networking/transport/transport_security_types.h"

enum e_online_session_flags
{
    _online_session_create_as_host_bit = 0,
    _online_session_uses_presence_bit,
    _online_session_uses_stats_bit,
    _online_session_uses_matchmaking_bit,
    _online_session_uses_arbitration_bit,
    _online_session_multiplayer_bit,
    _online_session_invites_disabled_bit,
    _online_session_join_via_presence_disabled_bit,
    _online_session_join_in_progress_disabled_bit,
    _online_session_join_via_presence_friends_only_bit,
    k_online_session_flags_count
};

enum e_online_session_player_flags
{
    _online_session_player_valid_bit = 0,
    _online_session_player_occupies_private_slot_bit,
    _online_session_player_is_online_enabled_bit
};

// The online session is the 0x160-byte state copied between a managed
// session's desired, pending and actual states. The manager's 0x638-byte
// entries are s_online_managed_session (March 825c28e8), not s_online_session.
struct s_online_session_player
{
    c_flags_no_init<e_online_session_player_flags, unsigned short, 3> flags;
    unsigned __int64 xuid;
};

struct s_online_session
{
    long controller_index;
    // Capability and join-policy flags for this session.
    c_flags_no_init<e_online_session_flags, unsigned short, 9> flags;
    long public_slot_count;
    long private_slot_count;
    s_transport_session_description session_description;
    unsigned __int64 nonce;
    void *handle;
    s_online_session_player players[16];
};


#if defined(_M_PPCBE) || defined(_XBOX)
typedef char online_session_player_size[(sizeof(s_online_session_player) == 0x10) ? 1 : -1];
typedef char online_session_size[(sizeof(s_online_session) == 0x160) ? 1 : -1];
typedef char online_session_handle_offset[(offsetof(s_online_session, handle) == 0x58) ? 1 : -1];
#endif

#endif
