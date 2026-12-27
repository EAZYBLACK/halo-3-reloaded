#ifndef SAVED_GAMES_SAVED_FILM_SCOREBOARD_H
#define SAVED_GAMES_SAVED_FILM_SCOREBOARD_H

#include "saved_games/saved_film_globals.h"
#include "saved_games/saved_film_tick.h"

static __forceinline long saved_film_scoreboard_playback_tick()
{
    return g_universal_saved_film_tick.peek();
}

// Whether the scoreboard message has been shown.
static __forceinline bool &saved_film_scoreboard_message_shown()
{
    return saved_film_manager_globals.ui_screen_active;
}

#endif
