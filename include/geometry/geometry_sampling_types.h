#ifndef GEOMETRY_GEOMETRY_SAMPLING_TYPES_H
#define GEOMETRY_GEOMETRY_SAMPLING_TYPES_H

#include <stddef.h>

#include "math/real_math_types.h"

// The light sample shared by the sampler and object lighting.
struct s_geometry_sample
{
    real_point3d sample_point;
    float light_probe_r[36];
    float light_probe_g[36];
    float light_probe_b[36];
    real_vector3d diffuse;
    real_vector3d normal;
    real_vector3d dominant_light_direction;
    real_rgb_color dominant_light_intensity;
    float dominant_light_contrast;
    bool needs_interpolation;
    float chocalate_mountain_scale;
};

enum e_geometry_sample_result
{
    _geometry_sample_result_sampled = 0,
    _geometry_sample_result_no_lightprobes,
    _geometry_sample_result_no_geometry,
    _geometry_sample_result_unlit_geometry,
    _geometry_sample_result_no_lightmap,
    _geometry_sample_result_no_lighting_data,
};

typedef char geometry_sample_size[(sizeof(s_geometry_sample) == 0x1f8) ? 1 : -1];
typedef char geometry_sample_light_probe_r_offset[(offsetof(s_geometry_sample, light_probe_r) == 0xc) ? 1 : -1];
typedef char geometry_sample_light_probe_g_offset[(offsetof(s_geometry_sample, light_probe_g) == 0x9c) ? 1 : -1];
typedef char geometry_sample_light_probe_b_offset[(offsetof(s_geometry_sample, light_probe_b) == 0x12c) ? 1 : -1];
typedef char geometry_sample_needs_interpolation_offset[(offsetof(s_geometry_sample, needs_interpolation) == 0x1f0) ? 1 : -1];
 typedef char geometry_sample_chocalate_mountain_scale_offset[(offsetof(s_geometry_sample, chocalate_mountain_scale) == 0x1f4) ? 1 : -1];

#endif // GEOMETRY_GEOMETRY_SAMPLING_TYPES_H
