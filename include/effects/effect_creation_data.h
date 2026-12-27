#ifndef EFFECTS_EFFECT_CREATION_DATA_H
#define EFFECTS_EFFECT_CREATION_DATA_H

#include <stddef.h>
#include "effects/effect_creation_flags.h"
#include "effects/effect_datum.h"
#include "effects/effect_vector_types.h"

struct collision_result;
// bits of s_effect_creation_data::overload_behavior_flags
enum e_effect_overload_behavior_flags
{
    _effect_overload_behavior_do_not_create_sounds_bit = 0,
    k_effect_overload_behavior_count
};

struct s_effect_creation_data {
    union { long flags; c_flags_no_init<e_effect_creation_flags, unsigned long, 5> m_flags; };
    c_tag_index definition_index;
    long object_index;
    s_damage_owner damage_owner;
    unsigned char damage_reporting_info;
    long parent_particle_index;
    short node_index;
    short explicit_marker_index;
    long overload_behavior_flags;
    union { const real_point3d *position; const s_effect_vector *effect_vectors; };
    long effect_vector_count;
    real_vector3d translational_velocity;
    long input_marker_name;
    union { long scale_a_function_reference; struct { unsigned char scale_a_index; char state_a_padding[3]; }; };
    union { long scale_b_function_reference; struct { unsigned char scale_b_index; char state_b_padding[3]; }; };
    short change_color_reference;
    float scale_a;
    float scale_b;
    long color;
    long impulse_field;
    const real_point2d *impact_size;
    long breakable_surface_event_index;
    s_location location;
    const collision_result *collision;
    const real_plane3d *location_constraint_plane;
};

typedef char effect_creation_data_size[(sizeof(void *) != 4 || sizeof(s_effect_creation_data) == 0x70) ? 1 : -1];
typedef char effect_creation_data_object_offset[(offsetof(s_effect_creation_data, parent_particle_index) == 0x1c) ? 1 : -1];

#endif
