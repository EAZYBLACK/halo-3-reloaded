#ifndef SAVED_GAMES_SAVED_FILM_SNIPPET_H
#define SAVED_GAMES_SAVED_FILM_SNIPPET_H

// Functions defined in tu/blamlibxbox/saved_film_snippet.cpp that other units call.

void saved_film_manager_perform_revert(void *set_director_state_out);

struct s_saved_film_history_archive_record;

extern "C" unsigned char saved_film_snippet_stop_recording(void);

extern "C" void saved_film_manager_notify_reverted_gamestate_loaded(long history_record_index, long update_number, const void *gamestate, long gamestate_size);
extern "C" long saved_film_history_record_manager_get_current_working_record_index(s_saved_film_history_archive_record *markers);
extern "C" long saved_film_history_record_manager_get_closest_record_less_than_tick(s_saved_film_history_archive_record *markers, long film_tick, bool chapters_only);

#endif // SAVED_GAMES_SAVED_FILM_SNIPPET_H
