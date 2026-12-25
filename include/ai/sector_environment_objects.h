#ifndef AI_SECTOR_ENVIRONMENT_OBJECTS_H
#define AI_SECTOR_ENVIRONMENT_OBJECTS_H

#include <stddef.h>

#include "math/real_math_types.h"

class c_pathfinding_object
{
public:
    unsigned short type;
    unsigned short policy;
    unsigned char placed;
    unsigned short placement_index;
    unsigned short ref_index;
    unsigned short m_structure_index;
    long object_index;
    long first_sector_index;
    long last_sector_index;
    unsigned char bounding_box_valid;
    real_rectangle3d m_bounding_box;
    long sector_count;
    long vertex_offset;
    long object_object_count;
    long object_intersection_count;
};

typedef char pathfinding_object_size[(sizeof(c_pathfinding_object) == 0x44) ? 1 : -1];
typedef char pathfinding_object_index_offset[(offsetof(c_pathfinding_object, object_index) == 0x0c) ? 1 : -1];
typedef char pathfinding_object_placed_offset[(offsetof(c_pathfinding_object, placed) == 4) ? 1 : -1];
typedef char pathfinding_object_bsp_index_offset[(offsetof(c_pathfinding_object, m_structure_index) == 10) ? 1 : -1];
typedef char pathfinding_object_m_bounding_box_offset[(offsetof(c_pathfinding_object, m_bounding_box) == 28) ? 1 : -1];

struct scenario;

long find_pathfinding_objects(scenario *scenario, short, c_pathfinding_object *pathfinding_objects, long, bool);
short pathfinding_object_get_object_ref_index(long runtime_object_index, short structure_index);

#endif // AI_SECTOR_ENVIRONMENT_OBJECTS_H
