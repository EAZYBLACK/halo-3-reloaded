#ifndef SCENARIO_SCENARIO_LIGHT_TYPES_H
#define SCENARIO_SCENARIO_LIGHT_TYPES_H

#include "scenario/scenario_objects.h"

// values of s_scenario_light::lightmap_type
enum
{
    _scenario_light_lightmap_type_default = 0,
    _scenario_light_lightmap_type_dynamic,
    _scenario_light_lightmap_type_mixed,
    _scenario_light_lightmap_type_static,
    k_number_of_scenario_light_lightmap_types
};

// Light-specific placement fields extending the common scenario object.
// The common scenario object supplies the palette index used by game_create_objects.
struct s_scenario_light : s_scenario_object_datum
{
    char device[8];
    short type;
    unsigned short flags;
    unsigned short lightmap_type;
    unsigned short lightmap_flags;
    float lightmap_half_life;
    float lightmap_light_scale;
    real_point3d target_point;
    float width;
    float height_scale;
    float field_of_view;
    float falloff_distance;
    float cutoff_distance;
};

// One palette entry describing an object type available for placement.
struct scenario_object_palette_entry
{
    s_tag_reference reference;
    // Sandbox menus use the palette entry string identifier at +0x10.
    union { long display_name; long category; };
    long maximum_instances_allowed;
    float price_per_instance;
    char spare_after_price[20];
};

typedef char scenario_light_size[(sizeof(s_scenario_light) == 0x8c) ? 1 : -1];
typedef char scenario_light_type_offset[(offsetof(s_scenario_light, type) == 0x5c) ? 1 : -1];
typedef char scenario_object_palette_entry_size[(sizeof(scenario_object_palette_entry) == 0x30) ? 1 : -1];

typedef char scenario_object_palette_entry_index_offset[(offsetof(scenario_object_palette_entry, reference) + offsetof(s_tag_reference, index) == 0xc) ? 1 : -1];
typedef char scenario_object_palette_entry_maximum_offset[(offsetof(scenario_object_palette_entry, maximum_instances_allowed) == 0x14) ? 1 : -1];
typedef char scenario_object_palette_entry_price_per_instance_offset[(offsetof(scenario_object_palette_entry, price_per_instance) == 0x18) ? 1 : -1];

#endif
