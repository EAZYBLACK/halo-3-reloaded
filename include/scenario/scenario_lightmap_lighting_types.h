#ifndef SCENARIO_SCENARIO_LIGHTMAP_LIGHTING_TYPES_H
#define SCENARIO_SCENARIO_LIGHTMAP_LIGHTING_TYPES_H
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"

// Serialized lightmap records read by select_instance_entry_point.
// Shorts after the last index pad each record to 4-byte alignment.
struct s_scenario_lightmap_pervertex_data { s_tag_block lightprobe_data; long lightprobe_runtime_vertex_buffer_index; };
struct s_scenario_lightmap_instance_data {
    short lightprobe_texture_array_index;
    short pervertex_block_index;
    short probe_index;
    short pad; };
struct s_per_instance_lightmap_texcoords {
    s_tag_block texture_coordinates;
    short vertex_buffer_index;
    short pad; };

typedef char lighting_cluster_size[(sizeof(s_scenario_lightmap_pervertex_data) == 16) ? 1 : -1];
typedef char structure_lighting_cluster_size[(sizeof(s_scenario_lightmap_instance_data) == 8) ? 1 : -1];
typedef char object_lighting_cluster_size[(sizeof(s_per_instance_lightmap_texcoords) == 16) ? 1 : -1];
typedef char lighting_cluster_samples_offset[(offsetof(s_scenario_lightmap_pervertex_data, lightprobe_runtime_vertex_buffer_index) == 12) ? 1 : -1];
typedef char object_lighting_cluster_samples_offset[(offsetof(s_per_instance_lightmap_texcoords, vertex_buffer_index) == 12) ? 1 : -1];
// Serialized Halo 3 original-platform records. Layout corroborated by TagTool's
// format, where each airprobe stores
// key/fill colors at +0x14/+0x1c and coefficients at +0x24 in each airprobe.
struct half_rgb_lightprobe_with_dominant_light {
    unsigned short dominant_light_direction[3];
    unsigned short pad;
    unsigned short dominant_light_intensity[3];
    unsigned short padding_intensity;
    union {
        unsigned short coefficients[27];
        unsigned short channel_coefficients[3][9];
    };
    unsigned short padding_coefficients;
};
struct s_scenario_lightmap_airprobe {
    real_point3d position;
    long name;
    union { unsigned long flags; unsigned short manual_bsp_flags; };
    half_rgb_lightprobe_with_dominant_light probe;
};
// Per-object static-lighting probes attached to scenery and machine instances.
struct s_scenario_lightmap_scenery_probe {
    c_object_identifier object_id;
    half_rgb_lightprobe_with_dominant_light probe;
};
struct s_scenario_lightmap_device_machine_probe {
    real_point3d position;
    half_rgb_lightprobe_with_dominant_light probe;
};
struct s_scenario_lightmap_device_machine_probe_data {
    c_object_identifier object_id;
    real_rectangle3d bounds;
    // probe_count, probes and probes_definition are the probes tag block (s_tag_block) spelled out.
    long probes_count;
    TAG_POINTER(s_scenario_lightmap_device_machine_probe) probes;
    TAG_POINTER(void) probes_definition;
};
typedef char lightmap_scenery_probe_size[(sizeof(s_scenario_lightmap_scenery_probe) == 0x50) ? 1 : -1];
typedef char lightmap_machine_probe_size[(sizeof(s_scenario_lightmap_device_machine_probe_data) == 0x2c) ? 1 : -1];
typedef char lightmap_machine_probes_count_offset[(offsetof(s_scenario_lightmap_device_machine_probe_data, probes_count) == 0x20) ? 1 : -1];
struct s_scenario_lightmap_entity_data {
    short lightprobe_texture_array_index;
    short pervertex_block_index;
};
typedef char sampling_airprobe_size[(sizeof(s_scenario_lightmap_airprobe) == 0x5c) ? 1 : -1];
typedef char sampling_airprobe_manual_bsp_flags_offset[(offsetof(s_scenario_lightmap_airprobe, manual_bsp_flags) == 0x10) ? 1 : -1];
typedef char sampling_instance_probe_size[(sizeof(half_rgb_lightprobe_with_dominant_light) == 0x48) ? 1 : -1];
#endif
