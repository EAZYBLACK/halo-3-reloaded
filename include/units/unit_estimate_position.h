#ifndef UNITS_UNIT_ESTIMATE_POSITION_H
#define UNITS_UNIT_ESTIMATE_POSITION_H

union real_point3d;
union real_vector3d;

void unit_estimate_position(long unit_index, short ticks, const real_point3d *origin, const real_vector3d *body_normal,
    const real_vector3d *desired_facing_vector, const real_vector3d *desired_gun_offset, real_point3d *result);

#endif // UNITS_UNIT_ESTIMATE_POSITION_H
