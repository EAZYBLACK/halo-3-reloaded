#ifndef RENDER_RENDER_STATIC_LIGHTING_STORAGE_H
#define RENDER_RENDER_STATIC_LIGHTING_STORAGE_H
#include "render/scripted_exposure.h"

struct s_data_array;
extern "C" {
extern __declspec(thread) s_data_array * g_screen_effect_data;
}

#endif
