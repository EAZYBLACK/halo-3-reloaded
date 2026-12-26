#ifndef CAMERA_CAMERA_SCRIPTING_H
#define CAMERA_CAMERA_SCRIPTING_H

#include "cache/restricted_memory_region_types.h"
#include <stddef.h>
#include "math/real_math_types.h"

// Functions defined in tu/blamlibxbox/camera_scripting.cpp.

long scripted_camera_get_first_person_camera_object(void);
void __tls_set_g_camera_script_globals_allocator(void *new_address);
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_camera_script_globals_allocator> g_camera_script_globals_allocator;
void scripted_camera_set_animation_relative_with_speed_loop_offset(long animation_graph_index, long animation_name_id, long unit_index,
    short flag_index, float animation_playback_speed, bool animation_loops, float animation_offset);
void scripted_camera_set(short camera_point_index, short hs_tick_count, long relative_to_object_index);
void scripted_camera_set_pan(short camera_point_index, short hs_tick_count);
void scripted_camera_pan(short start_camera_point_index, short end_camera_point_index, short total_hs_ticks,
    short ease_in_hs_ticks, float start_velocity_scale, short ease_out_hs_ticks, float end_velocity_scale);
void cinematic_camera_set_easing_in(float easing_in_time, float ending_velocity, float quaternion_w, float quaternion_x, float quaternion_y, float quaternion_z);
void cinematic_camera_set_easing_out(float easing_out_time);
void scripted_camera_set_animation_relative_with_speed_loop_offset(long bsp_index, long camera_index, long object_index, short name_index);
void scripted_camera_set_field_of_view(float fov, short hs_tick_count);
void scripted_camera_game_tick(void);
extern "C" void cinematic_lights_initialize_for_shot(long shot_index);
extern "C" void cinematic_scripting_start_animation(long cinematic_index, long scene_index, long scene_object_index, long object_index, long animation_string);
extern "C" void cinematic_scripting_create_and_animate_object(long cinematic_index, long scene_index,
    long scene_object_index, short name_index, long object_index, long animation_string, bool custom_script_result);
extern "C" void cinematic_scripting_destroy_object(long cinematic_index, long scene_index, long scene_object_index, long object_index);
extern "C" void cinematic_scripting_start_music(long cinematic_index, long scene_index, long shot_index, long music_index);

struct real_matrix4x3;
struct s_camera_frame
{
    real_point3d camera_position;
    real_vector3d camera_forward;
    real_vector3d camera_up;
    float horizontal_field_of_view;
    float horizontal_film_aperture;
    float focal_length;
    long depth_of_field;
    float near_focal_plane_distance;
    float far_focal_plane_distance;
    float focal_depth;
    float blur_amount;
};
typedef char camera_frame_size[(sizeof(s_camera_frame) == 0x44) ? 1 : -1];
typedef char camera_frame_focal_length_offset[(offsetof(s_camera_frame, focal_length) == 0x2c) ? 1 : -1];
struct s_cinematic_scene;

void transform_into_flag_space(struct real_matrix4x3 * matrix, long cutscene_flag_index);
extern "C" s_cinematic_scene *scripted_camera_get_scene(long cinematic_index, long scene_index);
extern "C" bool cinematic_scripting_object_coop_flags_valid(long cinematic_index, long scene_index, long object_index);
bool scripted_camera_get_deterministic_animated_camera_matrix(real_matrix4x3 *out_matrix, float *time);
void scripted_camera_get_deterministic_cinematic_camera_matrix(const s_camera_frame *frame, real_matrix4x3 *out_matrix);

enum e_scenario_camera_type;
union real_point3d;
union real_euler_angles3d;
struct s_camera_control;
struct s_observer_command;

void scripted_camera_set_internal(e_scenario_camera_type type, const real_point3d *position, const real_euler_angles3d *orientation,
    float interpolation_seconds, short camera_point_index, long relative_to_object_index);
void scripted_camera_update(void *camera, const s_camera_control *control, s_observer_command *result);

#endif // CAMERA_CAMERA_SCRIPTING_H
