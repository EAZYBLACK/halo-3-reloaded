#ifndef NETWORKING_LOGIC_STORAGE_DYNAMIC_MATCHMAKING_HOPPER_STATISTICS_TYPES_H
#define NETWORKING_LOGIC_STORAGE_DYNAMIC_MATCHMAKING_HOPPER_STATISTICS_TYPES_H

// dynamic_hopper_statistics.bin: how many people are online, and in each playlist.
struct s_dynamic_matchmaking_hopper_statistics
{
    long total_online_population;
    struct s_hopper_population_entry
    {
        long hopper_id;
        long hopper_population;
    } hoppers[32];
};

typedef char dynamic_hopper_statistics_size[(sizeof(s_dynamic_matchmaking_hopper_statistics) == 0x104) ? 1 : -1];

#endif // NETWORKING_LOGIC_STORAGE_DYNAMIC_MATCHMAKING_HOPPER_STATISTICS_TYPES_H
