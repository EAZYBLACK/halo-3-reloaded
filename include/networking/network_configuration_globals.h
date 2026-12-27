#ifndef NETWORKING_NETWORK_CONFIGURATION_GLOBALS_H
#define NETWORKING_NETWORK_CONFIGURATION_GLOBALS_H

#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"
#include <stddef.h>

// The download of the network configuration file and what became of it.
// TU2: the stored buffer grew by the configuration's 0xa24 bytes, 7909 -> 10505 (these fields moved 0x2584 -> 0x2fa8).
struct c_network_configuration_globals
{
    c_http_blf_simple_downloader<s_network_configuration> downloader;
    bool last_download_failed;
    bool has_downloaded_network_configuration;
    long attempt_index;
};

typedef char network_configuration_globals_size[(sizeof(void *) != 4 || sizeof(c_network_configuration_globals) == 0x2fb0) ? 1 : -1];
typedef char network_configuration_globals_failed_offset[(sizeof(void *) != 4
    || offsetof(c_network_configuration_globals, last_download_failed) == 0x2fa8) ? 1 : -1];

#endif // NETWORKING_NETWORK_CONFIGURATION_GLOBALS_H
