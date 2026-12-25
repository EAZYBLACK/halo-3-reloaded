#ifndef INTERFACE_USER_INTERFACE_SHARED_GLOBALS_H
#define INTERFACE_USER_INTERFACE_SHARED_GLOBALS_H

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include <stddef.h>

struct s_named_text_color
{
    long name;
    real_argb_color color;
};

struct s_tint_color_list
{
    int count;
    TAG_POINTER(real_argb_color) colors;
    TAG_POINTER(void) definition;
};

struct s_main_menu_character
{
    char object_name[32];
    char squad_name[32];
    long starting_location_name;
};

struct s_user_interface_shared_globals
{
    short incremental_text_update_period_milliseconds;
    short incremental_text_block_character;
    float near_clip_plane_distance;
    float projection_plane_distance;
    float far_clip_plane_distance;
    s_tag_reference ui_string_list;
    s_tag_reference ui_damage_reporting_list;
    s_tag_reference main_menu_music;
    long main_menu_music_fade_time;
    real_argb_color default_text_color;
    real_argb_color default_text_shadow_color;
    c_typed_tag_block<s_named_text_color> color_presets;
    s_tag_block tint_colors;
    s_tag_reference ui_default_sounds;
    s_tag_block gui_alert_descriptions;
    s_tag_block gui_dialog_descriptions;
    s_tag_block global_datasources;
    real_vector2d aspect_ratio_content_scale_factor[2];
    float horizontal_blur_factor;
    float vertical_blur_factor;
    s_main_menu_character characters[2];
    long navigation_tab_delay;
    unsigned long navigation_tab_fast_wait;
    unsigned long navigation_tab_fast_delay;
    long attract_mode_delay_seconds;
};

#define UI_SHARED_OFFSET(member, offset) typedef char ui_shared_##member##_offset[(offsetof(s_user_interface_shared_globals, member) == offset) ? 1 : -1]
UI_SHARED_OFFSET(incremental_text_update_period_milliseconds, 0x0);
UI_SHARED_OFFSET(incremental_text_block_character, 0x2);
UI_SHARED_OFFSET(ui_string_list, 0x10);
UI_SHARED_OFFSET(ui_damage_reporting_list, 0x20);
UI_SHARED_OFFSET(main_menu_music, 0x30);
UI_SHARED_OFFSET(main_menu_music_fade_time, 0x40);
UI_SHARED_OFFSET(default_text_color, 0x44);
UI_SHARED_OFFSET(default_text_shadow_color, 0x54);
UI_SHARED_OFFSET(color_presets, 0x64);
UI_SHARED_OFFSET(tint_colors, 0x70);
UI_SHARED_OFFSET(ui_default_sounds, 0x7c);
UI_SHARED_OFFSET(gui_alert_descriptions, 0x8c);
UI_SHARED_OFFSET(gui_dialog_descriptions, 0x98);
UI_SHARED_OFFSET(global_datasources, 0xa4);
UI_SHARED_OFFSET(aspect_ratio_content_scale_factor, 0xb0);
UI_SHARED_OFFSET(horizontal_blur_factor, 0xc0);
UI_SHARED_OFFSET(characters, 0xc8);
UI_SHARED_OFFSET(navigation_tab_delay, 0x150);
UI_SHARED_OFFSET(navigation_tab_fast_wait, 0x154);
UI_SHARED_OFFSET(navigation_tab_fast_delay, 0x158);
UI_SHARED_OFFSET(attract_mode_delay_seconds, 0x15c);
#undef UI_SHARED_OFFSET

typedef char user_interface_shared_globals_size[(sizeof(s_user_interface_shared_globals) == 0x160) ? 1 : -1];

#endif // INTERFACE_USER_INTERFACE_SHARED_GLOBALS_H
