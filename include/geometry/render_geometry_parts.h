#ifndef GEOMETRY_RENDER_GEOMETRY_PARTS_H
#define GEOMETRY_RENDER_GEOMETRY_PARTS_H
#include <stddef.h>

struct s_part
{
    short render_method_index;
    short transparent_sorting_index;
    unsigned short index_start;
    unsigned short index_count;
    short subpart_start;
    short subpart_count;
    unsigned char type;
    unsigned char flags;
    unsigned short budget_vertex_count;
};
typedef char render_geometry_part_size[(sizeof(s_part) == 16) ? 1 : -1];

struct s_subpart
{
    unsigned short index_start;
    unsigned short index_count;
    unsigned short part_index;
    unsigned short budget_vertex_count;
};

typedef char render_geometry_subpart_size[(sizeof(s_subpart) == 8) ? 1 : -1];
#endif
