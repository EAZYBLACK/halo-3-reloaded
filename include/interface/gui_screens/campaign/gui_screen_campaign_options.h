#ifndef INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_CAMPAIGN_OPTIONS_H
#define INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_CAMPAIGN_OPTIONS_H

#include <stddef.h>
#include "interface/gui_screens/campaign/gui_screen_screenshot_viewer.h"

struct c_screenshots_handler;

class c_screenshots_viewer_screen_widget : public c_screenshots_screen_widget_base
{
public:
    __forceinline c_screenshots_viewer_screen_widget(long name) :
        c_screenshots_screen_widget_base(name), m_desired_screenshot_index(0), m_current_screenshot_index(-1) {}

    virtual void initialize();
    virtual void dispose();
    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual wchar_t *get_screenshot_title(wchar_t *buffer, long buffer_length);
    virtual wchar_t *get_screenshot_description(wchar_t *buffer, long buffer_length);

    c_screenshots_handler *m_screenshots_handler;
    long m_desired_screenshot_index;
    long m_current_screenshot_index;
    long m_state;
};

typedef char campaign_options_queue_offset[
    (sizeof(void *) != 4 || offsetof(c_screenshots_viewer_screen_widget, m_screenshots_handler) == 0x1a88) ? 1 : -1];
typedef char campaign_options_selected_index_offset[
    (sizeof(void *) != 4 || offsetof(c_screenshots_viewer_screen_widget, m_desired_screenshot_index) == 0x1a8c) ? 1 : -1];
typedef char campaign_options_loaded_index_offset[
    (sizeof(void *) != 4 || offsetof(c_screenshots_viewer_screen_widget, m_current_screenshot_index) == 0x1a90) ? 1 : -1];
typedef char campaign_options_state_offset[
    (sizeof(void *) != 4 || offsetof(c_screenshots_viewer_screen_widget, m_state) == 0x1a94) ? 1 : -1];
typedef char campaign_options_size[(sizeof(void *) != 4 || sizeof(c_screenshots_viewer_screen_widget) == 0x1a98) ? 1 : -1];

class c_gui_screen_campaign_settings : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_campaign_settings(long name) : c_gui_screen_widget(name) {}

    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
};

typedef char campaign_settings_size[(sizeof(void *) != 4 || sizeof(c_gui_screen_campaign_settings) == 0x1a88) ? 1 : -1];

#endif // INTERFACE_GUI_SCREENS_CAMPAIGN_GUI_SCREEN_CAMPAIGN_OPTIONS_H
