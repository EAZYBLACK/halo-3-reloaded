// interfacelibxbox/start_menu_game_multiplayer.obj: from the records 0x4aa568 0x4aa840 0x4aaac0 0x4aacd0 0x4aae38 0x4ab0e0 0x4ab160 0x4ab1d8 0x4ab428 0x4ab5f8 0x4ab708 0x4ab740
// @flags /TP /O2 /Oc
// @address 0x49a5e8 ??0c_load_dialog_screen_message@@QAA@W4e_controller_index@@W4e_window_index@@JJJ@Z
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x49d848 ?get_render_window@c_gui_screen_widget@@QAA?AW4e_window_index@@XZ
// @address 0x5026a8 ?close_start_menu@c_start_menu_pane_screen_widget@@QAAXXZ
// @address 0x502888 ?handle_list_item_chosen@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
// @address 0x1c6f80 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x9a4c8 ?is_signed_in_to_machine@c_controller_interface@@QBA_NXZ
// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x1f45b8 ?main_menu_launch@@YAXXZ
// @address 0x3c6d08 ?network_life_cycle_in_matchmaking@@YA_NXZ
// @address 0x4ac720 ?network_squad_session_get_hopper@@YAGXZ
// @address 0x3c9520 ?network_squad_session_get_session_class@@YA?AW4e_network_session_class@@XZ
// @address 0x1e99c8 ?player_try_and_get_player_index_from_absolute_player_index@@YAJJ@Z
// @address 0x492d10 ?set_as_unsigned_in_user@c_controller_interface@@QAAX_N@Z
// @address 0x486ba8 ?user_interface_controller_update_network_properties@@YAXW4e_controller_index@@@Z
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x3cb2b0 ?network_life_cycle_session_get_map@@YA_NPAW4e_campaign_id@@PAW4e_map_id@@@Z
// @address 0x3cb590 ?user_interface_game_settings_get_game_variant@@YAPBVc_game_variant@@XZ
// @address 0x4a9ab8 ?set_map_image@c_gui_custom_bitmap_widget@@QAAXW4e_custom_map_image_type@@W4e_map_id@@_N@Z
// @address 0x5024a8 ?update@c_start_menu_pane_screen_widget@@UAAXK@Z
// @address 0x482710 ?user_interface_squad_get_player_count@@YAJXZ

#include "interface/gui_screens/boot_betrayer/gui_screen_boot_betrayer.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "interface/user_interface_squad_session.h"
#include "interface/start_menu_game_multiplayer_strings.h"
#include "interface/custom_map_image_types.h"
#include "memory/tls_globals.h"
#include "shell/shell.h"
#include <stddef.h>
#include "game/game_globals_storage.h"
#include "game/game_types.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_widget.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/map_variant.h"
#include "interface/user_interface_messages.h"
#include "game/players.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/gui_game_mode_types.h"
#include "game/game_engine_scoring_globals.h"
#include "game/game_engine_default.h"
#ifdef HALO3_64BIT
#include "game/game_engine_sandbox.h"
#endif
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "game/multiplayer_game_hopper.h"
#include "interface/user_interface_matchmaking.h"
#include "main/main_game.h"
#include "networking/logic/network_life_cycle.h"
#include "game/game_engine_team.h"
#include "interface/gui_screens/start_menu/panes/game_multiplayer/start_menu_game_multiplayer.h"
#include "interface/user_interface_networking.h"
#include "main/game_preferences.h"
#include "saved_games/saved_film.h"
#include "saved_games/content_catalogue.h"
#include "interface/game_tag_parser.h"
#include "interface/utf8_types.h"
#include "interface/user_interface_allocation.h"
#include "interface/controller_inline.h"
#include "game/player_configuration.h"
#include "interface/hopper_information_types.h"
#include "interface/controller_types.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "networking/session/network_session_class.h"
#include "saved_games/saved_film_playback.h"
#include "game/game_engine_list.h"
#include "game/game_engine_util.h"
#include "interface/user_interface_controller.h"
#include <new>
#include "main/game_preferences_game_setup.h"
#include "main/game_preferences_types.h"
#include "game/game_state_accessors.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "tag_files/string_ids.h"

