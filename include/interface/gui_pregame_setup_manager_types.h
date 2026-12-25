#ifndef INTERFACE_GUI_PREGAME_SETUP_MANAGER_TYPES_H
#define INTERFACE_GUI_PREGAME_SETUP_MANAGER_TYPES_H
#include "shell/shell.h"
#include <string.h>
#include "interface/gui_pregame_setup_manager.h"
#include "interface/gui_pregame_setup_types.h"
class c_dialog_result_message;
#include "interface/gui_selected_items.h"
#include "interface/gui_game_mode_types.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "networking/session/network_session_class.h"
class c_gui_selected_item;
extern "C" void gui_pregame_setup_manager_restore_game_setup_internal(
    c_gui_pregame_setup_manager *manager, s_gui_single_game_setup_storage *storage);

class c_gui_pregame_setup_manager {
    friend void gui_pregame_setup_manager_restore_game_setup_internal(
        c_gui_pregame_setup_manager *manager, s_gui_single_game_setup_storage *setup);
    friend bool user_interface_networking_enter_pregame_location(long game_mode);
public:
    c_gui_pregame_setup_manager()
    {
        for (long i = 0; i < 8; i++)
            m_selected_from_recent_list[i] = false;
    }
    __forceinline bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
    static bool get_selected_item_title(wchar_t *title, long buffer_count, e_gui_selected_item_type selection_type);
    long get_selected_item_category_id(e_gui_selected_item_type selection_type);
    void set_selected_item(e_controller_index controller_index, const c_gui_selected_item *selected_item, bool selected_from_recent_list, long source_screen_index_to_dispose);
public:
    __forceinline s_gui_single_game_setup_storage *get_pending_setup() { return &m_storage_to_set_on_next_update; }
    __forceinline void restore_game_setup(const s_gui_single_game_setup_storage *storage)
    {
        memcpy(&m_storage_to_set_on_next_update, storage, sizeof(m_storage_to_set_on_next_update));
        m_start_countdown_when_ready = false;
    }
private:
    void change_advertisement_mode(e_gui_network_session_advertisement_mode advertisement_mode, e_network_session_class current_session_class,
        e_network_session_class desired_session_class, long source_screen_index_to_dispose);
    static void set_default_privacy(e_gui_game_mode game_mode, bool squad_is_new);
    unsigned char m_selected_from_recent_list[8];
    e_gui_network_session_advertisement_mode m_network_mode_change_request;
    s_gui_single_game_setup_storage m_storage_to_set_on_next_update;
    bool m_start_countdown_when_ready;
};
extern c_gui_pregame_setup_manager g_gui_pregame_setup_manager;
#endif
