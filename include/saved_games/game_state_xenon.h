#ifndef SAVED_GAMES_GAME_STATE_XENON_H
#define SAVED_GAMES_GAME_STATE_XENON_H

// Functions defined in tu/blamlibxbox/game_state_xenon.cpp.

void game_state_create_or_open_file(void);
extern "C" bool cached_map_file_open_for_running_off_dvd(long file_index, const char *path);
extern "C" char *cache_file_try_to_get_shared_resource_usage(const char *path);
extern "C" long cache_files_individual_map_size(const char *path);

struct s_cache_file_table_of_contents;
struct s_cache_file_header;

extern "C" bool cache_map_file_can_use_for_io(long file_index);
extern "C" bool cached_map_file_read_header(long file_index);
extern "C" bool cached_map_file_dependencies_loaded(const s_cache_file_header *snapshot, unsigned long *mismatch_mask);
extern "C" long cached_map_files_find_map(const char *path);

#endif // SAVED_GAMES_GAME_STATE_XENON_H
