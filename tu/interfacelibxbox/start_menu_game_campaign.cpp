// interfacelibxbox/start_menu_game_campaign.obj: from the records 0x484a18 0x4a9b18 0x4a9c40 0x4a9d08 0x4a9ee8 0x4a9fc8 0x4aa1a8 0x4aa498 0x4aa500 0x4ae0f8 0x4ae760
// @flags /TP /O2 /Oc
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "tag_files/string_ids.h"
#include "interface/gui_screen_widget_legacy.h"
#include "interface/marketplace_ui.h"
#if !defined(_XBOX) || defined(__clang__)
#include "interface/gui_screens/start_menu/gui_screen_start_menu.h"
#include "port_blam_menu.h"
#endif
#include "interface/gui_screens/boot_betrayer/gui_screen_boot_betrayer.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "memory/static_arrays.h"
#include "shell/shell.h"
#include "interface/gui_data.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "interface/user_interface_memory.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#endif
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "interface/user_interface_networking.h"
#include "interface/user_interface.h"
#include "saved_games/saved_game_files.h"
#include "saved_games/campaign_autosave.h"
#include "interface/gui_screens/start_menu/panes/settings/start_menu_settings.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/gui_custom_bitmap_widget.h"
#include <new>
#include "saved_games/content_catalogue.h"
#include "saved_games/marketplace_asset_types.h"
#include "interface/ui_allocation_marker_types.h"
#include "interface/user_interface_allocation.h"
#include "simulation/simulation_queue_global_events.h"
enum e_network_session_class;
class c_game_tag_parser;
class c_gui_screen_widget;
#include "interface/game_tag_parser.h"
#include "interface/gui_screens/start_menu/panes/game_multiplayer/start_menu_game_multiplayer.h"
#include "interface/gui_screens/start_menu/panes/game_campaign/start_menu_game_campaign.h"
#include "interface/user_interface_window_manager.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record/gui_start_menu_hq_service_record.h"
#include "interface/c_player_marketplace.h"
#include "interface/user_interface_objectives.h"
class c_dialog_result_message;
class c_gui_list_item_widget;
#include "interface/gui_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/c_start_menu_item_gui_data.h"
#include "interface/controller_inline.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "interface/user_interface_device_selection.h"
#include "networking/logic/network_life_cycle.h"
#include "game/game.h"
#include "game/game_globals_storage.h"
#include "game/game_simulation_types.h"
#include "game/game_time_types.h"
#include "memory/tls_globals.h"
#include "saved_games/content_catalogue_types.h"
#include "saved_games/content_catalogue_externs.h"
#include "game/game_skull_types.h"
#include "networking/logic/squad_join_permission_types.h"

// @address 0x4c3040 ?handle_leave_game_response@c_start_menu_game_multiplayer@@SA_NPAVc_start_menu_pane_screen_widget@@PBVc_dialog_result_message@@@Z
// @address 0x5b6148 XShowMarketplaceUI_thunk


struct s_start_menu_game_campaign_marketplace_binding
{
    e_controller_index controller_index;
    c_player_marketplace *check;
};

// @address 0x9c770 ?user_interface_squad_exists@@YA_NXZ
// @address 0x3c6f38 ?network_squad_session_get_maximum_player_count@@YAJXZ
// @address 0x3c8520 ?user_interface_networking_get_closed@@YA_NXZ

