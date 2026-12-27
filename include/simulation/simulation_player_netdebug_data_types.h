#ifndef SIMULATION_SIMULATION_PLAYER_NETDEBUG_DATA_TYPES_H
#define SIMULATION_SIMULATION_PLAYER_NETDEBUG_DATA_TYPES_H

// How well a player's connection is doing, as shown by the bars beside each name.
struct s_simulation_player_netdebug_data
{
    bool is_host;
    unsigned short host_estimated_bps;
    unsigned short host_transmission_rate;
    unsigned short host_transmission_bps;
    unsigned short client_rtt_msec;
    unsigned short client_packet_rate;
    unsigned short client_bandwidth_bps;
    unsigned short client_packet_loss;
};
typedef char simulation_player_netdebug_data_size[(sizeof(s_simulation_player_netdebug_data) == 0x10) ? 1 : -1];

#endif // SIMULATION_SIMULATION_PLAYER_NETDEBUG_DATA_TYPES_H
