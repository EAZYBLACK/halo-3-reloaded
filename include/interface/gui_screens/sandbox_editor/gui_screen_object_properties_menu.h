#ifndef INTERFACE_GUI_SCREENS_SANDBOX_EDITOR_GUI_SCREEN_OBJECT_PROPERTIES_MENU_H
#define INTERFACE_GUI_SCREENS_SANDBOX_EDITOR_GUI_SCREEN_OBJECT_PROPERTIES_MENU_H

#include "interface/user_interface_data.h"
#include "interface/c_gui_screen_widget.h"
#include "memory/static_arrays.h"
#include "tag_files/string_ids.h"

struct s_variant_object_datum;
struct s_tag_block;
class c_gui_list_item_widget;
class c_controller_input_message;

class c_sandbox_object_properties_screen_widget : public c_gui_screen_widget
{
public:
    __forceinline c_sandbox_object_properties_screen_widget(long name) :
        c_gui_screen_widget(name), datasource(0), map_variant_index(-1) {}
    virtual void post_initialize();
    virtual void initialize_datasource();
    void show_only_necessary_fields(const s_variant_object_datum *variant_object);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual void update(unsigned long current_milliseconds);
    c_gui_data *datasource;
    long map_variant_index;
};

typedef char sandbox_object_properties_screen_size[
    (sizeof(void *) != 4 || ((sizeof(c_sandbox_object_properties_screen_widget) == 0x1a90))) ? 1 : -1];

class c_sandbox_object_properties_items_datasource : public c_gui_data_proxy
{
public:
    __forceinline c_sandbox_object_properties_items_datasource(c_gui_data *base_datasource,
        c_sandbox_object_properties_screen_widget *screen)
    {
        m_base_datasource = base_datasource;
        this->screen = screen;
    }
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    c_sandbox_object_properties_screen_widget *screen;
};

extern "C" long find_name_in_palette_by_object_definition_index(s_tag_block *block, long definition_index);
#endif // INTERFACE_GUI_SCREENS_SANDBOX_EDITOR_GUI_SCREEN_OBJECT_PROPERTIES_MENU_H
