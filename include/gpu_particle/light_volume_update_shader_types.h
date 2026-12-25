#ifndef GPU_PARTICLE_LIGHT_VOLUME_UPDATE_SHADER_TYPES_H
#define GPU_PARTICLE_LIGHT_VOLUME_UPDATE_SHADER_TYPES_H

#include "gpu_particle/vertex_shader.h"
#include "gpu_particle/light_volume_update_constant_list_types.h"
#include "gpu_particle/gpu_empty_constant_list_types.h"

struct s_light_volume_update_shader_pair
{
    s_gpu_vertex_shader<s_light_volume_update_vertex_shader_constant_list> vertex_shader;
    s_gpu_pixel_shader<s_gpu_empty_constant_list> pixel_shader;

    __forceinline void initialize()
    {
        vertex_shader.initialize();
        pixel_shader.initialize();
    }
};

#endif // GPU_PARTICLE_LIGHT_VOLUME_UPDATE_SHADER_TYPES_H
