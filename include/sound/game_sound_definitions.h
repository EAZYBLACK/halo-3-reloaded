#ifndef SOUND_GAME_SOUND_DEFINITIONS_H
#define SOUND_GAME_SOUND_DEFINITIONS_H

// Functions defined in tu/blamlibxbox/game_sound_definitions.cpp that other units call.

#include "sound/real_decibel.h"

// Shared default for scripted sound gain and distance overrides.
extern "C" const real_decibel k_scripted_sound_default_decibels;

struct real_decibel_volumes
{
    real_decibel v[4];
};

typedef char real_decibel_volumes_size[(sizeof(real_decibel_volumes) == 16) ? 1 : -1];

real_decibel pin_gain_db(real_decibel gain_db);
real_decibel real_gain_to_decibels(float gain);

#endif // SOUND_GAME_SOUND_DEFINITIONS_H
