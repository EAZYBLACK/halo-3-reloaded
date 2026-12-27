#ifndef MAIN_LEVELS_H
#define MAIN_LEVELS_H

#include "cseries/async_types.h"
#include "game/game_types.h"

// Functions defined in tu/blamlibxbox/levels.cpp that other units call.

struct s_level_insertion_datum
{
    short identifier;
    short insertion_point_count;
    long map_id;
    wchar_t insertion_point_names[4][32];
    wchar_t insertion_point_descriptions[4][128];
    unsigned char insertion_point_initial_zone_set[4];
};
struct c_cache_file_resource_uber_location_table;
struct s_data_array;
struct s_level_datum;
struct s_blf_chunk_campaign;


extern "C" bool levels_try_and_get_campaign_insertion(long map_id, s_level_insertion_datum *insertion);
extern "C" long levels_get_campaign_id_from_path(const char *path);
extern "C" short levels_get_campaign_level_index(long campaign_id, long map_id);
extern "C" long levels_get_default_multiplayer_map_id(void);
extern "C" bool levels_get_multiplayer_map_is_allowed(long map_id);
extern "C" void levels_get_multiplayer_map_ids(long *out_map_ids, long *in_out_count);
extern "C" char *levels_get_path(long campaign_id, long map_id, char *path, long maximum_characters);
// TU2 (guessed names)
extern "C" char *levels_get_real_physical_path(long campaign_id, long map_id, char *path, long maximum_characters);
extern "C" char *levels_path_find_dlc_level_datum(const char *original_dlc_path, char *out_level_datum);
extern "C" bool levels_legendary_dlc_maps_available();
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, s_level_datum *level);
extern "C" unsigned char cache_file_resource_uber_location_table_usable_location(const c_cache_file_resource_uber_location_table *set, long location_index);
extern "C" void levels_get_campaign_map_ids(long campaign_id, long *out_map_ids, long *in_out_count);
extern "C" void levels_update(void);
struct s_levels_enumeration_task;
extern "C" e_async_completion levels_dvd_enumeration_callback(s_levels_enumeration_task *task);
extern "C" void levels_add_campaign_from_configuration_file(const s_blf_chunk_campaign *campaign_data, bool must_byte_swap, const char *source_directory_path, bool dlc_content);
e_map_id levels_get_campaign_next_map_id(e_campaign_id campaign_id, e_map_id map_id);

void levels_initialize_for_new_map();
void levels_dispose_from_old_map();

extern "C" void levels_initialize(void);
extern "C" void levels_dispose(void);
#endif // MAIN_LEVELS_H
