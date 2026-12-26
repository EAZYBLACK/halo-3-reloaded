#ifndef CAMERA_OBSERVER_COMMAND_H
#define CAMERA_OBSERVER_COMMAND_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "camera/observer_depth_of_field_types.h"

// bits of s_observer_command::flags
enum
{
    _observer_command_valid_bit = 0,
    _observer_command_force_under_media_bit,
    _observer_command_force_above_media_bit,
    _observer_command_force_time_bit,
    _observer_command_ignore_obstructions_bit,
    _observer_command_has_collision_ignore_objects_bit,
    _observer_command_use_recent_ignore_objects_bit,
    _observer_command_freeze_camera_bit,
    _observer_command_relative_bit,
    _observer_command_variable_up_bit,
    _observer_command_has_safe_position_bit,
    _observer_command_can_modify_fov_bit,
    _observer_command_anticipate_collision_bit,
    _observer_command_collision_free_pill_bit
};

// What an observer moves toward its command; indexes s_observer_command::parameter_flags and parameter_timers.
enum
{
    _observer_focus_position = 0,
    _observer_focus_offset,
    _observer_view_offset,
    _observer_focus_distance,
    _observer_field_of_view,
    _observer_orientation,
    k_observer_parameters_count
};

// bits of each s_observer_command::parameter_flags
enum
{
    _observer_time_valid_bit = 0,
    _observer_time_force_bit
};

struct s_observer_command
{
    unsigned long flags;
    real_point3d focus_position;
    real_point3d focus_offset;
    real_vector2d view_offset;
    float focus_distance;
    float horizontal_field_of_view;
    real_vector3d forward;
    real_vector3d up;
    // Point view of the velocity for the point validation helpers.
    union { real_vector3d focus_velocity; real_point3d focus_velocity_as_point; };
    real_matrix4x3 focus_space;
    long relative_space_identifier;
    real_point3d safe_position;
    float timer;
    long collision_ignore_objects[2];
    long collision_ignore_objects_count;
    real_point3d pill_base;
    float pill_height;
    float pill_width;
    unsigned char parameter_flags[8];
    float parameter_timers[k_observer_parameters_count];
    s_observer_depth_of_field depth_of_field;
};

typedef char observer_command_size[(sizeof(s_observer_command) == 236) ? 1 : -1];
typedef char observer_command_focus_distance_offset[(offsetof(s_observer_command, focus_distance) == 36) ? 1 : -1];
typedef char observer_command_fov_offset[(offsetof(s_observer_command, horizontal_field_of_view) == 40) ? 1 : -1];
typedef char observer_command_forward_offset[(offsetof(s_observer_command, forward) == 44) ? 1 : -1];
typedef char observer_command_up_offset[(offsetof(s_observer_command, up) == 56) ? 1 : -1];

typedef char observer_command_focus_velocity_offset[(offsetof(s_observer_command, focus_velocity) == 68) ? 1 : -1];
typedef char observer_command_parameter_flags_offset[(offsetof(s_observer_command, parameter_flags) == 184) ? 1 : -1];
typedef char observer_command_parameter_timers_offset[(offsetof(s_observer_command, parameter_timers) == 192) ? 1 : -1];

#endif // CAMERA_OBSERVER_COMMAND_H
