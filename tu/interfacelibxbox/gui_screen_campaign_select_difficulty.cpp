// interfacelibxbox/gui_screen_campaign_select_difficulty.obj: from the records 0x46f570 0x4c3388 0x4c33c8 0x4c34f0 0x4c35b0 0x4c3660 0x4c3870
#include "interface/user_interface_clock.h"
#include "interface/user_interface_allocation.h"
#include "interface/gui_screen_campaign_select_difficulty_dependencies.h"
#include "main/game_preferences_types.h"
#include "interface/user_interface_dialog_globals.h"
#include "shell/shell.h"
#include <stddef.h>
#include "interface/c_player_profile.h"
#include "interface/gui_widget_types.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "interface/gui_pregame_setup_manager.h"
#include "bink/bink_playback.h"
#include "saved_games/saved_game_files.h"
#include "saved_games/campaign_autosave.h"
#include "interface/gui_screens/campaign/gui_screen_campaign_select_difficulty.h"
#include "saved_games/content_catalogue.h"
#include "interface/user_interface_error_manager.h"
#include "interface/look_sensitivity_types.h"
#include "interface/controller_inline.h"
#include "tag_files/string_ids.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/gui_pregame_setup_manager_types.h"
#include "interface/gui_pregame_setup_types.h"
#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_selected_items_difficulty.h"
#include <string.h>
#include "interface/controller_types.h"
#include <new>
// @flags /TP /O2 /Oc
class c_gui_selected_item;
// @address 0x4db218 ?initialize@c_gui_screen_campaign_select_difficulty@@UAAXXZ

class c_gui_difficulty_category_datasource;

// ---- record 0x4c34f0 ----

// @address 0x4db218 ?initialize@c_gui_screen_campaign_select_difficulty@@UAAXXZ
void c_gui_screen_campaign_select_difficulty::initialize()
{
    c_gui_screen_widget::initialize();
    set_initial_focus(_string_id_global__difficulty, m_difficulty);
}

// @address 0x4db380 ?initialize_datasource@c_gui_screen_campaign_select_difficulty@@UAAXXZ
void c_gui_screen_campaign_select_difficulty::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    c_gui_difficulty_category_datasource *datasource = new (static_cast<const char *>(0), 0, _ui_allocation_marker_dummy) c_gui_difficulty_category_datasource;
    if (datasource) {
        if (datasource->initialize(_string_id_global__difficulty))
            add_datasource(datasource);
        else
            ui_track_delete(datasource);
    }
}

// ---- records 0x4c33c8, 0x4c3660 ----

// @address 0x4db258 ?update@c_gui_screen_campaign_select_difficulty@@UAAXK@Z
void c_gui_screen_campaign_select_difficulty::update(unsigned long current_milliseconds)
{
    c_gui_screen_widget::update(current_milliseconds);
    c_gui_data *data = find_data(_string_id_global__difficulty, 0);
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_global__difficulty);
    c_gui_bitmap_widget *bitmap = (c_gui_bitmap_widget *)get_child_widget(_gui_bitmap, _string_id_gui__difficulty_image);
    {
        c_gui_list_widget *focused_list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_global__difficulty);
        if (focused_list) {
            long datasource = focused_list->get_datasource_name();
            set_text_widget_text_from_datasource(_string_id_global__description, datasource, focused_list->get_focused_element_handle(), _string_id_global__description);
        }
    }
    if (data && bitmap) {
        long frame = -1;
        if (data->get_integer_value(list->get_focused_element_handle(), _string_id_gui__image_index, &frame))
            bitmap->set_sprite_frame(frame);
    }
}

#define GUI_SCREEN_CAMPAIGN_SELECT_DIFFICULTY_GET_LAST_SETUP(setup) do { \
    bool blocked = false; \
    gui_screen_campaign_select_difficulty_check_blocked(&blocked); \
    if (blocked) return; \
    const s_gui_game_setup_storage *source = global_preferences_get_game_setup_storage(); \
    memcpy(&(setup), source, sizeof(setup)); \
} while (0)
#define GUI_SCREEN_CAMPAIGN_SELECT_DIFFICULTY_START_GAME_WHEN_READY(controller_index) do { \
    s_user_interface_networking_globals *state = &user_interface_networking_globals; \
    state->start_game_when_ready = true; \
    state->start_game_when_ready_controller_index = controller_index; \
    state->last_game_was_started_from_main_menu_mode = 1; \
} while (0)

// @address 0x4863f8 gui_screen_campaign_select_difficulty_check_blocked
extern "C" void gui_screen_campaign_select_difficulty_check_blocked(bool *blocked)
{
    if (blocked)
        *blocked = false;
    if (!g_user_interface_globals.campaign_custom_music_warning_shown && bink_is_idle_and_drive_empty()) {
        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__custom_music_in_campaign, 0, 0, k_any_controller, false, true);
        g_user_interface_globals.campaign_custom_music_warning_shown = true;
        if (blocked)
            *blocked = true;
    }
}

