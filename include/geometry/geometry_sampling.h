#ifndef GEOMETRY_GEOMETRY_SAMPLING_H
#define GEOMETRY_GEOMETRY_SAMPLING_H

#include <vectorintrinsics.h>

// XDK `XMLoadDHenN3` 16-byte unpack tables (integer words; loaded as vectors with `__lvx`).
extern "C" {
extern const unsigned int k_dhenn3_unpack_scale[4];
extern const unsigned int k_dhenn3_unpack_shift[4];
}

// Functions defined in tu/blamlibxbox/geometry_sampling.cpp that other units call.

union real_rgb_color;
union real_vector3d;

void calculate_dominant_light_from_lightprobe(const float *probe_r, const float *probe_g, const float *probe_b,
    real_vector3d *dir, real_rgb_color *intensity, float *contrast);

union real_point3d;
struct s_geometry_sampling_probe;

extern "C" long geometry_sampler_sample_one_air_probe(const real_point3d *sample_point, long air_probe_index, s_geometry_sampling_probe *lighting_sample);

struct s_geometry_sample;
enum e_geometry_sample_result;

extern "C" e_geometry_sample_result geometry_sampler_sample(const real_point3d &ray_start, const real_vector3d &ray_dir, bool ignore_all_objects,
    long ignore_object_index, bool light_probe, bool sample_diffuse, s_geometry_sample &sampled_result);

extern "C" {
}

#include "math/real_math_types.h"
#include "game/materials.h"

struct real_rgb_lightprobe {
    float single_sh_lightprobe[27];
};
struct s_geometry_test_result {
    real_point3d m_collision_point;
    real_point3d m_surface_point;
    real_point2d m_surface_uv;
    real_point2d m_lightmap_uv;
    real_vector3d m_surface_normal;
    long m_structure_bsp_index;
    long m_cluster_index;
    long m_instance_index;
    long m_object_index;
    bool m_has_per_vertex_lightprobe;
    bool m_has_per_pixel_lightmaps;
    bool m_has_single_lightprobe;
    char pad71;
    real_rgb_lightprobe m_single_sh_lightprobe;
    float m_interpolated_per_vertex_lightprobe[3][4];
    union {
        real_vector3d dominant_light_direction;
        real_rgb_color m_interpolated_dominant_light_intensity;
    };
    float m_s;
    float m_t;
    long m_triangle_index;
    real_point3d m_triangle_vertices[3];
    real_point2d m_triangle_uvs[3];
    real_point2d m_triangle_lightmap_uvs[3];
    long m_render_method_index;
    c_global_material_type m_global_material_type;
};


enum e_geometry_test_vector_outcome {
    _geometry_test_vector_outcome_success = 0,
    _geometry_test_vector_outcome_hit_object_but_failed,
    _geometry_test_vector_outcome_hit_bsp_but_failed,
    _geometry_test_vector_outcome_hit_instance_but_failed,
    _geometry_test_vector_outcome_hit_nothing,
};

class c_geometry_sampler {
public:
    static bool g_bounce_light_only;
    static float g_bounce_light_scale;
    static e_geometry_test_vector_outcome geometry_test_vector(const real_point3d &ray_start, const real_vector3d &ray_dir, bool ignore_all_objects,
        long ignore_object_index, bool ignore_lightmap_samples, bool ignore_instanced_geometry, bool get_render_method_index, s_geometry_test_result &result);
    static bool geometry_test_collision_result(long structure_bsp_index, long collision_object_index, long collision_instanced_geometry_instance_index, long collision_surface_index,
        const real_point3d *collision_point, bool ignore_lightmap_samples, bool get_render_method_index, bool &early_out, s_geometry_test_result &test_result);
    static s_geometry_sample m_default_lightprobe_sample;
private:
    static long find_render_method_index_from_collision(long bsp_index, long instance_index, long surface_index);

};

#endif // GEOMETRY_GEOMETRY_SAMPLING_H