struct utf8;


// @address 0x8e4a18 g_screenshots_uploader


static __forceinline short start_menu_game_multiplayer_submenu_user_index(long controller)
{
    c_controller_interface *c = controller_get((e_controller_index)controller);
    return c->get_user_index();
}


static __forceinline int start_menu_game_multiplayer_range_1_10(int x)
{
    if ((x < 1)) return 1;
    if ((x > 10)) return 1;
    return 0;
}

// @address 0x4c24d0 ?initialize_datasource@c_start_menu_game_multiplayer@@UAAXXZ
void c_start_menu_game_multiplayer::initialize_datasource()
{
    int item_count;
    c_gui_data *item;
    int controller;
    int local_player_count;
    int game_index;
    int result;
    unsigned char in_game;
    int index;
    c_gui_data **item_slot;
    const c_game_engine *game_engine;
    c_gui_screen_widget *view = this;
    c_gui_screen_widget::initialize_datasource();
    item_count = view->m_datasource_count;
    index = 0;
    if (item_count > 0)
    {
        item_slot = view->m_datasource;
        do
        {
            if ((*item_slot)->get_name() == _string_id_gui__sidebar_items)
            {
                item = view->m_datasource[index];
                if (item)
                {
                    item->clear_disabled_elements();
                    controller = (int)this->get_any_responding_controller();
                    if (!is_change_teams_allowed((e_controller_index)controller)) {
                        item->set_disabled_element(_string_id_global__name, _string_id_global__change_teams);
                    }
                    if (network_life_cycle_squad_local_peer_is_leader() && !network_life_cycle_in_matchmaking()) {
                        local_player_count = ::user_interface_squad_get_local_player_count();
                        if (user_interface_squad_get_player_count() <= local_player_count) {
                            item->set_disabled_element(_string_id_global__name, _string_id_global__leave_game);
                        }
                    } else {
                        item->set_disabled_element(_string_id_global__name, _string_id_gui__select_network_mode);
                        item->set_disabled_element(_string_id_global__name, _string_id_global__end_game);
                    }
                    item->set_disabled_element(_string_id_global__name, _string_id_gui__select_network_mode);
                    if (!network_life_cycle_squad_local_peer_is_leader()) {
                        item->set_disabled_element(_string_id_global__name, _string_id_gui_dialog__in_game_change_network_privacy);
                    }
                    if (!((network_squad_session_get_session_class() == _network_session_class_xbox_live && ((long)::network_life_cycle_squad_session_get_ui_game_mode()) != _gui_game_setup_mode_matchmaking))) {
                        item->set_disabled_element(_string_id_global__name, _string_id_gui_dialog__in_game_change_network_privacy);
                    }
                    in_game = 0;
                    game_index = tls_game_engine_globals()->game_engine_index;
                    if (!(start_menu_game_multiplayer_range_1_10(game_index))) {
                        game_engine = game_engines[game_index];
                    } else {
                        game_engine = 0;
                    }
                    result = game_engine->get_type();
                    if (result == _game_engine_type_sandbox) {
                        in_game = 1;
                    }
                    if (!in_game) {
                        item->set_disabled_element(_string_id_global__name, _string_id_gui__save_map);
                        item->set_disabled_element(_string_id_global__name, _string_id_gui__save_map_as);
                    }
                }
                break;
            }
            ++index;
            ++item_slot;
        } while (index < item_count);
    }
    return;
}

static __forceinline bool start_menu_game_multiplayer_update_game_in_progress()
{
    game_globals_storage *globals = tls_game_globals();
    return globals && (globals->initializing || globals->map_active);
}


