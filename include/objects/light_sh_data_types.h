#ifndef OBJECTS_LIGHT_SH_DATA_TYPES_H
#define OBJECTS_LIGHT_SH_DATA_TYPES_H

#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "render/render_lighting_types.h"

struct s_sh_light_state {
    long object_index;
    render_lighting final_render_lighting;
    float sampled_lighting_scale;
    float sh_r[9];
    float sh_g[9];
    float sh_b[9];
    long cinematic_lighting_tag_index;
    real_matrix4x3 camera_matrix;
};

typedef char light_sh_data_sampled_lighting_scale_offset[(offsetof(s_sh_light_state, sampled_lighting_scale) == 0x21c) ? 1 : -1];

#endif // OBJECTS_LIGHT_SH_DATA_TYPES_H
