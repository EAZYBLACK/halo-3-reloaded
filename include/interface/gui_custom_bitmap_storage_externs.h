#ifndef INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_EXTERNS_H
#define INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_EXTERNS_H


struct c_screenshots_handler;
class c_gui_widget;

extern "C" void screenshots_handler_update(c_screenshots_handler *manager);
extern "C" c_gui_widget *gui_widget_get_first_child_widget_by_type(c_gui_widget *widget, long type);

#endif // INTERFACE_GUI_CUSTOM_BITMAP_STORAGE_EXTERNS_H
