#ifndef OBJECTS_LIGHT_DATUM_H
#define OBJECTS_LIGHT_DATUM_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"

struct light_state {
    real_point3d position;
    real_point3d target_position;
    float offset_origin_distance;
    real_point3d offset_origin;
    real_vector3d forward;
    real_vector3d up;
};
typedef char light_state_size_check[(sizeof(light_state) == 0x40) ? 1 : -1];
typedef char light_state_forward_check[(offsetof(light_state, forward) == 0x28) ? 1 : -1];
// bits of light_datum::flags
enum
{
    _light_dynamic_bit = 0,
    _light_active_bit,
    _light_uses_ray_stepping_bit,
    _light_connected_to_map_bit,
    _light_has_duration_bit,
    _light_cinematic_only_bit,
    _light_created_from_structure_marker_bit
};

struct light_datum {
    short identifier;
    unsigned short flags;
    long definition_index;
    long scenario_light_index;
    long first_cluster_reference_index;
    long creation_time;
    real_point3d bounding_center;
    float bounding_radius;
    real_point3d lod_sphere_center;
    float lod_sphere_radius;
    real_point3d origin;
    s_location location;
    long attached_object_index;
    long object_function_reference;
    short object_attachment_index;
    short object_change_color_reference;
    long unattached_object_index;
    short object_node_index;
    short pad56;
    real_point3d node_relative_position;
    real_vector3d node_relative_forward;
    real_vector3d node_relative_up;
    union {
        struct {
            real_point3d position;
            real_point3d target_position;
            float offset_origin_distance;
            real_point3d offset_origin;
            real_vector3d forward;
            real_vector3d up;
        };
        light_state state;
    };
    float size_modifier;
    // Always 0.0 here and never read back. The March 2007 build computed a
    // parent-object dim factor into this slot, in code dead there and gone here.
    float fade;
    float maximum_scale;
    float current_scale;
    real_rgb_color color;
    float gel_translation_u;
    float gel_translation_v;
    // Always NONE (-1) from creation on; never read back, and no artifact names it.
    long precomputed_structure_visibility_block_index;
};

typedef char light_datum_size_check[(sizeof(light_datum) == 0xe4) ? 1 : -1];
typedef char light_datum_position_check[(offsetof(light_datum, position) == 0x7c) ? 1 : -1];
typedef char light_datum_color_check[(offsetof(light_datum, color) == 0xcc) ? 1 : -1];
typedef char light_datum_gel_offset_check[(offsetof(light_datum, gel_translation_u) == 0xd8) ? 1 : -1];

#endif
