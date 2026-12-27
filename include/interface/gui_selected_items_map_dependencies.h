#include "interface/gui_selected_item_metadata.h"
#include "saved_games/content_catalogue_iteration.h"
#ifndef INCLUDE_INTERFACE_GUI_SELECTED_ITEMS_MAP_DEPENDENCIES_H
#define INCLUDE_INTERFACE_GUI_SELECTED_ITEMS_MAP_DEPENDENCIES_H

#include "memory/static_arrays.h"
struct s_data_array;
struct s_level_datum;
struct s_saved_game_item_metadata;
class c_content_catalogue;
extern "C" bool ui_saved_game_item_metadata_get_metadata_text(const void *metadata, long line_name, c_static_wchar_string<1024> *text);
extern "C" bool levels_get_multiplayer_map_is_allowed(long map_id);
extern "C" void levels_get_multiplayer_map_ids(long *out_map_ids, long *in_out_count);
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, s_level_datum *level);
extern "C" bool content_catalogue_content_item_get_saved_game_metadata(const c_content_catalogue *catalogue,
    long content_item_index, s_saved_game_item_metadata *out_metadata);


struct s_ui_saved_game_item_metadata;

#endif // INCLUDE_INTERFACE_GUI_SELECTED_ITEMS_MAP_DEPENDENCIES_H
