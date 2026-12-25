#ifndef SKY_ATM_WEIGHTED_ATMOSPHERE_PARAMETERS_H
#define SKY_ATM_WEIGHTED_ATMOSPHERE_PARAMETERS_H

#include <stddef.h>
#include "math/real_math_types.h"

// The atmosphere shader's parameters followed by the patchy-fog parameters.
struct s_weighted_atmosphere_parameters
{
    bool atmosphere_enabled;
    real_rgb_color sun_intensity;
    real_vector3d sun_direction;
    float distance_bias;
    float max_fog_thickness;
    real_rgb_color beta_m;
    real_rgb_color beta_p;
    real_rgb_color beta_m_angular;
    real_rgb_color beta_p_angular;
    float heyey_greenstein;
    float reference_datum_plane;
    float mie_height;
    float rayleigh_height;
    float patchy_fog_density;
    float full_intensity_height;
    float half_intensity_height;
    real_vector3d wind_direction;
};

typedef char weighted_atmosphere_size[(sizeof(s_weighted_atmosphere_parameters) == 0x7c) ? 1 : -1];
typedef char weighted_atmosphere_reference_datum_plane[(offsetof(s_weighted_atmosphere_parameters, reference_datum_plane) == 0x58) ? 1 : -1];
typedef char weighted_atmosphere_patchy_fog_density[(offsetof(s_weighted_atmosphere_parameters, patchy_fog_density) == 0x64) ? 1 : -1];
typedef char weighted_atmosphere_wind_direction[(offsetof(s_weighted_atmosphere_parameters, wind_direction) == 0x70) ? 1 : -1];

#endif
