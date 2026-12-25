#ifndef RENDER_METHODS_RENDER_METHOD_SUBMIT_H
#define RENDER_METHODS_RENDER_METHOD_SUBMIT_H

#include "rasterizer/rasterizer_vertex_types.h"
#include "render_methods/render_method_definitions.h"

// Functions defined in tu/graphicslibxbox/render_method_submit.cpp.

struct s_render_method_animated_parameter;

bool render_method_submit_set_texture(long sampler, long bitmap_group_index, long bitmap_index);
void render_method_submit_valid();
float evaluate_function(long p0, const s_render_method_animated_parameter *ap);
extern "C" void render_method_submit_reset_cached_state();

class c_render_method;

extern "C" void render_method_submit_externs(const c_render_method *render_method, long entry_point, long type, unsigned char force);

class c_command_buffer_cache;
union real_vector4d;
struct geometry_material;
struct s_part;
struct s_render_geometry;
struct s_cached_command_buffer;
struct s_mesh;

extern "C" bool render_method_submit_test_geometry_keys(const unsigned __int64 *keys, int count);
extern "C" bool render_method_submit_volatile_per_node(long context, const c_render_method *render_method, long entry_point,
    bool force, bool set_sampler_state);
extern "C" void get_extern_constant(long index, real_vector4d *value);
bool render_method_submit(long index, class c_render_method const *render_method, enum e_vertex_type vertex_type,
    enum e_transfer_vector_vertex_types transfer_type, enum e_entry_point entry_point, bool force);
bool set_pixel_and_vertex_shaders(const c_render_method *render_method, e_vertex_type vertex_type, e_transfer_vector_vertex_types transfer_type,
    e_entry_point entry_point);

extern "C" void render_method_submit_data(long structure_bsp_index, void *shader_extern_info);

struct D3DDevice;
struct s_command_buffer_resource_snapshot;
extern "C" bool set_extern_texture(D3DDevice *device, long sampler, long texture_type);
extern "C" void submit_extern_texture(D3DDevice *device, s_command_buffer_resource_snapshot *memory_entry, long index, long sampler);

extern "C" bool render_method_submit_volatile_per_shader(const c_render_method *render_method, int vertex_type, int transfer_type, int entry_point, bool force);

#endif // RENDER_METHODS_RENDER_METHOD_SUBMIT_H
