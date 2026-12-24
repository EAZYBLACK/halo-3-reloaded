#ifndef OBJECTS_LIGHT_DEFINITIONS_H
#define OBJECTS_LIGHT_DEFINITIONS_H

#include <stddef.h>
#include "math/function_definitions.h"

struct light_function_property {
    long input_string_id;
    long range_string_id;
    char spare_before_function[8];
    c_function_definition function;
};
struct light_definition {
    unsigned long flags;
    short geometry_type;
    short pad6;
    float maximum_distance;
    float near_width;
    float height_scale;
    float field_of_view;
    light_function_property color;
    light_function_property intensity;
    char spare_before_gel_index[108-96];
    long gel_index;
    float light_distance_diffusion;
    float light_angular_smoothness;
    float light_angular_ambient;
    float destroy_after;
    char priority_near;
    char priority_far;
    char transition_bias;
    char spare_before_lens_flare_index[144-131];
    long lens_flare_index;
};

typedef char light_definition_size_check[(sizeof(light_definition) == 0x94) ? 1 : -1];
typedef char light_definition_gel_check[(offsetof(light_definition, gel_index) == 0x6c) ? 1 : -1];
typedef char light_definition_simple_check[(offsetof(light_definition, light_distance_diffusion) == 0x70) ? 1 : -1];

#endif
