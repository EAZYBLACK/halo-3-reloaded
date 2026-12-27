#include "rasterizer/rasterizer_device_states.h"
#include "main/screenshot_globals_header.h"
#ifndef RENDER_RENDER_LIGHTMAP_SHADOWS_GLOBALS_H
#define RENDER_RENDER_LIGHTMAP_SHADOWS_GLOBALS_H

struct s_rasterizer_game_states;
class c_lightmap_shadows_view;
struct s_screenshot_globals;
#include "rasterizer/rasterizer_performance_throttles.h"

extern "C" {
extern __declspec(thread) s_rasterizer_game_states *g_rasterizer_game_states;
}

#endif
