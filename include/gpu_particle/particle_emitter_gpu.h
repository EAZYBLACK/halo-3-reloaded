#ifndef GPU_PARTICLE_PARTICLE_EMITTER_GPU_H
#define GPU_PARTICLE_PARTICLE_EMITTER_GPU_H

#include "gpu_particle/constant_table_types.h"
#include "gpu_particle/gpu_storage.h"
#include "gpu_particle/target_table_types.h"

struct particle_block_queue_system;
class common_gpu_vertex_buffer;
struct s_gpu_constant_table_base;
class c_particle;
class c_particle_state_list;

class c_particle_emitter_gpu {
public:
    static particle_block_queue_system x_queued_buffer_system;
    static common_gpu_vertex_buffer x_overall_storage;
    struct s_spawn_vertex_shader_constant_list { enum { slot_count = 1 }; };
    struct s_render_vertex_shader_constant_list {
        enum { slot_count = 5 };
        static const bool x_in_place[slot_count];
        static const int x_keys[slot_count];
    };
    struct s_update_vertex_shader_constant_list {
        enum { slot_count = 6 };
        static const bool x_in_place[slot_count];
        static const int x_keys[slot_count];
    };
    struct s_layout;
    static s_layout x_layout;
    static __forceinline void initialize_for_map();
    static __forceinline void dispose_from_map();
    static __forceinline void dispose_shaders();
    static void spawn_all();
    static void frame_advance_all(float elapsed_time);
    void render() const;
    unsigned long queue_particle(int priority, const c_particle *particle, float elapsed_time, bool temporary);
    int allocate_particle(int priority, float lifetime);
    void frame_advance(float elapsed_time, const s_gpu_constant_table_base *table, c_particle_state_list *states);
    void set_shader_functions(const s_gpu_constant_table_base *table) const;
public:
    short m_identifier;
    long m_system_index;
    long m_emitter_def_index;
    long m_emitter_index;
    long m_row_head;
    unsigned short m_particle_count;
private:
    template<class ConstantList> void set_shader_state(const s_gpu_constant_table<ConstantList> *table, const c_particle_state_list *states) const;
    template<class ConstantList> void set_shader_render_state(const s_gpu_constant_table<ConstantList> *table, unsigned long flags) const;
    template<class ConstantList> void set_shader_variants(const s_gpu_constant_table<ConstantList> *table) const;
    template<class ConstantList> void set_shader_update_state(const s_gpu_constant_table<ConstantList> *table, const class c_particle_state_list *states) const;
    static void initialize_shaders();
};

typedef char particle_emitter_gpu_size[(sizeof(c_particle_emitter_gpu) == 0x18) ? 1 : -1];

// The vertex layout of one GPU particle: eleven elements behind the layout's element table.
struct c_particle_emitter_gpu::s_layout : s_gpu_target_table<11>
{
    s_layout();

    s_gpu_storage_float4 position;
    s_gpu_storage_half4 velocity;
    s_gpu_storage_ushort4n random;
    s_gpu_storage_ushort4n random2;
    s_gpu_storage_ushort4n scale;
    s_gpu_storage_half4 time;
    s_gpu_storage_half2 size;
    s_gpu_storage_ushort2n texture_coordinates;
    s_gpu_storage_dec3n rotation;
    s_gpu_storage_color primary_color;
    s_gpu_storage_color color;
};

template<>
void c_particle_emitter_gpu::set_shader_state<c_particle_emitter_gpu::s_update_vertex_shader_constant_list>(
    const s_gpu_constant_table<c_particle_emitter_gpu::s_update_vertex_shader_constant_list> *table,
    const c_particle_state_list *states) const;

template<>
void c_particle_emitter_gpu::set_shader_update_state<c_particle_emitter_gpu::s_update_vertex_shader_constant_list>(
    const s_gpu_constant_table<c_particle_emitter_gpu::s_update_vertex_shader_constant_list> *table,
    const c_particle_state_list *states) const;

#endif
