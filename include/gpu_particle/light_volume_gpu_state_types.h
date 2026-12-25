#ifndef GPU_PARTICLE_LIGHT_VOLUME_GPU_STATE_TYPES_H
#define GPU_PARTICLE_LIGHT_VOLUME_GPU_STATE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

// Overall state the update and render shaders of one light volume read: one 16-byte register per scalar
// or vector, then its ten state values.
struct s_light_volume_gpu_overall_state
{
    real_vector4d m_appearance_flags;
    real_vector4d m_brightness_ratio;
    real_vector4d m_offset;
    real_vector4d m_num_profiles;
    real_vector4d m_profile_distance;
    real_vector4d m_profile_length;
    real_point3d m_origin;
    float origin_w;
    real_vector3d m_direction;
    float direction_w;
    real_vector4d m_inputs[10];
};

typedef char light_volume_gpu_overall_state_size[(sizeof(s_light_volume_gpu_overall_state) == 0x120) ? 1 : -1];
typedef char light_volume_gpu_overall_state_origin_offset[(offsetof(s_light_volume_gpu_overall_state, m_origin) == 0x60) ? 1 : -1];
typedef char light_volume_gpu_overall_state_direction_offset[(offsetof(s_light_volume_gpu_overall_state, m_direction) == 0x70) ? 1 : -1];
typedef char light_volume_gpu_overall_state_inputs_offset[(offsetof(s_light_volume_gpu_overall_state, m_inputs) == 0x80) ? 1 : -1];

#endif // GPU_PARTICLE_LIGHT_VOLUME_GPU_STATE_TYPES_H
