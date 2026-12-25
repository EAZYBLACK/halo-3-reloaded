#ifndef NETWORKING_SESSION_NETWORK_OBSERVER_H
#define NETWORKING_SESSION_NETWORK_OBSERVER_H

// Functions defined in tu/networkinglibxbox/network_observer.cpp.

class c_network_observer;
class c_network_session_membership;

#include "networking/session/network_observer_join_queries.h"
extern "C" bool network_join_is_any_join_in_progress(void);
extern "C" bool network_owner_entry_is_pending(c_network_session_membership *owner, long index);
extern "C" long network_observer_stream_balance_set_observer_bandwidth(c_network_observer *observer, long observer_index, long active_stream_count,
	long bandwidth_bps, long initial_bandwidth_bps, long maximum_bandwidth_bps, const char *who);
extern "C" long network_observer_stream_balance_all_stream_bandwidth(c_network_observer *observer, long total_used_upstream_bandwidth, long total_maximum_upstream_bandwidth, bool all_streams_are_maxed,
	bool some_stream_is_synchronous_joining, long active_stream_count, long simulation_stream_count, long load_bearing_stream_count, unsigned long streams_wants_to_grow, long streams_requires_initial_probe_count);

#endif // NETWORKING_SESSION_NETWORK_OBSERVER_H