// @address 0x49bcc8 parse_xml_ui_screen_party_privacy
bool parse_xml_ui_screen_party_privacy(void *context, wchar_t *output, long buffer_length)
{
    bool copied;
    int max_players;
    int campaign_mode;
    int string_id;
    unsigned int copy_length;
    copied = false;
    if (user_interface_squad_exists()) {
        c_static_wchar_string<1024> buffer;
        max_players = network_squad_session_get_maximum_player_count();
        if (::user_interface_squad_get_player_count() >= max_players) {
            string_id = _string_id_gui__privacy_full;
        } else if (::network_squad_session_get_session_class() == _network_session_class_system_link) {
            string_id = _string_id_gui__privacy_system_link;
        } else if (::network_squad_session_get_session_class() == _network_session_class_offline) {
            string_id = _string_id_gui__privacy_offline;
        } else if (user_interface_networking_get_closed()) {
            string_id = _string_id_gui__privacy_closed;
        } else {
            campaign_mode = user_interface_squad_get_join_mode();
            switch (campaign_mode) {
            case _permission_game_open: string_id = _string_id_gui__privacy_open_to_public; break;
            case _permission_game_friends: string_id = _string_id_gui__privacy_open_to_friends; break;
            case _permission_game_invite: string_id = _string_id_gui__privacy_invite_only; break;
            case _permission_game_closed: string_id = _string_id_gui__privacy_closed; break;
            // match: 0x49bcc8: assume keeps string_id in a register; without it string_id spills to stack and the frame grows
            default: __assume(0);
            }
        }
        if (static_cast<c_gui_screen_widget *>(context)->get_string_by_string_id(string_id, &buffer)) {
            copy_length = (unsigned int)buffer_length;
            if (copy_length > 0x400) copy_length = 0x400;
            ustrnzcpy(output, buffer.get_string(), copy_length);
            copied = true;
        }
    }
    return copied;
}

// @address 0x4c2128 ?parse_xml_primary_mission_objectives@@YA_NPAXPA_WJ@Z
bool parse_xml_primary_mission_objectives(void *context, wchar_t *buffer, long buffer_length)
{
    c_static_wchar_string<256> text;
    user_interface_build_primary_objectives_text(&text);
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    return *buffer != 0;
}

// @address 0x4c2190 ?parse_xml_secondary_mission_objectives@@YA_NPAXPA_WJ@Z
bool parse_xml_secondary_mission_objectives(void *context, wchar_t *buffer, long buffer_length)
{
    c_static_wchar_string<256> text;
    user_interface_build_secondary_objectives_text(&text);
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    return *buffer != 0;
}

// @address 0x5026a8 ?close_start_menu@c_start_menu_pane_screen_widget@@QAAXXZ

// @address 0x4c17a8 ?initialize@c_start_menu_game_campaign@@UAAXXZ
void c_start_menu_game_campaign::initialize()
{
    gui_screen_widget_initialize(this);
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy)
        c_magic_string_game_tag_parser(L"<primary-objectives", this, parse_xml_primary_mission_objectives));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy)
        c_magic_string_game_tag_parser(L"<secondary-objectives", this, parse_xml_secondary_mission_objectives));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<lobby-privacy", this, parse_xml_ui_screen_party_privacy));
}

// @address 0x4c18d0 ?post_initialize@c_start_menu_game_campaign@@UAAXXZ
void c_start_menu_game_campaign::post_initialize()
{
    int driving_controller;
    c_controller_interface *controller_interface;
    driving_controller = (int)get_driving_controller();
    if ((unsigned int)driving_controller <= _controller3)
    {
        controller_interface = controller_get((e_controller_index)driving_controller);
        if (controller_interface->is_signed_in_to_machine() &&
            !content_catalogue_has_storage_device(&g_content_catalogue_globals.user_catalogues[controller_interface->get_controller_index()]) &&
            !controller_interface->is_guest() && !controller_interface->is_unsigned_in_user())
        {
            user_interface_offer_opportunity_to_select_storage_device((e_controller_index)driving_controller, m_name, m_screen_index);
        }
    }
    c_start_menu_pane_screen_widget::post_initialize();
    return;
}

