#ifndef NETWORKING_ONLINE_ONLINE_USER_STATE_H
#define NETWORKING_ONLINE_ONLINE_USER_STATE_H
#include <stddef.h>

struct s_online_user_globals
{
    bool is_signed_in;
    bool is_silver_or_gold_xbox_live;
    bool is_online_enabled;
    bool is_free_live_gold;
    bool is_user_created_content_allowed;
    bool is_friend_created_content_allowed;
    long guest_number; // Guest number, or -1 when not a guest
    unsigned __int64 player_identifier;
    unsigned __int64 local_xuid;
    unsigned __int64 online_xuid;
    wchar_t gamertag[16];
};

typedef char online_user_state_size[(sizeof(s_online_user_globals) == 0x48) ? 1 : -1];
typedef char online_user_state_identifier_offset[(offsetof(s_online_user_globals, player_identifier) == 0x10) ? 1 : -1];
typedef char online_user_state_gamertag_offset[(offsetof(s_online_user_globals, gamertag) == 0x28) ? 1 : -1];
#endif
