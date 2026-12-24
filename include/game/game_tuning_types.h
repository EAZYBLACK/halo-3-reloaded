#ifndef GAME_GAME_TUNING_TYPES_H
#define GAME_GAME_TUNING_TYPES_H

#include <stddef.h>

struct s_global_tuning {
    union {
        struct {
            float biped_modifier, vehicle_modifier, weapon_modifier, equipment_modifier;
            float terminal_modifier;
            float projectile_modifier;
            float scenery_modifier, machine_modifier;
            float control_modifier;
            float sound_scenery_modifier;
            float crate_modifier;
            float creature_modifier;
            float giant_modifier;
            float effect_scenery_modifier;
        };
        float values[14];
    };
};
struct s_performance_throttles {
    unsigned long throttle_flags;
    float water_lod;
    float decorator_fade_distance_scale;
    float effects_lod_distance_scale;
    float instance_fade_modifier;
    float object_fade_modifier;
    float object_lod_modifier;
    float decal_fade_distance_scale;
    long cpu_dynamic_light_max_count;
    float cpu_dynamic_light_scale;
    long gpu_dynamic_light_max_count;
    float gpu_dynamic_light_scale;
    long shadow_generate_count;
    float shadow_quality_lod;
};
extern "C" {
extern s_global_tuning g_game_tuning_globals;
extern s_performance_throttles g_game_tuning_players[4];
}

#if defined(_XBOX)
typedef char s_global_tuning_size_check[(sizeof(s_global_tuning) == 0x38) ? 1 : -1];
typedef char s_global_tuning_terminal_check[(offsetof(s_global_tuning, terminal_modifier) == 0x10) ? 1 : -1];
typedef char s_global_tuning_control_check[(offsetof(s_global_tuning, control_modifier) == 0x20) ? 1 : -1];
typedef char s_global_tuning_creature_check[(offsetof(s_global_tuning, creature_modifier) == 0x2c) ? 1 : -1];
typedef char s_player_tuning_water_lod_check[(offsetof(s_performance_throttles, water_lod) == 4) ? 1 : -1];
typedef char s_player_tuning_effects_lod_distance_scale_check[(offsetof(s_performance_throttles, effects_lod_distance_scale) == 0xc) ? 1 : -1];
typedef char s_player_tuning_object_lod_modifier_check[(offsetof(s_performance_throttles, object_lod_modifier) == 0x18) ? 1 : -1];
typedef char s_player_tuning_decal_fade_distance_scale_check[(offsetof(s_performance_throttles, decal_fade_distance_scale) == 0x1c) ? 1 : -1];
typedef char s_player_tuning_gpu_dynamic_light_max_count_check[(offsetof(s_performance_throttles, gpu_dynamic_light_max_count) == 0x28) ? 1 : -1];
typedef char s_player_tuning_shadow_quality_lod_check[(offsetof(s_performance_throttles, shadow_quality_lod) == 0x34) ? 1 : -1];
typedef char s_player_tuning_size_check[(sizeof(s_performance_throttles) == 0x38) ? 1 : -1];
#endif

#endif // GAME_GAME_TUNING_TYPES_H
