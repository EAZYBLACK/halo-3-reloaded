#ifndef SAVED_GAMES_SAVED_GAME_FILES_METADATA_H
#define SAVED_GAMES_SAVED_GAME_FILES_METADATA_H

#include "saved_games/saved_game_item_metadata.h"

extern "C" void saved_game_item_metadata_initialize_from_current_game_settings(s_saved_game_item_metadata *out, unsigned int controller_index, int file_type,
    const wchar_t *in_name, const wchar_t *in_description, unsigned __int64 size_in_bytes);

#endif
