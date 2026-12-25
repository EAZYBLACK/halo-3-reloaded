#ifndef PHYSICS_HAVOK_CONSTANTS_TYPES_H
#define PHYSICS_HAVOK_CONSTANTS_TYPES_H

#include <stddef.h>

struct s_havok_constants
{
    float havok_collision_tolerance;
    float havok_iterative_linear_cast_early_out_distance;
    long havok_environment_type;
    long havok_debug_mode;
    float havok_shape_radius;
    bool havok_disable_deactivation;
    float havok_deactivation_reference_distance;
    bool havok_jumping_beans;
    bool havok_weld_environment;
    bool havok_shape_cache;
    bool havok_shape_cache_debug;
    bool havok_enable_back_stepping;
    bool havok_enable_sweep_shapes;
    bool havok_display_stats;
    bool havok_initialize_profiling;
    bool havok_render_impacts;
    bool havok_render_proxies;
    bool havok_render_collision_damage;
    bool havok_play_impact_effects;
    bool havok_play_biped_impact_effects;
    bool havok_render_shape_properties;
    bool havok_cleanup_inactive_agents;
    bool havok_batch_add_entities_disabled;
    float havok_maximum_linear_velocity;
    float havok_minimum_maximum_penetration_depth; // Minimum allowed penetration depth.
};

typedef char havok_constants_environment_offset[(offsetof(s_havok_constants, havok_environment_type) == 0x08) ? 1 : -1];
typedef char havok_constants_debug_offset[(offsetof(s_havok_constants, havok_debug_mode) == 0x0c) ? 1 : -1];
typedef char havok_constants_deactivation_distance_offset[(offsetof(s_havok_constants, havok_deactivation_reference_distance) == 0x18) ? 1 : -1];
typedef char havok_constants_havok_jumping_beans_offset[(offsetof(s_havok_constants, havok_jumping_beans) == 0x1c) ? 1 : -1];
typedef char havok_constants_havok_weld_environment_offset[(offsetof(s_havok_constants, havok_weld_environment) == 0x1d) ? 1 : -1];
typedef char havok_constants_cache_offset[(offsetof(s_havok_constants, havok_shape_cache) == 0x1e) ? 1 : -1];
typedef char havok_constants_back_stepping_offset[(offsetof(s_havok_constants, havok_enable_back_stepping) == 0x20) ? 1 : -1];
typedef char havok_constants_impact_effects_offset[(offsetof(s_havok_constants, havok_play_impact_effects) == 0x27) ? 1 : -1];
typedef char havok_constants_batch_add_offset[(offsetof(s_havok_constants, havok_batch_add_entities_disabled) == 0x2b) ? 1 : -1];
typedef char havok_constants_size[(sizeof(s_havok_constants) == 0x34) ? 1 : -1];

#endif // PHYSICS_HAVOK_CONSTANTS_TYPES_H