// @address 0x4c2750 ?update@c_start_menu_game_multiplayer@@UAAXK@Z
void c_start_menu_game_multiplayer::update(unsigned long current_milliseconds)
{
    // match: 0x4c2750: pointer __restrict qualifier prevents alias reload
    c_gui_data *__restrict data;
    c_gui_widget *widget;
    long a;
    long b;
    long element;
    unsigned short mask;

    c_start_menu_pane_screen_widget::update(current_milliseconds);
    data = 0;
    for (long i = 0; i < m_datasource_count; i++)
    {
        if (m_datasource[i]->get_name() == _string_id_gui__teams)
        {
            data = m_datasource[i];
            break;
        }
    }
    widget = this->get_child_widget(_gui_bitmap, _string_id_gui__map_image);
    if (data)
    {
        const c_game_variant *variant = user_interface_game_settings_get_game_variant();
        // a and b are the campaign and map ids out of the session call; b is reused for the team index below
        if (network_life_cycle_session_get_map((e_campaign_id *)&a, (e_map_id *)&b) && variant)
        {
            data->clear_disabled_elements();
            mask = game_engine_get_available_teams();
            for (element = data->get_first_element_handle(); element != -1; element = data->get_next_element_handle(element))
            {
                if (data->get_integer_value(element, _string_id_global__value, &b) && ((1 << b) & mask) == 0)
                {
                    a = -1;
                    if (data->get_string_id_value(element, _string_id_global__name, &a))
                        data->set_disabled_element(_string_id_global__name, a);
                }
            }
        }
    }
    if (widget && start_menu_game_multiplayer_update_game_in_progress())
        ((c_gui_custom_bitmap_widget *)widget)->set_map_image(_custom_map_image_type_normal, (e_map_id)tls_game_globals()->options.map_id, true);
}


// @address 0x4c2d70 start_menu_game_multiplayer_change_team
extern "C" void start_menu_game_multiplayer_change_team(long controller_index, long team_index)
{
    if ((team_index >= 0 && team_index < k_multiplayer_team_count) || team_index == -1)
    {
        long player_index = ::user_interface_squad_get_player_at_local_controller((e_controller_index)controller_index);
        if (player_index != -1 && ::user_interface_squad_get_player_data(player_index)->host.team_index != team_index)
        {
            network_session_interface_set_controller_desired_team(controller_index, team_index);
            user_interface_controller_update_network_properties((e_controller_index)controller_index);
        }
    }
}

// @address 0x4c4f28 ?submenu_invoked@c_start_menu_game_multiplayer@@UAAXPAVc_gui_list_widget@@@Z
void c_start_menu_game_multiplayer::submenu_invoked(c_gui_list_widget *submenu_widget)
{
    long value = -1;
    switch (submenu_widget->m_name)
    {
    case _string_id_global__change_teams:
    {
        long user = start_menu_game_multiplayer_submenu_user_index(
            this->get_any_responding_controller());
        if (user != -1)
            value = network_session_interface_get_user_team_index(user);
        break;
    }
    }
    if (value != -1)
        submenu_widget->set_focused_datasource_element_from_value(_string_id_global__value, value, false);
}


