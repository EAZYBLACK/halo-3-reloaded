#ifndef NETWORKING_ONLINE_ONLINE_SESSION_RESULTS_TYPES_H
#define NETWORKING_ONLINE_ONLINE_SESSION_RESULTS_TYPES_H

#include <xtl.h>
#include "networking/transport/transport_security_types.h"

struct s_online_session_search_result
{
    wchar_t session_name[32];
    union
    {
        XSESSION_INFO info;
        s_transport_session_description description;
    };
    unsigned long open_public_slots, open_private_slots, filled_public_slots, filled_private_slots;
    long property_count;
    XUSER_PROPERTY properties[3];
    long context_count;
    XUSER_CONTEXT contexts[2];
};
typedef char online_session_description_size[(sizeof(XSESSION_INFO) == sizeof(s_transport_session_description)) ? 1 : -1];

struct s_online_session_search_results { unsigned long result_count; s_online_session_search_result results[50]; };

#endif
