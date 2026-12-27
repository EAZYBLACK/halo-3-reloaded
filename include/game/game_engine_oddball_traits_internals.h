#ifndef GAME_GAME_ENGINE_ODDBALL_TRAITS_INTERNALS_H
#define GAME_GAME_ENGINE_ODDBALL_TRAITS_INTERNALS_H

#include "game/player_traits.h"
#include "game/game_engine_variant_definitions.h"
#include "game/game_engine_traits.h"
#include "game/game_engine_slayer.h"

class c_bitstream;
struct s_saved_game_item_metadata;

struct s_game_engine_slayer_variant_definition
{
    s_game_engine_base_variant_definition base;
    short team_scoring_setting;
    short score_to_win;
    signed char kill_points;
    signed char assist_points;
    signed char death_points;
    signed char suicide_points;
    signed char betrayal_points;
    signed char leader_killed_points;
    signed char elimination_points;
    signed char assassination_bonus_points;
    signed char headshot_bonus_points;
    signed char melee_bonus_points;
    signed char sticky_bonus_points;
    signed char splatter_bonus_points;
    signed char killing_spree_bonus_points;
    long leader_player_traits;
};

extern "C" void saved_game_item_metadata_encode(const s_saved_game_item_metadata *metadata, c_bitstream *packet);

#endif // GAME_GAME_ENGINE_ODDBALL_TRAITS_INTERNALS_H
