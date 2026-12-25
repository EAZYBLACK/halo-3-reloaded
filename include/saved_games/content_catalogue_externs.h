#ifndef SAVED_GAMES_CONTENT_CATALOGUE_EXTERNS_H
#define SAVED_GAMES_CONTENT_CATALOGUE_EXTERNS_H

class c_content_catalogue;
struct s_content_item;
struct s_data_array;

extern "C" void content_catalogue_content_item_flush(c_content_catalogue *catalogue, long content_item_index, bool synchronous);
extern "C" void content_item_delete_container(s_content_item *item, bool synchronous);
extern "C" bool content_item_retrieve_saved_game_metadata_internal(s_content_item *content_item, bool synchronous);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, void *level);
extern "C" char *levels_get_path(long campaign_id, long map_id, char *path, long maximum_characters);
extern "C" char *levels_get_real_physical_path(long campaign_id, long map_id, char *path, long maximum_characters);
extern "C" void levels_get_multiplayer_map_ids(long *out_map_ids, long *in_out_count);

enum e_game_content_type;
#include "saved_games/content_catalogue_iteration.h"
#include "saved_games/content_catalogue_queries.h"

#endif // SAVED_GAMES_CONTENT_CATALOGUE_EXTERNS_H
