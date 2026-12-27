#ifndef UNITS_VEHICLE_TYPE_HUMAN_PLANE_EXIT_H
#define UNITS_VEHICLE_TYPE_HUMAN_PLANE_EXIT_H

union real_point3d;
extern "C" void equipment_calculate_spawn_location(long vehicle_index, float distance, float height, float radius,
    short seat_type, real_point3d *point, bool unused);

#endif // UNITS_VEHICLE_TYPE_HUMAN_PLANE_EXIT_H
