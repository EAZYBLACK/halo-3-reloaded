#ifndef AI_PATH_TYPES_H
#define AI_PATH_TYPES_H

#include <stddef.h>

#include "ai/ai_point3d.h"
#include "ai/hint_ref.h"
#include "ai/sector_ref.h"
#include "cseries/cseries.h"

struct path_input
{
    float pathfinding_radius;
    long ignore_source_object_index;
    long ignore_target_object_index;
    c_ai_point3d start_point;
    c_sector_ref start_sector_ref;
    real_point3d attractor_point;
    long attractor_object_index;
    float attractor_radius;
    float attractor_obstacle_radius; // Attractor strength stored as a float.
    float attractor_weight;
    float search_maximum_distance;
    float hint_link_penalty;
    bool start_valid;
    unsigned char ignore_broken_surfaces;
    bool search_bounded;
    char obstacle_avoid_attractor;
    bool attractor_valid;
    bool giant;
    bool vehicle;
    char : 8;
};

struct path_step_source
{
    short type;
    unsigned short structure_index;
    long sector_link_index;
};

struct path_error_info
{
    short error_stage, num_thresholds;
    union
    {
        long failed_threshold_values[6];
        path_step_source failed_threshold[3];
    };
};

// bits of path_step::flags
enum
{
    _path_step_uninterruptable_bit = 0,
    _path_step_climbing_bit
};

struct path_step
{
    short type;
    short flags;
    c_sector_ref sector_ref;
    c_hint_ref hint_ref;
    c_ai_point3d point;
};

// bits of path_link::adjacent_pathfinding_sector_flags
enum
{
    _sector_walkable = 0,
    _sector_breakable,
    _sector_mobile,
    _sector_source_environment,
    _sector_floor,
    _sector_ceiling,
    _sector_wall_north,
    _sector_wall_south,
    _sector_wall_east,
    _sector_wall_west,
    _sector_crouchable,
    _sector_aligned,
    _sector_step,
    _sector_interior,
    _sector_rail,
    _sector_user
};

// which way a sector faces
const unsigned long k_sector_wall_mask = FLAG(_sector_wall_north) | FLAG(_sector_wall_south) | FLAG(_sector_wall_east) | FLAG(_sector_wall_west);
const unsigned long k_sector_direction_mask = FLAG(_sector_floor) | FLAG(_sector_ceiling) | k_sector_wall_mask;

// Traversal scratch links built per sector by build_path_links_for_sector.
struct path_link
{
    c_sector_ref adjacent_sector_ref;
    short adjacent_pathfinding_sector_flags;
    short : 16;
    union { struct {
    short source_type;
    short structure_bsp_index;
    long index;
    }; path_step_source source; };
    c_ai_point3d base_point;
    real_vector3d link_vector;
    bool threshold;
    bool non_blocking_threshold;
    bool use_distance_metric;
};

typedef char path_link_size[(sizeof(path_link) == 0x30) ? 1 : -1];
typedef char path_input_size[(sizeof(path_input) == 0x4c) ? 1 : -1];
typedef char path_input_unit_offset[(offsetof(path_input, ignore_source_object_index) == 4) ? 1 : -1];
typedef char path_input_destination_object_offset[(offsetof(path_input, ignore_target_object_index) == 8) ? 1 : -1];
typedef char path_input_attractor_object_offset[(offsetof(path_input, attractor_object_index) == 0x2c) ? 1 : -1];
typedef char path_step_source_size[(sizeof(path_step_source) == 8) ? 1 : -1];
typedef char path_error_info_size[(sizeof(path_error_info) == 0x1c) ? 1 : -1];
typedef char path_step_size[(sizeof(path_step) == 0x1c) ? 1 : -1];

#endif // AI_PATH_TYPES_H
