#ifndef SAVED_GAMES_GAME_CONTENT_TYPES_H
#define SAVED_GAMES_GAME_CONTENT_TYPES_H

enum e_game_content_type
{
    _game_content_type_unknown = -1,
    _game_content_type_savegame = 0,
    _game_content_map_variant = 1,
    _game_content_personal_files = 2,
    _game_content_game_variant_ctf = 3,
    _game_content_game_variant_slayer = 4,
    _game_content_game_variant_oddball = 5,
    _game_content_game_variant_king = 6,
    _game_content_game_variant_juggernaut = 7,
    _game_content_game_variant_territories = 8,
    _game_content_game_variant_assault = 9,
    _game_content_game_variant_vip = 10,
    _game_content_game_variant_infection = 11,
    _game_content_saved_film = 12,
    _game_content_saved_film_clip = 13,
    _game_content_saved_screen_shot = 14,
    k_number_of_game_content_types = 15
};

enum e_saved_game_file_type;

e_game_content_type saved_game_file_type_to_game_content_type(e_saved_game_file_type saved_game_file_type);

#endif
