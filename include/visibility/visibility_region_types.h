#ifndef VISIBILITY_VISIBILITY_REGION_TYPES_H
#define VISIBILITY_VISIBILITY_REGION_TYPES_H

#include "visibility/visibility_projection_types.h"
#include "objects/object_reference_types.h"
#include "memory/static_arrays.h"

// Region layout shared by portal traversal and structure collection.
struct visibility_cluster
{
    union { struct { signed char bsp_index; unsigned char cluster_index; }; s_cluster_reference cluster_reference; };
    short volume_counts[6];
    short first_volume_indices[6];
};

struct s_visibility_region
{
    short projection_count;
    visibility_projection projections[6];
    short cluster_count;
    visibility_cluster clusters[128];
    long cluster_remap_table[128];
    short volume_count;
    visibility_volume volumes[512];
};

// One visibility question (what can this view, light or sphere see?) and the region that answers it.
struct s_visibility_input
{
    s_visibility_region region;
    s_cluster_reference cluster_reference;
    long user_index;
    long player_window_index;
    long flags;
    short projection_count;
    real_point3d sphere_center;
    float sphere_radius;
    long collection_type;
    long collection_shape;
    long visible_items_marker_index;
    unsigned long visible_cluster_bitvector[16][8];
    c_static_array<c_static_array<char, 256>, 16> cluster_to_visibility_cluster_lookup;
};

typedef char layout_check_1[(sizeof(visibility_cluster) == 0x1a) ? 1 : -1];
typedef char layout_check_2[(sizeof(s_visibility_region) == 0x2fc40) ? 1 : -1];
typedef char layout_check_3[(offsetof(s_visibility_region, clusters) == 0xd32) ? 1 : -1];
typedef char layout_check_4[(offsetof(s_visibility_region, volumes) == 0x1c40) ? 1 : -1];
typedef char layout_check_5[(offsetof(s_visibility_input, flags) == 0x2fc4c) ? 1 : -1];
typedef char layout_check_6[(offsetof(s_visibility_input, sphere_center) == 0x2fc54) ? 1 : -1];
typedef char layout_check_7[(offsetof(s_visibility_input, visible_cluster_bitvector) == 0x2fc70) ? 1 : -1];
typedef char layout_check_8[(offsetof(s_visibility_input, region.projections) == 0x10) ? 1 : -1];
typedef char layout_check_9[(sizeof(s_visibility_input) == 200304) ? 1 : -1];

#endif
