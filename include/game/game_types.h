#ifndef GAME_GAME_TYPES_H
#define GAME_GAME_TYPES_H

// values of game_options::game_mode
enum e_game_mode
{
    _game_mode_none = 0,
    _game_mode_campaign,
    _game_mode_multiplayer,
    _game_mode_ui_shell,
    _game_mode_tool,
    k_game_mode_count
};

enum e_game_team
{
    _game_team_none = -1,

    // the sides of a campaign level
    _campaign_team_default = 0,
    _campaign_team_player,
    _campaign_team_human,
    _campaign_team_covenant,
    _campaign_team_flood,
    _campaign_team_sentinel,
    _campaign_team_heretic,
    _campaign_team_prophet,
    _campaign_team_guilty,
    _campaign_team_unused9,
    _campaign_team_unused10,
    _campaign_team_unused11,
    _campaign_team_unused12,
    _campaign_team_unused13,
    _campaign_team_unused14,
    _campaign_team_unused15,
    k_campaign_team_count,

    // the teams of a multiplayer game
    _multiplayer_team_first = 0,
    _multiplayer_team_red = _multiplayer_team_first,
    _multiplayer_team_blue,
    _multiplayer_team_green,
    _multiplayer_team_yellow,
    _multiplayer_team_purple,
    _multiplayer_team_orange,
    _multiplayer_team_brown,
    _multiplayer_team_grey,
    k_multiplayer_team_count,
    _multiplayer_team_last = k_multiplayer_team_count - 1,

    k_maximum_teams = k_campaign_team_count
};

enum e_multiplayer_team_designator {
    _multiplayer_team_designator_first = 0,
    _multiplayer_team_designator_defender = 0,
    _multiplayer_team_designator_attacker = 1,
    _multiplayer_team_designator_third_party = 2,
    _multiplayer_team_designator_fourth_party = 3,
    _multiplayer_team_designator_fifth_party = 4,
    _multiplayer_team_designator_sixth_party = 5,
    _multiplayer_team_designator_seventh_party = 6,
    _multiplayer_team_designator_eighth_party = 7,
    _multiplayer_team_designator_neutral = 8,
    k_multiplayer_team_designator_count = 9,
    _multiplayer_team_designator_invalid = 9
};

enum e_campaign_game_mode
{
    _campaign_game_mode_solo = 0,
    _campaign_game_mode_coop,
    k_campaign_game_mode_count
};

enum e_campaign_difficulty_level {
    _campaign_difficulty_level_easy = 0,
    campaign_difficulty_default = 0,
    _campaign_difficulty_level_normal = 1,
    _campaign_difficulty_level_hard = 2,
    _campaign_difficulty_level_impossible = 3,
    k_campaign_difficulty_levels_count = 4,
    campaign_difficulty_count = 5
};

enum e_campaign_id {
    _campaign_id_default = 1,
    _campaign_id_none = -1,
};

enum e_map_id {
    _map_id_mainmenu = 0x10231971,
    _map_id_first = 0xbbd,
    _map_id_none = -1,
};

enum e_game_engine_type {
    _game_engine_type_none = 0,
    _game_engine_type_ctf = 1,
    _game_engine_type_slayer = 2,
    _game_engine_type_oddball = 3,
    _game_engine_type_king = 4,
    _game_engine_type_sandbox = 5,
    _game_engine_type_vip = 6,
    _game_engine_type_juggernaut = 7,
    _game_engine_type_territories = 8,
    _game_engine_type_assault = 9,
    _game_engine_type_infection = 10,
    k_number_of_game_engine_types = 11
};

typedef char game_types_size_team[(sizeof(e_game_team) == 4) ? 1 : -1];
typedef char game_types_size_designator[(sizeof(e_multiplayer_team_designator) == 4) ? 1 : -1];
typedef char game_types_size_difficulty[(sizeof(e_campaign_difficulty_level) == 4) ? 1 : -1];
typedef char game_types_size_campaign_id[(sizeof(e_campaign_id) == 4) ? 1 : -1];
typedef char game_types_size_map_id[(sizeof(e_map_id) == 4) ? 1 : -1];
typedef char game_types_size_engine_type[(sizeof(e_game_engine_type) == 4) ? 1 : -1];

#endif // GAME_GAME_TYPES_H
