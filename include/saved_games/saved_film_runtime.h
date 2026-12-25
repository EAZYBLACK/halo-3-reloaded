#ifndef SAVED_GAMES_SAVED_FILM_RUNTIME_H
#define SAVED_GAMES_SAVED_FILM_RUNTIME_H

#include "shell/shell.h"

class c_async_double_buffer;
class c_saved_film;
struct game_options;
#ifdef HALO3_64BIT
struct s_file_reference;
#endif
struct s_simulation_camera_update;
struct simulation_update;

// Recording and playback operations shared with the simulation runtime.
extern "C" {
void saved_film_manager_close(void);
int saved_film_manager_get_snippet_state(void);
void saved_film_manager_handle_camera_update(int valid_camera_mask, const s_simulation_camera_update *camera_updates);
void saved_film_manager_update_seeking(long current_film_tick);
void saved_film_manager_playback_lock_set(float playback_game_speed, unsigned char locked);
bool saved_film_manager_snippets_available(void);
#ifdef HALO3_64BIT
bool saved_film_is_recording_to_file(const s_file_reference *file);
#endif
c_async_double_buffer *saved_film_history_buffer_acquire(void);
void saved_film_snippet_initialize_state(void);
void saved_film_snippet_get_camera_for_simulation_update(s_simulation_camera_update *camera_update_out);
bool saved_film_write_simulation_update(c_saved_film *film, const simulation_update *update);
bool saved_film_open_for_write(c_saved_film *film, const char *filename, const game_options *options, e_controller_index controller_index);
}

#endif // SAVED_GAMES_SAVED_FILM_RUNTIME_H
