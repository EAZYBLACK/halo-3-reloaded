#ifndef INTERFACE_C_SIGNED_IN_USERS_WATCHER_H
#define INTERFACE_C_SIGNED_IN_USERS_WATCHER_H

#include "game/player_identifier_types.h"

struct c_signed_in_users_watcher
{
    // values of c_signed_in_users_watcher::watched_state
    enum e_watched_state
    {
        _watched_state_signed_in_users = 0,
        _watched_state_online_users
    };

    long watched_state;
    s_player_identifier player_ids[4];
    bool have_users_changed();
};

typedef char signed_in_users_watcher_size[(sizeof(void *) != 4 || sizeof(c_signed_in_users_watcher) == 0x24) ? 1 : -1];

#endif // INTERFACE_C_SIGNED_IN_USERS_WATCHER_H
