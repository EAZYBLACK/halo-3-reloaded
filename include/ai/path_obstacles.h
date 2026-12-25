#ifndef AI_PATH_OBSTACLES_H
#define AI_PATH_OBSTACLES_H

// Functions defined in tu/ailibxbox/path_obstacles.cpp that other units call.

struct obstacles;
union real_point3d;
union real_vector3d;
struct s_obstacle_profile;

void obstacle_profile_set_actor(long actor_index, union real_point3d const * destination, union real_vector3d const * facing_direction,
    short projection_axis, bool projection_sign, struct s_obstacle_profile * profile);
bool obstacles_add_disc(obstacles *list, long object_index, short flags, const real_point3d *center, float radius);
void obstacles_recompute(struct obstacles * list, float radius);

struct profile_source;
struct special_movement;

extern "C" void obstacle_profile_new(s_obstacle_profile *profile, const real_point3d *center, float radius, long flags,
    profile_source *movement, const real_vector3d *movement_direction, long ignore_source_object_index, long ignore_target_object_index);
extern "C" void obstacles_get_discs_in_sphere(long actor_index, long flags, short projection_axis, bool projection_sign, special_movement *movement, obstacles *obs, obstacles *ignored_obstacles,
    const real_point3d *center, const real_point3d *actor_position, float radius, const real_vector3d *movement_direction, const real_vector3d *facing_direction, long ignore_source_object_index, long ignore_target_object_index);

union real_point2d;
union real_vector2d;

void obstacles_disc_tangents(const obstacles *obs, short disc_index, const real_point2d *point, float radius,
    real_vector2d *tangent0, real_vector2d *tangent1, float *distance);

struct path_state;
struct path_step;
extern "C" bool path_avoid_obstacles(long actor_index, const path_state *state, short input_step_count, const path_step *input_steps,
    bool allow_high_threshold_hints, short *avoided_step_count, path_step *avoided_steps, bool *steps_finish_path, long *ignorable_obstacle_ref,
    short *ignorable_obstacle_flags_ref, bool *obstacle_on_goal);

#endif // AI_PATH_OBSTACLES_H