// @address 0x4c1998 ?initialize_datasource@c_start_menu_game_campaign@@UAAXXZ
void c_start_menu_game_campaign::initialize_datasource()
{
    c_start_menu_pane_screen_widget::initialize_datasource();
    long datasource_count = m_datasource_count;
    long datasource_index = 0;
    if (datasource_count > 0)
    {
        c_gui_data **datasource = m_datasource;
        do
        {
            if ((*datasource)->get_name() == _string_id_gui__sidebar_items)
            {
                c_start_menu_item_gui_data *item = (c_start_menu_item_gui_data *)m_datasource[datasource_index];
                if (item != 0)
                {
                    item->clear_disabled_elements();
                    // Directly launched offline Campaign has no hosted squad.
                    const bool local_campaign = tls_game_globals()->options.game_simulation == _game_simulation_local;
                    if (!local_campaign && !network_life_cycle_squad_local_peer_is_host())
                    {
                        item->set_disabled_element(_string_id_global__name, _string_id_global__revert_to_last_save);
                        item->set_disabled_element(_string_id_global__name, _string_id_global__restart_level);
                    }
                    else
                    {
                        game_globals_storage *globals = tls_game_globals();
                        if (globals->options.game_mode == _game_mode_campaign && !game_is_cooperative() &&
                            (((unsigned int)(globals->options.game_mode == _game_mode_campaign ? globals->options.campaign_active_primary_skulls : 0) & FLAG(_campaign_skull_primary_iron)) != 0))
                            item->set_disabled_element(_string_id_global__name, _string_id_global__revert_to_last_save);
                    }
                    const long max_coop_players = saved_game_files_get_max_coop_players();
                    const long total_players = user_interface_squad_exists() ? user_interface_squad_get_player_count() : 1;
                    const long local_players = user_interface_squad_exists() ? user_interface_squad_get_local_player_count() : 1;
                    const bool allow_save_and_quit = !user_interface_squad_exists()
                        || (total_players >= 1 && total_players <= max_coop_players && local_players == total_players);
                    if (!allow_save_and_quit)
                        item->set_disabled_element(_string_id_global__name, _string_id_global__save_and_quit);
                    else
                        item->set_disabled_element(_string_id_global__name, _string_id_global__leave_game);
                    if (!network_life_cycle_squad_local_peer_is_leader())
                        item->set_disabled_element(_string_id_global__name, _string_id_gui_dialog__in_game_change_network_privacy);
                    if (network_squad_session_get_session_class() != _network_session_class_xbox_live || game_is_cooperative())
                        item->set_disabled_element(_string_id_global__name, _string_id_gui_dialog__in_game_change_network_privacy);
                }
                break;
            }
            datasource_index++;
            datasource++;
        } while (datasource_index < datasource_count);
    }
}

// @address 0x4c1b78 ?update@c_start_menu_game_campaign@@UAAXK@Z
void c_start_menu_game_campaign::update(unsigned long current_milliseconds)
{
    c_start_menu_pane_screen_widget::update(current_milliseconds);
    c_gui_custom_bitmap_widget *map_bitmap = (c_gui_custom_bitmap_widget *)get_child_widget(_gui_bitmap, _string_id_gui__map_image);
    bool show_widget;
    if (game_time_globals->initialized) {
        show_widget = (bool)((game_time_globals->paused_flags >> _game_time_pause_debug_menu) & 1);
    } else {
        show_widget = false;
    }
    c_gui_widget *widget = get_child_widget(_gui_group, _string_id_global__pause);
    if (widget) {
        widget->set_visible(show_widget);
    }
    if (map_bitmap) {
        game_globals_storage *globals = tls_game_globals();
        bool in_game = globals && (globals->initializing || globals->map_active);
        if (in_game) {
            map_bitmap->set_map_image(_custom_map_image_type_normal, globals->options.map_id, true);
        }
    }
}

// @address 0x490570 ?user_interface_networking_get_session_advertisement@@YA?AW4e_gui_network_session_advertisement_mode@@XZ
// @address 0x294128 ?content_catalogue_display_device_selection_guide_interface@@YAXW4e_controller_index@@@Z

