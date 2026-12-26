#ifndef RENDER_RENDER_TEXTURE_CAMERA_GLOBALS_H
#define RENDER_RENDER_TEXTURE_CAMERA_GLOBALS_H

#include "math/real_math_types.h"

// values of s_render_texture_camera_globals::projection_type
enum e_texture_camera_projection_type
{
    _texture_camera_projection_projective = 0,
    k_texture_camera_projection_type_count
};

// values of s_render_texture_camera_globals::render_mode
enum e_texture_camera_render_mode
{
    _texture_camera_render_default = 0,
    _texture_camera_render_target_only,
    k_texture_camera_render_mode_count
};

// values of s_render_texture_camera_globals::fov_type
enum e_texture_camera_fov_type
{
    _texture_camera_fov_fixed = 0,
    _texture_camera_fov_frame_target,
    k_texture_camera_fov_type_count
};

// values of s_render_texture_camera_globals::position_type, s_render_texture_camera_globals::target_type
enum e_texture_camera_type
{
    _texture_camera_type_marker_id = 0,
    _texture_camera_type_position,
    k_texture_camera_type_count
};

// values of s_render_texture_camera_globals::orientation_type
enum e_texture_camera_orientation_type
{
    _texture_camera_orientation_target_auto = 0,
    _texture_camera_orientation_position_marker,
    _texture_camera_orientation_target_marker,
    _texture_camera_orientation_explicit,
    _texture_camera_orientation_attached_object_orient,
    k_texture_camera_orientation_type_count
};

struct s_render_texture_camera_globals
{
    bool active, bink_is_active, dynamic_lights;
    unsigned char : 8;
    long render_mode;
    long position_type, target_type, orientation_type;
    long projection_type;
    long fov_type;
    union {
        real_point3d position;
        struct { long object_index, marker_index; };
    };
    union {
        real_vector3d position_offset;
        real_point3d position_offset_point;
    };
    union {
        real_point3d target;
        struct { long target_object_index, target_marker_id; };
    };
    real_vector3d camera_forward;
    real_vector3d camera_up;
    float vertical_fov_radians;
    float aspect_ratio;
    long width, height;
};

extern "C" {
extern __declspec(thread) s_render_texture_camera_globals *g_render_texture_camera_globals;
}

#endif // RENDER_RENDER_TEXTURE_CAMERA_GLOBALS_H
