#ifndef INTERFACE_GUI_SCREENS_START_MENU_PANES_SETTINGS_START_MENU_SETTINGS_H
#define INTERFACE_GUI_SCREENS_START_MENU_PANES_SETTINGS_START_MENU_SETTINGS_H

#include "cseries/cseries.h"
#include "interface/gui_data.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"

// Functions defined in tu/interfacelibxbox/start_menu_settings.cpp.

bool parse_xml_look_sensitivity(void *widget, wchar_t *buffer, long buffer_length);
bool parse_xml_look_centering(void *widget, wchar_t *buffer, long buffer_length);

class c_gui_widget;
class c_controller_input_message;
class c_gui_data;
class c_gui_list_item_widget;
class c_gui_list_widget;
class c_gui_custom_bitmap_widget;
struct c_screenshots_handler;
class c_gui_selected_item;

// The settings pane of the start menu.
class c_start_menu_settings : public c_start_menu_pane_screen_widget
{
public:
    __forceinline c_start_menu_settings(long name) : c_start_menu_pane_screen_widget(name)
    {
        m_appearance_camera_zoom = 0.0f;
        m_appearance_camera_yaw = 0.0f;
        m_automatic_button_key = NONE;
    }
    virtual ~c_start_menu_settings() {}
#if !defined(_XBOX) || defined(__clang__)
    virtual void initialize_datasource();
    virtual bool get_string_by_string_id(long id, c_static_wchar_string<1024> *text);
#endif
    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_list_item_chosen(
        const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);

protected:
    virtual bool controller_event_should_go_to_parent(const c_controller_input_message *message) { return true; }
#if !defined(_XBOX) || defined(__clang__)
    enum e_pc_reset_state : unsigned char { _pc_reset_idle, _pc_reset_confirm, _pc_reset_done } m_pc_reset_state;
#endif
};

struct c_gui_start_menu_hq_screenshots : c_start_menu_pane_screen_widget
{
    __forceinline c_gui_start_menu_hq_screenshots(long name) :
        c_start_menu_pane_screen_widget(name, NONE),
        m_previous_scroll_position(NONE),
        m_screenshots_handler(0)
    {
    }

    virtual void initialize();
    virtual void dispose();
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);
    virtual void update(unsigned long current_milliseconds);
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(
        const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);

protected:
    virtual bool controller_event_should_go_to_parent(const c_controller_input_message *message) { return false; }

public:
    long m_previous_scroll_position;
    c_screenshots_handler *m_screenshots_handler;
};

typedef char settings_screenshots_scroll_position_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_start_menu_hq_screenshots, m_previous_scroll_position) == 0x1b08))) ? 1 : -1];
typedef char settings_screenshots_array_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_start_menu_hq_screenshots, m_screenshots_handler) == 0x1b0c))) ? 1 : -1];
typedef char settings_screenshots_size[(sizeof(void *) != 4 || ((sizeof(c_gui_start_menu_hq_screenshots) == 0x1b10))) ? 1 : -1];

// Settings screenshots datasource: the ordered-data base owns the name and
// disabled elements; the controller and the screenshot queue follow its
// 0x10c bytes. Its rows are the queue's entries.
struct c_player_screenshots_datasource : public c_gui_ordered_data
{
    __forceinline c_player_screenshots_datasource(long controller_index)
    {
        m_controller_index = controller_index;
        m_screenshots_handler = 0;
    }
    virtual bool initialize(long name);
    virtual void dispose();
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
    virtual const c_gui_selected_item *get_gui_selected_item(long element_handle) const;

protected:
    virtual long get_current_item_count_internal();

public:
    int m_controller_index;
    c_screenshots_handler *m_screenshots_handler;
};

typedef char settings_datasource_size[(sizeof(void *) != 4 || ((sizeof(c_player_screenshots_datasource) == 0x114))) ? 1 : -1];

extern "C" void gui_start_menu_hq_screenshots_update_screenshot_preview_images(c_gui_start_menu_hq_screenshots *screen);
extern "C" bool gui_start_menu_hq_screenshots_build_preview_image(c_gui_start_menu_hq_screenshots *screen, c_gui_list_item_widget *list_item);
extern "C" void gui_start_menu_hq_screenshots_transfer_preview_image(c_gui_start_menu_hq_screenshots *screen,
    c_gui_widget *list_item_from, c_gui_list_item_widget *list_item_to);
extern "C" void gui_start_menu_hq_screenshots_clear_preview_image(c_gui_start_menu_hq_screenshots *screen, c_gui_list_item_widget *list_item);
extern "C" void gui_start_menu_hq_screenshots_transfer_big_preview_image(c_gui_start_menu_hq_screenshots *screen,
    c_gui_list_widget *screenshots_list, c_gui_custom_bitmap_widget *big_preview_image);

extern "C" bool parse_screenshot_title(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length);
extern "C" bool parse_screenshot_details(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length);
extern "C" bool parse_screenshot_author(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length);
extern "C" bool parse_screenshot_date(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length);
extern "C" bool parse_screenshot_size(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length);


#endif // INTERFACE_GUI_SCREENS_START_MENU_PANES_SETTINGS_START_MENU_SETTINGS_H
