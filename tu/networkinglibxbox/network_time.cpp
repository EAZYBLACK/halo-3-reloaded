// networkinglibxbox/network_time.obj: from the records 0x3d3508 0x3d8418
// @flags /TP /O2 /Oc
// @address 0x3ec1c8 ?network_session_time_get_time@@YAKPBUs_transport_secure_identifier@@@Z
// @address 0x3f10d8 ?synchronous_catchup_complete@c_simulation_view@@QAAXXZ
// @address 0x90608 GetTickCount

#include "networking/network_time.h"
#include "networking/session/network_session.h"
#include "networking/network_time_types.h"


#include "networking/session/network_session_manager.h"

#include "simulation/simulation_view.h"

#include "cseries/crt_xdk.h"
#include "networking/transport/transport_security_types.h"

// @address 0x8e64d8 network_time_globals
extern "C" {
s_network_time_globals network_time_globals;
}

void c_simulation_view::synchronous_catchup_complete()
{
    c_simulation_view *v = this;
    v->m_synchronous_catchup_finish_time = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
    if (v->m_synchronous_catchup_buffer_offset != -1) {
        v->m_synchronous_catchup_buffer_offset = -1;
        v->m_synchronous_catchup_stage = _synchronous_catchup_not_in_progress;
        v->m_synchronous_catchup_start_update = -1;
        v->m_synchronous_catchup_time_of_last_activity = -1;
    }
}

static __forceinline unsigned long network_time_add_session_tick(unsigned long session_time, unsigned long tick)
{
    return session_time + tick;
}

unsigned long network_session_time_get_time(const s_transport_secure_identifier *session_id)
{
    unsigned long result = 0;
    c_network_session_manager *session_manager = network_time_globals.session_manager;
    if (session_manager != 0) {
        c_network_session *session = session_manager->get_session(session_id);
        if (session != 0 && session->time_exists()) {
            result = network_time_add_session_tick(session->m_creation_time, GetTickCount());
        }
    }
    return result;
}
