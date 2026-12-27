#ifndef SKY_ATM_ATMOSPHERE_RENDER_INTERFACE_H
#define SKY_ATM_ATMOSPHERE_RENDER_INTERFACE_H

// Atmosphere-side views of the C render interface.
// Other rendering units retain their private setting and sky-index views.
struct s_cluster_reference;
struct c_atmosphere_setting;
struct s_weighted_atmosphere_parameters;
struct s_atmosphere_sky_index;
struct real_linear_rgb_color;
union real_vector3d;

extern "C" void atmosphere_fog_interface_accumulate_atmosphere_settings(
    s_cluster_reference starting_cluster_reference, const c_atmosphere_setting *src_parameters, s_weighted_atmosphere_parameters *accumulated_parameters, float weight);
extern "C" void atmosphere_fog_interface_get_sun_parameters(
    s_atmosphere_sky_index starting_cluster_reference, const c_atmosphere_setting *setting, real_linear_rgb_color *sun_intensity, real_vector3d *sun_direction);

#endif // SKY_ATM_ATMOSPHERE_RENDER_INTERFACE_H
