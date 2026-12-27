// interfacelibxbox/gui_screen_saved_film_control_pad.obj: from the records 0x4de660 0x4de698 0x4dec48 0x4deeb8 0x4defd0 0x4df458
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "interface/user_interface_device_selection.h"
#include "interface/user_interface_sound.h"
#include "game/game_globals_storage.h"
#include "interface/gui_widget_types.h"
#include "cseries/cseries.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "simulation/simulation.h"
#include "saved_games/saved_film.h"
#include "saved_games/saved_film_tick.h"
#include "interface/file_share_category_dependencies.h"
// @address 0x8c3f05 g_utility_drive_mounted
#include "game/game.h"
#include "interface/c_controller.h"
#include "saved_games/content_catalogue.h"
#include "saved_games/content_catalogue_types.h"
#include "game/player_mapping_types.h"
#include "memory/tls_globals.h"
#include "interface/user_interface_messages.h"
#include "interface/c_gui_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "game/player_configuration.h"
#include "interface/c_gui_list_widget.h"
#include "interface/user_interface_sound_effect_types.h"
#include "saved_games/saved_film_recording_types.h"
#include "saved_games/saved_film_globals.h"
#include "saved_games/saved_film_playback.h"
#include "interface/gui_widget.h"
#include <new>
#include "interface/gui_screen_menu_externs.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "saved_games/saved_film_snippet.h"
#include "interface/gui_screens/saved_film/gui_screen_saved_film_control_pad.h"
#include "saved_games/saved_film_recording_state.h"
#include "interface/c_gui_list_item_widget.h"
#include "tag_files/string_ids.h"
#include "simulation/simulation_world_types.h"
// @address 0x4f70f0 ?update_enabled_menu_items@c_saved_film_control_pad@@QAAXXZ
// @address 0x4f6b08 ?post_initialize@c_saved_film_control_pad@@UAAXXZ
// @address 0x49c830 ?post_initialize@c_gui_screen_widget@@UAAXXZ
// @address 0x1f1de0 saved_film_manager_get_snippet_state
// @address 0x970410 saved_film_manager_globals
// @address 0x49a5e8 ??0c_load_dialog_screen_message@@QAA@W4e_controller_index@@W4e_window_index@@JJJ@Z

// @address 0x8e4a18 g_screenshots_uploader
// @address 0x97040c g_universal_saved_film_tick

typedef char saved_film_control_pad_film_offset[(offsetof(s_saved_film_manager_globals, saved_film) == 0x40) ? 1 : -1];
typedef char saved_film_control_pad_speed_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_manager_globals, playback_game_speed) == 0x101fc))) ? 1 : -1];

static __forceinline c_gui_data *saved_film_control_pad_find_data(c_gui_screen_widget *screen, long name)
{
    c_gui_screen_widget *view = screen;
    c_gui_data *result = 0;
    for (long index = 0; index < view->m_datasource_count; index++)
    {
        if (view->m_datasource[index]->get_name() == name)
        {
            result = view->m_datasource[index];
            break;
        }
    }
    return result;
}

static __forceinline long saved_film_control_pad_current_tick()
{
    long tick = 0;
    tick = saved_film_manager_globals.saved_film.get_ticks_remaining();
    return tick;
}

// Disable film controls that are unavailable in the current playback and recording state.
void c_saved_film_control_pad::update_enabled_menu_items()
{
    c_gui_data *data = saved_film_control_pad_find_data(this, _string_id_gui__saved_film_control_buttons);
    if (data == 0)
        return;

    long slot_count = saved_film_manager_get_snippet_state();
    data->clear_disabled_elements();
    data->set_disabled_element(_string_id_gui__item, _string_id_gui__take_screenshot_upload);
    data->set_disabled_element(_string_id_gui__item, _string_id_gui__take_screenshot_disabled);
    if (saved_film_control_pad_current_tick() == 0)
    {
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__pause_film);
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__play_film);
    }
    else
    {
        if (!(saved_film_manager_globals.playback_game_speed <= 0.0f))
            data->set_disabled_element(_string_id_gui__item, _string_id_gui__play_film);
        else
            data->set_disabled_element(_string_id_gui__item, _string_id_gui__pause_film);
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__replay_film);
    }
    switch (slot_count)
    {
    case _saved_film_snippet_state_recording:
    case _saved_film_snippet_state_recorded_and_ready:
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__record_clip);
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__end_preview);
        break;
    case _saved_film_snippet_state_previewing:
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__record_clip);
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__stop_recording);
        break;
    case _saved_film_snippet_state_none:
    case _saved_film_snippet_state_recording_waiting_for_seek:
    case _saved_film_snippet_state_recording_waiting_for_start:
    case _saved_film_snippet_state_previewing_waiting_for_seek:
    case _saved_film_snippet_state_commiting_invoking_title_keyboard:
    case _saved_film_snippet_state_commiting_waiting_title_keyboard:
    case _saved_film_snippet_state_commiting_invoking_description_keyboard:
    case _saved_film_snippet_state_commiting_waiting_description_keyboard:
    case _saved_film_snippet_state_commiting_initiate_creation:
    case _saved_film_snippet_state_commiting_wait_for_creation:
    case _saved_film_snippet_state_commiting_initiate_metadata_update:
    case _saved_film_snippet_state_commiting_wait_for_metadata_update:
    case _saved_film_snippet_state_resetting:
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__stop_recording);
        data->set_disabled_element(_string_id_gui__item, _string_id_gui__end_preview);
        break;
    default:
        return;
    }
}

