#ifndef INTERFACE_USER_INTERFACE_WINDOW_MANAGER_H
#define INTERFACE_USER_INTERFACE_WINDOW_MANAGER_H

#include "interface/c_window_manager.h"
#include "memory/data_types.h"
#include "shell/shell.h"
#include "main/loading.h"

#if defined(_XBOX) && !defined(__clang__)
#include "interface/user_interface_controller_globals.h"

class c_behavior_state;
// Xbox places these three independently owned globals consecutively.
struct s_loading_cache_controller_storage
{
    s_user_interface_foreign_globals cache;
    c_behavior_state *new_state_data;
    s_user_interface_controller_globals controllers;
};
typedef char loading_cache_new_state_offset[(offsetof(s_loading_cache_controller_storage, new_state_data) == 0x10c) ? 1 : -1];
typedef char loading_cache_controllers_offset[(offsetof(s_loading_cache_controller_storage, controllers) == 0x110) ? 1 : -1];
extern "C" s_loading_cache_controller_storage g_loading_cache_controller_storage;
#endif

// Functions defined in tu/interfacelibxbox/user_interface_window_manager.cpp.

class c_gui_screen_widget;

struct s_screen_handle : s_datum_header
{
    c_gui_screen_widget *screen;
};

extern "C" c_gui_screen_widget *gui_alert_screen_widget_get_current_alert_ui_for_window(e_window_index window_index);
extern "C" void window_manager_play_controller_sound(int override_index, int input_type, unsigned int input_component);
extern "C" void user_interface_networking_in_progress_update(void);

extern "C" void window_manager_begin_transition_out(c_window_manager *window_manager, c_gui_screen_widget *screen, int transition_type);

union rectangle2d;
struct s_window_manager_screen_render_data;
class c_gui_widget;

extern "C" void window_manager_add_widgets_to_render_list_recursive(
    const rectangle2d *window_bounds, c_gui_widget *root_widget,
    s_window_manager_screen_render_data *render_data, long local_controller_index);
extern "C" void window_manager_render(
    c_window_manager *window_manager, e_window_index window_index, long user_index,
    const rectangle2d *viewport_bounds, bool is_screenshot);

// The singleton used by window-manager methods and their GUI callers.
extern "C" c_window_manager g_window_manager;
extern "C" bool window_manager_controller_input_should_be_suppressed(c_window_manager *window_manager, e_controller_index controller_index);

extern "C" const char k_file_share_keyboard_task_name[];

#endif // INTERFACE_USER_INTERFACE_WINDOW_MANAGER_H
