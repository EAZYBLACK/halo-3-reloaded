#ifndef RASTERIZER_XENON_RASTERIZER_XENON_MAIN_H
#define RASTERIZER_XENON_RASTERIZER_XENON_MAIN_H

// Functions defined in tu/graphicslibxbox/rasterizer_xenon_main.cpp.

void rasterizer_vblank_callback(const void *callback_data);
extern "C" bool rasterizer_dump_display_to_dds(const char *path, bool supersample);

class c_rasterizer_xenon_memory;

extern "C" unsigned short rasterizer_xenon_encode_rgb565(const unsigned short *channels);
extern "C" float rasterizer_xenon_decode_10bit_float(unsigned short index);
extern "C" void rasterizer_xenon_memory_initialize_masks(c_rasterizer_xenon_memory *);
extern "C" c_rasterizer_xenon_memory *rasterizer_xenon_memory_create();

struct D3DSurface;
extern "C" void rasterizer_setup_targets_dynamic_light(D3DSurface *render_target0, D3DSurface *render_target1, D3DSurface *depth_stencil);

extern "C" void render_state_cache_initialize_for_new_structure_bsp(unsigned long structure_bsp_mask);

#endif // RASTERIZER_XENON_RASTERIZER_XENON_MAIN_H
