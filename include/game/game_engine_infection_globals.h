#ifndef GAME_GAME_ENGINE_INFECTION_GLOBALS_H
#define GAME_GAME_ENGINE_INFECTION_GLOBALS_H

class c_game_engine_infection_variant;
extern "C" c_game_engine_infection_variant *infection_variant;

#include "game/game_engine_area_set_types.h"
#include <stddef.h>

struct s_infection_bitvector {
    unsigned short bits;
    __forceinline bool test(long bit) const { return (bits & (1 << bit))!=0; }
    __forceinline void set(long bit,bool value) { if(value) bits |= 1 << bit; else bits &= ~(1 << bit); }
};

struct s_infection_globals
{
    union { unsigned short zombie_bitvector; s_infection_bitvector zombie_flags; };
    union { unsigned short first_zombie_bitvector; s_infection_bitvector first_zombie_flags; };
    long safe_haven_timer;
    union { unsigned short zombie_team_bitvector; s_infection_bitvector zombie_team_flags; };
    union { unsigned short players_in_safe_haven_bitvector; s_infection_bitvector players_in_safe_haven_flags; };
    c_area_set<c_area, 12> safe_havens;
    long zombie_kills[16];
    long human_kills[16];
    bool emitted_last_man_standing_event;
};
struct game_engine_infection_engine_globals
{
    char engine_state[0xe18c];
    s_infection_globals infection;
};

typedef char infection_state_havens_offset[(offsetof(s_infection_globals, safe_havens) == 0xc) ? 1 : -1];
typedef char infection_state_kills_offset[(offsetof(s_infection_globals, zombie_kills) == 0x4cc) ? 1 : -1];
typedef char infection_globals_state_offset[(offsetof(game_engine_infection_engine_globals, infection) == 0xe18c) ? 1 : -1];

#endif
