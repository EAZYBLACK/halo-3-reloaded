#ifndef INTERFACE_LOAD_OBJECT_PROPERTY_PANEL_SCREEN_MESSAGE_H
#define INTERFACE_LOAD_OBJECT_PROPERTY_PANEL_SCREEN_MESSAGE_H

#include "interface/user_interface_messages.h"

class c_load_object_property_panel_screen_message : public c_load_screen_message
{
public:
    c_load_object_property_panel_screen_message(e_controller_index controller, e_window_index window,
        long layered_position, long map_variant_index, bool splitscreen);
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;
    long m_map_variant_index;
};

#endif
