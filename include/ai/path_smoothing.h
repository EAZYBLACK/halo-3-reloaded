#ifndef AI_PATH_SMOOTHING_H
#define AI_PATH_SMOOTHING_H

// Functions defined in tu/ailibxbox/path_smoothing.cpp.

struct path_state;
struct path_step;
union real_point3d;

bool find_turning_point(short structure_bsp_index, const real_point3d *point, float radius, long starting_link_index, bool clockwise,
    short projection_axis, bool projection_sign, bool ignore_broken_surfaces, real_point3d *turning_point);
void find_avoidance_point(union real_point3d const * start_point, union real_point3d const * turning_point, union real_point3d const * point_i_was_trying_to_get_to, float radius,
    bool clockwise, short projection_axis, bool projection_sign, union real_point3d * avoidance_point);
void path_smooth(path_state *state, short raw_step_count, const path_step *raw_steps, 
    short *smoothed_step_count, path_step *smoothed_steps, bool *steps_finish_path);

union real_point2d;

void find_tangent_point(const real_point2d *point, const real_point2d *center, float radius, bool clockwise, real_point2d *tangent_point);

#endif // AI_PATH_SMOOTHING_H
