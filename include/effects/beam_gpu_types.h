#ifndef EFFECTS_BEAM_GPU_TYPES_H
#define EFFECTS_BEAM_GPU_TYPES_H
#include <stddef.h>
#include "gpu_particle/gpu_storage.h"
#include "gpu_particle/target_table_types.h"
#include "memory/data_types.h"
template<class ConstantList> struct s_gpu_constant_table;
class c_beam_states;
class common_gpu_vertex_buffer;
class c_beam_system;

class c_beam_gpu
{
    friend class c_beam_system;
public:
    static common_gpu_vertex_buffer x_overall_storage;
    static unsigned char x_debug_synchronous;
    static long create(unsigned char priority, long beam_index);
    static void dispose_from_game();
    static void destroy(long datum_index);
    static void frame_advance_all(float delta_time);
    static __forceinline c_beam_gpu *get(long datum_index);
    void render(const c_beam_states *beam_states) const;
    long m_identifier;
    long m_beam_index;
    long m_row_head;
    unsigned short m_flags;
    unsigned short m_unused;
    struct s_row {
        short identifier;
        unsigned short m_row;
        long m_prev;
        long m_next;
        static __forceinline s_row *get(long datum_index);
        static void destroy(long row_index, bool recursive);
    };
    struct s_render_vertex_shader_constant_list
    {
        enum { slot_count = 2 };
        static const bool x_in_place[slot_count];
        static const int x_keys[slot_count];
    };
    struct s_update_vertex_shader_constant_list
    {
        enum { slot_count = 7 };
        static const bool x_in_place[slot_count];
        static const int x_keys[slot_count];
    };
private:
    template<class ConstantList> void set_shader_state(const s_gpu_constant_table<ConstantList> *table,
        const c_beam_states *states, long profile_count) const;
    template<class ConstantList> void set_shader_functions(const s_gpu_constant_table<ConstantList> *table) const;
    template<class ConstantList> void set_shader_strip(const s_gpu_constant_table<ConstantList> *table, long value) const;
    template<class ConstantList> void set_shader_strip(const s_gpu_constant_table<ConstantList> *table) const;
    void frame_advance(c_beam_states *states);
    static void initialize_shaders();
};


// The render layout of one GPU beam: four elements behind the layout's element table.
struct s_beam_gpu_target_table : s_gpu_target_table<4>
{
    s_beam_gpu_target_table();

    s_gpu_storage_float4 position;
    s_gpu_storage_ushort4n unused_ushort4n;
    s_gpu_storage_half4 unused_half4;
    s_gpu_storage_color color;
};

typedef char beam_gpu_size[(sizeof(c_beam_gpu) == 0x10) ? 1 : -1];

#endif
