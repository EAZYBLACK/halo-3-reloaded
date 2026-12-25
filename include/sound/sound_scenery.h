#ifndef SOUND_SOUND_SCENERY_H
#define SOUND_SOUND_SCENERY_H

#include "objects/object_datum.h"
#include "sound/game_sound_definitions.h"

// Functions defined in tu/blamlibxbox/sound_scenery.cpp.

struct s_scenario_sound_scenery;

struct sound_scenery_datum
{
    object_datum object;
    long volume_type;
    float height;
    float override_minimum_distance;
    float override_maximum_distance;
    float override_inner_cone_angle;
    float override_outer_cone_angle;
    real_decibel override_outer_cone_gain_db;
};

void sound_scenery_place(long object_index, s_scenario_sound_scenery *scenario_sound_scenery);

#endif // SOUND_SOUND_SCENERY_H
