#ifndef GEOMETRY_RENDER_GEOMETRY_MESH_TYPES_H
#define GEOMETRY_RENDER_GEOMETRY_MESH_TYPES_H
#include "tag_files/tag_types.h"
#include <stddef.h>

// Element of s_mesh::instance_buckets: one mesh supernode with its block of instance indices.
struct s_instance_bucket
{
    unsigned short mesh_index;
    unsigned short definition_index;
    c_typed_tag_block<unsigned short> instances;
};

typedef char mesh_instance_bucket_size[(sizeof(s_instance_bucket) == 16) ? 1 : -1];
typedef char mesh_instance_bucket_instances_offset[(offsetof(s_instance_bucket, instances) == 4) ? 1 : -1];

// bits of s_mesh::flags
enum e_mesh_flags
{
    _mesh_has_vertex_color_bit = 0,
    _mesh_use_region_index_for_transparent_sorting_bit,
    _mesh_use_vertex_buffers_for_indices_bit,
    _mesh_has_per_instance_lighting_bit,
    _mesh_is_unindexed_bit,
    k_number_of_mesh_flags
};

// Xbox 360 serialized mesh: rigid node and vertex format at 0x2d and 0x2e.
struct s_mesh
{
    s_tag_block parts;
    s_tag_block subparts;
    short vertex_buffer_indices[8];
    short index_buffer_indices[2];
    unsigned char flags;
    unsigned char rigid_node_index;
    unsigned char vertex_type;
    unsigned char transfer_vector_vertex_type;
    unsigned char index_buffer_type;
    unsigned char alignment[3];
    s_tag_block instance_buckets;
    s_tag_block water_indices_start;
};
struct s_per_mesh_node_map
{
    long node_map_count;
    TAG_POINTER(const unsigned char) node_map;
    TAG_POINTER(void) node_map_definition;
};
typedef char mesh_size[(sizeof(s_mesh) == 0x4c) ? 1 : -1];
typedef char mesh_node_offset[(offsetof(s_mesh, rigid_node_index) == 0x2d) ? 1 : -1];
typedef char mesh_vertex_type_offset[(offsetof(s_mesh, vertex_type) == 0x2e) ? 1 : -1];
#endif
