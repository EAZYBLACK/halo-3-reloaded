// graphicslibxbox/rasterizer_vertex_definitions.obj: from the records 0x46af10
// @flags /TP /O2
// @address 0x481d90 ?rasterizer_vertex_get_stride_from_declaration@@YAEPBUrasterizer_vertex_declaration@@@Z

/* The byte size of a vertex declaration: the sum of its register mappings' sizes up to the terminator (-1); a
   mapping with attribute -2 is padding whose size is its format byte. */

#include "rasterizer/rasterizer_vertex_buffer.h"
#include "rasterizer/rasterizer_vertex_definitions.h"

// @address 0x24a6c k_vertex_semantic_usages
// @rdata 0x82024a6c..0x82024aa4
const unsigned long k_vertex_semantic_usages[14] = { 0, 2, 1, 5, 3, 7, 6, 5, 10, 10, 0, 3, 2, 1 };
// @rdata-end

// @address 0x750580 g_rasterizer_vertex_buffer_declarations
rasterizer_vertex_declaration g_rasterizer_vertex_buffer_declarations[c_rasterizer_vertex_buffer::k_number_of_vertex_buffer_declarations] = {
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_none, { { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_world, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector3d, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_real_vector2d, 5, 0 }, { _rasterizer_vertex_attribute_normal, _rasterizer_vertex_format_10_11_11_normalized, 3, 0 }, { _rasterizer_vertex_attribute_tangent, _rasterizer_vertex_format_10_11_11_normalized, 6, 0 }, { _rasterizer_vertex_attribute_binormal, _rasterizer_vertex_format_10_11_11_normalized, 7, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_rigid, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_word_vector4d_normalized, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_word_vector2d_normalized, 5, 0 }, { _rasterizer_vertex_attribute_normal, _rasterizer_vertex_format_10_11_11_normalized, 3, 0 }, { _rasterizer_vertex_attribute_tangent, _rasterizer_vertex_format_10_11_11_normalized, 6, 0 }, { _rasterizer_vertex_attribute_binormal, _rasterizer_vertex_format_10_11_11_normalized, 7, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_skinned, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_word_vector4d_normalized, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_word_vector2d_normalized, 5, 0 }, { _rasterizer_vertex_attribute_normal, _rasterizer_vertex_format_10_11_11_normalized, 3, 0 }, { _rasterizer_vertex_attribute_tangent, _rasterizer_vertex_format_10_11_11_normalized, 6, 0 }, { _rasterizer_vertex_attribute_binormal, _rasterizer_vertex_format_10_11_11_normalized, 7, 0 }, { _rasterizer_vertex_attribute_node_indices, _rasterizer_vertex_format_byte_vector4d, 2, 0 }, { _rasterizer_vertex_attribute_node_weights, _rasterizer_vertex_format_byte_vector4d_normalized, 1, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_lightmap_uv, { { _rasterizer_vertex_attribute_secondary_texcoord, _rasterizer_vertex_format_word_vector2d_normalized, 5, 1 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_lightmap_color, { { _rasterizer_vertex_attribute_color, _rasterizer_vertex_format_byte_argb_color, 10, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_lightmap_per_vertex_lightprobe, { { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_argb_color, 5, 3 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_argb_color, 5, 4 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_argb_color, 5, 5 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_argb_color, 5, 6 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_argb_color, 5, 7 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_pca, { { _rasterizer_vertex_attribute_pca_cluster_id, _rasterizer_vertex_format_real, 11, 0 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_real_vector4d, 5, 2 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_ldprt, { { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_prt_ambient_only, { { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_vector4d_normalized, 1, 1 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_prt_linear, { { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_byte_vector4d_normalized, 1, 1 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_prt_quadratic, { { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_10_10_10_normalized, 1, 1 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_10_10_10_normalized, 1, 2 }, { _rasterizer_vertex_attribute_pca_weights, _rasterizer_vertex_format_10_10_10_normalized, 1, 3 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_screen, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector2d, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_real_vector2d, 5, 0 }, { _rasterizer_vertex_attribute_color, _rasterizer_vertex_format_byte_argb_color, 10, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_debug, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector3d, 0, 0 }, { _rasterizer_vertex_attribute_color, _rasterizer_vertex_format_byte_argb_color, 10, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_vert_color, { { _rasterizer_vertex_attribute_vert_color, _rasterizer_vertex_format_real_vector3d, 5, 2 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_transparent, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector3d, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_real_vector2d, 5, 0 }, { _rasterizer_vertex_attribute_color, _rasterizer_vertex_format_byte_argb_color, 10, 0 }, { -1 } } },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_decorator_instance, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_word_vector4d_normalized, 0, 1 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_byte_vector4d, 3, 1 }, { _rasterizer_vertex_attribute_color, _rasterizer_vertex_format_byte_argb_color, 10, 1 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_index_buffer_triangle_list, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_short_vector2d, 0, 2 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_index_buffer_triangle_strip, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_short_vector2d, 0, 2 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_index_buffer_quad_list, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_short_vector2d, 0, 2 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_decorator_vertex, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_word_vector4d_normalized, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_word_vector2d_normalized, 5, 0 }, { _rasterizer_vertex_attribute_normal, _rasterizer_vertex_format_10_11_11_normalized, 3, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_particle_model_vertex, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_word_vector4d_normalized, 0, 0 }, { _rasterizer_vertex_attribute_texcoord, _rasterizer_vertex_format_word_vector2d_normalized, 5, 0 }, { _rasterizer_vertex_attribute_normal, _rasterizer_vertex_format_10_11_11_normalized, 3, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_index_buffer_water, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_short_vector2d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_short_vector2d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_short_vector2d, 0, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_water, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector3d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector3d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector3d, 0, 0 }, { -1 } } },
    { c_rasterizer_vertex_buffer::_vertex_buffer_declaration_ripple_particle, { { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { _rasterizer_vertex_attribute_position, _rasterizer_vertex_format_real_vector4d, 0, 0 }, { -1 } } },
    { 0 },
};

static __forceinline unsigned char vertex_type_size(signed char type)
{
  unsigned char size;
  switch (type) {
  case _rasterizer_vertex_format_real_vector3d:
    size = 12;
    break;
  case _rasterizer_vertex_format_real_vector4d:
    size = 16;
    break;
  case _rasterizer_vertex_format_real:
  case _rasterizer_vertex_format_byte_vector4d:
  case _rasterizer_vertex_format_byte_vector4d_normalized:
  case _rasterizer_vertex_format_byte_argb_color:
  case _rasterizer_vertex_format_short_vector2d:
  case _rasterizer_vertex_format_short_vector2d_normalized:
  case _rasterizer_vertex_format_word_vector2d_normalized:
  case _rasterizer_vertex_format_10_11_11:
  case _rasterizer_vertex_format_10_11_11_normalized:
  case _rasterizer_vertex_format_real16_vector2d:
  case _rasterizer_vertex_format_10_10_10_normalized:
    size = 4;
    break;
  case _rasterizer_vertex_format_real_vector2d:
  case _rasterizer_vertex_format_short_vector4d:
  case _rasterizer_vertex_format_short_vector4d_normalized:
  case _rasterizer_vertex_format_word_vector4d_normalized:
  case _rasterizer_vertex_format_real16_vector4d:
    size = 8;
    break;
  default:
    // match: 0x481d90: unreachable hint omits dead branch check
    __assume(0);
  }
  return size;
}

unsigned char rasterizer_vertex_get_stride_from_declaration(const rasterizer_vertex_declaration *declaration)
{
  long total = 0;
  for (unsigned long i = 0; i < 13; i++) {
    const rasterizer_vertex_register_mapping *register_mapping = &declaration->register_mappings[i];
    long size;
    if (register_mapping->attribute >= 0)
      size = vertex_type_size(register_mapping->format);
    else if (register_mapping->attribute == _rasterizer_vertex_attribute_skip_bytes)
      size = register_mapping->format;
    else
      size = 0;
    total += size;
    if (register_mapping->attribute == -1)
      break;
  }
  return (unsigned char)total;
}
