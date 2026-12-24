#ifndef EFFECTS_BEAM_GPU_H
#define EFFECTS_BEAM_GPU_H

#include <stddef.h>
#include "memory/data_types.h"
#include "memory/data.h"
#include "effects/effect_runtime_storage.h"

template<class ConstantList> struct s_gpu_constant_table;
class c_beam_states;
class c_beam_system;

#include "effects/beam_gpu_types.h"

__forceinline c_beam_gpu *c_beam_gpu::get(long volume_index)
    {
        return datum_get<c_beam_gpu>(g_beam_gpu_data, volume_index);
    }

#endif
