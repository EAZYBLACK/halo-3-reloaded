#include "sound/scripted_sound_constants.h"
#ifndef HS_HS_FUNCTION_EXTERNS_H
#define HS_HS_FUNCTION_EXTERNS_H

#include "input/input.h"
#include "math/real_math_types.h"
#include "render/camera_fx_settings.h"

enum e_runtime_platform_type
{
    _runtime_platform_xbox = 0,
    _runtime_platform_not_xbox,
    _runtime_platform_pc = 1
};

struct real_decibel;

extern e_runtime_platform_type active_type;

extern "C" {
extern unsigned char g_vehicle_ghost_effects_enabled;
}
#endif