// @address 0x4c2df0 start_menu_game_multiplayer_handle_leave_game_choice
extern "C" void start_menu_game_multiplayer_handle_leave_game_choice(c_gui_screen_widget *screen, long controller_index)
{
    long dialog = -1;
    bool single_player = ::user_interface_squad_get_local_player_count() == 1 || ::user_interface_squad_get_local_player_count() == 0;
    bool unsigned_in_user = !controller_get((e_controller_index)controller_index)->is_signed_in_to_machine();
    long mode = ((long)::network_life_cycle_squad_session_get_ui_game_mode());
#ifdef HALO3_64BIT
    // A directly launched Forge map can be active before a squad mode exists.
    if (screen->get_name() == _string_id_gui__start_menu_game_editor && game_engine_is_sandbox())
        mode = _gui_game_setup_mode_mapeditor;
#endif
    switch (mode)
    {
    default:
        if (single_player) dialog = _string_id_gui_dialog__in_game_leave_game_last_player;
        else if (unsigned_in_user) dialog = _string_id_gui_dialog__in_game_leave_game_more_players_no_profile;
        else dialog = _string_id_gui_dialog__in_game_leave_game_more_players_with_profile;
        break;
    case _gui_game_setup_mode_theater:
        if (g_screenshots_uploader && g_screenshots_uploader->m_screenshots_uploader_task) dialog = _string_id_gui_dialog__screenshot_uploading_leave_session;
        else if (single_player) dialog = _string_id_gui_dialog__in_theater_leave_game_one_profile;
        else if (unsigned_in_user) dialog = _string_id_gui_dialog__in_theater_leave_game_temp_profile;
        else dialog = _string_id_gui_dialog__in_theater_leave_game_multi_profile;
        break;
    case _gui_game_setup_mode_mapeditor:
        if (single_player) dialog = _string_id_gui_dialog__in_forge_leave_game_one_profile;
        else if (unsigned_in_user) dialog = _string_id_gui_dialog__in_forge_leave_game_temp_profile;
        else dialog = _string_id_gui_dialog__in_forge_leave_game_multi_profile;
        break;
    case _gui_game_setup_mode_matchmaking:
    {
        s_hopper_information hopper_information;
        if (::user_interface_matchmaking_get_hopper_information(network_squad_session_get_hopper(), &hopper_information))
        {
            if (hopper_information.is_ranked && hopper_information.has_xp_penalty)
                dialog = single_player ? _string_id_gui_dialog__in_match_leave_game_one_profile_lose_skill_and_xp
                    : _string_id_gui_dialog__in_match_leave_game_multi_profile_lose_skill_and_xp;
            else if (hopper_information.is_ranked)
                dialog = single_player ? _string_id_gui_dialog__in_match_leave_game_one_profile_lose_skill : _string_id_gui_dialog__in_match_leave_game_multi_profile_lose_skill;
            else if (hopper_information.has_xp_penalty)
                dialog = single_player ? _string_id_gui_dialog__in_match_leave_game_one_profile_lose_xp : _string_id_gui_dialog__in_match_leave_game_multi_profile_lose_xp;
            else
                dialog = single_player ? _string_id_gui_dialog__in_match_leave_game_one_profile : _string_id_gui_dialog__in_match_leave_game_multi_profile;
        }
        break;
    }
    }
    if (dialog != -1)
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
        if (memory)
        {
            c_load_dialog_screen_message *message = new (memory) c_load_dialog_screen_message((e_controller_index)controller_index,
                screen->get_render_window(), screen->get_name(), dialog, screen->get_name());
            if (message) ::user_interface_messaging_post(message);
        }
    }
}

