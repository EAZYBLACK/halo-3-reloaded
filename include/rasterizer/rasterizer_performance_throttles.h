#ifndef RASTERIZER_RASTERIZER_PERFORMANCE_THROTTLES_H
#define RASTERIZER_RASTERIZER_PERFORMANCE_THROTTLES_H

#include <stddef.h>

// How much detail to draw, for one to four players on a screen. A scenario or the rasterizer
// globals tag can replace the built-in table; the entry in use is copied out once a frame.
struct s_performance_throttles {
    // bits of s_performance_throttles::throttle_flags
    enum e_flags
    {
        _bloom_ignore_LDR_bit = 0,
        _object_disable_prt_bit,
        _disable_first_person_shadow_bit
    };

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

class c_performance_throttles
{
public:
    static s_performance_throttles m_current_throttles;
    static signed char m_ignore_predefined_performance_throttles;
    static s_performance_throttles m_default_throttles[4];
    static void set_performance_throttle(const char *throttle_name, long num_players, float value);
    static float get_performance_throttle(const char *throttle_name, long num_players);
    static void update_current_performance_throttles();
    static __forceinline s_performance_throttles *get_current_performance_throttles() { return &m_current_throttles; }
};

// How strongly each object type fades with distance, by e_object_type.
extern "C" float g_object_fade_modifiers[14];

#if defined(_XBOX)
typedef char s_performance_throttles_water_lod_check[(offsetof(s_performance_throttles, water_lod) == 4) ? 1 : -1];
typedef char s_performance_throttles_effects_lod_distance_scale_check[(offsetof(s_performance_throttles, effects_lod_distance_scale) == 0xc) ? 1 : -1];
typedef char s_performance_throttles_object_lod_modifier_check[(offsetof(s_performance_throttles, object_lod_modifier) == 0x18) ? 1 : -1];
typedef char s_performance_throttles_decal_fade_distance_scale_check[(offsetof(s_performance_throttles, decal_fade_distance_scale) == 0x1c) ? 1 : -1];
typedef char s_performance_throttles_gpu_dynamic_light_max_count_check[(offsetof(s_performance_throttles, gpu_dynamic_light_max_count) == 0x28) ? 1 : -1];
typedef char s_performance_throttles_shadow_quality_lod_check[(offsetof(s_performance_throttles, shadow_quality_lod) == 0x34) ? 1 : -1];
typedef char s_performance_throttles_size_check[(sizeof(s_performance_throttles) == 0x38) ? 1 : -1];
#endif

#endif // RASTERIZER_RASTERIZER_PERFORMANCE_THROTTLES_H
