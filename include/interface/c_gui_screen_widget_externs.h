#ifndef INTERFACE_C_GUI_SCREEN_WIDGET_EXTERNS_H
#define INTERFACE_C_GUI_SCREEN_WIDGET_EXTERNS_H

#include "math/real_math_types.h"
class c_gui_widget;
class c_gui_screen_widget;
class c_gui_list_widget;
class c_window_manager;
class c_controller_input_message;
class c_dialog_result_message;
class c_player_profile_interface;

extern "C" void gui_screen_widget_reposition_for_splitscreen(c_gui_screen_widget *screen);
extern "C" void gui_screen_widget_load_display_group_by_name(c_gui_screen_widget *screen, long type, long name);
extern "C" c_window_manager g_window_manager;
extern "C" void gui_widget_remove_child_widget(c_gui_widget *parent, c_gui_widget *child);
extern "C" void gui_widget_add_child_widget(c_gui_widget *parent, c_gui_widget *child);
extern "C" bool gui_screen_widget_handle_controller_alt_stick_attempt(c_gui_screen_widget *screen, const c_controller_input_message *message);
extern "C" c_gui_widget *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);
extern "C" c_gui_list_widget *gui_widget_get_parent_list(c_gui_widget *widget);
extern "C" c_gui_widget *gui_widget_get_next_widget_of_type(c_gui_widget *widget, long type);
extern "C" void interface_get_current_display_settings(rectangle2d *out_render_bounds,
    rectangle2d *out_render_title_safe_bounds, rectangle2d *out_display_bounds,
    rectangle2d *out_display_title_safe_bounds);
extern "C" c_gui_widget *gui_widget_get_next_list_item_widget(c_gui_widget *widget, bool only_consider_valid_items);

extern "C" {
extern const wchar_t k_focused_item_tag_text[];
bool parse_xml_display_setting_description(void *context, wchar_t *buffer, long buffer_length);
int global_preferences_get_subtitle_setting(c_player_profile_interface *profile);
int global_preferences_get_display_brightness(void);
}

#endif