// @address 0x4c2ac8 ?handle_list_item_chosen@c_start_menu_game_multiplayer@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_game_multiplayer::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    long choice;
    if (list_name == _string_id_global__change_teams || list_name == _string_id_gui__sidebar)
    {
        if (list_name != _string_id_global__change_teams)
        {
            choice = -1;
            if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &choice))
            {
                if (choice <= _string_id_gui__save_map_as)
                {
                    if (choice < _string_id_gui__save_map)
                    {
                        if (choice != _string_id_global__leave_game)
                        {
                            if (choice == _string_id_global__end_game)
                            {
                                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                                c_load_dialog_screen_message *dialog = memory
                                    ? new (memory) c_load_dialog_screen_message(
                                          message->get_controller(), this->get_render_window(), this->get_name(),
                                          _string_id_gui_dialog__in_game_end_game, this->get_name())
                                    : 0;
                                if (dialog) ::user_interface_messaging_post(dialog);
                                handled = true;
                            }
                        }
                        else
                        {
                            start_menu_game_multiplayer_handle_leave_game_choice(this, message->get_controller());
                            handled = true;
                        }
                    }
                    else
                    {
                        void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                        c_load_dialog_screen_message *dialog = memory
                            ? new (memory) c_load_dialog_screen_message(
                                  message->get_controller(), this->get_render_window(), this->get_name(),
                                  _string_id_gui_dialog__in_game_save_map, this->get_name())
                            : 0;
                        if (dialog) ::user_interface_messaging_post(dialog);
                        handled = true;
                    }
                }
                else if (choice == _string_id_gui_dialog__in_game_change_network_privacy)
                {
                    void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                    c_load_dialog_screen_message *dialog = memory ? new (memory) c_load_dialog_screen_message(message->get_controller(),
                                                                        this->get_render_window(), this->get_name(),
                                                                        _string_id_gui_dialog__in_game_change_network_privacy, this->get_name())
                                                                  : 0;
                    if (dialog)
                    {
                        dialog->set_parent_screen_index(this->get_screen_index());
                        ::user_interface_messaging_post(dialog);
                    }
                    handled = true;
                }
            }
        }
        choice = -1;
        if (datasource->get_integer_value(list_item_widget->get_element_handle(), _string_id_global__value, &choice))
        {
            if ((choice >= 0 && choice < k_maximum_teams) || choice == -1)
            {
                long controller = this->get_any_responding_controller();
                start_menu_game_multiplayer_change_team(controller, choice);
                this->close_start_menu();
            }
        }
    }
    if (!handled) handled = this->c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}

// @address 0x4c3040 ?handle_leave_game_response@c_start_menu_game_multiplayer@@SA_NPAVc_start_menu_pane_screen_widget@@PBVc_dialog_result_message@@@Z
bool c_start_menu_game_multiplayer::handle_leave_game_response(c_start_menu_pane_screen_widget *screen, const c_dialog_result_message *dialog_result_message)
{
    bool handled = false;
    bool leave_squad = false;
    switch (dialog_result_message->get_dialog_name())
    {
    case _string_id_gui_dialog__in_game_leave_game_last_player:
    case _string_id_gui_dialog__in_match_leave_game_one_profile:
    case _string_id_gui_dialog__in_match_leave_game_one_profile_lose_skill:
    case _string_id_gui_dialog__in_match_leave_game_one_profile_lose_skill_and_xp:
    case _string_id_gui_dialog__in_match_leave_game_one_profile_lose_xp:
    case _string_id_gui_dialog__in_forge_leave_game_one_profile:
    case _string_id_gui_dialog__in_theater_leave_game_one_profile:
        if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
        {
            if (::user_interface_squad_get_local_player_count() == 0)
                main_menu_launch();
            else
                leave_squad = true;
        }
        handled = true;
        break;
    case _string_id_gui_dialog__in_game_leave_game_more_players_with_profile:
    case _string_id_gui_dialog__in_match_leave_game_multi_profile:
    case _string_id_gui_dialog__in_match_leave_game_multi_profile_lose_skill:
    case _string_id_gui_dialog__in_match_leave_game_multi_profile_lose_skill_and_xp:
    case _string_id_gui_dialog__in_match_leave_game_multi_profile_lose_xp:
    case _string_id_gui_dialog__in_forge_leave_game_multi_profile:
    case _string_id_gui_dialog__in_theater_leave_game_multi_profile:
        if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
            leave_squad = true;
        handled = true;
        break;
    case _string_id_gui_dialog__in_game_leave_game_more_players_no_profile:
    case _string_id_gui_dialog__in_forge_leave_game_temp_profile:
    case _string_id_gui_dialog__in_theater_leave_game_temp_profile:
        if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
            leave_squad = true;
        else if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_second)
            controller_get(dialog_result_message->get_controller())->set_as_unsigned_in_user(false);
        handled = true;
        break;
    case _string_id_gui_dialog__screenshot_uploading_leave_session:
        if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
        {
            screenshots_uploader_end_screenshot_upload(g_screenshots_uploader);
            start_menu_game_multiplayer_handle_leave_game_choice(screen, dialog_result_message->get_controller());
        }
        handled = true;
        break;
    }
    if (leave_squad)
    {
        user_interface_leave_squad(0);
        screen->close_start_menu();
    }
    return handled;
}

