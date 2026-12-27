#ifndef RASTERIZER_RASTERIZER_GAME_STATES_H
#define RASTERIZER_RASTERIZER_GAME_STATES_H
#include <stddef.h>
// Rendering switches a script can change (motion blur, fog, weather), and the weather effect playing for each atmosphere.
struct s_rasterizer_game_states
{
    bool motion_blur_enabled;
    bool atmosphere_fog_enabled;
    bool patchy_fog_enabled;
    unsigned char weather_enabled;
    bool cinematic_motion_blur;
    long weather_effect_indices[128];
};
typedef char effect_render_weather_offset[(offsetof(s_rasterizer_game_states, weather_effect_indices) == 8) ? 1 : -1];
extern "C" { extern __declspec(thread) s_rasterizer_game_states *g_rasterizer_game_states; }

static __forceinline s_rasterizer_game_states *tls_rasterizer_game_states() { return g_rasterizer_game_states; }

#endif
