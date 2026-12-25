#ifndef SAVED_GAMES_CONTENT_ITEM_STORAGE_H
#define SAVED_GAMES_CONTENT_ITEM_STORAGE_H
#include "saved_games/content_catalogue_types.h"
extern s_content_catalogue_globals g_content_catalogue_globals;
extern "C" long content_catalogue_content_item_create(c_content_catalogue *catalogue, const wchar_t *display_name, const wchar_t *extra_display_metadata_text,
    long game_content_type, bool bind_to_profile, long maximum_size_bytes, bool immediate);
#endif
