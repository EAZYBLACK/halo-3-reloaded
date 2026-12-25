#ifndef CAMERA_OBSERVER_DIRECTOR_H
#define CAMERA_OBSERVER_DIRECTOR_H

// Functions defined in tu/blamlibxbox/observer_director.cpp.

extern "C" long game_director_get_dead_desired_camera_mode(long target_object_index, long user_index);

class c_observer_director;

extern "C" bool director_in_free_camera_mode(const c_observer_director *director);

union real_point3d;
union real_vector3d;

extern "C" void get_good_near_object_camera_position(int best_unit_index, real_point3d *out_position, real_vector3d *out_forward);

#endif // CAMERA_OBSERVER_DIRECTOR_H
