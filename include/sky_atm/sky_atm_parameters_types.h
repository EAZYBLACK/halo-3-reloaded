#ifndef SKY_ATM_SKY_ATM_PARAMETERS_TYPES_H
#define SKY_ATM_SKY_ATM_PARAMETERS_TYPES_H

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// bits of c_atmosphere_setting::m_atmosphere_flags
enum e_atmosphere_flags
{
    k_enable_atmosphere_fog = 0,
    k_atmosphere_override_sun_colors,
    k_atmosphere_enable_patchy_fog
};

struct c_atmosphere_setting
{
    unsigned short m_atmosphere_flags;
    unsigned short : 16;
    string_id name;
    float dominant_light_theta;
    float dominant_light_phi;
    real_rgb_color m_dominant_light_color;
    float m_dominant_light_intensity;
    float reference_datum_plane;
    float rayleigh_height_scale;
    float mie_height_scale;
    float rayleigh_multiplier;
    float mie_multiplier;
    float hg;
    float desaturation;
    float distance_bias;
    float max_fog_thickness;
    real_vector3d beta_m;
    real_vector3d beta_p;
    real_vector3d beta_m_angular_prefix;
    real_vector3d beta_p_angular_prefix;
    float patchy_fog_density;
    float full_intensity_height;
    float half_intensity_height;
    real_vector3d wind_direction;
    s_tag_reference effect_tag;
    float weight;
    float effect_weight;
};

struct c_underwater_setting
{
    long name;
    float murkiness;
    real_rgb_color fog_color;
};

// The scenario global_atmosphere_settings reference selects this 'skya' tag in both
// atmosphere and water rendering. The unmodeled prefix precedes the two blocks.
struct c_sky_atm_parameters
{
    unsigned short sky_atm_flags;
    unsigned short : 16;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    float cluster_search_radius;
    float falloff_start_distance;
    float distance_falloff_power;
    float transparent_sort_distance;
    unsigned char transparent_sort_layer;
    s_tag_block atmosphere_settings;
    c_typed_tag_block<c_underwater_setting> underwater_settings;
};

typedef char sky_atmosphere_setting_size[(sizeof(c_atmosphere_setting) == 0xa4) ? 1 : -1];
typedef char sky_atmosphere_weight_offset[(offsetof(c_atmosphere_setting, weight) == 0x9c) ? 1 : -1];
typedef char sky_atmosphere_falloff_offset[(offsetof(c_sky_atm_parameters, cluster_search_radius) == 0x20) ? 1 : -1];
typedef char sky_atmosphere_sort_layer_offset[(offsetof(c_sky_atm_parameters, transparent_sort_layer) == 0x30) ? 1 : -1];
typedef char sky_water_material_size[(sizeof(c_underwater_setting) == 0x14) ? 1 : -1];
typedef char sky_atmosphere_settings_offset[(offsetof(c_sky_atm_parameters, atmosphere_settings) == 0x34) ? 1 : -1];
typedef char sky_water_underwater_settings_offset[(offsetof(c_sky_atm_parameters, underwater_settings) == 0x40) ? 1 : -1];

#endif
