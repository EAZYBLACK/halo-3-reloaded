#ifndef UNITS_GIANTS_H
#define UNITS_GIANTS_H

// Functions defined in tu/objectslibxbox/giants.cpp.

void giant_setup_foot_tracking_data(long giant_index);
void giant_setup_buckling_parameters(long giant_index);
bool giant_handle_motor_update(long giant_index, bool allow_giant_ik_and_elevation_control);
extern "C" float giant_buckling_magnitude_get(long giant_index);
extern "C" long giant_waiting_to_buckle_or_buckling(long giant_index);

class c_animation_manager;
void giant_animation_setup_mixing_board(c_animation_manager *animation_manager);

struct real_matrix4x3;
union real_point3d;
union real_vector3d;

bool giant_find_ground_point(long giant_index, union real_point3d const * foot_point, union real_point3d * test_point_out,
    union real_vector3d * test_vector_out, union real_point3d * ground_point_out);
extern "C" long giant_get_variant_animation_state(long giant_index);
void setup_buckling_globals(long giant_index, long x_step_count, long y_step_count, const real_matrix4x3 *world_center_matrix,
    float x_min, float y_min, float x_stride, float y_stride);
bool giant_solve_future_marker_position(long giant_index, long marker_name, long frame_index, real_matrix4x3 *marker_matrix_out);

class c_sector_ref;

void giant_find_pathfinding_location(long giant_index, short *, long *, c_sector_ref * sector, real_point3d *point, long *object_index, unsigned long *flags);

struct s_buckling_workspace;

// match: 0x375fb0: __restrict on this first declaration pins the I in the mangled name
float compute_score_of_buckle_angles(const s_buckling_workspace *__restrict workspace, float pitch_radians, float roll_radians,
    const real_matrix4x3 *max_depth_matrix, real_matrix4x3 *output_world_matrix);

struct real_orientation;
extern "C" real_orientation s_giant_orientations[255];

bool giant_ik_foot_chain(long object_index, real_point3d *world_target_point, float target_scale, long foot_marker_name, float lower_limit,
    float upper_limit, long node_matrices_count, real_matrix4x3 *node_matrices);

#endif // UNITS_GIANTS_H
