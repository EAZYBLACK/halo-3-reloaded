#ifndef CAMERA_CAMERA_GLOBALS_H
#define CAMERA_CAMERA_GLOBALS_H

#include <stddef.h>

// The camera settings of the globals tag (March: g_camera_globals, camera_globals.obj).
// camera_globals_initialize_from_tags (director.cpp) copies the tag's camera block over the defaults; the
// cameras read it every update. Names follow what each reader does with the value.
struct s_camera_globals
{
    float camera_field_of_view_scale;                  // flying camera
    float camera_yaw_scale;                            // flying camera look input
    float camera_pitch_scale;
    float camera_forward_scale;                        // flying and orbiting camera movement input
    float camera_side_scale;
    float camera_up_scale;
    float dead_camera_transition_time;          // dead camera: transition timer = this - time dead
    float dead_camera_falling_death_transition_time;
    float dead_camera_initial_distance;   // dead camera focus distance on its first update
    float dead_camera_final_distance;           // dead camera focus distance; grows to five times this
    float dead_camera_z_offset;                   // dead camera height above the body's root node
    float dead_camera_maximum_elevation;       // the killer-tracking pitch stays above -this
    float dead_camera_movement_delay;
    float dead_camera_time_in_seconds;                   // observer director: seconds below dead_camera_minimum_falling_velocity
    float dead_camera_minimum_falling_velocity;
    float flying_camera_maximum_boost_speed;                          // flying and orbiting camera speed boost
    float flying_camera_time_to_maximum_boost;                           // flying camera: seconds to reach boost_scale
    short flying_camera_boost_transition_function;                       // flying camera: transition function over boost_time
    float flying_camera_zoomed_field_of_view;          // degrees, while locked in the xy plane
    float flying_camera_zoomed_look_speed_scale;             // look scale while locked in the xy plane
    float flying_camera_bounding_sphere_radius;                     // flying camera collision and soft ceiling sphere
    float flying_camera_movement_delay;
    float flying_camera_zoom_transition_time;         // timer of observer command parameter 4
    float flying_camera_vertical_time_to_max_speed;
    short flying_camera_vertical_transition_function;
    float orbiting_camera_minimum_distance;
    float orbiting_camera_maximum_distance;
    float orbiting_camera_movement_delay;
    float orbiting_camera_z_offset;
    float orbiting_camera_minimum_elevation;        // the pitch stays between -minimum and -maximum
    float orbiting_camera_maximum_elevation;
    float saved_film_director_max_playback_speed;
    float saved_film_rewind_fade_out_time;  // unused
    float saved_film_rewind_fade_in_time;    // directors' transition timer = -this after a revert
    float game_director_enter_vehicle_transition_time;     // observer director: switching to following or first person
    float game_director_exit_vehicle_transition_time;
};

typedef char camera_globals_size[(sizeof(s_camera_globals) == 0x90) ? 1 : -1];
typedef char camera_globals_flying_camera_boost_transition_function_offset[(offsetof(s_camera_globals, flying_camera_boost_transition_function) == 0x44) ? 1 : -1];
typedef char camera_globals_flying_fov_offset[(offsetof(s_camera_globals, flying_camera_zoomed_field_of_view) == 0x48) ? 1 : -1];
typedef char camera_globals_flying_camera_vertical_transition_function_offset[(offsetof(s_camera_globals, flying_camera_vertical_transition_function) == 0x60) ? 1 : -1];
typedef char camera_globals_orbiting_minimum_offset[(offsetof(s_camera_globals, orbiting_camera_minimum_distance) == 0x64) ? 1 : -1];
typedef char camera_globals_saved_film_speed_offset[(offsetof(s_camera_globals, saved_film_director_max_playback_speed) == 0x7c) ? 1 : -1];

// March: g_camera_globals (camera_globals.obj).
extern s_camera_globals g_camera_globals;


#endif // CAMERA_CAMERA_GLOBALS_H