void c_saved_film_control_pad::post_initialize()
{
    update_enabled_menu_items();
    c_gui_screen_widget::post_initialize();
}

// @address 0x49d848 ?get_render_window@c_gui_screen_widget@@QAA?AW4e_window_index@@XZ

static __forceinline void saved_film_control_pad_close(c_gui_screen_widget *screen)
{
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}

// @address 0x4f7360 ?handle_controller_input_message@c_saved_film_control_pad@@UAA_NPBVc_controller_input_message@@@Z
bool c_saved_film_control_pad::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    bool suppress = false;
    switch (message->m_component)
    {
    case _controller_component_button_b:
    case _controller_component_button_x:
        if (saved_film_manager_get_snippet_state() == _saved_film_snippet_state_none)
            saved_film_control_pad_close(this);
        handled = true;
        break;
    case _controller_component_button_start:
        saved_film_control_pad_close(this);
        break;
    case _controller_component_stick_left_thumb:
    case _controller_component_stick_right_thumb:
        suppress = true;
        break;
    }
    if (!handled && !suppress)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

static __forceinline bool saved_film_control_pad_handle_storage_result(const c_dialog_result_message *message)
{
    bool handled = false;
    if (message->m_dialog_name == _string_id_gui_dialog__need_to_select_storage_device_to_save)
    {
        if (message->m_dialog_result == _gui_dialog_choice_first)
            content_catalogue_display_device_selection_guide_interface(message->m_controller);
        handled = true;
    }
    return handled;
}

static __forceinline c_content_catalogue *saved_film_content_catalogue_get(e_controller_index controller_index)
{
    return &content_catalogues().user_catalogues[controller_index];
}

