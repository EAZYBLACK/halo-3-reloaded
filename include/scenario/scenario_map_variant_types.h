#ifndef SCENARIO_SCENARIO_MAP_VARIANT_TYPES_H
#define SCENARIO_SCENARIO_MAP_VARIANT_TYPES_H

#include "scenario/scenario_objects.h"
#include "objects/multiplayer_object_types.h"

// Placement tails shared by object_placement and scenario_map_variant.
// Each tail ends with shared multiplayer properties for units, equipment,
// scenery 0x80, crates 0x7c.
struct s_scenario_unit_placement
{
    s_scenario_object_with_permutation permutation;
    s_scenario_unit_datum unit;
    s_scenario_multiplayer_object_properties multiplayer;
};
struct s_scenario_equipment
{
    s_scenario_object_datum object;
    long equipment_flags;
    s_scenario_multiplayer_object_properties multiplayer;
};
struct s_scenario_scenery_placement
{
    s_scenario_scenery scenery;
    s_scenario_multiplayer_object_properties multiplayer;
};
struct s_scenario_crate_placement
{
    s_scenario_crate crate;
    s_scenario_multiplayer_object_properties multiplayer;
};
typedef char scenario_unit_multiplayer_offset[(offsetof(s_scenario_unit_placement, multiplayer) == 0x74) ? 1 : -1];
typedef char scenario_equipment_multiplayer_offset[(offsetof(s_scenario_equipment, multiplayer) == 0x58) ? 1 : -1];
typedef char scenario_scenery_multiplayer_offset[(offsetof(s_scenario_scenery_placement, multiplayer) == 0x80) ? 1 : -1];
typedef char scenario_crate_multiplayer_offset[(offsetof(s_scenario_crate_placement, multiplayer) == 0x7c) ? 1 : -1];
#endif
