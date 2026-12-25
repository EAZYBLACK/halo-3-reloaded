#ifndef GAME_GAME_ENGINE_INFECTION_TRAITS_INTERNALS_H
#define GAME_GAME_ENGINE_INFECTION_TRAITS_INTERNALS_H
#include "game/game_engine_base_variant.h"
#include "game/game_engine_variant_definitions.h"
#include "game/game_engine_traits.h"
#include "game/game_engine_infection_variant.h"

struct s_game_engine_infection_variant_definition
{
    s_game_engine_base_variant_definition base;
    unsigned long flags;
    short safe_havens_settings;
    short next_zombie_settings;
    short initial_zombie_count;
    short safe_haven_movement_time;
    signed char zombie_kill_points;
    signed char infection_points;
    signed char safe_haven_arrival_points;
    signed char suicide_points;
    signed char betrayal_points;
    signed char last_man_bonus_points;
    long zombie_traits;
    long first_zombie_traits;
    long safe_haven_defender_traits;
    long last_human_traits;
};
#endif
