#ifndef NETWORKING_SESSION_NETWORK_QUALITY_H
#define NETWORKING_SESSION_NETWORK_QUALITY_H

#include <stddef.h>

struct s_network_quality_data
{
    long probes_sent;
    long probes_received;
    long ping_msec_minimum;
    long ping_msec_median;
    long bandwidth_upstream_bps;
    long bandwidth_downstream_bps;
    long words18[2];
};

typedef char network_quality_downstream_offset[(offsetof(s_network_quality_data, bandwidth_downstream_bps) == 0x14) ? 1 : -1];
typedef char network_quality_size[(sizeof(s_network_quality_data) == 0x20) ? 1 : -1];

#endif // NETWORKING_SESSION_NETWORK_QUALITY_H
