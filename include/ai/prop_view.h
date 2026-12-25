#ifndef AI_PROP_VIEW_H
#define AI_PROP_VIEW_H

#include "math/real_math_types.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/actor_type_grunt_types.h"
#include "objects/cluster_reference.h"
#include <stddef.h>

struct pursuit_location
{
    unsigned short type;
    s_cluster_reference static_cluster_ref;
    c_sector_ref sector_ref;
    c_ai_point3d position;
};

// Per-actor perception, pursuit and orphan tracking for a prop.
struct prop_view {
    short flags;
    short prop_class;
    short audibility;
    short ineffability;
    short line_of_sight;
    short visible_ticks;
    long last_perceived_time;
    long last_visible_time;
    long first_sighted_time;
    c_ai_point3d last_visible_position;
    real_vector3d actor_to_prop;
    signed char quantized_facing;
    long last_unreachable_time;
    long unassailable_reset_time;
    float awareness_of_me;
    float scariness;
    short advancing_ticks;
    short search_stage;
    union {
        unsigned short pursuit_location_type;
        s_pursuit_position pursuit_location;
        s_pursuit_position pursuit;
        struct pursuit_location location;
    };
    short orphan_visibility;
    short orphan_los;
    short orphan_lifespan_ticks;
    short orphan_inspection_ticks;
    union { real_vector3d orphan_hint_vector; real_point3d orphan_hint_vector_as_point; };
    short ticks_until_orphan;
    long orphaned_time;
    real_point3d last_new_position;
};
typedef char prop_view_size[(sizeof(prop_view) == 0x8c) ? 1 : -1];
typedef char pursuit_location_size[(sizeof(pursuit_location) == 0x18) ? 1 : -1];
typedef char pursuit_location_cluster_offset[(offsetof(pursuit_location, static_cluster_ref) == 2) ? 1 : -1];
typedef char pursuit_location_sector_offset[(offsetof(pursuit_location, sector_ref) == 4) ? 1 : -1];
typedef char pursuit_location_position_offset[(offsetof(pursuit_location, position) == 8) ? 1 : -1];
typedef char prop_view_unreachable_offset[(offsetof(prop_view, last_unreachable_time) == 0x38) ? 1 : -1];
typedef char prop_view_search_stage_offset[(offsetof(prop_view, search_stage) == 0x4a) ? 1 : -1];
typedef char prop_view_orphaned_time_offset[(offsetof(prop_view, orphaned_time) == 0x7c) ? 1 : -1];
typedef char prop_view_point_offset[(offsetof(prop_view, last_visible_position) == 0x18) ? 1 : -1];
typedef char prop_view_awareness_of_me_offset[(offsetof(prop_view, awareness_of_me) == 0x40) ? 1 : -1];
typedef char prop_view_pursuit_offset[(offsetof(prop_view, pursuit) == 0x4c) ? 1 : -1];
typedef char prop_view_orphan_hint_vector_offset[(offsetof(prop_view, orphan_hint_vector) == 0x6c) ? 1 : -1];
typedef char prop_view_sighting_offset[(offsetof(prop_view, last_new_position) == 0x80) ? 1 : -1];

#endif
