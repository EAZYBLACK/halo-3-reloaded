#ifndef SAVED_GAMES_GAME_STATE_XENON_H
#define SAVED_GAMES_GAME_STATE_XENON_H

// Functions defined in tu/blamlibxbox/game_state_xenon.cpp.

void game_state_create_or_open_file(void);
extern "C" bool cached_map_file_open_for_running_off_dvd(long file_index, const char *path);
extern "C" char *cache_file_try_to_get_shared_resource_usage(const char *path);
extern "C" long cache_files_individual_map_size(const char *path);

struct s_xenon_game_state_globals;
struct s_cache_file_header;

extern "C" s_xenon_game_state_globals *game_state_xenon_get_globals(void);
extern "C" bool game_state_xenon_is_file_valid(long file_index);
extern "C" bool cached_map_file_read_header(long file_index);
extern "C" bool file_compare_last_modification_dates(const s_cache_file_header *snapshot, unsigned long *mismatch_mask);
extern "C" long cached_map_files_find_map(const char *path);
extern "C" void game_state_xenon_initialize_globals(void);

#endif // SAVED_GAMES_GAME_STATE_XENON_H
