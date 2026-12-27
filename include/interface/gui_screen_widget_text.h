#ifndef INTERFACE_GUI_SCREEN_WIDGET_TEXT_H
#define INTERFACE_GUI_SCREEN_WIDGET_TEXT_H

class c_gui_screen_widget;

extern "C" void gui_screen_widget_load_display_group_by_name(c_gui_screen_widget *screen, long type, long name);
extern "C" void gui_screen_widget_set_text_widget_text(c_gui_screen_widget *screen, long widget_name, const wchar_t *widget_text);

#endif // INTERFACE_GUI_SCREEN_WIDGET_TEXT_H
