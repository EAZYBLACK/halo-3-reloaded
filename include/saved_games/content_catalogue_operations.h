#ifndef INCLUDE_SAVED_GAMES_CONTENT_CATALOGUE_OPERATIONS_H
#define INCLUDE_SAVED_GAMES_CONTENT_CATALOGUE_OPERATIONS_H

#include "saved_games/game_content_types.h"
class c_content_catalogue;

extern "C" long content_catalogue_content_item_create(c_content_catalogue *catalogue, const wchar_t *display_name, const wchar_t *extra_display_metadata_text,
    long game_content_type, bool bind_to_profile, long maximum_size_bytes, bool immediate);
#include "saved_games/content_catalogue_flush.h"
extern "C" bool content_catalogue_content_item_get_directory_file_path(
    const c_content_catalogue *catalogue, long content_item_index, char *buffer, long buffer_size, long flag);
extern "C" long content_catalogue_content_item_overwrite(c_content_catalogue *catalogue, const wchar_t *display_name, const wchar_t *extra_display_metadata_text,
    e_game_content_type game_content_type, bool bind_to_profile, long maximum_size_bytes, long immediate);

#endif // INCLUDE_SAVED_GAMES_CONTENT_CATALOGUE_OPERATIONS_H
