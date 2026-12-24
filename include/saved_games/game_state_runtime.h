#ifndef SAVED_GAMES_GAME_STATE_RUNTIME_H
#define SAVED_GAMES_GAME_STATE_RUNTIME_H

struct s_game_state_compressed_buffer;

extern "C" { void game_state_call_before_save_procs(int); }
extern "C" { void game_state_call_after_save_procs(long); }
extern "C" { int game_state_process_pending_changes(void); }
extern "C" { unsigned char game_state_compressor_game_state_decompress_buffer(s_game_state_compressed_buffer *state, int, int, int); }

#endif // SAVED_GAMES_GAME_STATE_RUNTIME_H
