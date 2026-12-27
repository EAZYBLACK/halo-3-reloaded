#ifndef OBJECTS_LIGHT_DEFINITIONS_H
#define OBJECTS_LIGHT_DEFINITIONS_H

#include <stddef.h>
#include "math/function_definitions.h"

struct light_function {
    long input_string_id;
    long range_string_id;
    char spare_before_function[8];
    c_function_definition function;
};
// bits of light_definition::flags
enum
{
    _light_definition_shadow_casting_bit = 1,
    _light_definition_render_first_person_only_bit,
    _light_definition_render_third_person_only_bit,
    _light_definition_dont_render_splitscreen_bit,
    _light_definition_render_in_multiplayer_override_bit = 6,
    _light_definition_move_to_camera_in_first_person_bit,
    _light_definition_never_priority_cull_bit,
    _light_definition_affected_by_can_use_flashlights_bit
};

struct light_definition {
    unsigned long flags;
    short geometry_type;
    short pad6;
    float maximum_distance;
    float near_width;
    float height_scale;
    float field_of_view;
    light_function color;
    light_function intensity;
    char spare_before_gel_index[108-96];
    long gel_bitmap_index;
    float light_distance_diffusion;
    float light_angular_smoothness;
    float light_angular_ambient;
    float lifetime;
    char priority_near;
    char priority_far;
    char transition_bias;
    char spare_before_lens_flare_index[144-131];
    long lens_flare_index;
};

typedef char light_definition_size_check[(sizeof(light_definition) == 0x94) ? 1 : -1];
typedef char light_definition_gel_check[(offsetof(light_definition, gel_bitmap_index) == 0x6c) ? 1 : -1];
typedef char light_definition_simple_check[(offsetof(light_definition, light_distance_diffusion) == 0x70) ? 1 : -1];

#endif