// @address 0x4c1c58 ?handle_dialog_result@c_start_menu_game_campaign@@UAA_NPBVc_dialog_result_message@@@Z
bool c_start_menu_game_campaign::handle_dialog_result(const c_dialog_result_message *dialog_result_message)
{
    bool handled = c_start_menu_game_multiplayer::handle_leave_game_response(this, dialog_result_message);
    if (!handled)
    {
        switch (dialog_result_message->get_dialog_name())
        {
        case _string_id_gui_dialog__in_campaign_save_and_quit:
        case _string_id_gui_dialog__in_coop_end_game:
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
            {
                c_window_manager *manager = &g_window_manager;
                manager->m_fade_in = 1;
                manager->m_fade_out_and_quit_campaign = 1;
                close_start_menu();
            }
            handled = true;
            break;
        case _string_id_gui_dialog__in_campaign_revert_to_last_save:
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
            {
                ::simulation_queue_game_global_event_insert(_simulation_queue_game_global_event_type_revert_map);
                close_start_menu();
            }
            handled = true;
            break;
        case _string_id_gui_dialog__in_campaign_restart_level:
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
            {
                ::simulation_queue_game_global_event_insert(_simulation_queue_game_global_event_type_reset_map);
                close_start_menu();
            }
            handled = true;
            break;
        case _string_id_gui_dialog__in_game_change_network_privacy:
        {
            long advertisement = user_interface_networking_get_session_advertisement();
            switch ((unsigned long)dialog_result_message->get_dialog_result())
            {
            case _gui_dialog_choice_first: advertisement = _network_advertise_xbox_live_public; break;
            case _gui_dialog_choice_second: advertisement = _network_advertise_xbox_live_friends_only; break;
            case _gui_dialog_choice_third: advertisement = _network_advertise_xbox_live_invite_only; break;
            }
            user_interface_networking_set_session_advertisement(advertisement);
            handled = true;
            break;
        }
        default:
            break;
        }
    }
    if (!handled)
    {
        handled = false;
        if (dialog_result_message->get_dialog_name() == _string_id_gui_dialog__need_to_select_storage_device_to_save)
        {
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
                content_catalogue_display_device_selection_guide_interface(dialog_result_message->get_controller());
            handled = true;
        }
    }
    return handled;
}

// @address 0x4c5e78 ?initialize@c_gui_start_menu_hq_service_record@@UAAXXZ
void c_gui_start_menu_hq_service_record::initialize()
{
    gui_screen_widget_initialize(this);
    this->add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy)
        c_magic_string_game_tag_parser(L"<bnet-pro-button", this, parse_xml_look_sensitivity));
    this->add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy)
        c_magic_string_game_tag_parser(L"<bnet-pro-message", this, parse_xml_look_centering));
}

static __forceinline s_start_menu_game_campaign_marketplace_binding start_menu_game_campaign_bind_marketplace(e_controller_index controller_index)
{
    s_start_menu_game_campaign_marketplace_binding binding;
    binding.controller_index = controller_index;
    binding.check = &g_player_marketplace[controller_index];
    return binding;
}

