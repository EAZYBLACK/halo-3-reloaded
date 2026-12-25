#ifndef INTERFACE_GUI_SCREENS_START_MENU_PANES_HQ_SCREENSHOTS_LOAD_SCREENSHOTS_VIEWER_SCREEN_MESSAGE_H
#define INTERFACE_GUI_SCREENS_START_MENU_PANES_HQ_SCREENSHOTS_LOAD_SCREENSHOTS_VIEWER_SCREEN_MESSAGE_H

#include "interface/user_interface_messages.h"
#include "tag_files/string_ids.h"

class c_load_screenshots_viewer_screen_message : public c_load_screen_message
{
public:
    __forceinline c_load_screenshots_viewer_screen_message(e_controller_index controller, e_window_index window,
        long layered_position, long screenshot_index)
        : c_load_screen_message(_string_id_gui__screenshots_viewer, controller, window, layered_position),
          m_screenshot_index(screenshot_index) {}
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;
    long m_screenshot_index;
};

#endif // INTERFACE_GUI_SCREENS_START_MENU_PANES_HQ_SCREENSHOTS_LOAD_SCREENSHOTS_VIEWER_SCREEN_MESSAGE_H