// @address 0x4c3210 ?is_change_teams_allowed@@YA_NW4e_controller_index@@@Z
bool is_change_teams_allowed(e_controller_index controller_index)
{
    bool allowed = false;
    if (game_in_progress_inline() &&
        (tls_game_globals()->options.game_mode == _game_mode_multiplayer) &&
        !network_life_cycle_in_matchmaking() &&
        (unsigned long)controller_index <= _controller3 &&
        controller_get((e_controller_index)controller_index)->in_use() &&
        controller_get((e_controller_index)controller_index)->get_user_index() >= 0 &&
        controller_get((e_controller_index)controller_index)->get_user_index() < 4)
    {
        long absolute_player_index = ::user_interface_squad_get_player_at_local_controller(controller_index);
        long player_index = ((unsigned long)absolute_player_index <= 15 && absolute_player_index != -1)
            ? player_try_and_get_player_index_from_absolute_player_index(absolute_player_index)
            : -1;
        allowed = (player_index != -1) ? game_engine_teams_player_can_change_teams(player_index) : false;
    }
    return allowed;
}

// @address 0x4c3320 parse_game_type
extern "C" bool parse_game_type(void *context, wchar_t *buffer, long buffer_length)
{
    const wchar_t *source = ((c_start_menu_game_multiplayer *)context)->m_hopper_name;
    if (source != 0)
    {
        ustrnzcpy(buffer, source, buffer_length);
    }
    return true;
}

// @address 0x4c3358 parse_game_description
extern "C" bool parse_game_description(void *context, wchar_t *buffer, long buffer_length)
{
    const wchar_t *source = ((c_start_menu_game_multiplayer *)context)->m_hopper_description;
    if (source != 0)
    {
        ustrnzcpy(buffer, source, buffer_length);
    }
    return true;
}

// @address 0x1e3e90 ?save_to@c_map_variant@@QBAXPAV1@@Z

// @address 0x294128 ?content_catalogue_display_device_selection_guide_interface@@YAXW4e_controller_index@@@Z
// @address 0x490570 ?user_interface_networking_get_session_advertisement@@YA?AW4e_gui_network_session_advertisement_mode@@XZ

