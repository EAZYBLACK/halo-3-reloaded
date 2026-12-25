#ifndef RASTERIZER_RASTERIZER_MAIN_GLOBALS_H
#define RASTERIZER_RASTERIZER_MAIN_GLOBALS_H

#include "rasterizer/hue_saturation_control.h"
#include "math/real_math_constants.h"

// Globals owned by rasterizer_main.cpp, shared with device-state users.
struct D3DDevice;
struct D3DPixelShader;
struct D3DVertexShader;
class c_interlocked_long;

extern c_interlocked_long g_thread_owning_device;

// TU2 (12070): 10 shared shaders (TU0 8). Slots 8 and 9 are drawn by rasterizer_psuedo_dynamic_screen_quad_draw for
// explicit shader index -2 and -3.
#define k_rasterizer_shared_shader_count 10
struct s_rasterizer_global_shader_globals
{
    D3DPixelShader *pixel_shaders[k_rasterizer_shared_shader_count];
    D3DVertexShader *vertex_shaders[k_rasterizer_shared_shader_count];
};

typedef char rasterizer_main_shader_cache_size[(sizeof(s_rasterizer_global_shader_globals) == 20 * sizeof(void *)) ? 1 : -1];

extern "C" s_rasterizer_global_shader_globals g_rasterizer_shared_shader_cache;

struct D3DTexture;
extern "C" void rasterizer_main_create_atlas_texture(char *base_address, long index, D3DTexture **out_texture);
struct c_hue_saturation_control;

struct s_rasterizer_main_declaration;
struct s_rasterizer_main_declaration_element;
struct rasterizer_main_memory_globals;
struct rasterizer_main_pair { long first, second; };

struct s_beam_gpu_target_table;

extern "C" {
extern rasterizer_main_pair g_rasterizer_main_atmosphere_state;
extern unsigned long k_rasterizer_vertex_shader_1[], k_rasterizer_vertex_shader_2[], k_rasterizer_vertex_shader_3[], k_rasterizer_vertex_shader_4[];
extern unsigned long k_rasterizer_vertex_shader_5[], k_rasterizer_vertex_shader_6[], k_rasterizer_vertex_shader_7[], k_rasterizer_pixel_shader_0[];
extern unsigned long k_rasterizer_pixel_shader_1[], k_rasterizer_pixel_shader_2[], k_rasterizer_pixel_shader_3[], k_rasterizer_pixel_shader_4[];
extern unsigned long k_rasterizer_pixel_shader_5[], k_rasterizer_pixel_shader_6[], k_rasterizer_pixel_shader_7[];
extern unsigned long k_rasterizer_vertex_shader_8[], k_rasterizer_vertex_shader_9[], k_rasterizer_pixel_shader_8[], k_rasterizer_pixel_shader_9[]; // TU2 (12070)
extern s_beam_gpu_target_table g_beam_gpu_target_table[];
#include "memory/shared_resource_allocator.h"
}

extern "C" D3DDevice *g_rasterizer_device;

#endif
