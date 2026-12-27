#ifndef SAVED_GAMES_SAVED_GAME_FILE_TYPES_H
#define SAVED_GAMES_SAVED_GAME_FILE_TYPES_H

enum e_saved_game_file_type
{
    k_saved_game_file_type_none = -1,
    _saved_game_campaign = 0,
    _saved_game_variant_ctf = 1,
    _saved_game_variant_slayer = 2,
    _saved_game_variant_oddball = 3,
    _saved_game_variant_king = 4,
    _saved_game_variant_juggernaut = 5,
    _saved_game_variant_territories = 6,
    _saved_game_variant_assault = 7,
    _saved_game_variant_infection = 8,
    _saved_game_variant_vip = 9,
    _saved_game_map_variant = 10,
    _saved_game_film = 11,
    _saved_game_film_clip = 12,
    _saved_game_screen_shot = 13,
    k_saved_game_file_type_count = 14,
    k_saved_game_file_type_any = 14,
    k_saved_game_file_type_any_game_variant = 15,
};

#endif // SAVED_GAMES_SAVED_GAME_FILE_TYPES_H
