#ifndef CACHE_MAP_MEMORY_CONFIGURATION_H
#define CACHE_MAP_MEMORY_CONFIGURATION_H

// How the current map's memory is laid out.
enum e_map_memory_configuration
{
    _map_memory_configuration_none,
    _map_memory_configuration_main_menu,
    _map_memory_configuration_multiplayer,
    _map_memory_configuration_multiplayer_saved_film,
    _map_memory_configuration_campaign,
    _map_memory_configuration_campaign_saved_film,
    _map_memory_configuration_campaign_epilogue,
    k_map_memory_configuration_count
};

#endif // CACHE_MAP_MEMORY_CONFIGURATION_H
