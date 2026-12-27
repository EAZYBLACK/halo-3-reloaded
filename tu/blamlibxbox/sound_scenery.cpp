// blamlibxbox/sound_scenery.obj: from the records 0x577950
// @flags /TP /O2 /Oc
#include "objects/object_header.h"
#include "sound/sound_scenery.h"

struct s_scenario_sound_scenery {
    char object_placement[84];
    long volume_type;
    float height;
    float override_minimum_distance;
    float override_maximum_distance;
    float override_inner_cone_angle;
    float override_outer_cone_angle;
    real_decibel override_outer_cone_gain_db;
};
// @address 0x591718 ?sound_scenery_place@@YAXJPAUs_scenario_sound_scenery@@@Z
void sound_scenery_place(long object_index, s_scenario_sound_scenery *scenario_sound_scenery) {
    sound_scenery_datum *sound_scenery = OBJECT_GET(object_index, sound_scenery_datum, _object_mask_sound_scenery);
    sound_scenery->volume_type = scenario_sound_scenery->volume_type;
    sound_scenery->height = scenario_sound_scenery->height;
    sound_scenery->override_minimum_distance = scenario_sound_scenery->override_minimum_distance;
    sound_scenery->override_maximum_distance = scenario_sound_scenery->override_maximum_distance;
    sound_scenery->override_inner_cone_angle = scenario_sound_scenery->override_inner_cone_angle;
    sound_scenery->override_outer_cone_angle = scenario_sound_scenery->override_outer_cone_angle;
    sound_scenery->override_outer_cone_gain_db = scenario_sound_scenery->override_outer_cone_gain_db;
}