// @address 0x4f7478 ?handle_list_item_chosen@c_saved_film_control_pad@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_saved_film_control_pad::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__button_list)
    {
        long selected[4];
        selected[0] = -1;
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_gui__item, selected))
        {
            handled = true;
            switch (selected[0])
            {
            case _string_id_gui__skip_back:
                saved_film_manager_request_revert(_saved_film_revert_backwards);
                break;
            case _string_id_gui__skip_forward:
                saved_film_manager_request_revert(_saved_film_revert_forwards);
                break;
            case _string_id_gui__take_screenshot:
            case _string_id_gui__take_screenshot_upload:
                {
                    e_controller_index controller_index = message->m_controller;
                    c_controller_interface *controller = controller_get(controller_index);
                    if (content_catalogue_has_storage_device(saved_film_content_catalogue_get(controller->get_controller_index())))
                    {
                        if (content_file_share_enabled() && controller->is_signed_in_to_machine())
                        {
                            if (g_screenshots_uploader && g_screenshots_uploader->m_screenshots_uploader_task == _screenshots_uploader_task_none)
                            {
                                void *memory = ::user_interface_malloc_tracked(sizeof(c_load_screen_message), (char const *)(0), 0);
                                if (memory)
                                {
                                    e_controller_index message_controller = message->m_controller;
                                    c_load_screen_message *screen_message = new (memory)
                                        c_load_screen_message(_string_id_gui__saved_film_take_screenshot, message_controller, get_render_window(), _string_id_gui__top_most);
                                    if (screen_message)
                                    {
                                        ::user_interface_messaging_post(screen_message);
                                        saved_film_control_pad_close(this);
                                    }
                                }
                            }
                        }
                        else
                            ::user_interface_play_sound(_ui_global_sound_effect_failure, m_definition.sound_override_reference_index);
                    }
                    else
                        user_interface_offer_opportunity_to_select_storage_device(controller_index, m_name,
                            m_screen_index);
                    break;
                }
            case _string_id_gui__record_clip:
                {
                    e_controller_index controller_index = message->m_controller;
                    if (content_file_share_enabled() && controller_get(controller_index)->is_signed_in_to_machine())
                        saved_film_manager_start_recording_snippet();
                    else
                        ::user_interface_play_sound(_ui_global_sound_effect_failure, m_definition.sound_override_reference_index);
                    break;
                }
            case _string_id_gui__play_film:
                saved_film_manager_set_playback_game_speed(1.0f);
                break;
            case _string_id_gui__pause_film:
                saved_film_manager_set_playback_game_speed(0.0f);
                break;
            case _string_id_gui__replay_film:
                saved_film_manager_replay_film();
                break;
            case _string_id_gui__stop_recording:
                if (saved_film_manager_get_snippet_state() != _saved_film_snippet_state_recording || !saved_film_manager_snippets_available() || saved_film_snippet_globals.current_state != _saved_film_snippet_state_recording)
                    break;
                if (!saved_film_snippet_stop_recording())
                {
                    if (!saved_film_manager_globals.playback_aborted)
                    {
                        saved_film_manager_globals.playback_aborted = 1;
                        saved_film_manager_globals.playback_abort_reason = _saved_film_playback_abort_snippet_failed_to_stop_recording;
                    }
                }
                else
                    saved_film_manager_playback_lock_set(0.0f, 1);
                break;
            case _string_id_gui__end_preview:
                if (saved_film_manager_get_snippet_state() != _saved_film_snippet_state_previewing || !saved_film_manager_snippets_available() || saved_film_snippet_globals.current_state != _saved_film_snippet_state_previewing ||
                    g_universal_saved_film_tick.value <= saved_film_manager_get_snippet_start_tick())
                    break;
                saved_film_snippet_globals.current_state = _saved_film_snippet_state_recorded_and_ready;
                saved_film_manager_playback_lock_set(0.0f, 1);
                break;
            case _string_id_gui__eject:
                {
                    void *memory = ::user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), (char const *)(0), 0);
                    if (!memory)
                        break;
                    e_controller_index controller_index = message->m_controller;
                    long name = m_name;
                    c_load_dialog_screen_message *dialog = new (memory)
                        c_load_dialog_screen_message(controller_index, get_render_window(), name, _string_id_gui_dialog__in_game_exit_film_playback, name);
                    if (!dialog)
                        break;
                    dialog->set_parent_screen_index(m_screen_index);
                    ::user_interface_messaging_post(dialog);
                    break;
                }
            default:
                handled = false;
                break;
            }
        }
    }
    return handled;
}

// @address 0x4f7900 ?handle_dialog_result@c_saved_film_control_pad@@UAA_NPBVc_dialog_result_message@@@Z
bool c_saved_film_control_pad::handle_dialog_result(const c_dialog_result_message *dialog_result_message)
{
    bool handled = false;
    switch (dialog_result_message->m_dialog_name)
    {
    case _string_id_gui_dialog__in_game_exit_film_playback:
        if (dialog_result_message->m_dialog_result == _gui_dialog_choice_first)
        {
            if (g_screenshots_uploader && g_screenshots_uploader->m_screenshots_uploader_task != _screenshots_uploader_task_none)
            {
                void *memory = ::user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), (char const *)(0), 0);
                if (memory)
                {
                    long name = m_name;
                    e_controller_index controller = dialog_result_message->m_controller;
                    c_load_dialog_screen_message *dialog = new (memory) c_load_dialog_screen_message(controller,
                        get_render_window(), m_name, _string_id_gui_dialog__screenshot_uploading_end_session, name);
                    if (dialog)
                        ::user_interface_messaging_post(dialog);
                }
            }
            else
                saved_film_manager_request_end_film();
        }
        handled = true;
        break;
    case _string_id_gui_dialog__screenshot_uploading_end_session:
        if (dialog_result_message->m_dialog_result == _gui_dialog_choice_first)
        {
            screenshots_uploader_end_screenshot_upload(g_screenshots_uploader);
            saved_film_manager_request_end_film();
        }
        handled = true;
        break;
    }
    if (!handled)
        handled = saved_film_control_pad_handle_storage_result(dialog_result_message);
    return handled;
}

static __forceinline c_screenshots_uploader *saved_film_control_pad_playback()
{
    return g_screenshots_uploader;
}

