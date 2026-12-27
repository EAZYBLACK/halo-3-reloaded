#ifndef GAME_GAME_SKULLS_H
#define GAME_GAME_SKULLS_H

#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"

enum e_campaign_skulls_secondary
{
    _campaign_skull_secondary_assassin = 0,
    _campaign_skull_secondary_blind,
    _campaign_skull_secondary_superman,
    _campaign_skull_secondary_grunt_birthday_party,
    _campaign_skull_secondary_IWHBYD,
    k_campaign_skull_secondary_count
};

static __forceinline int skull_out_of_range(int skull, int count)
{
    if ((skull < 0)) return 1;
    if ((skull >= count)) return 1;
    return 0;
}

static __forceinline bool game_secondary_skull_is_active(long skull)
{
    unsigned long skulls = tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_active_secondary_skulls : 0;
    return ((skulls >> skull) & 1) != 0;
}

#endif // GAME_GAME_SKULLS_H
