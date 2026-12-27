#ifndef CAMERA_CAMERA_SCRIPT_GLOBALS_TYPES_H
#define CAMERA_CAMERA_SCRIPT_GLOBALS_TYPES_H

#include "math/real_math_types.h"
#include "cseries/cseries.h"
#include "camera/camera_pan_navigator.h"

struct s_scripted_camera_constant_pan {
  real_point3d target_point;
  real_quaternion target_orientation;
  long start_time;
  c_camera_pan_navigator pan_navigator;
};

enum e_scenario_camera_type {
  _scenario_camera_type_target_relative,
  _scenario_camera_type_ignore_target_orientation,
  _scenario_camera_type_dolly,
  _scenario_camera_type_ignore_target_updates,
};
struct s_scripted_camera_dolly {
  real_point3d start_point;
  real_vector3d movement_vector;
};
struct s_scripted_camera_control_point {
  short camera_point_index;
  c_enum_no_init<e_scenario_camera_type, short, 0, 4> camera_type;
  union {
    struct {
      real_point3d position;
      real_vector3d side;
    };
    s_scripted_camera_dolly dolly;
  };
};
enum e_easing_type { _easing_type_off, _easing_type_in, _easing_type_out };

enum e_camera_script_mode
{
    _camera_script_mode_none = 0,
    _camera_script_mode_point,
    _camera_script_mode_point_pan,
    _camera_script_mode_animation,
    _camera_script_mode_first_person,
    _camera_script_mode_cinematic,
    k_camera_script_modes_count
};
struct s_scripted_camera_globals {
  bool enabled;
  bool first_update;
  union {
    unsigned short mode;
    c_enum_no_init<e_camera_script_mode, short, 0, 6> scripted_mode;
  };
  float field_of_view_time_elapsed;
  float field_of_view_time_total;
  float field_of_view_start;
  float field_of_view_end;
  long game_tick_timer;
  union {
    real_point3d point;
    real_vector3d position_offset;
  };
  real_vector3d forward;
  real_vector3d up;
  long relative_object_index;
  struct s_scripted_camera_animation {
    long start_tick;
    long animation_graph_index;
    long animation_name_id;
    short relative_cutscene_flag_index;
    float animation_playback_speed;
    bool animation_loops;
  };
  struct s_scripted_camera_cinematic {
    long cinematic_scene_tag_index;
    long shot_index;
    long frame_index;
    long last_frame;
    long relative_cutscene_flag_index;
    bool render_main_camera_to_texture_camera;
    long active_camera_name;
    bool texture_camera_enabled;
    long total_cinematic_ticks;
    // March: scripted_camera_set_cinematic stamps game_time_get() here on entry (82a1bad4),
    // and scripted_camera_game_tick passes (game_time_get() - this) to cinematic_set_frame_status (82a1b3c4).
    long total_cinematic_time;
    c_enum_no_init<e_easing_type, short, 0, 3> easing_type;
    float easing_time;
    real_quaternion easing_look_initial;
    union {
      real_quaternion easing_look_final;
      struct { real_vector3d easing_velocity; float field_of_view; };
    };
    real_point3d easing_position_initial;
    real_point3d easing_position_final;
    float velocity_final;
    union { real_vector3d velocity; real_point3d velocity_as_point; };
  };
  union {
    s_scripted_camera_animation internal_animation;
    s_scripted_camera_constant_pan internal_constant_pan;
    s_scripted_camera_cinematic internal_cinematic;
    s_scripted_camera_control_point internal_control_point;
  };
};

typedef char camera_script_globals_internal_constant_pan_offset[(offsetof(s_scripted_camera_globals, internal_constant_pan) == 0x40) ? 1 : -1];
typedef char camera_scripting_pan_size[(sizeof(s_scripted_camera_constant_pan) == 0x38) ? 1 : -1];

typedef char camera_script_globals_size[(sizeof(s_scripted_camera_globals) == 0xb8) ? 1 : -1];
typedef char camera_script_globals_object_offset[(offsetof(s_scripted_camera_globals, relative_object_index) == 0x3c) ? 1 : -1];
typedef char camera_script_globals_texture_offset[(offsetof(s_scripted_camera_globals, internal_cinematic.render_main_camera_to_texture_camera) == 0x54) ? 1 : -1];
typedef char camera_script_globals_time_offset[(offsetof(s_scripted_camera_globals, internal_cinematic.total_cinematic_ticks) == 0x60) ? 1 : -1];
typedef char camera_script_globals_velocity_as_point[(offsetof(s_scripted_camera_globals, internal_cinematic.velocity_as_point) == 0xac) ? 1 : -1];

typedef char camera_animation_animation_playback_speed_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_animation, animation_playback_speed) == 0x10) ? 1 : -1];
typedef char camera_track_flag_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, relative_cutscene_flag_index) == 0x10) ? 1 : -1];
typedef char camera_track_target_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, active_camera_name) == 0x18) ? 1 : -1];
typedef char camera_track_total_cinematic_ticks_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, total_cinematic_ticks) == 0x20) ? 1 : -1];
typedef char camera_track_easing_type_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, easing_type) == 0x28) ? 1 : -1];
typedef char camera_track_easing_time_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, easing_time) == 0x2c) ? 1 : -1];
typedef char camera_track_size[(sizeof(s_scripted_camera_globals::s_scripted_camera_cinematic) == 0x78) ? 1 : -1];

typedef char camera_track_easing_velocity_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, easing_velocity) == 0x40) ? 1 : -1];
typedef char camera_track_field_of_view_offset[(offsetof(s_scripted_camera_globals::s_scripted_camera_cinematic, field_of_view) == 0x4c) ? 1 : -1];

extern "C" {
extern __declspec(thread) s_scripted_camera_globals *g_camera_script_globals;
}

#endif // CAMERA_CAMERA_SCRIPT_GLOBALS_TYPES_H
