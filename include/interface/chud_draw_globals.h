#ifndef INTERFACE_CHUD_DRAW_GLOBALS_H
#define INTERFACE_CHUD_DRAW_GLOBALS_H

#include <stddef.h>

#include "math/real_math_types.h"

// The curvature record is also the draw/view scaling record at +0x90.
struct s_chud_curvature_info {
    long supported_res_flags;
    float source_fov_y, source_aspect, dest_offset_z;
    long virtual_width;
    long virtual_height;
    real_point2d sensor_origin;
    float sensor_radius, blip_radius;
    real_vector2d global_safe_frame_fraction;
    real_vector2d safe_frame_ding;
    float message_anchor_vertical_offset;
    float state_message_vertical_offset;
    float bottom_state_vertical_offset;
    float bottom_primary_vertical_offset;
    float medal_scale, medal_width;
    float state_message_scale, message_scale, message_height;
    long delta_message_count;
};
typedef s_chud_curvature_info chud_table_entry;
typedef char chud_curvature_info_size[(sizeof(s_chud_curvature_info) == 0x60) ? 1 : -1];
typedef char chud_curvature_info_count_offset[(offsetof(s_chud_curvature_info, delta_message_count) == 0x5c) ? 1 : -1];

struct s_chud_draw_globals {
    real_rectangle2d displayed_global_bounds;
    real_rectangle2d displayed_global_safe_bounds;
    real_rectangle2d displayed_window_bounds;
    real_rectangle2d displayed_window_safe_bounds;
    real_rectangle2d rendered_global_bounds;
    real_rectangle2d rendered_global_safe_bounds;
    union {
        real_rectangle2d rendered_window_bounds;
        struct { float left, right, top, bottom; };
    };
    real_rectangle2d rendered_window_safe_bounds;
    rectangle2d adjusted_camera_window_title_safe_pixel_bounds;
    float virtual_width, virtual_height;
    s_chud_curvature_info *current_curvature_info;
    real_point2d current_sensor_origin;
    long current_resolution;
    float global_alpha;
    float global_first_person_theta;
    long user_index;
    long user_skin_index;
    long metagame_player_count;
    real_vector2d saved_film_bar_position;
};
extern "C" s_chud_draw_globals g_chud_draw_globals;

#if defined(_XBOX)
typedef char s_chud_curvature_info_sensor_radius_check[(offsetof(s_chud_curvature_info, sensor_radius) == 0x20) ? 1 : -1];
typedef char s_chud_curvature_info_global_safe_frame_fraction_check[(offsetof(s_chud_curvature_info, global_safe_frame_fraction) == 0x28) ? 1 : -1];
typedef char s_chud_curvature_info_safe_frame_ding_check[(offsetof(s_chud_curvature_info, safe_frame_ding) == 0x30) ? 1 : -1];
typedef char s_chud_curvature_info_message_anchor_vertical_offset_check[(offsetof(s_chud_curvature_info, message_anchor_vertical_offset) == 0x38) ? 1 : -1];
typedef char s_chud_draw_globals_adjusted_camera_window_title_safe_pixel_bounds_check[(offsetof(s_chud_draw_globals, adjusted_camera_window_title_safe_pixel_bounds) == 0x80) ? 1 : -1];
typedef char s_chud_draw_globals_virtual_width_check[(offsetof(s_chud_draw_globals, virtual_width) == 0x88) ? 1 : -1];
typedef char s_chud_draw_globals_current_curvature_info_check[(offsetof(s_chud_draw_globals, current_curvature_info) == 0x90) ? 1 : -1];
typedef char s_chud_draw_globals_global_alpha_check[(sizeof(void *) != 4 || offsetof(s_chud_draw_globals, global_alpha) == 0xa0) ? 1 : -1];
typedef char s_chud_draw_globals_global_first_person_theta_check[(sizeof(void *) != 4 || offsetof(s_chud_draw_globals, global_first_person_theta) == 0xa4) ? 1 : -1];
typedef char s_chud_draw_globals_user_index_check[(sizeof(void *) != 4 || offsetof(s_chud_draw_globals, user_index) == 0xa8) ? 1 : -1];
typedef char s_chud_draw_globals_saved_film_bar_position_check[(sizeof(void *) != 4 || offsetof(s_chud_draw_globals, saved_film_bar_position) == 0xb4) ? 1 : -1];
typedef char s_chud_draw_globals_size_check[(sizeof(void *) != 4 || sizeof(s_chud_draw_globals) == 0xbc) ? 1 : -1];
#endif

#endif // INTERFACE_CHUD_DRAW_GLOBALS_H
