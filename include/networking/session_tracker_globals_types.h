#ifndef NETWORKING_SESSION_TRACKER_GLOBALS_TYPES_H
#define NETWORKING_SESSION_TRACKER_GLOBALS_TYPES_H

#include "networking/logic/session_tracker_class.h"

// The one session tracker the matchmaking searches share.
struct s_session_tracker_globals
{
    c_session_tracker session_tracker;
};

typedef char session_tracker_globals_size[(sizeof(void *) != 4 || sizeof(s_session_tracker_globals) == 0xd0) ? 1 : -1];

#endif
