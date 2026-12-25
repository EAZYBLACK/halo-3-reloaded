#ifndef RASTERIZER_RASTERIZER_STENCIL_H
#define RASTERIZER_RASTERIZER_STENCIL_H

#include "rasterizer/rasterizer.h"

extern "C" void rasterizer_set_shadow_stencil_ref(int, int, int, int);
extern "C" void rasterizer_set_stencil_mode_with_value(c_rasterizer::e_stencil_mode, unsigned char);

#endif // RASTERIZER_RASTERIZER_STENCIL_H
