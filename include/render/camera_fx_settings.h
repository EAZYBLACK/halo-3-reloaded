#ifndef RENDER_CAMERA_FX_SETTINGS_H
#define RENDER_CAMERA_FX_SETTINGS_H

// Functions defined in tu/graphicslibxbox/camera_fx_settings.cpp.

void __tls_set_g_scripted_exposure_game_globals_allocator(void *new_address);
extern "C" void render_animate_exposure_full(float initial_exposure_stops, float target_exposure_stops, float initial_exposure_blend, float target_exposure_blend, float duration_seconds);
extern "C" void render_exposure_set_environment_darken(float stops);

#include "cache/restricted_memory_regions.h"

typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_scripted_exposure_game_globals_allocator> camera_fx_settings_allocation_manager;

extern camera_fx_settings_allocation_manager g_scripted_exposure_game_globals_allocator;

#endif // RENDER_CAMERA_FX_SETTINGS_H
