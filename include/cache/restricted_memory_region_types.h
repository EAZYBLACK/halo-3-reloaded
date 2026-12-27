#ifndef CACHE_RESTRICTED_MEMORY_REGION_TYPES_H
#define CACHE_RESTRICTED_MEMORY_REGION_TYPES_H

// The parts of the game's memory that only one thread may write at a time.
enum e_restricted_memory_region
{
    k_game_state_header_region = 0,
    k_game_state_update_region,
    k_game_state_render_region,
    k_game_state_shared_region,
    k_global_render_data_region,
    k_total_restricted_memory_regions
};

#endif
