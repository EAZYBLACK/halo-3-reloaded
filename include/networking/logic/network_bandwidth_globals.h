#ifndef NETWORKING_LOGIC_NETWORK_BANDWIDTH_GLOBALS_H
#define NETWORKING_LOGIC_NETWORK_BANDWIDTH_GLOBALS_H

#include <stddef.h>

class c_network_observer;
struct s_bandwidth_configuration;
struct s_network_bandwidth_persistent_data {
  long qos_sample_count;
  long qos_sample_bps[8];
  long bandwidth_measurement_count;
  long bandwidth_measurement_successful_bps[8];
  long bandwidth_measurement_unsafe_bps[8];
  long bandwidth_dispute_count;
};


struct s_network_bandwidth_globals
{
    bool initialized;
    c_network_observer *observer;
    s_bandwidth_configuration *configuration;
    s_network_bandwidth_persistent_data *history;
    bool online_environment;
    bool tracking_bandwidth;
    bool in_game;
    long tracking_start_timestamp;
    bool estimate_based_on_measurement;
    long estimated_bps;
    long estimated_max_machine_count;
};

typedef char bandwidth_globals_size[(sizeof(void *) != 4 || ((sizeof(s_network_bandwidth_globals) == 0x24))) ? 1 : -1];
typedef char bandwidth_globals_observer_offset[(sizeof(void *) != 4 || ((offsetof(s_network_bandwidth_globals, observer) == 4))) ? 1 : -1];
typedef char bandwidth_globals_tracking_start_timestamp_offset[(sizeof(void *) != 4 || ((offsetof(s_network_bandwidth_globals, tracking_start_timestamp) == 0x14))) ? 1 : -1];
typedef char estimated_bps_globals_estimated_bps_offset[(sizeof(void *) != 4 || ((offsetof(s_network_bandwidth_globals, estimated_bps) == 0x1c))) ? 1 : -1];

extern "C" s_network_bandwidth_globals network_bandwidth_globals;

#endif
