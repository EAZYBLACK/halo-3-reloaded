#ifndef SIMULATION_SIMULATION_VIEW_API_H
#define SIMULATION_SIMULATION_VIEW_API_H

struct c_game_state_compressor;

extern "C" bool game_state_compressor_game_state_get_compressed(
    c_game_state_compressor *context, long run_save_procs, unsigned long compression_level, void **compressed_game_state_out, unsigned long *compressed_size_out);
extern "C" long k_synchronous_client_catchup_maximum_item_size;

#endif // SIMULATION_SIMULATION_VIEW_API_H
