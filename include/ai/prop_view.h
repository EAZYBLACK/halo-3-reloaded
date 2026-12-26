#ifndef AI_PROP_VIEW_H
#define AI_PROP_VIEW_H

#include "math/real_math_types.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/actor_type_grunt_types.h"
#include "objects/cluster_reference.h"
#include <stddef.h>

// bits of prop_view::flags
enum
{
    _actor_view_advancing_bit = 0,
    _actor_view_initiate_search_bit,
    _actor_view_initiate_presearch_bit,
    _actor_view_tried_to_presearch_bit,
    _actor_view_abandoned_search_bit,
    _actor_view_abandoned_search_restricted_bit,
    _actor_view_orphan_inspected_bit,
    _actor_view_last_new_position_valid_bit
};

// values of prop_view::quantized_facing
enum
{
    _prop_facing_direct = 0,
    _prop_facing_nearby,
    _prop_facing_central,
    _prop_facing_peripheral,
    _prop_facing_behind,
    NUMBER_OF_PROP_FACINGS
};

// values of prop_view::prop_class, actor_situation::highest_prop_class, prop_datum::prop_class
enum
{
    _prop_class_none = 0,
    _prop_class_dead_enemy,
    _prop_class_non_attacking_enemy,
    _prop_class_disregarded_orphan,
    _prop_class_inspected_orphan,
    _prop_class_uninspected_orphan,
    _prop_class_certain_orphan,
    _prop_class_visible_enemy,
    _prop_class_nearby_enemy,
    _prop_class_potentially_dangerous_enemy,
    _prop_class_dangerous_enemy,
    _prop_class_attacking_enemy,
    _prop_class_very_close_enemy,
    _prop_class_damaging_enemy,
    NUMBER_OF_PROP_CLASSES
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
    struct pursuit_location location;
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
typedef char prop_view_unreachable_offset[(offsetof(prop_view, last_unreachable_time) == 0x38) ? 1 : -1];
typedef char prop_view_search_stage_offset[(offsetof(prop_view, search_stage) == 0x4a) ? 1 : -1];
typedef char prop_view_orphaned_time_offset[(offsetof(prop_view, orphaned_time) == 0x7c) ? 1 : -1];
typedef char prop_view_point_offset[(offsetof(prop_view, last_visible_position) == 0x18) ? 1 : -1];
typedef char prop_view_awareness_of_me_offset[(offsetof(prop_view, awareness_of_me) == 0x40) ? 1 : -1];
typedef char prop_view_location_offset[(offsetof(prop_view, location) == 0x4c) ? 1 : -1];
typedef char prop_view_orphan_hint_vector_offset[(offsetof(prop_view, orphan_hint_vector) == 0x6c) ? 1 : -1];
typedef char prop_view_sighting_offset[(offsetof(prop_view, last_new_position) == 0x80) ? 1 : -1];

#endif
