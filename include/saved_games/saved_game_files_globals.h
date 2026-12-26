#include "tag_files/files.h"
#ifndef SAVED_GAMES_SAVED_GAME_FILES_GLOBALS_H
#define SAVED_GAMES_SAVED_GAME_FILES_GLOBALS_H
#include "main/game_preferences_types.h"

#include "saved_games/saved_game_files_context_types.h"
#include "saved_games/game_state_lock.h"
#include "interface/game_tag_parser.h"
#include "interface/user_interface_error_manager.h"

// bits of s_saved_game_files_globals::flags
enum e_saved_game_flags
{
    _last_game_film_saved_by_user_bit = 0,
    k_saved_game_flags_count
};

struct s_saved_game_files_globals
{
    long flags;
    s_saved_game_file_text_parser_input saved_game_file_text_parse_data;
    c_magic_string_game_tag_parser parsers[4];
};

extern "C" s_saved_game_files_globals g_saved_game_files_globals;

extern "C" signed char g_saved_games_uniqify_seed_dirty;
extern "C" long g_saved_games_uniqify_seed[];
extern "C" char g_global_preferences_storage[];
extern "C" s_game_state_proc_globals g_game_state_proc_globals;

#include "saved_games/saved_film_storage.h"

#endif // SAVED_GAMES_SAVED_GAME_FILES_GLOBALS_H