void c_saved_film_control_pad::update(unsigned long current_milliseconds)
{
    long state = saved_film_manager_get_snippet_state();
    c_gui_data *data = saved_film_control_pad_find_data(this, _string_id_gui__saved_film_control_buttons);
    c_gui_widget *list = this->get_child_widget(_gui_list, _string_id_gui__button_list);
    c_gui_screen_widget::update(current_milliseconds);
    update_enabled_menu_items();
    if (data && list)
    {
        if (state == _saved_film_snippet_state_none)
            list->set_enabled(true);
        else
            list->set_enabled(false);
        for (c_gui_widget *item = gui_widget_get_first_child_widget_by_type(list, _gui_list_item); item;
            item = gui_widget_get_next_list_item_widget(item, true))
        {
            long handle = item->get_element_handle();
            long button_name;
            if (handle == -1 || !data->get_string_id_value(handle, _string_id_gui__item, &button_name))
                continue;
            for (c_gui_widget *bitmap = gui_widget_get_first_child_widget_by_type(item, _gui_bitmap); bitmap;
                bitmap = gui_widget_get_next_widget_of_type(bitmap, _gui_bitmap))
            {
                if (bitmap->m_name != _string_id_gui__hilite)
                    bitmap->set_visible(false);
            }
            c_gui_widget *bitmap = item->get_child_widget(_gui_bitmap, button_name);
            if (bitmap)
                bitmap->set_visible(true);
            switch (state)
            {
            case _saved_film_snippet_state_none:
                if (button_name == _string_id_gui__take_screenshot)
                {
                    if (saved_film_control_pad_playback() && saved_film_control_pad_playback()->m_screenshots_uploader_task != _screenshots_uploader_task_none)
                        item->set_enabled(false);
                    else
                        item->set_enabled(true);
                }
                break;
            case _saved_film_snippet_state_recording:
                if (button_name == _string_id_gui__stop_recording)
                    item->set_enabled(true);
                else
                    item->set_enabled(false);
                break;
            case _saved_film_snippet_state_previewing:
                if (button_name == _string_id_gui__end_preview && g_universal_saved_film_tick.value > saved_film_manager_get_snippet_start_tick())
                {
                    item->set_enabled(true);
                    break;
                }
            case _saved_film_snippet_state_recording_waiting_for_seek:
            case _saved_film_snippet_state_recording_waiting_for_start:
            case _saved_film_snippet_state_recorded_and_ready:
            case _saved_film_snippet_state_previewing_waiting_for_seek:
            case _saved_film_snippet_state_resetting:
                item->set_enabled(false);
                break;
            }
            if (button_name == _string_id_gui__skip_back && !saved_film_manager_can_revert(_saved_film_revert_backwards))
                item->set_enabled(false);
            if (button_name == _string_id_gui__skip_forward && !saved_film_manager_can_revert(_saved_film_revert_forwards))
                item->set_enabled(false);
            if (button_name == _string_id_gui__record_clip)
            {
                bool enabled = game_in_progress() && tls_game_globals()->options.game_mode == _game_mode_multiplayer &&
                    tls_game_globals()->options.game_playback == _game_playback_film && tls_player_mapping_globals()->active_output_user_count == 1 &&
                    saved_film_manager_get_snippet_start_tick() == -1 && saved_film_manager_get_ticks_remaining() != 0 && controller_get_first_non_guest_signed_in_controller() != -1;
                if (!enabled)
                    item->set_enabled(false);
            }
            if (button_name == _string_id_gui__take_screenshot)
            {
                bool enabled = game_in_progress() && tls_game_globals()->options.game_playback == _game_playback_film &&
                    tls_player_mapping_globals()->active_output_user_count == 1;
                if (!enabled)
                    item->set_enabled(false);
            }
            if (button_name == _string_id_gui__replay_film && tls_game_globals()->options.game_mode == _game_mode_campaign)
                item->set_enabled(false);
        }
    }
    list = this->get_child_widget(_gui_list, _string_id_gui__button_list);
    if (list)
    {
        long datasource_name = ((c_gui_list_widget *)list)->m_datasource_name;
        set_text_widget_string_id_from_datasource(_string_id_gui__status, datasource_name, ((c_gui_list_widget *)list)->get_focused_element_handle(), _string_id_gui__item);
    }

    if (m_previous_state != _saved_film_snippet_state_recorded_and_ready && state == _saved_film_snippet_state_recorded_and_ready)
    {
        void *memory = ::user_interface_malloc_tracked(sizeof(c_load_screen_message), (char const *)(0), 0);
        if (memory)
        {
            c_load_screen_message *message = new(memory) c_load_screen_message(_string_id_gui__saved_film_snippet, k_any_controller, get_render_window(), _string_id_gui__top_most);
            if (message)
            {
                ::user_interface_messaging_post(message);
                saved_film_control_pad_close(this);
            }
        }
    }
    if (saved_film_manager_film_is_ended(0))
        saved_film_control_pad_close(this);
    m_previous_state = state;
}