// 0x4aacd0: the dialog-result handler the start menu calls for its multiplayer dialogs
// @address 0x4c2960 ?handle_dialog_result@c_start_menu_game_multiplayer@@UAA_NPBVc_dialog_result_message@@@Z
bool c_start_menu_game_multiplayer::handle_dialog_result(const c_dialog_result_message *dialog_result_message)
{
    bool handled = c_start_menu_game_multiplayer::handle_leave_game_response(this, dialog_result_message);
    if (!handled)
    {
        long dialog_index = dialog_result_message->get_dialog_name() - _string_id_gui_dialog__in_game_end_game;
        if (dialog_result_message->get_dialog_name() - _string_id_gui_dialog__in_game_end_game != 0)
        {
            if ((unsigned long)dialog_index != 2)
            {
                if ((unsigned long)dialog_index == 63)
                {
                    e_gui_network_session_advertisement_mode advertisement = user_interface_networking_get_session_advertisement();
                    switch (dialog_result_message->get_dialog_result())
                    {
                    case _gui_dialog_choice_second:
                        user_interface_networking_set_session_advertisement(_network_advertise_xbox_live_friends_only);
                        break;
                    case _gui_dialog_choice_third:
                        user_interface_networking_set_session_advertisement(_network_advertise_xbox_live_invite_only);
                        break;
                    case _gui_dialog_choice_first:
                        advertisement = _network_advertise_xbox_live_public;
                        // fall through
                    default:
                        user_interface_networking_set_session_advertisement(advertisement);
                        break;
                    }
                    handled = true;
                }
            }
            else
            {
                if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
                {
                    s_gui_single_game_setup_storage setup;
#if !defined(_XBOX) || defined(__clang__)
                    // The original never says which lobby these settings belong to.
                    setup.game_mode = _gui_game_setup_mode_mapeditor;
#endif
                    memcpy(setup.mapeditor_storage, &global_preferences_get_game_setup_storage()->mapeditor, sizeof(setup.mapeditor_storage));
                    tls_game_engine_globals()->runtime_map_variant.save_to(&setup.mapeditor().map_variant_settings.map_variant);
                    global_preferences_update_last_game_setup(&setup);
                    close_start_menu();
                }
                handled = true;
            }
        }
        else
        {
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first)
            {
                if (network_life_cycle_squad_local_peer_is_leader())
                    network_squad_session_end_game();
                close_start_menu();
            }
            handled = true;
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


// @address 0x515e4 k_magic_string_hopper_name
// @address 0x515f8 k_magic_string_hopper_description
// @rdata 0x820515e4..0x82051624
extern "C" {
const wchar_t k_magic_string_hopper_name[] = {
    '<', 'g', 'a', 'm', 'e', 't', 'y', 'p', 'e', 0
};
const wchar_t k_magic_string_hopper_description[] = {
    '<', 'g', 'a', 'm', 'e', 't', 'y', 'p', 'e', '-', 'd', 'e', 's', 'c', 'r', 'i', 'p', 't', 'i', 'o', 'n', 0
};
}
// @rdata-end


static __forceinline void start_menu_game_multiplayer_ustrncpy(wchar_t *dest, const wchar_t *source, long count)
{
    for (long index = 0; index <= count; index++) {
        if (!(dest[index] = *source))
            break;
        ++source;
    }
}

// @address 0x4c21f8 ?initialize@c_start_menu_game_multiplayer@@UAAXXZ
void c_start_menu_game_multiplayer::initialize()
{
    unsigned short hopper = network_squad_session_get_hopper();
    c_gui_screen_widget::initialize();
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_hopper_name, this, parse_game_type));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_hopper_description, this, parse_game_description));
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<lobby-privacy", this, parse_xml_ui_screen_party_privacy));
    ustrnzcpy_inline(m_hopper_name, L"", 32);
    ustrnzcpy_inline(m_hopper_description, L"", 256);
    if (((long)::network_life_cycle_squad_session_get_ui_game_mode()) == _gui_game_setup_mode_matchmaking && hopper != 0xffff)
    {
        s_hopper_information information;
        if (::user_interface_matchmaking_get_hopper_information(hopper, &information))
        {
            start_menu_game_multiplayer_ustrncpy(m_hopper_name, (const wchar_t *)information.name, 32);
            bool converted = false;
            const utf8 *description = multiplayer_game_hopper_get_description(information.hopper_identifier);
            wchar_t buffer[256];
            if (description != 0)
            {
                ::utf8_string_to_wchar_string((utf8 const *)(const unsigned char *)description, (wchar_t *)((unsigned short *)buffer), 0x100, (long *)(0));
                converted = true;
            }
            if (converted)
                start_menu_game_multiplayer_ustrncpy(m_hopper_description, buffer, 0x100);
        }
    }
}

// @address 0x4dffd8 ?create_bitmap_widget@c_start_menu_game_multiplayer@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_start_menu_game_multiplayer::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__map_image)
        return new (0, 0, _ui_allocation_marker_dummy) c_gui_custom_bitmap_widget();
    return new (0, 0, _ui_allocation_marker_dummy) c_gui_bitmap_widget();
}
