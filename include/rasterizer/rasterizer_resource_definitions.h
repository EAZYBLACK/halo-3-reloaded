#ifndef RASTERIZER_RASTERIZER_RESOURCE_DEFINITIONS_H
#define RASTERIZER_RASTERIZER_RESOURCE_DEFINITIONS_H

#include "rasterizer/rasterizer_vertex_types.h"

enum e_lighting_vertex_types
{
    _lighting_vertex_none = 0,
    _lighting_vertex_vert_color,
    _lighting_vertex_lightmap_uv,
    _lighting_vertex_per_vertex_lightprobe,
    k_number_of_lighting_vertex_types
};

// Functions and data defined in tu/graphicslibxbox/rasterizer_resource_definitions.cpp that other units use.

extern "C" unsigned long compress_real_vector3d_normalized_to_DHenN3(const float *vector);

struct _D3DVERTEXELEMENT9;
struct D3DVertexDeclaration;
enum e_vertex_type;
enum e_transfer_vector_vertex_types;
enum e_entry_point;

extern "C" D3DVertexDeclaration *rasterizer_get_vertex_declaration(
    e_vertex_type vertex_type, e_transfer_vector_vertex_types transfer_type, e_entry_point entry);

// The D3DDECL_END() element that ends every vertex declaration.
extern "C" const _D3DVERTEXELEMENT9 k_vertex_declaration_terminator;

class c_vertex_declaration_table
{
public:
    static bool initialize_vertex_declarations();
    static bool set(e_vertex_type vertex_type, e_transfer_vector_vertex_types transfer_type, e_entry_point entry);
    static long calculate_stride(long vb_type, long vertex_type);

    // Elements of each vertex type, lighting and transfer vector: concatenated into one declaration per
    // combination. The GPU effect units append their streams to their vertex types at startup.
    static _D3DVERTEXELEMENT9 base_vertex_decls[k_number_of_vertex_types][64];
    static _D3DVERTEXELEMENT9 lighting_vertex_decls[4][64];
    static _D3DVERTEXELEMENT9 transfer_vertex_decls[4][64];

private:
    static void concat_decl(_D3DVERTEXELEMENT9 *const result,
        const _D3DVERTEXELEMENT9 *const a, const _D3DVERTEXELEMENT9 *const b,
        const _D3DVERTEXELEMENT9 *const c);
};

#endif // RASTERIZER_RASTERIZER_RESOURCE_DEFINITIONS_H
