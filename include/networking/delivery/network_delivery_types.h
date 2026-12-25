#ifndef NETWORKING_DELIVERY_NETWORK_DELIVERY_TYPES_H
#define NETWORKING_DELIVERY_NETWORK_DELIVERY_TYPES_H

enum e_network_read_result
{
    _network_read_result_success,
    _network_read_result_premature_stop,
    _network_read_result_discard,
    _network_read_result_corrupt,
};

// Connection retirement reports delivery at 1/2/3; subsequent acknowledgement
// feedback is 4/5. The channel and observer consume those distinct events.
enum e_network_packet_event
{
    _network_packet_event_none,
    _network_packet_event_retired_acknowledged,
    _network_packet_event_retired,
    _network_packet_event_lost,
    _network_packet_event_acknowledged,
    _network_packet_event_acknowledged_after_lost,
};

#endif // NETWORKING_DELIVERY_NETWORK_DELIVERY_TYPES_H
