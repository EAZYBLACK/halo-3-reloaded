#ifndef SAVED_GAMES_SAVED_GAME_FILES_CONTEXT_TYPES_H
#define SAVED_GAMES_SAVED_GAME_FILES_CONTEXT_TYPES_H

struct s_saved_game_file_text_parser_input
{
    long user_index;
    const wchar_t *map_variant_name;
    const wchar_t *game_variant_name;
    const wchar_t *campaign_map_name;
    long campaign_difficulty;
};

#endif // SAVED_GAMES_SAVED_GAME_FILES_CONTEXT_TYPES_H
