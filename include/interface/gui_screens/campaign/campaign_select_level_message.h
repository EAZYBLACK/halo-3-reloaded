#ifndef INTERFACE_CAMPAIGN_SELECT_LEVEL_MESSAGE_H
#define INTERFACE_CAMPAIGN_SELECT_LEVEL_MESSAGE_H

#include "interface/user_interface_messages.h"
#include "tag_files/string_ids.h"

class c_load_campaign_select_level_screen_message : public c_load_screen_message
{
public:
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;
    __forceinline c_load_campaign_select_level_screen_message(e_controller_index controller, e_window_index window, long layered_position,
        long campaign_setup_mode, long campaign_id, long map_id)
        : c_load_screen_message(_string_id_gui__campaign_select_level, controller, window, layered_position)
    {
        m_campaign_setup_mode = campaign_setup_mode;
        m_campaign_id = campaign_id;
        m_map_id = map_id;
    }

    long m_campaign_setup_mode;
    long m_campaign_id;
    long m_map_id;
};

#endif
