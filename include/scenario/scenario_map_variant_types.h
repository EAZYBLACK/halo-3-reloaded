#ifndef SCENARIO_SCENARIO_MAP_VARIANT_TYPES_H
#define SCENARIO_SCENARIO_MAP_VARIANT_TYPES_H

#include "scenario/scenario_objects.h"
#include "objects/multiplayer_object_types.h"

// The same memory as s_scenario_multiplayer_object_properties (objects/multiplayer_object_types.h), seen the way the code here uses it.
struct s_scenario_object_placement {
    long game_engine_symmetric_placement;
    unsigned short game_engine_placement_flags;
    unsigned short team_designator;
    unsigned char spawn_order;
    unsigned char quota_minimum;
    signed char quota_maximum;
    signed char spawn_flags;
    unsigned short spawn_time_seconds;
    unsigned short abandoned_time_seconds;
    signed char remapping;
    unsigned char override_shape;
    unsigned char teleporter_channel;
    char spare_before_parent_name_index[3];
    short parent_name_index;
    char spare_before_boundary_width[8];
    float override_boundary_width_or_radius;
    float override_boundary_box_length;
    float override_boundary_positive_height;
    float override_boundary_negative_height;
    float respawn_weight;
    s_scenario_object_placement() : game_engine_placement_flags(0), spawn_flags(0) {}
};

// Placement tails shared by object_placement and scenario_map_variant.
// Each tail ends with shared multiplayer properties for units, equipment,
// scenery 0x80, crates 0x7c.
struct s_scenario_unit_placement
{
    s_scenario_object_permutation permutation;
    s_scenario_unit_datum unit;
    s_scenario_object_placement multiplayer;
};
struct s_scenario_equipment
{
    s_scenario_object_datum object;
    long equipment_flags;
    s_scenario_object_placement multiplayer;
};
struct s_scenario_scenery_placement
{
    s_scenario_scenery scenery;
    s_scenario_object_placement multiplayer;
};
struct s_scenario_crate_placement
{
    s_scenario_crate crate;
    s_scenario_object_placement multiplayer;
};
typedef char scenario_unit_multiplayer_offset[(offsetof(s_scenario_unit_placement, multiplayer) == 0x74) ? 1 : -1];
typedef char scenario_equipment_multiplayer_offset[(offsetof(s_scenario_equipment, multiplayer) == 0x58) ? 1 : -1];
typedef char scenario_scenery_multiplayer_offset[(offsetof(s_scenario_scenery_placement, multiplayer) == 0x80) ? 1 : -1];
typedef char scenario_crate_multiplayer_offset[(offsetof(s_scenario_crate_placement, multiplayer) == 0x7c) ? 1 : -1];
#endif
