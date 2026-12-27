#ifndef UNITS_UNIT_CAMERA_H
#define UNITS_UNIT_CAMERA_H

#include <stddef.h>
#include "cseries/cseries_types.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// The camera block of a unit or seat definition, and what unit_get_camera_info (players.cpp) reports from it.
// Field names follow the readers: following_camera.cpp (tracks, acceleration) and player_control.cpp (pitch).

struct s_unit_camera_track
{
    s_tag_reference track;
};

struct s_unit_camera_acceleration_displacement_function
{
    float k;
    float scale;
    float power;
    float maximum;
    float camera_scale_axial;
    float camera_scale_perpendicular;
};

struct s_unit_camera_acceleration
{
    s_unit_camera_acceleration_displacement_function velocity_displacements[3];
    float maximum_displacement_velocity;
};

// bits of s_unit_camera::flags
enum e_unit_camera_flags
{
    _unit_camera_flag_pitch_bounds_in_absolute_space = 0,
    k_unit_camera_flags_count
};

struct s_unit_camera
{
    unsigned short flags;
    string_id marker_name;
    string_id submerged_marker_name;
    float pitch_autolevel;
    real_bounds pitch_range;
    c_typed_tag_block<s_unit_camera_track> unit_camera_tracks;
    float pitch_minimum_spring;
    float pitch_maximum_spring;
    float spring_velocity;
    c_typed_tag_block<s_unit_camera_acceleration> unit_camera_acceleration_block;
};

struct s_unit_camera_info
{
    long unit_index;
    short seat_index;
    const s_unit_camera *unit_camera;
    real_point3d unit_origin;
    long support_weapon_index;
};

typedef char unit_camera_acceleration_size[(sizeof(s_unit_camera_acceleration) == 76) ? 1 : -1];
typedef char unit_unit_camera_tracks_offset[(offsetof(s_unit_camera, unit_camera_tracks) == 24) ? 1 : -1];
typedef char unit_unit_camera_acceleration_block_offset[(offsetof(s_unit_camera, unit_camera_acceleration_block) == 48) ? 1 : -1];
typedef char unit_camera_size[(sizeof(s_unit_camera) == 60) ? 1 : -1];
typedef char unit_camera_info_size[(sizeof(void *) != 4 || (sizeof(s_unit_camera_info) == 28)) ? 1 : -1];

#endif // UNITS_UNIT_CAMERA_H
