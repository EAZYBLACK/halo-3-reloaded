#ifndef INTERFACE_GUI_SCREEN_IN_PROGRESS_EXTERNS_H
#define INTERFACE_GUI_SCREEN_IN_PROGRESS_EXTERNS_H

class c_gui_screen_widget;

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool string_list_get_interface_string(int controller, int string, wchar_t *buffer);
#else
// Xbox codegen uses the full result register.
extern "C" int string_list_get_interface_string(int controller, int id, wchar_t *buffer);
#endif
extern "C" void gui_screen_widget_set_text_widget_text(void *screen, int widget_name, const wchar_t *widget_text);
extern "C" void gui_screen_widget_load_display_group_by_name(c_gui_screen_widget *screen, long type, long name);

#endif // INTERFACE_GUI_SCREEN_IN_PROGRESS_EXTERNS_H
