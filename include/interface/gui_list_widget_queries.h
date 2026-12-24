#ifndef INTERFACE_GUI_LIST_WIDGET_QUERIES_H
#define INTERFACE_GUI_LIST_WIDGET_QUERIES_H

class c_gui_widget;

extern "C" c_gui_widget *gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(c_gui_widget *owner, long element_handle);

#endif // INTERFACE_GUI_LIST_WIDGET_QUERIES_H
