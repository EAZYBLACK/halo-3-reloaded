#ifndef NETWORKING_LIFE_CYCLE_SESSION_ADDRESS_STATE_TYPES_H
#define NETWORKING_LIFE_CYCLE_SESSION_ADDRESS_STATE_TYPES_H

#include "memory/data_types.h"
#include "networking/life_cycle_qos_request_types.h"

struct s_qos_listener_data { bool logged_initial; unsigned long update_time; s_transport_qos_listener_stats qos_listener_stats; };

#endif // NETWORKING_LIFE_CYCLE_SESSION_ADDRESS_STATE_TYPES_H
