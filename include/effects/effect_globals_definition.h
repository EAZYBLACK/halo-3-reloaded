#ifndef EFFECTS_EFFECT_GLOBALS_DEFINITION_H
#define EFFECTS_EFFECT_GLOBALS_DEFINITION_H

#include <stddef.h>
#include "tag_files/tag_types.h"

// The effect globals tag: how many of each kind of effect may exist, and how much of that room
// each priority may use so that important effects always find a place.

enum e_effect_holdback_type
{
    _effect_holdback_type_effect = 0,
    _effect_holdback_type_event = 1,
    _effect_holdback_type_location = 2,
    _effect_holdback_type_lightprobe = 3,
    _effect_holdback_type_effect_message = 4,
    _effect_holdback_type_beam_system = 5,
    _effect_holdback_type_beam_location = 6,
    _effect_holdback_type_beam = 7,
    _effect_holdback_type_beam_profile_row = 8,
    _effect_holdback_type_contrail_system = 9,
    _effect_holdback_type_contrail_location = 10,
    _effect_holdback_type_contrail = 11,
    _effect_holdback_type_contrail_profile_row = 12,
    _effect_holdback_type_decal_system = 13,
    _effect_holdback_type_decal = 14,
    _effect_holdback_type_decal_vertex = 15,
    _effect_holdback_type_decal_index = 16,
    _effect_holdback_type_light_volume_system = 17,
    _effect_holdback_type_light_volume_location = 18,
    _effect_holdback_type_light_volume = 19,
    _effect_holdback_type_light_volume_profile_row = 20,
    _effect_holdback_type_particle_system = 21,
    _effect_holdback_type_particle_location = 22,
    _effect_holdback_type_particle_emitter = 23,
    _effect_holdback_type_cpu_particle = 24,
    _effect_holdback_type_gpu_particle_row = 25,
    _effect_holdback_type_contrail_queue = 26,
    _effect_holdback_type_particle_queue = 27,
    k_effect_holdback_type_max = 28
};

struct s_effect_component_holdbacks
{
    struct s_holdback
    {
        long m_priority;
        long m_absolute;
        float m_relative;
        unsigned long m_budget;
    };

    long m_holdback_type;
    unsigned long m_absolute_budget;
    union
    {
        s_tag_block m_holdbacks;
        struct { long holdback_count; TAG_POINTER(s_holdback) holdbacks; TAG_POINTER(void) holdback_definition; };
    };
};

struct s_effect_globals_definition
{
    long component_holdback_count;
    TAG_POINTER(s_effect_component_holdbacks) component_holdbacks;
};

extern "C" s_effect_globals_definition *effect_globals;

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char effect_component_holdbacks_size[(sizeof(s_effect_component_holdbacks) == 0x14) ? 1 : -1];
typedef char effect_component_holdbacks_offset[(offsetof(s_effect_component_holdbacks, holdbacks) == 12) ? 1 : -1];
typedef char effect_holdback_size[(sizeof(s_effect_component_holdbacks::s_holdback) == 0x10) ? 1 : -1];
#endif

#endif // EFFECTS_EFFECT_GLOBALS_DEFINITION_H
