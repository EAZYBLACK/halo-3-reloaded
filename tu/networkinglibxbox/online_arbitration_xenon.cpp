// networkinglibxbox/online_arbitration_xenon.obj: from the records 0x407e60 0x407e70 0x407ef0
// @flags /TP /O2 /Oc
#define NOD3D
#include <xtl.h>
#include <string.h>
#include "networking/online/online_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/online/online_arbitration_xenon.h"
#include "networking/online/online_arbitration_types.h"

s_online_arbitration_globals g_online_arbitration_globals;

// @address 0x41e950 ?get_context_string@c_arbitration_overlapped_task@@UBAPBDXZ
const char *c_arbitration_overlapped_task::get_context_string() const
{
    return "arbitration";
}

// @address 0x41e960 ?start@c_arbitration_overlapped_task@@UAAKPAX@Z
unsigned long c_arbitration_overlapped_task::start(void *platform_handle)
{
    unsigned long results_buffer_size = sizeof(m_registration_result);
    unsigned long result = E_FAIL;
    if (online_is_connected_to_live())
    {
        void *session = m_session_handle;
        if (managed_session_handle_valid(session))
        {
            result = XSessionArbitrationRegister(session, 0, m_session_nonce,
                &results_buffer_size, (XSESSION_REGISTRATION_RESULTS *)m_registration_result, (XOVERLAPPED *)platform_handle);
        }
    }
    return result;
}

// @address 0x41e9e0 online_arbitration_registration_get_result
unsigned char online_arbitration_registration_get_result(s_arbitration_registration_result *arbitration_result_out)
{
    memset(arbitration_result_out, 0, sizeof(*arbitration_result_out));
    c_arbitration_overlapped_task *registration_task = g_online_arbitration_globals.arbitration_overlapped_task;
    XSESSION_REGISTRATION_RESULTS *registration_results = (XSESSION_REGISTRATION_RESULTS *)registration_task->m_registration_result;
    arbitration_result_out->registrant_count = 0;
    for (unsigned long machine_index = 0; machine_index < registration_results->wNumRegistrants; machine_index++)
    {
        const XSESSION_REGISTRANT *machine = &registration_results->rgRegistrants[machine_index];
        for (unsigned long user_index = 0; user_index < machine->bNumUsers; user_index++)
        {
            s_arbitration_registrant *registrant = &arbitration_result_out->registrants[arbitration_result_out->registrant_count];
            registrant->machine_id = machine->qwMachineID;
            registrant->trustworthiness = machine->bTrustworthiness;
            registrant->xuid = machine->rgUsers[user_index];
            arbitration_result_out->registrant_count++;
        }
    }
    return 1;
}
