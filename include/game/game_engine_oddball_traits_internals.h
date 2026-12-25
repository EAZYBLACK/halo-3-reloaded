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
    short team_scoring;
    short score_to_win;
    signed char kill;
    signed char assist;
    signed char death;
    signed char suicide;
    signed char betrayal;
    signed char leader_killed;
    signed char elimination;
    signed char assassination;
    signed char headshot;
    signed char melee;
    signed char sticky;
    signed char splatter;
    signed char killing_spree;
    long leader_traits;
};

extern "C" void saved_game_item_metadata_encode(const s_saved_game_item_metadata *metadata, c_bitstream *packet);

#endif // GAME_GAME_ENGINE_ODDBALL_TRAITS_INTERNALS_H
