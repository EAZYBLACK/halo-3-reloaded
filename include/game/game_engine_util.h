#ifndef GAME_GAME_ENGINE_UTIL_H
#define GAME_GAME_ENGINE_UTIL_H

#include "game/weapon_set_types.h"

// Functions defined in tu/blamlibxbox/game_engine_util.cpp.

class c_game_engine;
struct s_game_engine_event_data;
struct s_player_appearance;
union real_rgb_color;
enum e_game_team;
template<long k_maximum_count> class c_static_wchar_string;

void game_engine_get_universal_string(long string, c_static_wchar_string<256> *text);
void game_engine_get_change_colors(long player_index, const s_player_appearance *appearance, e_game_team team, real_rgb_color *change_colors, bool *custom_colors);

const c_game_engine *current_game_engine(void);
void build_multiplayer_string(long player_index, wchar_t const * raw_string,
    struct s_game_engine_event_data const * event_data, long buffer_size, wchar_t * buffer);
#include "game/game_engine_events.h"

enum
{
    _game_engine_editor_biped_object = 0,
    _game_engine_editor_helper_object,
    _game_engine_game_object_ball,
    _game_engine_game_object_flag,
    _game_engine_game_object_bomb,
    _game_engine_game_object_influence_area,
    k_game_engine_game_object_count
};
short game_engine_get_multiplayer_weapon_selection_absolute_index(long weapon_name);
long game_engine_get_multiplayer_weapon_selection_name(short absolute_index);
long game_engine_get_game_object_definition_index(long game_object_index);
long game_engine_get_carried_multiplayer_weapon_index(long player_index, long multiplayer_type);
long player_get_composite_score(long player_index);
long game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index(short absolute_index, e_weapon_set weapon_set);
long parse_multiplayer_string_token(long player_index, const wchar_t *token, long token_length,
    const s_game_engine_event_data *event_data, wchar_t *destination, long available_characters_to_write);

struct s_lookup { int key; int value; int bit; };
extern "C" s_lookup g_game_engine_medal_events[];
extern "C" unsigned short game_engine_get_available_teams(void);
#endif // GAME_GAME_ENGINE_UTIL_H
