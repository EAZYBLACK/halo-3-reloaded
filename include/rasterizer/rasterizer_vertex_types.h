#ifndef RASTERIZER_RASTERIZER_VERTEX_TYPES_H
#define RASTERIZER_RASTERIZER_VERTEX_TYPES_H

// The vertex declaration (register mappings up to a terminator whose attribute is -1).

// Vertex types in the shaders' VERTEX_TYPE_* order.
enum e_vertex_type
{
    _vertex_type_world = 0,
    _vertex_type_rigid,
    _vertex_type_skinned,
    _vertex_type_particle_model,
    _vertex_type_flat_world,
    _vertex_type_flat_rigid,
    _vertex_type_flat_skinned,
    _vertex_type_screen,
    _vertex_type_debug,
    _vertex_type_transparent,
    _vertex_type_particle,
    _vertex_type_contrail,
    _vertex_type_light_volume,
    _vertex_type_chud_simple,
    _vertex_type_chud_fancy,
    _vertex_type_decorator,
    _vertex_type_tiny_position_only,
    _vertex_type_patchy_fog,
    _vertex_type_water,
    _vertex_type_ripple,
    _vertex_type_implicit_geometry,
    _vertex_type_beam,
    k_number_of_vertex_types
};

// Shader declarations without transfer vectors.
enum e_transfer_vector_vertex_types
{
    _transfer_vertex_none = 0,
    _transfer_prt_ambient_only,
    _transfer_prt_linear,
    _transfer_prt_quadratic,
    k_number_of_transfer_vertex_types
};

enum e_rasterizer_vertex_format
{
    _rasterizer_vertex_format_real = 0,
    _rasterizer_vertex_format_real_vector2d,
    _rasterizer_vertex_format_real_vector3d,
    _rasterizer_vertex_format_real_vector4d,
    _rasterizer_vertex_format_byte_vector4d,
    _rasterizer_vertex_format_byte_vector4d_normalized,
    _rasterizer_vertex_format_byte_argb_color,
    _rasterizer_vertex_format_short_vector2d,
    _rasterizer_vertex_format_short_vector4d,
    _rasterizer_vertex_format_short_vector2d_normalized,
    _rasterizer_vertex_format_short_vector4d_normalized,
    _rasterizer_vertex_format_word_vector2d_normalized,
    _rasterizer_vertex_format_word_vector4d_normalized,
    _rasterizer_vertex_format_10_11_11,
    _rasterizer_vertex_format_10_11_11_normalized,
    _rasterizer_vertex_format_real16_vector2d,
    _rasterizer_vertex_format_real16_vector4d,
    _rasterizer_vertex_format_10_10_10_normalized,
    k_number_of_rasterizer_vertex_formats
};

// values of rasterizer_vertex_register_mapping::attribute
enum e_rasterizer_vertex_attribute
{
    _rasterizer_vertex_attribute_skip_bytes = -2,
    _rasterizer_vertex_attribute_terminator,
    _rasterizer_vertex_attribute_position,
    _rasterizer_vertex_attribute_node_indices,
    _rasterizer_vertex_attribute_node_weights,
    _rasterizer_vertex_attribute_texcoord,
    _rasterizer_vertex_attribute_normal,
    _rasterizer_vertex_attribute_binormal,
    _rasterizer_vertex_attribute_tangent,
    _rasterizer_vertex_attribute_secondary_texcoord,
    _rasterizer_vertex_attribute_color,
    _rasterizer_vertex_attribute_vert_color,
    _rasterizer_vertex_attribute_billboard_offset,
    _rasterizer_vertex_attribute_billboard_axis,
    _rasterizer_vertex_attribute_pca_cluster_id,
    _rasterizer_vertex_attribute_pca_weights,
    NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES
};

// One vertex attribute of a declaration. An attribute of -1 ends the declaration; -2 is padding whose
// size in bytes is `format`.
struct rasterizer_vertex_register_mapping {
    signed char attribute;
    signed char format;
    unsigned char usage;
    unsigned char usage_index;
};
typedef char rasterizer_vertex_register_mapping_size_check[(sizeof(rasterizer_vertex_register_mapping) == 4) ? 1 : -1];

struct rasterizer_vertex_declaration {
    unsigned char declaration_index;
    rasterizer_vertex_register_mapping register_mappings[13];
};
typedef char rasterizer_vertex_declaration_size_check[(sizeof(rasterizer_vertex_declaration) == 53) ? 1 : -1];

#endif // RASTERIZER_RASTERIZER_VERTEX_TYPES_H
