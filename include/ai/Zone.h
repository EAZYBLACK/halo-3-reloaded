#ifndef AI_ZONE_H
#define AI_ZONE_H

#include <stddef.h>

#include "ai/ai_point3d.h"
#include "tag_files/tag_types.h"

// A reference to one area of one zone (ai\Zone.cpp; ZONE_AREA_REF_NONE lives there in the March 2007
// debug build). Copied and compared by value as one word.
#pragma pack(push, 2)
struct zone_area_ref
{
    union
    {
        struct { short zone_index; short area_index; };
        long value;
    };
};
#pragma pack(pop)

typedef char zone_area_ref_size[(sizeof(zone_area_ref) == 4) ? 1 : -1];

extern zone_area_ref ZONE_AREA_REF_NONE;

// bits of area_definition::flags
enum
{
    _area_flags_vehicle_bit = 0,
    _area_flags_perch_DEPRECATED_bit,
    _area_flags_manual_reference_frame_bit,
    _area_flags_turret_deployment_bit
};

struct area_definition
{
    char name[32];
    long flags;
    c_ai_point3d mean_point;
    float std_dev;                              // squads: adoption and dynamic-area falloff
    short starting_index;
    short count;
    unsigned long cluster_occupancy_bitvector[8];             // squads_test_activation intersects these with the BSP PVS.
    short manual_reference_frame;
    short area_type;
    s_tag_block flight_hint_references;
};

struct zone_definition
{
    char name[32];
    unsigned long flags;
    short runtime_structure_bsp_reference_index;
    unsigned short bsp_flags;
    s_tag_block firing_points;
    s_tag_block areas;
};

typedef char area_definition_std_dev_offset[(offsetof(area_definition, std_dev) == 0x34) ? 1 : -1];
typedef char area_definition_flags_offset[(offsetof(area_definition, flags) == 0x20) ? 1 : -1];
typedef char area_definition_size[(sizeof(area_definition) == 0x6c) ? 1 : -1];
typedef char area_definition_mean_point_offset[(offsetof(area_definition, mean_point) == 0x24) ? 1 : -1];
typedef char area_definition_firing_position_offset[(offsetof(area_definition, starting_index) == 0x38) ? 1 : -1];
typedef char area_definition_flight_hint_references_offset[(offsetof(area_definition, flight_hint_references) == 0x60) ? 1 : -1];
typedef char area_definition_cluster_occupancy_bitvector_offset[(offsetof(area_definition, cluster_occupancy_bitvector) == 0x3c) ? 1 : -1];
typedef char area_definition_name_offset[(offsetof(area_definition, name) == 0) ? 1 : -1];
typedef char area_definition_manual_reference_frame_offset[(offsetof(area_definition, manual_reference_frame) == 0x5c) ? 1 : -1];
typedef char area_definition_area_type_offset[(offsetof(area_definition, area_type) == 0x5e) ? 1 : -1];
typedef char zone_definition_size[(sizeof(zone_definition) == 0x40) ? 1 : -1];
typedef char zone_definition_name_offset[(offsetof(zone_definition, name) == 0) ? 1 : -1];
typedef char zone_definition_flags_offset[(offsetof(zone_definition, flags) == 0x20) ? 1 : -1];
typedef char zone_definition_runtime_structure_bsp_reference_index_offset[(offsetof(zone_definition, runtime_structure_bsp_reference_index) == 0x24) ? 1 : -1];
typedef char zone_definition_bsp_flags_offset[(offsetof(zone_definition, bsp_flags) == 0x26) ? 1 : -1];
typedef char zone_definition_areas_offset[(offsetof(zone_definition, areas) == 0x34) ? 1 : -1];
typedef char zone_definition_firing_points_offset[(offsetof(zone_definition, firing_points) == 0x28) ? 1 : -1];

// Functions defined in tu/ailibxbox/Zone.cpp that other units call.

area_definition *zone_get_area(short zone_index, short area_index);

#endif // AI_ZONE_H
