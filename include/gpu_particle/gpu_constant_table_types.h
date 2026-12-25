#ifndef GPU_PARTICLE_GPU_CONSTANT_TABLE_TYPES_H
#define GPU_PARTICLE_GPU_CONSTANT_TABLE_TYPES_H

#include "gpu_particle/desc_types.h"
#include "gpu_particle/shader_info_types.h"

struct s_gpu_constant_table_base
{
    c_rasterizer_constant_table_definition *table;
    c_rasterizer_constant_desc *constants;
    unsigned long m_constant_count;
    unsigned char any_in_place;

    void own_constants() const;
    void disown_constants() const;
};

#endif