// @address 0x4c6538 ?handle_list_item_chosen@c_gui_start_menu_hq_service_record@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_start_menu_hq_service_record::handle_list_item_chosen(const c_controller_input_message *message,
    long list, c_gui_list_item_widget *item, c_gui_data *data)
{
    bool handled = false;
    if (list == _string_id_gui__sidebar)
    {
        long value = -1;
        const bool &has_value = data->get_string_id_value(item->get_element_handle(), _string_id_global__name, &value);
        if (has_value)
        {
            switch (value)
            {
            case _string_id_gui__marketplace:
            {
#if !defined(_XBOX) || defined(__clang__)
                auto *menu = (c_start_menu_screen_widget *)get_parent_screen();
                if (menu)
                {
                    menu->load_pane(BLAM_CATEGORIES, false, _screen_transition_type_custom0, -1, -1, m_appearance_camera_zoom, m_appearance_camera_yaw);
                    item->start_animation_at_time(_custom_animation0, (unsigned long)-1, true);
                }
                handled = true;
#else
                e_controller_index controller = this->get_any_responding_controller();
                marketplace_show_ui(controller, 0, 0, -1);
#endif
                break;
            }
            case _string_id_gui__file_share_bungie:
                if (get_alpha_is_external_beta())
                    handled = true;
                break;
            case _string_id_gui__bnet_pro:
            {
                const s_start_menu_game_campaign_marketplace_binding &binding = start_menu_game_campaign_bind_marketplace(
                    this->get_any_responding_controller());
                binding.check->m_controller_index = binding.controller_index;
                c_player_marketplace *marketplace = binding.check;
                if (marketplace->m_subscription_info_valid)
                {
                    if (!marketplace->m_purchase_attempted_this_session)
                        marketplace->show_purchase_ui(marketplace->m_subscription_next_offer_id);
                    else
#if defined(__clang__)
                        marketplace->show_purchase_ui(0);
#else
                        // match: 0x4c6538: identity rotate emits the else-path mr r3,r11 copy; without it the copy is missing
                        ((c_player_marketplace *)_rotl((unsigned long)marketplace, 32))->show_purchase_ui(0);
#endif
                }
                break;
            }
            }
        }
    }
    if (!handled)
        handled = c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list, item, data);
    return handled;
}

// @address 0x4c1e38 ?handle_list_item_chosen@c_start_menu_game_campaign@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_game_campaign::handle_list_item_chosen(const c_controller_input_message *message,
    long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__sidebar)
    {
        long choice = -1;
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &choice))
        {
#if !defined(_XBOX) || defined(__clang__)
            // Going back is the host's to do in a predicted campaign game (networking/campaign_netcode_setting.h).
            if ((choice == _string_id_global__restart_level || choice == _string_id_global__revert_to_last_save) &&
                simulation_campaign_state_is_client())
                choice = _string_id_global__leave_game;
#endif
            switch (choice)
            {
            case _string_id_global__restart_level:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(),
                              _string_id_gui_dialog__in_campaign_restart_level, get_name())
                    : 0;
                if (dialog) ::user_interface_messaging_post(dialog);
                handled = true;
                break;
            }
            case _string_id_global__revert_to_last_save:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(),
                              _string_id_gui_dialog__in_campaign_revert_to_last_save, get_name())
                    : 0;
                if (dialog) ::user_interface_messaging_post(dialog);
                handled = true;
                break;
            }
            case _string_id_global__leave_game:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(),
                              _string_id_gui_dialog__in_coop_end_game, get_name())
                    : 0;
                if (dialog) ::user_interface_messaging_post(dialog);
                handled = true;
                break;
            }
            case _string_id_global__save_and_quit:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(),
                              _string_id_gui_dialog__in_campaign_save_and_quit, get_name())
                    : 0;
                if (dialog) ::user_interface_messaging_post(dialog);
                handled = true;
                break;
            }
            case _string_id_gui__resume:
                close_start_menu();
                handled = true;
                break;
            case _string_id_gui_dialog__in_game_change_network_privacy:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(), _string_id_gui_dialog__in_game_change_network_privacy, get_name())
                    : 0;
                if (dialog)
                {
                    dialog->set_parent_screen_index(get_screen_index());
                    ::user_interface_messaging_post(dialog);
                }
                handled = true;
                break;
            }
            }
        }
    }
    if (!handled)
        handled = c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}

// @address 0x4dffd8 ?create_bitmap_widget@c_start_menu_game_campaign@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_start_menu_game_campaign::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__map_image)
        return new (0, 0, _ui_allocation_marker_dummy) c_gui_custom_bitmap_widget();
    return new (0, 0, _ui_allocation_marker_dummy) c_gui_bitmap_widget();
}
