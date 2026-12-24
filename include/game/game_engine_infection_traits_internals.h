#ifndef GAME_GAME_ENGINE_INFECTION_TRAITS_INTERNALS_H
#define GAME_GAME_ENGINE_INFECTION_TRAITS_INTERNALS_H
#include "game/game_engine_base_variant.h"
#include "game/game_engine_variant_definitions.h"
#include "game/game_engine_traits.h"

// match: 0x27aad0, 0x27acc0: copy/set_from_definition storage holds the base
// variant, packed setting bytes, and four trait blocks.
struct s_infection_variant_storage
{
    c_game_engine_base_variant base;
    char base_padding[4];
    unsigned char flags;
    signed char safe_havens;
    signed char next_zombie;
    signed char initial_zombie_count;
    short safe_haven_movement_time;
    signed char points[6]; // zombie kill, infection, safe haven arrival, suicide, betrayal, last man bonus
    c_player_traits traits[4]; // zombie, first zombie, safe haven defender, last human
};
struct s_game_engine_infection_variant_definition
{
    s_game_engine_base_variant_definition base;
    unsigned long flags;
    short safe_havens_settings;
    short next_zombie_settings;
    short initial_zombie_count;
    short safe_haven_movement_time;
    signed char points[6]; // zombie kill, infection, safe haven arrival, suicide, betrayal, last man bonus
    long traits[4];
};
extern "C" {
void game_engine_infection_variant_copy(s_infection_variant_storage *, const s_infection_variant_storage *);
void game_engine_infection_variant_set_from_definition(s_infection_variant_storage *, const s_game_engine_infection_variant_definition *);
}
#endif
