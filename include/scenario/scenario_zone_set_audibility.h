#ifndef SCENARIO_SCENARIO_ZONE_SET_AUDIBILITY_H
#define SCENARIO_SCENARIO_ZONE_SET_AUDIBILITY_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

struct scenario_audibility_room_bounds
{
    long first_room_index;
    long room_index_count;
};

struct s_game_audibility_bsp_game_portal_mapping
{
    long first_door_occluder_index;
    unsigned long door_occluder_count;
};

// Zone-set audibility tag element. The perception
// initializer reads the bounds mapping and room indices.
struct s_game_audibility
{
    long door_occluder_count;
    long room_count;
    float minimum_room_distance;
    float maximum_room_distance;
    c_typed_tag_block<unsigned long> door_portals_encoded_pas;
    c_typed_tag_block<unsigned long> room_door_portal_encoded_pas;
    s_tag_block ai_deafening_encoded_pas;
    s_tag_block room_to_room_encoded_distances;
    c_typed_tag_block<s_game_audibility_bsp_game_portal_mapping> game_portal_to_door_occluder_mapping;
    s_tag_block bsp_cluster_to_room_index_bounds;
    s_tag_block cluster_reference_to_room_index_storage;
};

typedef char scenario_zone_set_audibility_size[(sizeof(s_game_audibility) == 0x64) ? 1 : -1];
typedef char scenario_zone_set_audibility_bounds_offset[(offsetof(s_game_audibility, bsp_cluster_to_room_index_bounds) == 0x4c) ? 1 : -1];
typedef char scenario_zone_set_audibility_indices_offset[(offsetof(s_game_audibility, cluster_reference_to_room_index_storage) == 0x58) ? 1 : -1];

#endif
