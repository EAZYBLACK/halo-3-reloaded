// networkinglibxbox/network_recruiting_search.obj: from the records 0x90738
// @flags /TP /O2 /Oc
// @address 0xa0608 ?network_recruiting_search_update@@YAXXZ
// @address 0x8e64d8 network_time_globals
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "networking/logic/network_recruiting_search.h"
#include "networking/logic/network_recruiting_search_internals.h"
#include "networking/network_time_types.h"

void network_recruiting_search_update(void)
{
    if (g_recruiting_search_globals.search_active) {
        if (!(g_recruiting_search_globals.recruiting_seeker.flags.get() & FLAG(_recruiting_seeker_search_failed_bit))) {
            g_recruiting_search_globals.recruiting_seeker.update_session_search();
        }
        for (int i = 0; i < g_recruiting_search_globals.maximum_session_count; i++) {
            s_available_session *entry = &g_recruiting_search_globals.session_storage[i];
            if (entry->session_valid) {
                int entry_time = entry->last_update_timestamp;
                int now;
                if (network_time_globals.time_locked) {
                    now = network_time_globals.time_locked_timestamp;
                } else {
                    now = GetTickCount();
                }
                if (now - entry_time > 10000) {
                    memset(entry, 0, sizeof(*entry));
                    g_recruiting_search_globals.sessions_updated = 1;
                }
            }
        }
    }
}

s_network_recruiting_search_globals g_recruiting_search_globals;
