#ifndef RENDER_RENDER_OBJECT_INFO_H
#define RENDER_RENDER_OBJECT_INFO_H

#include <stddef.h>

struct s_shader_extern_info;

// Which model to draw for one visible object: the piece chosen for each region, its distance level and its pose.
struct s_render_object_info
{
    long region_count;
    long render_model_index;
    long skinning_memory_designator;
    unsigned char skinning_matrix_count;
    unsigned char region_mesh_indices[16];
    unsigned short region_z_sort_offset_enum_index[16];
    short lod_index;
    short lightmap_object_index;
    unsigned long clip_plane_masks;
    s_shader_extern_info *render_info;
};

typedef char render_object_info_region_z_sort_offset[(offsetof(s_render_object_info, region_z_sort_offset_enum_index) == 0x1e) ? 1 : -1];
typedef char render_object_info_size[(sizeof(void *) != 4 || (sizeof(s_render_object_info) == 0x4c)) ? 1 : -1];

#endif
