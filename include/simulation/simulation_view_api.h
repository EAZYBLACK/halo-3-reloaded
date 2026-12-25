#ifndef SIMULATION_SIMULATION_VIEW_API_H
#define SIMULATION_SIMULATION_VIEW_API_H

struct s_game_state_compressed_buffer;

extern "C" bool game_state_compressor_game_state_get_compressed(
    s_game_state_compressed_buffer *context, long unused, unsigned long flags, void **buffer_out, unsigned long *size_out);
extern "C" long k_synchronous_client_catchup_maximum_item_size;

#endif // SIMULATION_SIMULATION_VIEW_API_H
