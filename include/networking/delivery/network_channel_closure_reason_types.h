#ifndef NETWORKING_DELIVERY_NETWORK_CHANNEL_CLOSURE_REASON_TYPES_H
#define NETWORKING_DELIVERY_NETWORK_CHANNEL_CLOSURE_REASON_TYPES_H

enum e_network_channel_closure_reason
{
    _network_channel_reason_none = 0,
    _network_channel_reason_link_destroyed,
    _network_channel_reason_link_refused_listening,
    _network_channel_reason_channel_deleted,
    _network_channel_reason_connect_request_timeout,
    _network_channel_reason_connect_refuse,
    _network_channel_reason_connect_reinitiated,
    _network_channel_reason_establish_timeout,
    _network_channel_reason_address_change,
    _network_channel_reason_destination_unreachable,
    _network_channel_reason_remote_closure,
    _network_channel_reason_connection_overflowed,
    _network_channel_reason_message_queue_overflowed,
    _network_channel_reason_observer_security_lost,
    _network_channel_reason_observer_owners_released,
    _network_channel_reason_observer_fatal_refusal,
    _network_channel_reason_observer_timeout,
    _network_channel_reason_observer_reset,
    _network_channel_reason_observer_reset_security,
    _network_channel_reason_test,
    k_network_channel_reason_count
};

#endif // NETWORKING_DELIVERY_NETWORK_CHANNEL_CLOSURE_REASON_TYPES_H
