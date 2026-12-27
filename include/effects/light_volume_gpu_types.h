#ifndef EFFECTS_LIGHT_VOLUME_GPU_TYPES_H
#define EFFECTS_LIGHT_VOLUME_GPU_TYPES_H

#include <stddef.h>
#include "gpu_particle/gpu_storage.h"
#include "gpu_particle/target_table_types.h"
#include "effects/effect_runtime_storage.h"

template<class ConstantList> struct s_gpu_constant_table;
struct s_gpu_constant_table_base;
struct s_gpu_buffer;
class c_light_volume_states;

class c_light_volume_gpu
{
public:
    static s_gpu_buffer x_overall_storage;
    static unsigned char x_debug_synchronous;
    struct s_row {
        short identifier;
        unsigned short m_row;
        long m_prev;
        long m_next;
    };
    struct s_render_vertex_shader_constant_list
    {
        enum { slot_count = 2 };
    };
    struct s_layout;
    static s_layout x_layout;

    static void frame_advance_all(float delta_time);
    void render(const c_light_volume_states *light_volume_states) const;

    short identifier;
    long m_light_volume_index;
    long m_row_head;
    unsigned short m_flags;

private:
    void frame_advance(c_light_volume_states *states);
    void set_shader_functions(const s_gpu_constant_table_base *table) const;
    template<class ConstantList> void set_shader_strip(const s_gpu_constant_table<ConstantList> *table, long value) const;
};

// The vertex layout of one GPU light volume profile: three elements behind the layout's element table.
struct c_light_volume_gpu::s_layout : s_gpu_target_table<3>
{
    s_layout();

    s_gpu_storage_float4 position;
    s_gpu_storage_half2 size;
    s_gpu_storage_color color;
};

typedef char light_volume_gpu_size[(sizeof(c_light_volume_gpu) == 0x10) ? 1 : -1];
typedef char light_volume_gpu_row_head_offset[(offsetof(c_light_volume_gpu, m_row_head) == 8) ? 1 : -1];
typedef char light_volume_gpu_flags_offset[(offsetof(c_light_volume_gpu, m_flags) == 12) ? 1 : -1];
typedef char light_volume_gpu_row_size[(sizeof(c_light_volume_gpu::s_row) == 12) ? 1 : -1];
typedef char light_volume_gpu_row_next_offset[(offsetof(c_light_volume_gpu::s_row, m_next) == 8) ? 1 : -1];

#endif // EFFECTS_LIGHT_VOLUME_GPU_TYPES_H
