#ifndef SAVED_GAMES_SAVED_FILM_RUNTIME_API_H
#define SAVED_GAMES_SAVED_FILM_RUNTIME_API_H

#include "shell/shell.h"

class c_physical_memory_allocation;
class c_gui_error_manager;
class c_synchronized_long;
class c_saved_film_scratch_memory;
struct s_saved_film_history_archive_record;
struct s_game_state_compressed_buffer;

extern c_physical_memory_allocation g_saved_film_allocator;
extern "C" c_saved_film_scratch_memory g_saved_film_scratch_memory;
extern "C" bool game_state_compressor_game_state_get_compressed(s_game_state_compressed_buffer *buffer, long run_save_procs, unsigned long compression_level,
	void **compressed_game_state_out, unsigned long *compressed_size_out);
extern "C" unsigned char game_state_compressor_game_state_get_compressed_from_buffer(s_game_state_compressed_buffer *, unsigned long, const void *, unsigned long, void **, unsigned long *);
extern "C" long saved_film_history_record_manager_get_closest_record_less_than_tick(s_saved_film_history_archive_record *entries, long film_tick, bool chapters_only);
extern "C" void *gui_error_manager_get_error(c_gui_error_manager *errors, e_controller_index controller_index, long error_name,
	const wchar_t *custom_message);
extern "C" long saved_game_files_update_metadata(long controller_index, long content_item_index, const wchar_t *display_name,
	const wchar_t *description, c_synchronized_long *success, c_synchronized_long *done);
extern "C" void saved_film_manager_notify_reverted_gamestate_loaded(long history_record_index, long update_number, const void *gamestate, long gamestate_size);

#endif
