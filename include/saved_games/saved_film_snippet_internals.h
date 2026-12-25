#ifndef SAVED_GAMES_SAVED_FILM_SNIPPET_INTERNALS_H
#define SAVED_GAMES_SAVED_FILM_SNIPPET_INTERNALS_H

#include "multithreading/synchronized_value.h"
#include "saved_games/saved_film_recording_types.h"

enum
{
    k_saved_film_history_record_count = 16
};

extern "C" void saved_film_manager_set_director_state(s_saved_film_manager_user_director_state *director_state);

extern "C" c_interlocked_long g_saved_film_snippet_tick;

#endif // SAVED_GAMES_SAVED_FILM_SNIPPET_INTERNALS_H
