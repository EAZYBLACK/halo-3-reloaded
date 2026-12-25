#ifndef RENDER_RENDER_LIGHTING_TYPES_H
#define RENDER_RENDER_LIGHTING_TYPES_H
#include <stddef.h>
#include "geometry/geometry_sampling_types.h"
#include "cubemaps/cubemap_sample.h"

// Shared layout used by cached lighting, interpolation and shader externs.
struct render_lighting
{
    real_vector3d shadow_direction;
    s_geometry_sample lightprobe_sample;
    c_dynamic_cubemap_sample cubemap_state;
    long cinematic_sh_light_index;
};
typedef char render_lighting_size[(sizeof(render_lighting) == 0x218) ? 1 : -1];
typedef char render_lighting_lightprobe_sample_offset[(offsetof(render_lighting, lightprobe_sample) == 0xc) ? 1 : -1];
typedef char render_lighting_cubemap_state_offset[(offsetof(render_lighting, cubemap_state) == 0x204) ? 1 : -1];
#endif
