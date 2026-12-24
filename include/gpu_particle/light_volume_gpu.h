#ifndef GPU_PARTICLE_LIGHT_VOLUME_GPU_H
#define GPU_PARTICLE_LIGHT_VOLUME_GPU_H

// Functions defined in tu/graphicslibxbox/light_volume_gpu.cpp.

#include "effects/beam_gpu_types.h"
#include "effects/light_volume_gpu_types.h"
#include "gpu_particle/shader_slot_types.h"

template<> void s_gpu_shader<c_beam_gpu::s_update_vertex_shader_constant_list>::initialize(c_rasterizer_constant_table_ref table_ref);

// Overall-state constant layout the update/render shader states upload.
__declspec(align(16)) struct beam_gpu_scalar { float value; };
__declspec(align(16)) struct beam_gpu_pair { real_vector2d value; };
__declspec(align(16)) struct beam_gpu_position { real_point3d value; };
__declspec(align(16)) struct beam_gpu_direction { real_vector3d value; };
__declspec(align(16)) struct beam_gpu_profile { float m_origin_fade, m_origin_cutoff, m_edge_fade, m_edge_cutoff; };
struct beam_gpu_shader_overall {
    beam_gpu_scalar m_profile_type, m_ngon_sides, m_appearance_flags, m_offset, m_num_profiles, m_percentile_step, m_capped_length, m_cap_percentage;
    beam_gpu_pair m_uv_tiling_rate, m_uv_scroll_rate;
    beam_gpu_scalar m_game_time;
    beam_gpu_position m_origin;
    beam_gpu_direction m_direction;
    beam_gpu_profile m_fade;
    beam_gpu_scalar m_inputs[12];
};

class c_light_volume_states;
class c_light_volume;

extern "C" void light_volume_gpu_initialize_for_game(void);
extern "C" void beam_gpu_initialize_for_game(void);
extern "C" void light_volume_render_callback(c_light_volume *light_volume);

struct s_pass_state;

extern "C" void light_volume_gpu_set_render_shader_state(const c_light_volume_gpu *light_volume_gpu, s_pass_state *table,
    const c_light_volume_states *states);

#endif // GPU_PARTICLE_LIGHT_VOLUME_GPU_H
