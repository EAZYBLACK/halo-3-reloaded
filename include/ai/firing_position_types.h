#ifndef AI_FIRING_POSITION_TYPES_H
#define AI_FIRING_POSITION_TYPES_H

#include <stddef.h>
#include "ai/firing_position_definition.h"
#include "ai/firing_position_ref.h"

struct firing_position {
 firing_position_definition *definition;
 union {
  firing_position_ref original_index;
  long reference;
  struct { short firing_position_index; unsigned short source_index; };
 };
 short line_of_sight;
 short pad0a;
 real_point3d position;
 float path_distance_from_actor;
 real_vector3d path_direction_from_actor;
 float path_distance_to_target;
 float path_closest_approach_to_target;
 float linear_distance_squared_to_target;
 real_vector3d path_direction_from_target;
 real_vector3d direction_from_target;
 bool valid;
 bool rejected;
 bool avoided;
 bool evaluated;
 float pre_preference;
 float pre_avoidance;
 union {
  float penalty;
  float score;
  float base_score;
 };
 union {
  float hide_score;
  float secondary_score;
 };
 bool perch_point;
 bool flight_point;
 bool goal_area;
 bool search_area;
 bool leader_area;
 bool two_sided_obstruction;
 short cornering;
 bool cornering_open;
 char pad69;
 short pad6a;
 c_ai_point3d marker_point;
 real_vector3d marker_alignment;
};

typedef char firing_position_original_index_offset[(sizeof(void *) != 4 || ((offsetof(firing_position, original_index) == 4))) ? 1 : -1];
typedef char firing_position_line_of_sight_offset[(sizeof(void *) != 4 || ((offsetof(firing_position, two_sided_obstruction) == 0x65))) ? 1 : -1];
typedef char firing_position_layout_size[(sizeof(void *) != 4 || sizeof(firing_position) == 0x88) ? 1 : -1];

#endif // AI_FIRING_POSITION_TYPES_H
