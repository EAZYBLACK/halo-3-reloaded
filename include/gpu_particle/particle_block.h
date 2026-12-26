#ifndef GPU_PARTICLE_PARTICLE_BLOCK_H
#define GPU_PARTICLE_PARTICLE_BLOCK_H

// Functions defined in tu/graphicslibxbox/particle_block.cpp.

#include "cache/restricted_memory_regions.h"

void __tls_set_g_widget_data_allocator(void *new_address);
void __tls_set_g_dynamic_firing_set_allocator(void *new_address);

template<long k_target_count> struct s_gpu_target_table;
int particle_emitter_gpu_row_create(int type, int owner);
struct particle_block_strip_owner;
struct s_gpu_constant_table_base;


extern "C" void particle_emitter_gpu_row_destroy(long block_index, bool delete_following);
extern "C" long light_volume_gpu_create(unsigned char priority, long instance_index);
extern "C" void contrail_gpu_row_destroy(long block_index, bool delete_following);
void __tls_set_g_light_volume_row_gpu_allocator(void *address);
extern "C" void light_volume_gpu_initialize_shaders(void);
extern "C" void particle_block_add_vertex_declaration(s_gpu_target_table<1> *build, long row, void *owner);

struct s_gpu_constant_table_base;
class c_particle_state_list;
class c_particle_emitter_gpu;
struct s_gpu_constant_table_base;

extern "C" void light_volume_gpu_set_buffer_address(void *value);

template<>
void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &light_volume_gpu_set_buffer_address>::reserve_memory(const char *name, const char *type, unsigned int size,
    long alignment_bits);

extern "C" {
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &light_volume_gpu_set_buffer_address> g_light_volume_gpu_buffer_allocation;
}
extern "C" void particle_block_initialize_spawn_slot_list(void);

#include "gpu_particle/shader_slot_types.h"
#include "gpu_particle/particle_emitter_gpu.h"
extern "C" void particle_block_bind_render_slot_set(
    s_gpu_global_shader<c_particle_emitter_gpu::s_render_vertex_shader_constant_list> *slot_set, c_rasterizer_constant_table_definition *table);
#endif // GPU_PARTICLE_PARTICLE_BLOCK_H
