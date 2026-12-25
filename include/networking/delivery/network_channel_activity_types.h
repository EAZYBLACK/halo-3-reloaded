#ifndef NETWORKING_DELIVERY_NETWORK_CHANNEL_ACTIVITY_TYPES_H
#define NETWORKING_DELIVERY_NETWORK_CHANNEL_ACTIVITY_TYPES_H

enum e_network_channel_activity
{
    _network_channel_activity_send = 0,
    _network_channel_activity_send_sequenced = 1,
    _network_channel_activity_send_voice = 2,
    _network_channel_activity_receive = 3,
    _network_channel_activity_receive_acknowledgement = 4,
    _network_channel_activity_receive_voice = 5
};

#endif // NETWORKING_DELIVERY_NETWORK_CHANNEL_ACTIVITY_TYPES_H
