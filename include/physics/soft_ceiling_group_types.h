#ifndef PHYSICS_SOFT_CEILING_GROUP_TYPES_H
#define PHYSICS_SOFT_CEILING_GROUP_TYPES_H

#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "physics/soft_ceiling_triangle_types.h"

// values of s_structure_soft_ceiling::type
enum e_soft_ceiling_type
{
    _soft_ceiling_type_acceleration = 0,
    _soft_ceiling_type_soft_kill,
    _soft_ceiling_type_slip_surface,
    k_soft_ceiling_type_count
};

struct s_structure_soft_ceiling {
    long name;
    unsigned short type;
    short pad6;
    long triangles_count;
    TAG_POINTER(s_structure_soft_ceiling_triangle) triangles;
    long pad10;
};

#endif // PHYSICS_SOFT_CEILING_GROUP_TYPES_H
