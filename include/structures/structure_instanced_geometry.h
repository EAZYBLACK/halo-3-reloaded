#ifndef STRUCTURES_STRUCTURE_INSTANCED_GEOMETRY_H
#define STRUCTURES_STRUCTURE_INSTANCED_GEOMETRY_H

#include "cseries/cseries.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"
#include <stddef.h>

struct s_collision_bsp_physics_definition;

// Instance placements store the transform and world bounds;
// render_structure supplies the flags and cubemap; visibility supplies the fade limits.
struct structure_instanced_geometry_instance
{
    real_matrix4x3 world_transform;
    short definition_block_index;
    unsigned short flags;
    short lightmap_texcoord_block_index;
    // Filler between the lightmap texcoords index and the world bounds; no in-tree reader uses these bytes.
    char bounding_sphere_padding[6];
    real_point3d world_bounding_sphere_center;
    float world_bounding_sphere_radius;
    unsigned long transform_checksum;
    string_id name;
    short pathfinding_policy;
    short lightmapping_policy;
    float lightmap_resolution_scale;
    union
    {
        c_typed_tag_block<s_collision_bsp_physics_definition> bsp_physics;
        struct
        {
            long physics_count;
            TAG_POINTER(struct havok_runtime_pool_instance_collision) collision;
            long physics_definition;
        };
    };
    short fade_screen_pixels_start;
    short fade_screen_pixels_end;
    short cubemap_0_bitmap_index;
    // Trailing filler after the cubemap index; no in-tree reader uses these bytes.
    char instance_tail_padding[6];
};

typedef char structure_instance_lightmap_texcoords_offset[(offsetof(structure_instanced_geometry_instance, lightmap_texcoord_block_index) == 0x38) ? 1 : -1];
typedef char structure_instance_lightmapping_policy_offset[(offsetof(structure_instanced_geometry_instance, lightmapping_policy) == 0x5a) ? 1 : -1];
typedef char structure_instance_bsp_physics_offset[(offsetof(structure_instanced_geometry_instance, bsp_physics) == 0x60) ? 1 : -1];

typedef char structure_instance_collision_offset[(offsetof(structure_instanced_geometry_instance, collision) == 0x64) ? 1 : -1];

typedef char structure_instance_layout_1[(sizeof(structure_instanced_geometry_instance) == 0x78) ? 1 : -1];
typedef char structure_instance_layout_2[(offsetof(structure_instanced_geometry_instance, definition_block_index) == 0x34) ? 1 : -1];
typedef char structure_instance_layout_3[(offsetof(structure_instanced_geometry_instance, world_bounding_sphere_center) == 0x40) ? 1 : -1];
typedef char structure_instance_layout_4[(offsetof(structure_instanced_geometry_instance, world_bounding_sphere_radius) == 0x4c) ? 1 : -1];
typedef char structure_instance_transform_checksum_offset[(offsetof(structure_instanced_geometry_instance, transform_checksum) == 0x50) ? 1 : -1];
typedef char structure_instance_name_offset[(offsetof(structure_instanced_geometry_instance, name) == 0x54) ? 1 : -1];
typedef char structure_instance_pathfinding_policy_offset[(offsetof(structure_instanced_geometry_instance, pathfinding_policy) == 0x58) ? 1 : -1];
typedef char structure_instance_lightmap_resolution_scale_offset[(offsetof(structure_instanced_geometry_instance, lightmap_resolution_scale) == 0x5c) ? 1 : -1];
typedef char structure_instance_layout_5[(offsetof(structure_instanced_geometry_instance, fade_screen_pixels_start) == 0x6c) ? 1 : -1];
typedef char structure_instance_layout_6[(offsetof(structure_instanced_geometry_instance, cubemap_0_bitmap_index) == 0x70) ? 1 : -1];

#endif
