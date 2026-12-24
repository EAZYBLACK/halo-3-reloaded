#ifndef SAVED_GAMES_GAME_STATE_LOCK_H
#define SAVED_GAMES_GAME_STATE_LOCK_H

#include "multithreading/synchronized_value.h"

struct s_game_state_proc_globals
{
    c_synchronized_long state;
    volatile unsigned long thread_inlock_token;
};

extern "C++" c_synchronized_long g_game_state_locked;

// Load and revert paths set this before callbacks run and clear it
// before unlocking resources (game_state_call_after_save_procs).
// The announcer stop callback must leave its game-state queue untouched then.

static __forceinline bool game_state_is_locked()
{
    return g_game_state_locked.value != 0;
}

#endif
