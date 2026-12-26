#ifndef SIMULATION_SIMULATION_UPDATE_METADATA_H
#define SIMULATION_SIMULATION_UPDATE_METADATA_H

// bits of s_simulation_update_metadata::flags
enum e_simulation_update_metadata_flags
{
    _simulation_update_from_local_simulation_bit = 0,
    _simulation_update_from_synchronous_update_bit,
    _simulation_update_from_saved_film_bit
};

struct s_simulation_update_metadata
{
    unsigned short flags;
    int saved_film_position;
    int saved_film_tick;
    s_simulation_update_metadata() : flags(0) {}
};

typedef char simulation_update_metadata_size[(sizeof(s_simulation_update_metadata) == 12) ? 1 : -1];

#endif
