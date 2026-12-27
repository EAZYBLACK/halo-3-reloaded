#ifndef GPU_PARTICLE_GPU_CONSTANT_TABLE_TYPES_H
#define GPU_PARTICLE_GPU_CONSTANT_TABLE_TYPES_H

#include "gpu_particle/desc_types.h"
#include "gpu_particle/shader_info_types.h"
#include "rasterizer/c_rasterizer_constant_table_ref.h"

// Where each of a GPU particle shader's inputs goes. set_struct sends one of them.
struct s_gpu_constant_table_base
{
    c_rasterizer_constant_table_definition *table;
    c_rasterizer_constant_desc *constants;
    unsigned long m_constant_count;
    unsigned char any_in_place;

    void own_constants() const;
    void disown_constants() const;

    __forceinline void set_struct(long index, const void *data) const
    {
        ((const c_rasterizer_constant_table_ref *)this)->set_constants(&constants[index], data);
    }
    // Only the first register_count registers.
    __forceinline void set_struct(long index, unsigned char register_count, const void *data) const
    {
        c_rasterizer_constant_desc desc = constants[index];
        desc.count = register_count;
        ((const c_rasterizer_constant_table_ref *)this)->set_constants(&desc, data);
    }
    // Property functions, four registers each.
    void set_functions(long index, long function_count, const void *functions) const;
};

#endif
