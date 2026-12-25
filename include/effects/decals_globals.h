#include "effects/decal_system_types.h"
#include "effects/decal_types.h"
#include "effects/decal_message_queue_tls.h"
#include "rasterizer/rasterizer_depth_bias_globals.h"
#ifndef EFFECTS_DECALS_GLOBALS_H
#define EFFECTS_DECALS_GLOBALS_H

#include "rasterizer/rasterizer_floating_point_depth.h"

#include "render/render_objects_globals.h"
#include "effects/effect_array_globals.h"

#include "rasterizer/rasterizer.h"

#include "game/game_globals_storage.h"

class c_decal;
class c_decal_system;
struct s_data_array;
#include "math/real_math_types.h"
struct s_collision_test_flags;
struct s_game_cluster_bit_vectors;

struct s_decals_pass_counts
{
    unsigned long system_count;
    unsigned long decal_count;
    long vertex_count;
    long index_count;
};
typedef char decals_pass_counts_size[(sizeof(s_decals_pass_counts) == 0x10) ? 1 : -1];

extern "C" {
#include "memory/shared_resource_allocator.h"

extern bool g_decal_system_last_allocation_succeeded[2];
extern unsigned char g_decal_last_allocation_succeeded[2];
extern __declspec(thread) s_decals_pass_counts *g_decal_counts;
extern __declspec(thread) s_data_array *g_decal_array;
extern s_game_cluster_bit_vectors x_last_known_cluster_pvs;
extern real_plane3d g_decals_scratch_plane;
}

extern s_collision_test_flags k_decal_vector_test_mask;

#endif // EFFECTS_DECALS_GLOBALS_H
