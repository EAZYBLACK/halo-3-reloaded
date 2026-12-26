#ifndef RASTERIZER_RASTERIZER_SHADER_TAG_TYPES_H
#define RASTERIZER_RASTERIZER_SHADER_TAG_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "render_methods/render_method_shader_definition_types.h"


struct s_global_render_method_pixel_shader
{
    s_tag_block entry_points;
    unsigned long version;
    s_tag_block compiled_shaders;
};
struct s_global_render_method_vertex_shader
{
    s_tag_block vertex_types;
    unsigned long version;
    s_tag_block compiled_shaders;
};
typedef char global_pixel_shader_definition_size[(sizeof(s_global_render_method_pixel_shader) == 0x1c) ? 1 : -1];
typedef char global_vertex_shader_definition_size[(sizeof(s_global_render_method_vertex_shader) == 0x1c) ? 1 : -1];
typedef char global_pixel_shader_block_offset[(offsetof(s_global_render_method_pixel_shader, compiled_shaders) == 0x10) ? 1 : -1];
typedef char global_vertex_shader_block_offset[(offsetof(s_global_render_method_vertex_shader, compiled_shaders) == 0x10) ? 1 : -1];

#endif
