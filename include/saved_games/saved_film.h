#ifndef SAVED_GAMES_SAVED_FILM_H
#define SAVED_GAMES_SAVED_FILM_H

#include "shell/shell.h"
#include "saved_games/saved_film_runtime.h"
#include "saved_games/saved_film_work_types.h"

// Functions defined in tu/blamlibxbox/saved_film.cpp.

long saved_film_manager_get_ticks_remaining(void);
void saved_film_manager_notify_gamestate_load(void);

enum e_map_memory_configuration;
class c_async_double_buffer;
struct s_simulation_camera_update;
struct c_screenshots_uploader;
class c_saved_film_scratch_memory;

extern "C" long global_preferences_get_xbox_live_private_privacy_setting(void);
extern "C" void saved_film_delete_crash_reports(void);
extern "C" void saved_film_manager_initialize(void);
extern "C" bool saved_film_manager_film_valid(long controller_index, const char *film_name);
extern "C" bool saved_film_manager_set_playback_game_speed(float game_speed);
extern "C" void saved_film_manager_request_revert(int desired_revert_type);
extern "C" void saved_film_manager_commit_snippet_autoname(long controller_index);
extern "C" void saved_film_manager_delete_current_snippet(void);
int saved_film_manager_get_snippet_start_tick(void);
extern "C" bool saved_film_manager_load_pending_gamestate_to_compressor(void);
extern "C" bool saved_film_manager_can_revert(int desired_revert_type);
extern "C" void saved_film_manager_clear_playback_state(void);
extern "C" unsigned long saved_film_manager_has_pending_global_state_change(void);
extern "C" void screenshots_uploader_end_screenshot_upload(c_screenshots_uploader *playback);
extern "C" bool saved_film_history_ready_for_revert_or_reset(void);
extern "C" void saved_film_history_notify_initial_gamestate_loaded(void);
extern "C" int saved_film_history_get_target_record_index_by_revert_type(int revert_type);
extern "C" void saved_film_history_initialize_internal(void);
extern "C" void saved_film_manager_start_recording_snippet(void);
extern "C" bool saved_film_snippet_preview_start(void);
extern "C" void saved_film_manager_end_film_internal(void);
extern "C" void screenshots_uploader_update(c_screenshots_uploader *unused);
extern "C" void saved_film_manager_set_reproduction_enabled(bool reproduction_enabled);
extern "C" void saved_film_manager_load_pending_gamestate();
extern "C" void saved_film_manager_update(void);
extern "C" bool saved_film_history_revert_internal(long target_record_index);

class c_saved_film;
struct s_saved_film_history_archive_record;
struct simulation_update;

extern "C" int saved_film_history_record_manager_chapter_count(const s_saved_film_history_archive_record *entries);
extern "C" bool saved_film_manager_film_is_ended(float *out_seconds_ago);
extern "C" unsigned char saved_film_manager_rewind_and_seek_to_film_tick(int film_tick, unsigned char seek_and_stop);
extern "C" bool saved_film_manager_revert_desired(void);
bool saved_film_manager_can_set_playback_control(void);
extern "C" wchar_t *levels_get_active_session_map_name(wchar_t *map_name_buffer, long maximum_characters);
extern "C" bool saved_film_manager_open_film_for_reading(long controller_index, const char *film_name);
extern "C" void screenshots_uploader_end_progress_spinner(c_screenshots_uploader *playback);
extern "C" bool saved_film_write_data(c_saved_film *film, const void *data, long data_size);
extern "C" bool saved_film_open_for_read(c_saved_film *film, const char *filename, long controller_index, bool disable_version_check);
extern "C" void saved_film_manager_memory_initialize(e_map_memory_configuration memory_configuration);
void saved_film_manager_memory_dispose(void);
extern "C" void screenshots_uploader_memory_initialize(e_map_memory_configuration memory_configuration);
extern "C" void screenshots_uploader_memory_dispose(void);
extern "C" s_saved_film_history_archive_record *saved_film_history_record_manager_get_new_working_record(s_saved_film_history_archive_record *entries, bool chapter);
extern "C" int saved_film_history_record_manager_get_closest_record_greater_than_tick(s_saved_film_history_archive_record *entries, int film_tick);
extern "C" int saved_film_history_record_manager_evict_oldest_local_record(s_saved_film_history_archive_record *entries);
extern "C" void saved_film_snippet_dispose_virtual_keyboard_task(void);
extern "C" void dispose_progress_spinner_if_active(void);
extern "C" void saved_film_manager_write_simulation_update(const simulation_update *update);
extern "C" void screenshots_uploader_start_progress_spinner(c_screenshots_uploader *playback, long unused);
extern "C" unsigned char saved_film_snippet_pad_camera_file_for_write_completion(void);
extern "C" unsigned char saved_film_read_gamestate(c_saved_film *film, long *update, void *compressed_game_state_buffer_out,
	long buffer_size, long *compressed_game_state_size_out, long *update_number_out);
extern "C" bool saved_film_manager_read_update(long *update_out);
extern "C" void saved_film_manager_commit_snippet_keyboard(e_controller_index controller_index);

struct game_options;
class c_physical_memory_allocation;
template<long> class c_static_wchar_string;

extern "C" bool saved_film_manager_should_record_film(const game_options *options);
extern "C" void saved_film_snippet_build_auto_name(long controller_index, c_static_wchar_string<16> *snippet_name_out);
extern "C" void saved_film_snippet_build_auto_description(long controller_index, c_static_wchar_string<128> *snippet_description_out);
extern c_physical_memory_allocation g_saved_film_memory_allocator;

class c_allocation_base;
#include "bink/bink_sdk.h"

extern "C" c_screenshots_uploader *g_screenshots_uploader;
extern "C" void saved_film_manager_get_director_state(void *director_state_out);

extern "C" void screenshots_uploader_dispose_from_old_map(void);
#endif // SAVED_GAMES_SAVED_FILM_H
