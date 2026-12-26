#ifndef NETWORKING_LOGIC_NETWORK_ARBITRATION_GLOBALS_TYPES_H
#define NETWORKING_LOGIC_NETWORK_ARBITRATION_GLOBALS_TYPES_H

#include "memory/data_types.h"
#include "networking/online/online_arbitration_types.h"
#include <stddef.h>

// values of s_network_arbitration_globals::arbitration_status
enum e_network_arbitration_status
{
    _network_arbitration_status_none = 0,
    _network_arbitration_status_registration_in_progress,
    _network_arbitration_status_registered,
    _network_arbitration_status_registration_failed,
    k_network_arbitration_status_count
};

struct s_network_arbitration_globals
{
    bool initialized;
    long arbitration_managed_session_index;
    long arbitration_status;
    s_arbitration_registration_result registration_result;
};

typedef char network_arbitration_globals_registration_result_offset[(offsetof(s_network_arbitration_globals, registration_result) == 16) ? 1 : -1];
typedef char network_arbitration_globals_size[(sizeof(s_network_arbitration_globals) == 0x198) ? 1 : -1];

#endif // NETWORKING_LOGIC_NETWORK_ARBITRATION_GLOBALS_TYPES_H
