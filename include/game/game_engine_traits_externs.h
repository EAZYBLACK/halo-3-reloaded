#ifndef GAME_GAME_ENGINE_TRAITS_EXTERNS_H
#define GAME_GAME_ENGINE_TRAITS_EXTERNS_H

#include "game/game_types.h"
#include "saved_games/saved_game_file_types.h"

class c_bitstream;
#include "saved_games/saved_game_item_metadata.h"

extern "C" void saved_game_item_metadata_initialize(s_saved_game_item_metadata *out, unsigned int controller_index, int file_type,
    const wchar_t *in_name, const wchar_t *in_description, unsigned __int64 unique_id, unsigned __int64 size_in_bytes);
e_saved_game_file_type game_engine_index_to_saved_game_file_type(e_game_engine_type game_engine_type);
extern "C" void saved_game_item_metadata_decode(void *metadata, c_bitstream *packet);
extern "C" const short k_game_engine_zone_variant_times[];

#endif // GAME_GAME_ENGINE_TRAITS_EXTERNS_H
