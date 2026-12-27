#ifndef OBJECTS_SCENERY_H
#define OBJECTS_SCENERY_H

#include "objects/object_definitions.h"
#include "objects/object_datum.h"

// bits of _scenery_datum::flags
enum
{
    _scenery_self_animated_idle_bit = 0,
    _scenery_disconnected_from_physics_bit,
    _scenery_sky_visibility_bit,
    _scenery_non_collision_model_physics_bit
};

// values of _scenery_datum::pathfinding_policy
enum
{
    _pathfinding_policy_cut_out = 0,
    _pathfinding_policy_static,
    _pathfinding_policy_dynamic,
    _pathfinding_policy_none,
    k_scenery_pathfinding_count
};

struct _scenery_datum {
  object_datum object;
  long flags;
  unsigned short pathfinding_policy;
  long lightmap_object_index;
  long animation_relative_object_index;
};

typedef char scenery_pathfinding_policy_offset[
    (offsetof(_scenery_datum, pathfinding_policy) == 0x164) ? 1 : -1];

typedef char scenery_object_named_flags_offset[(offsetof(_scenery_datum, flags) == 0x160) ? 1 : -1];

typedef char scenery_lightmap_object_index_offset[(offsetof(_scenery_datum, lightmap_object_index) == 0x168) ? 1 : -1];

struct scenery_definition : _object_definition
{
    short pathfinding_policy;
    unsigned short flags;
    short lightmapping_policy;
};

typedef char scenery_definition_flags_offset[(offsetof(scenery_definition, flags) == 0xfa) ? 1 : -1];

// Functions defined in tu/objectslibxbox/scenery.cpp that other units call.

struct s_scenario_scenery;
void scenery_place(long scenery_index, s_scenario_scenery *scenario_scenery);

short scenery_animation_get_ticks_remaining_for_scripting(long scenery_index);
void scenery_animation_start_idle(long scenery_index);
bool scenery_animation_start_private(
    long scenery_index, long animation_graph_index, long animation_name_id, short frame_index,
    long relative_object_index, bool custom_animation, bool enable_looping);

#endif // OBJECTS_SCENERY_H
