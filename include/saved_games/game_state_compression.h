#ifndef SAVED_GAMES_GAME_STATE_COMPRESSION_H
#define SAVED_GAMES_GAME_STATE_COMPRESSION_H

struct s_game_state_compressed_buffer;

extern "C" bool game_state_compressor_game_state_get_compressed_from_buffer(s_game_state_compressed_buffer *context, unsigned long flags, const void *gamestate,
    unsigned long gamestate_size, void **compressed_game_state_out, unsigned long *compressed_size_out);

#endif // SAVED_GAMES_GAME_STATE_COMPRESSION_H
