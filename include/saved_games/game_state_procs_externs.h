#ifndef SAVED_GAMES_GAME_STATE_PROCS_EXTERNS_H
#define SAVED_GAMES_GAME_STATE_PROCS_EXTERNS_H



extern "C" { extern void (*g_game_state_after_save_procs[3])(long); }
extern "C" { extern void (*g_game_state_before_save_procs[4])(long); }

struct s_optional_cache_globals;
extern "C" {
extern volatile int g_game_state_render_fence;
extern s_optional_cache_globals g_optional_cache_globals;
}

#endif // SAVED_GAMES_GAME_STATE_PROCS_EXTERNS_H
