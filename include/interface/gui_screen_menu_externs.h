#ifndef INTERFACE_GUI_SCREEN_MENU_EXTERNS_H
#define INTERFACE_GUI_SCREEN_MENU_EXTERNS_H

#include "main/main_render_loading_types.h"

class c_gui_widget;

extern "C" c_gui_widget *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);
extern "C" void main_menu_screen_widget_compute_active_players(void *self, void *active_players);

#endif // INTERFACE_GUI_SCREEN_MENU_EXTERNS_H
