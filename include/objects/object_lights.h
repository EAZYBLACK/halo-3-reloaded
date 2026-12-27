#ifndef OBJECTS_OBJECT_LIGHTS_H
#define OBJECTS_OBJECT_LIGHTS_H

// Functions defined in tu/objectslibxbox/object_lights.cpp that other units call.

union real_point3d;
union real_vector3d;
struct s_geometry_sample;

long lights_distant_lighting_at_point_new(long flags, long object_index, long ignore_object_index, bool need_valid_sample,
	const real_point3d *position, s_geometry_sample *out_sample, real_vector3d *override_direction, bool is_flying);

#endif // OBJECTS_OBJECT_LIGHTS_H
