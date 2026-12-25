#ifndef GAME_GAME_ENGINE_TRAITS_H
#define GAME_GAME_ENGINE_TRAITS_H

#include "game/game_types.h"

// Functions defined in tu/blamlibxbox/game_engine_traits.cpp.

extern "C" void game_engine_social_options_copy(short *destination, const long *source);

class c_game_engine_base_variant;
struct s_game_engine_base_variant_definition;

extern "C" void game_engine_base_variant_set(
    c_game_engine_base_variant *variant, const s_game_engine_base_variant_definition *definition, e_game_engine_type engine_type);

extern "C" const short k_game_variant_score_time_values[];

class c_game_engine_map_override_options;
extern "C" void game_engine_map_override_options_copy(
    c_game_engine_map_override_options *destination, const c_game_engine_map_override_options *source);

#endif // GAME_GAME_ENGINE_TRAITS_H
