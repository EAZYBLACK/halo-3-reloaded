#ifndef RASTERIZER_LENS_FLARE_GLOBALS_H
#define RASTERIZER_LENS_FLARE_GLOBALS_H

#include "render/render_flags.h"
#include "rasterizer/lens_flare_globals_types.h"

extern "C" {
extern lens_flare_globals g_lens_flare_globals;
// Frame texture flags saved before lens_flares_garbage_collect clears the current frame.
}

#endif // RASTERIZER_LENS_FLARE_GLOBALS_H
