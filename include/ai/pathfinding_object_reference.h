#ifndef AI_PATHFINDING_OBJECT_REFERENCE_H
#define AI_PATHFINDING_OBJECT_REFERENCE_H
#include <stddef.h>
#include "tag_files/tag_types.h"

enum
{
    _pathfinding_object_type_none = -1,
    _pathfinding_object_type_environment,
    _pathfinding_object_type_scenery,
    _pathfinding_object_type_machine,
    _pathfinding_object_type_crate,
    _pathfinding_object_type_giant,
    _pathfinding_object_type_poop,
    _pathfinding_object_type_volume,
    _pathfinding_object_type_polygon,
    k_pathfinding_object_type_count
};

struct environment_object_bsp_reference
{
    unsigned long bsp_reference;
    short node_index;
    short unused;
    s_tag_block bsp2d_refs;
    long vertex_offset;
};
struct pathfinding_object_reference
{
    unsigned short flags;
    short unused;
    long count;
    TAG_POINTER(environment_object_bsp_reference) entries;
    long bsp_block_definition;
    long object_unique_id;
    short origin_bsp_index;
    unsigned char object_type;
    unsigned char source;
};
typedef char pathfinding_object_reference_size[(sizeof(pathfinding_object_reference) == 0x18) ? 1 : -1];
typedef char pathfinding_object_bsp_reference_size[(sizeof(environment_object_bsp_reference) == 0x18) ? 1 : -1];
#endif
