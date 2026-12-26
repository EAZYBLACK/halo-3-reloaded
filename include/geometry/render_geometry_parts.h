#ifndef GEOMETRY_RENDER_GEOMETRY_PARTS_H
#define GEOMETRY_RENDER_GEOMETRY_PARTS_H
#include <stddef.h>

// bits of s_part::flags
enum e_part_flags
{
    _part_dislikes_photons_bit = 0,
    _part_ignored_by_lightmapper_bit,
    _part_has_transparent_sorting_plane_bit,
    _part_is_water_surface
};

// values of s_part::type
enum e_geometry_part_type
{
    _geometry_part_type_opaque_not_drawn = 0,
    _geometry_part_type_opaque_shadow_only,
    _geometry_part_type_opaque_shadow_casting,
    _geometry_part_type_opaque_non_shadowing,
    _geometry_part_type_transparent,
    _geometry_part_type_lightmap_only,
    NUMBER_OF_GEOMETRY_PART_TYPES
};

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
