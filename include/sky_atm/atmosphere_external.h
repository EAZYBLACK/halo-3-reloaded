#ifndef SKY_ATM_ATMOSPHERE_EXTERNAL_H
#define SKY_ATM_ATMOSPHERE_EXTERNAL_H

struct real_linear_rgb_color;
union real_vector3d;

// Sky lighting query used by atmosphere_fog_interface_get_sun_parameters.
extern "C" void get_sun_constants_from_sky(long scenario_sky_index, real_linear_rgb_color *sun_intensity, real_vector3d *sun_direction);

#endif
