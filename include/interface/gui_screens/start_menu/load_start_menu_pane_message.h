#ifndef INTERFACE_LOAD_START_MENU_PANE_MESSAGE_H
#define INTERFACE_LOAD_START_MENU_PANE_MESSAGE_H

#include "interface/user_interface_messages.h"
#include "networking/online/online_service_record.h"

class c_load_start_menu_pane_screen_message : public c_load_screen_message {
public:
    __forceinline c_load_start_menu_pane_screen_message(long screen_name, e_controller_index controller, e_window_index window,
        long layered_position, const s_player_identifier *owner_player_id, const s_player_identifier *target_player_id,
        const unsigned __int64 *target_player_xuid, const s_service_record_identity *service_record_identity, float appearance_camera_zoom, float appearance_camera_yaw)
        : c_load_screen_message(screen_name, controller, window, layered_position)
    {
        m_owner_player_id = *owner_player_id;
        m_target_player_id = *target_player_id;
        m_target_player_xuid = *target_player_xuid;
        m_service_record_identity = *service_record_identity;
        m_appearance_camera_zoom = appearance_camera_zoom;
        m_appearance_camera_yaw = appearance_camera_yaw;
    }
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;
    s_player_identifier m_owner_player_id;
    s_player_identifier m_target_player_id;
    unsigned __int64 m_target_player_xuid;
    s_service_record_identity m_service_record_identity;
    float m_appearance_camera_zoom;
    float m_appearance_camera_yaw;
};

#endif
