#ifndef SAVED_GAMES_GAME_STATE_RUNTIME_H
#define SAVED_GAMES_GAME_STATE_RUNTIME_H

struct c_game_state_compressor;

extern "C" { void game_state_call_before_save_procs(int); }
extern "C" { void game_state_call_after_save_procs(long); }
extern "C" { int main_game_change_update(void); }
extern "C" { unsigned char game_state_compressor_game_state_decompress_buffer(c_game_state_compressor *state, int, int, int); }

#endif // SAVED_GAMES_GAME_STATE_RUNTIME_H
