#ifndef RENDER_METHODS_RENDER_METHOD_SUBMIT_H
#define RENDER_METHODS_RENDER_METHOD_SUBMIT_H

#include "rasterizer/rasterizer_vertex_types.h"
#include "render_methods/render_method_definitions.h"

// Functions defined in tu/graphicslibxbox/render_method_submit.cpp.

struct s_render_method_animated_parameter;

bool render_method_submit_set_texture(long sampler_index, long bitmap_group_index, long bitmap_index);
void render_method_submit_valid();
float evaluate_function(long render_method_context_tag_index, const s_render_method_animated_parameter *anim_parameter);
extern "C" void render_method_submit_reset_cached_state();

class c_render_method;

extern "C" void render_method_submit_externs(const c_render_method *render_method, long entry_point, long volatility_level, unsigned char using_command_buffers);

class c_command_buffer_cache;
union real_vector4d;
struct geometry_material;
struct s_part;
struct s_render_geometry;
struct s_cached_command_buffer;
struct s_mesh;

extern "C" bool render_method_submit_test_geometry_keys(const unsigned __int64 *keys, int count);
extern "C" bool render_method_submit_volatile_per_node(long render_method_context_tag_index, const c_render_method *render_method, long entry_point,
    bool is_implicit_geometry, bool using_command_buffers);
extern "C" void get_extern_constant(long extern_index, real_vector4d *constant);
bool render_method_submit(long render_method_context_tag_index, class c_render_method const *render_method, enum e_vertex_type vertex_type,
    enum e_transfer_vector_vertex_types prt_vertex_type, enum e_entry_point entry_point, bool is_implicit_geometry);
bool set_pixel_and_vertex_shaders(const c_render_method *render_method, e_vertex_type vertex_type, e_transfer_vector_vertex_types prt_vertex_type,
    e_entry_point entry_point);

extern "C" void render_method_submit_data(long structure_bsp_index, void *shader_extern_info);

struct D3DDevice;
struct s_command_buffer_resource_snapshot;
extern "C" bool set_extern_texture(D3DDevice *device, long sampler, long texture_type);
extern "C" void submit_extern_texture(D3DDevice *device, s_command_buffer_resource_snapshot *memory_entry, long index, long sampler);

extern "C" bool render_method_submit_volatile_per_shader(const c_render_method *render_method, int vertex_type, int prt_vertex_type, int entry_point, bool is_implicit_geometry);

#endif // RENDER_METHODS_RENDER_METHOD_SUBMIT_H
