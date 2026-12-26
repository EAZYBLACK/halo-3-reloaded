#ifndef OBJECTS_OBJECT_AI_PROPERTIES_H
#define OBJECTS_OBJECT_AI_PROPERTIES_H

#include <stddef.h>
// bits of object_ai_properties::flags
enum
{
    _object_ai_properties_destroyable_cover_bit = 0,
    _object_ai_properties_pathfindable_on_destruction_bit,
    _object_ai_properties_dynamic_cover_bit,
    _object_ai_properties_non_flight_blocking_bit,
    _object_ai_properties_cover_no_radius_bit,
    _object_ai_properties_runtime_has_corner_markers_bit
};

// Shared tag element: path_obstacle_avoidance reads flags and size;
// actor_moving_ground reads the leap-jump speed at 0x0e.
struct object_ai_properties
{
    long flags;
    long type_name;
    // TagTool GameObject.AiProperty Padding0: H3 keeps 4 pad bytes here (Reach reuses them as InteractionName).
    char ai_type_name_padding[4];
    short ai_size;
    short leap_jump_speed;
};
typedef char object_ai_properties_size[(sizeof(object_ai_properties) == 0x10) ? 1 : -1];
typedef char object_ai_properties_jump_offset[(offsetof(object_ai_properties, leap_jump_speed) == 0x0e) ? 1 : -1];
#endif