// @address 0x4db4f0 ?difficulty_chosen_immediate@c_gui_screen_campaign_select_difficulty@@AAAXW4e_controller_index@@@Z
void c_gui_screen_campaign_select_difficulty::difficulty_chosen_immediate(e_controller_index controller_index)
{
    c_gui_data *data = find_data(_string_id_global__difficulty, 0);
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_global__difficulty);
    if (data && list) {
        const c_gui_difficulty_selected_item *item = (const c_gui_difficulty_selected_item *)data->get_gui_selected_item(list->get_focused_element_handle());
        if (item) {
            s_gui_game_setup_storage setup;
            s_gui_game_setup_storage::s_campaign_settings &campaign_settings = setup.campaign;
            long difficulty = item->m_difficulty;
            c_player_profile_interface *profile = controller_get(controller_index)->get_player_profile_interface();
            if (profile && difficulty >= 0)
                profile->set_campaign_difficulty((e_campaign_difficulty_level)difficulty, true);
            switch (m_campaign_setup_mode) {
            case _campaign_difficulty_setup_mode_start_new_campaign:
                GUI_SCREEN_CAMPAIGN_SELECT_DIFFICULTY_GET_LAST_SETUP(setup);
                campaign_settings.difficulty = difficulty;
                campaign_settings.campaign_id = _campaign_id_default;
                campaign_settings.map_id = 3005;
                campaign_settings.valid = true;
                global_preferences_set_last_game_setup(&setup);
                if (user_interface_networking_enter_pregame_location(_gui_game_setup_mode_campaign))
                    GUI_SCREEN_CAMPAIGN_SELECT_DIFFICULTY_START_GAME_WHEN_READY(controller_index);
                break;
            case _campaign_difficulty_setup_mode_replay_level:
                GUI_SCREEN_CAMPAIGN_SELECT_DIFFICULTY_GET_LAST_SETUP(setup);
                campaign_settings.difficulty = difficulty;
                campaign_settings.campaign_id = m_campaign_id;
                campaign_settings.map_id = m_map_id;
                campaign_settings.valid = true;
                global_preferences_set_last_game_setup(&setup);
                if (user_interface_networking_enter_pregame_location(_gui_game_setup_mode_campaign))
                    GUI_SCREEN_CAMPAIGN_SELECT_DIFFICULTY_START_GAME_WHEN_READY(controller_index);
                break;
            case _campaign_difficulty_setup_mode_lobby:
                g_gui_pregame_setup_manager.set_selected_item(controller_index, (c_gui_selected_item const *)item, false, -1);
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                break;
            }
        }
    }
}

static __forceinline bool gui_screen_campaign_select_difficulty_handle_device_selection(const c_dialog_result_message *message)
{
    bool handled = false;
    if (message->get_dialog_name() == _string_id_gui_dialog__need_to_select_storage_device_to_save) {
        if (message->get_dialog_result() == _gui_dialog_choice_first)
            content_catalogue_display_device_selection_guide_interface(message->get_controller());
        handled = true;
    }
    return handled;
}

// @address 0x4db440 ?handle_dialog_result@c_gui_screen_campaign_select_difficulty@@UAA_NPBVc_dialog_result_message@@@Z
bool c_gui_screen_campaign_select_difficulty::handle_dialog_result(const c_dialog_result_message *message)
{
    bool handled = false;
    if (message->get_dialog_name() == _string_id_gui_dialog__campaign_changing_setting_will_delete_saved_game) {
        if (message->get_dialog_result() == _gui_dialog_choice_first) {
            user_interface_networking_delete_squad_saved_games(message->get_controller());
            difficulty_chosen_immediate(message->get_controller());
        }
        handled = true;
    }
    if (!handled)
        handled = gui_screen_campaign_select_difficulty_handle_device_selection(message);
    return handled;
}

// ---- record 0x4c3870 (CLEAN RECORD shape, accepted callee names) ----

// @address 0x4db700 ?handle_list_item_chosen@c_gui_screen_campaign_select_difficulty@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_screen_campaign_select_difficulty::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool choice_handled = false;
    if (list_name == _string_id_global__difficulty)
    {
        bool show_overwrite_dialog = (long)m_campaign_setup_mode == _campaign_difficulty_setup_mode_lobby
            && user_interface_squad_exists()
            && user_interface_networking_has_matching_saved_game(message->get_controller());
        if (show_overwrite_dialog != 0)
        {
            void *dialog_storage = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
            if (dialog_storage != 0)
            {
                long dialog_layer = m_name;
                long message_controller = message->get_controller();
                c_load_dialog_screen_message *dialog_message = new (dialog_storage)
                    c_load_dialog_screen_message((e_controller_index)message_controller, get_render_window(), dialog_layer, _string_id_gui_dialog__campaign_changing_setting_will_delete_saved_game, dialog_layer);
                if (dialog_message != 0)
                {
                    dialog_message->set_parent_screen_index(get_screen_index());
                    ::user_interface_messaging_post(dialog_message);
                }
            }
        }
        else
        {
            difficulty_chosen_immediate(message->get_controller());
        }
        choice_handled = true;
    }
    // match: 0x4db700: preserves boolean normalization before returning the handled result.
    if (!choice_handled)
        choice_handled = false;
    return choice_handled;
}

typedef char campaign_difficulty_join_error_offset[(offsetof(s_user_interface_networking_globals, previous_join_alert) == 0xc) ? 1 : -1];
typedef char campaign_difficulty_networking_size[(sizeof(s_user_interface_networking_globals) == 0x90) ? 1 : -1];
typedef char campaign_difficulty_start_request_offset[(offsetof(s_user_interface_networking_globals, last_game_was_started_from_main_menu_mode) == 0x14) ? 1 : -1];
typedef char campaign_difficulty_start_state_size[(sizeof(s_user_interface_networking_globals) == 0x90) ? 1 : -1];
