#ifndef EFFECTS_SCREEN_EFFECT_DEFINITION_TYPES_H
#define EFFECTS_SCREEN_EFFECT_DEFINITION_TYPES_H

#include <stddef.h>
#include "effects/screen_effect_settings.h"
#include "math/function_definitions.h"
#include "tag_files/tag_types.h"

struct s_screen_effect_scalar_function
{
    c_function_definition function;
};

// One screen effect of a tag: how it fades with distance, time and viewing angle, and what it does at full strength.
struct s_single_screen_effect_definition
{
    // bits of s_single_screen_effect_definition::flags
    enum e_flags
    {
        _debug_disable_bit = 0,
        _allow_effect_outside_radius_bit,
        _first_person_only_bit,
        _third_person_only_bit,
        k_flag_count
    };

    float evaluate_falloff(float distance_world, float angle_radians, float time_seconds) const;

    long name;
    unsigned long flags;
    float radius;
    s_screen_effect_scalar_function distance_falloff;
    float lifetime;
    s_screen_effect_scalar_function time_falloff;
    s_screen_effect_scalar_function angle_falloff;
    s_screen_effect_settings settings;
};

struct s_area_screen_effect_definition
{
    struct { long count; TAG_POINTER(s_single_screen_effect_definition) address; } effects;
};

typedef char single_screen_effect_definition_lifetime_offset[(offsetof(s_single_screen_effect_definition, lifetime) == 0x20) ? 1 : -1];
typedef char single_screen_effect_definition_settings_offset[(offsetof(s_single_screen_effect_definition, settings) == 0x4c) ? 1 : -1];
typedef char single_screen_effect_definition_size[(sizeof(s_single_screen_effect_definition) == 0x84) ? 1 : -1];

#endif // EFFECTS_SCREEN_EFFECT_DEFINITION_TYPES_H
