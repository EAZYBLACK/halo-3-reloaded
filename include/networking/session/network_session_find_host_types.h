#ifndef NETWORKING_SESSION_NETWORK_SESSION_FIND_HOST_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_FIND_HOST_TYPES_H

struct s_network_session_find_host
{
    long selected_host : 5;
    long secondary_host : 5;
    long all_potential_hosts_connected : 1;
    long potential_good_host : 1;
    long unused : 4;
    long potential_host_mask : 16;
};

typedef char network_session_find_host_size[(sizeof(void *) != 4 || sizeof(s_network_session_find_host) == 4) ? 1 : -1];

#endif // NETWORKING_SESSION_NETWORK_SESSION_FIND_HOST_TYPES_H
