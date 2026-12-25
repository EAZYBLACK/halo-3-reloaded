// blamlibxbox/tag_vertex_buffers.obj: from the records 0x287210 0x287278
// @flags /TP /O1
#include <xtl.h>
#include <xgraphics.h>
#include "tag_files/tag_groups.h"
#include "tag_files/tag_api_interop.h"
#include "tag_files/tag_vertex_buffer_types.h"
#include "tag_files/tag_vertex_buffers.h"

// @address 0x2986d8 ?tag_d3d_vertex_buffer_fixup@@YA_NPAUs_tag_interop@@PAVc_tag_interop_verifier@@@Z
bool tag_d3d_vertex_buffer_fixup(s_tag_interop *vertex_buffer_interop, c_tag_interop_verifier *interop_verifier)
{
    s_render_vertex_buffer_descriptor *vertex_buffer = (s_render_vertex_buffer_descriptor *)(void *)vertex_buffer_interop->descriptor;
    s_tag_d3d_vertex_buffer *d3d_buffer = (s_tag_d3d_vertex_buffer *)vertex_buffer_interop->address;
    long vertex_data_size = vertex_buffer->vertex_data.size;
    void *vertex_data = tag_data_get_pointer(&vertex_buffer->vertex_data, 0, vertex_data_size);
    XGSetVertexBufferHeader(vertex_data_size, 4, D3DPOOL_DEFAULT, 0, &d3d_buffer->xenon_vertex_buffer);
    XGOffsetResourceAddress(&d3d_buffer->xenon_vertex_buffer, vertex_data);
    d3d_buffer->rebuild((c_rasterizer_vertex_buffer::e_vertex_buffer_declaration)vertex_buffer->declaration,
        vertex_buffer->vertex_count, vertex_buffer->stride, &d3d_buffer->xenon_vertex_buffer);
    return true;
}

// @address 0x298740 ?tag_d3d_index_buffer_fixup@@YA_NPAUs_tag_interop@@PAVc_tag_interop_verifier@@@Z
bool tag_d3d_index_buffer_fixup(s_tag_interop *index_buffer_interop, c_tag_interop_verifier *interop_verifier)
{
    s_render_index_buffer_descriptor *index_buffer = (s_render_index_buffer_descriptor *)(void *)index_buffer_interop->descriptor;
    s_tag_d3d_index_buffer *d3d_buffer = (s_tag_d3d_index_buffer *)index_buffer_interop->address;
    unsigned long index_data_size = index_buffer->index_data.size;
    void *index_data = index_buffer->index_data.address;
    XGSetIndexBufferHeader(index_data_size, 4, (D3DFORMAT)1, D3DPOOL_DEFAULT, 0, &d3d_buffer->xenon_index_buffer);
    XGOffsetResourceAddress(&d3d_buffer->xenon_index_buffer, index_data);
    d3d_buffer->rebuild(index_buffer->primitive_type, index_data_size >> 1, &d3d_buffer->xenon_index_buffer);
    return true;
}

// @address 0x55a910 ?tag_d3d_vertex_buffer_teardown@@YA_NPAUs_tag_interop@@@Z
bool tag_d3d_vertex_buffer_teardown(s_tag_interop *)
{
    return true;
}

// @address 0x55a910 ?tag_d3d_index_buffer_teardown@@YA_NPAUs_tag_interop@@@Z
bool tag_d3d_index_buffer_teardown(s_tag_interop *)
{
    return true;
}
