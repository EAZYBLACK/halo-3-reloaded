#ifndef RASTERIZER_RASTERIZER_VERTEX_BUFFER_H
#define RASTERIZER_RASTERIZER_VERTEX_BUFFER_H

#include "tag_files/tag_types.h"

struct D3DVertexBuffer;

// March 82ca8be0: rebuild stores the resource pointer, declaration, count and stride.
class c_rasterizer_vertex_buffer
{
public:
    enum e_vertex_buffer_declaration
    {
        _vertex_buffer_declaration_none = 0,
        _vertex_buffer_declaration_world,
        _vertex_buffer_declaration_rigid,
        _vertex_buffer_declaration_skinned,
        _vertex_buffer_declaration_lightmap_uv,
        _vertex_buffer_declaration_lightmap_color,
        _vertex_buffer_declaration_lightmap_per_vertex_lightprobe,
        _vertex_buffer_declaration_pca,
        _vertex_buffer_declaration_ldprt,
        _vertex_buffer_declaration_prt_ambient_only,
        _vertex_buffer_declaration_prt_linear,
        _vertex_buffer_declaration_prt_quadratic,
        _vertex_buffer_declaration_screen,
        _vertex_buffer_declaration_debug,
        _vertex_buffer_declaration_vert_color,
        _vertex_buffer_declaration_transparent,
        _vertex_buffer_declaration_particle_storage,
        _vertex_buffer_declaration_address2d,
        _vertex_buffer_declaration_contrail_storage,
        _vertex_buffer_declaration_light_volume_storage,
        _vertex_buffer_declaration_decorator_instance,
        _vertex_buffer_declaration_index_buffer_triangle_list,
        _vertex_buffer_declaration_index_buffer_triangle_strip,
        _vertex_buffer_declaration_index_buffer_quad_list,
        _vertex_buffer_declaration_decorator_vertex,
        _vertex_buffer_declaration_particle_model_vertex,
        _vertex_buffer_declaration_index_buffer_water,
        _vertex_buffer_declaration_water,
        _vertex_buffer_declaration_ripple_particle,
        _vertex_buffer_declaration_beam_storage,
        k_number_of_vertex_buffer_declarations
    };

#if !defined(_XBOX) || defined(__clang__)
    constexpr c_rasterizer_vertex_buffer() : m_declaration_type(_vertex_buffer_declaration_none), m_stride(0), m_count(0), m_d3d_buffer() {}
#endif

    bool create(e_vertex_buffer_declaration declaration, long count);

    void rebuild(e_vertex_buffer_declaration declaration, long count, long stride, D3DVertexBuffer *buffer)
    {
        m_d3d_buffer = buffer;
        m_declaration_type = (unsigned char)declaration;
        m_count = (unsigned short)count;
        m_stride = (unsigned char)stride;
    }

    __forceinline e_vertex_buffer_declaration get_declaration() const { return (e_vertex_buffer_declaration)m_declaration_type; }
    __forceinline unsigned char get_vertex_stride() const { return m_stride; }
    __forceinline unsigned short get_vertex_count() const { return m_count; }
    __forceinline D3DVertexBuffer *get_d3d_buffer() const { return m_d3d_buffer; }

    unsigned char m_declaration_type;
    unsigned char m_stride;
    unsigned short m_count;
    TAG_POINTER(D3DVertexBuffer) m_d3d_buffer;
};

class c_rasterizer_vertex_buffer_factory_interface
{
public:
    static void *write_lock(c_rasterizer_vertex_buffer *buffer);
    static const void *read_lock(c_rasterizer_vertex_buffer *buffer, bool manually_flush);
    static bool unlock(c_rasterizer_vertex_buffer *buffer);
};

typedef char rasterizer_vertex_buffer_size[(sizeof(c_rasterizer_vertex_buffer) == 0x08) ? 1 : -1];

#if !defined(_XBOX) || defined(__clang__)
bool rasterizer_set_vertex_stream_with_offset(const c_rasterizer_vertex_buffer *stream, unsigned long offset);
#endif

#endif // RASTERIZER_RASTERIZER_VERTEX_BUFFER_H
