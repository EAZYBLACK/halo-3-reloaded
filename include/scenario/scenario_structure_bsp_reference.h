#ifndef SCENARIO_SCENARIO_STRUCTURE_BSP_REFERENCE_H
#define SCENARIO_SCENARIO_STRUCTURE_BSP_REFERENCE_H

#include <stddef.h>

#include "tag_files/tag_types.h"

struct scenario_structure_bsp_reference
{
    s_tag_reference structure_bsp;
    s_tag_reference structure_design;
    char spare_before_default_sky_index[0x42 - 32];
    short default_sky_reference_index;
    short default_instance_fade_start_pixels;
    short default_instance_fade_end_pixels;
    s_tag_reference cubemap_bitmap_group_reference;
    s_tag_reference wind_reference;
    char cloned_bsp_flags[108 - 0x68];
};

typedef char scenario_structure_default_instance_fade_start_pixels_offset[(offsetof(scenario_structure_bsp_reference, default_instance_fade_start_pixels) == 0x44) ? 1 : -1];
typedef char scenario_structure_default_instance_fade_end_pixels_offset[(offsetof(scenario_structure_bsp_reference, default_instance_fade_end_pixels) == 0x46) ? 1 : -1];

typedef char scenario_structure_bsp_reference_size[(sizeof(scenario_structure_bsp_reference) == 108) ? 1 : -1];
typedef char scenario_structure_bsp_reference_decorator_offset[(offsetof(scenario_structure_bsp_reference, cubemap_bitmap_group_reference.index) == 0x54) ? 1 : -1];
typedef char scenario_structure_bsp_reference_wind_reference_offset[(offsetof(scenario_structure_bsp_reference, wind_reference.index) == 0x64) ? 1 : -1];
typedef char scenario_structure_bsp_reference_tag_index_offset[(offsetof(scenario_structure_bsp_reference, structure_bsp.index) == 12) ? 1 : -1];
// Water physics reads the structure design index and
// passes that index to tag_get('sddt', index).
typedef char scenario_structure_bsp_reference_design_index_offset[(offsetof(scenario_structure_bsp_reference, structure_design.index) == 28) ? 1 : -1];

#endif // SCENARIO_SCENARIO_STRUCTURE_BSP_REFERENCE_H
