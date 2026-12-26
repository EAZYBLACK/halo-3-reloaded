#ifndef MODELS_MODEL_TARGET_TYPES_H
#define MODELS_MODEL_TARGET_TYPES_H
#include <stddef.h>

// bits of s_model_target::flags
enum
{
    _model_target_lock_on_human_bit = 0,
    _model_target_lock_on_plasma_bit,
    _model_target_headshot_bit,
    _model_target_vulnerable_bit,
    _model_target_lock_on_plasma_always_bit,
    _model_target_ignored_on_local_physics_bit,
    _model_target_network_lead_vector_only_bit
};

struct s_model_target
{
    long marker_name;
    float radius_or_width;
    float cone_angle;
    short damage_section_index; // actor_combat tests the object's damage-section state at this index
    short variant_index;
    float targeting_relevance;
    float aoe_exclusion_radius;
    long flags;
    float lock_on_distance;
};

typedef char model_target_size[(sizeof(s_model_target) == 0x20) ? 1 : -1];
typedef char model_target_relevance_offset[(offsetof(s_model_target, targeting_relevance) == 0x10) ? 1 : -1];
typedef char model_target_aoe_exclusion_radius_offset[(offsetof(s_model_target, aoe_exclusion_radius) == 0x14) ? 1 : -1];
typedef char model_target_flags_offset[(offsetof(s_model_target, flags) == 0x18) ? 1 : -1];
#endif
