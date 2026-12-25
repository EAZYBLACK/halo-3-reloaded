#ifndef MATH_SPHERICAL_HARMONICS_H
#define MATH_SPHERICAL_HARMONICS_H

// Functions defined in tu/blamlibxbox/spherical_harmonics.cpp that other units call.

union real_vector3d;

extern "C" bool sh_eval_cone_light(unsigned long order, const real_vector3d *direction, float radius,
    float r_longensity, float g_longensity, float b_longensity, float *r_out, float *g_out, float *b_out);

float *sh_scale(float *out, unsigned long order, const float *values, float scale);
float sh_reconstruct_order_3(real_vector3d *direction, float *sh_coefficients);
// match: 0x172720: b is __restrict in the mangled name ?sh_add@@YAPAMPAMKPBMPIBM@Z (PIBM)
float *sh_add(float *out, unsigned long order, const float *pa, const float *__restrict pb);
bool sh_eval_directional_light(unsigned long order, const real_vector3d *dir,
    float r_intensity, float g_intensity, float b_intensity, float *r_out, float *g_out, float *b_out);
float *sh_eval_direction(float *out, unsigned long order, const real_vector3d *game_world_dir);

#endif // MATH_SPHERICAL_HARMONICS_H
