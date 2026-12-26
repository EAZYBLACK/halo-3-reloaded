// interfacelibxbox/start_menu_game_editor.obj: from the records 0x284d70 0x4ab778 0x4ab780 0x4ab928 0x4abd30 0x4abdc8 0x4ac028 0x4ac1e0 0x4ac7d8 0x4acae8 0x4ad220 0x4ad310 0x4ad4f0 0x4ad848 0x4ad8e0 0x4ad918 0x4ad968 0x4ad988 0x4ada80 0x4b7c78
// @compiler xdk6130
#include "saved_games/content_catalogue_device_selection.h"
#include "saved_games/content_item_status_types.h"
#include "interface/gui_screens/boot_betrayer/gui_screen_boot_betrayer.h"
#include "interface/game_tag_parser.h"
#include "interface/c_gui_list_widget.h"
#include "interface/user_interface_allocation.h"
#include "saved_games/game_content_types.h"
#include "saved_games/content_critical_section_types.h"
#include "game/game_engine_scoring_globals.h"
#include "interface/user_interface_clock.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "interface/controller_inline.h"
#include "scenario/scenario.h"
// @flags /TP /O2 /Oc
// @address 0x22578 k_real_zero_storage
// @address 0x119cb88 g_controller_globals
// @address 0x9900b8 ?g_level_globals@@3Us_level_globals@@A
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_data.h"
#include "memory/static_arrays.h"
#include "memory/tls_globals.h"
#include "game/player_mapping_inline.h"
#include "math/real_math_constants.h"
#include "multithreading/synchronized_value.h"
#include "tag_files/tag_types.h"
#include "tag_files/string_ids.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor_externs.h"
#include "interface/gui_screens/alpha/gui_screen_alpha_motd.h"
#include "interface/gui_widget_types.h"
#include <string.h>
#include <stdlib.h>
#include <ppcintrinsics.h>
#include "game/game_globals.h"
#include "multithreading/synchronization.h"
#include "game/players.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "text/unicode.h"
#include "cseries/async_xoverlapped.h"
#include "networking/logic/network_life_cycle.h"
#include "simulation/simulation.h"
#include "game/game_engine_sandbox.h"
#include "game/game_engine_sandbox_variant.h"
#include "game/game_variant_inline.h"
#include "tag_files/files.h"
#include "game/game_engine.h"
#include "game/game_engine_variant.h"
#include "interface/gui_screens/start_menu/panes/game_multiplayer/start_menu_game_multiplayer.h"
#include "interface/user_interface_networking.h"
#include "interface/user_interface_utilities.h"
#include "main/game_preferences.h"
#include "networking/logic/network_session_interface.h"
#include "saved_games/saved_game_files.h"
#include "scenario/scenario_map_variant.h"
#include "animations/animation_manager.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"
#include "tag_files/file_reference.h"
#include "saved_games/saved_game_item_metadata.h"
#include "saved_games/saved_game_files_context_types.h"
#include "game/map_variant.h"
#include "interface/user_interface_error_manager.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/virtual_keyboard_task.h"
#include "cache/cache_files.h"

#include "saved_games/saved_game_variant_file_types.h"
#include "interface/gui_screens/start_menu/panes/hq_screenshots/gui_start_menu_hq_screenshots_submenu.h"

#include "saved_games/content_item_types.h"
#include "interface/user_interface_messages.h"
#include "interface/c_window_manager.h"
#include "interface/user_interface_window_manager.h"
#include <new>
#include "interface/controller_types.h"
#include "networking/session/network_session_class.h"
#include "game/game_engine_util.h"
#include "game/map_variant_object_properties_types.h"
#include "main/levels_globals.h"
#include "interface/gui_selected_items.h"
#include "game/game_engine_sandbox_dependencies.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "memory/datum_index.h"

struct s_start_menu_game_editor_saved_context
{
    long index;
    const wchar_t *name;
    long zero8;
    long zero12;
    long handle;
    e_campaign_id campaign_id;
};

class c_load_legal_screen_message : public c_load_screen_message
{
public:
    __forceinline c_load_legal_screen_message(
        e_controller_index controller, e_window_index window, c_start_menu_game_editor *invoked_from, bool save_as)
        : c_load_screen_message(_string_id_gui__forge_legal, controller, window, _string_id_gui__top_most)
    {
        m_invoked_from = invoked_from;
        m_save_as = save_as;
    }
    virtual void apply_initial_state(c_gui_screen_widget *screen_widget) const;
    c_start_menu_game_editor *m_invoked_from;
    bool m_save_as;
};

class c_gui_gametype_category_datasource : public c_gui_ordered_data
{
public:
    __forceinline c_gui_gametype_category_datasource() : m_number_of_gametypes(0) {}
    virtual void get_column_names(long *const column_names, long *column_count) { *column_count = 0; }
    virtual bool get_element(long element_handle, void *element, long element_size);
    virtual bool initialize(long name);
    virtual bool get_integer_value(long element_handle, long value_name, long *value);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer);
protected:
    virtual long get_current_item_count_internal();
private:
    c_static_array<e_game_engine_type, 32> m_available_gametypes;
    long m_number_of_gametypes;
};

typedef char game_editor_category_size[(sizeof(void *) != 4 || ((sizeof(c_gui_gametype_category_datasource) == 0x190))) ? 1 : -1];

#include "game/game_engine_string_types.h"

#include "game/game_engine_variant_display.h"


#include "game/game_engine_settings_definitions.h"


#include "saved_games/content_catalogue_types.h"



class c_message;
struct utf8;
class c_content_catalogue;
extern "C" {


}
#include "saved_games/saved_game_scope_lock.h"




long c_gui_gametype_category_datasource::get_current_item_count_internal()
{
    return m_number_of_gametypes;
}

bool c_gui_gametype_category_datasource::get_element(long element_handle, void *element, long element_size)
{
    memcpy(element, &m_available_gametypes[element_handle], sizeof(e_game_engine_type));
    return true;
}

bool c_gui_gametype_category_datasource::initialize(long name)
{
    bool success = c_gui_data::initialize(name);
    if (success)
    {
        short number_of_gametypes = 0;
        for (e_game_engine_type type = _game_engine_type_none; type < k_number_of_game_engine_types; type = static_cast<e_game_engine_type>(type + 1))
        {
            if (type != _game_engine_type_sandbox)
            {
                m_available_gametypes[number_of_gametypes] = type;
                number_of_gametypes++;
            }
        }
        m_number_of_gametypes = number_of_gametypes;
    }
    return success;
}

bool c_gui_gametype_category_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    *value = m_available_gametypes[element_handle];
    return true;
}








// @address 0x4c5708 ?get_text_value@c_gui_gametype_category_datasource@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_gametype_category_datasource::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    c_static_wchar_string_1024 *value = (c_static_wchar_string_1024 *)buffer;
    e_game_engine_type gametype = m_available_gametypes[element_handle];
    if (gametype != _game_engine_type_none)
    {
        c_game_variant variant;
        build_default_game_variant(&variant, gametype);
        ((c_game_engine_base_variant *)variant.m_variant_storage)->get_game_engine_name((c_static_wchar_string<1024> *)value);
    }
    else
    {
        value->string[0] = 0;
        if (global_game_globals != 0 && global_game_globals->multiplayer_globals_index != -1)
        {
            const cache_file_tag_instance *instance =
                &global_tag_instances[datum_index_to_absolute_index(global_game_globals->multiplayer_globals_index)];
            s_tag_block *block = &((s_multiplayer_globals_definition *)instance->definition)->universal;
            if (block->count > 0)
                string_list_get_interface_string(((s_multiplayer_universal_globals_definition *)block->address)->multiplayer_text_index, _string_id_global__all_gametypes, value);
        }
    }
    return true;
}



static __forceinline unsigned long start_menu_game_editor_milliseconds()
{
    unsigned long value = g_user_interface_globals.m_current_milliseconds.peek();
    return value;
}


#pragma pack(push, 4)

class c_controller_input_message;
class c_dialog_result_message;

// @address 0x2961c0 content_catalogue_content_item_get_game_file_reference
extern "C" bool content_catalogue_content_item_get_game_file_reference(const c_content_catalogue *catalogue, long content_item_index, s_file_reference *out_file_reference)
{
    bool success = false;
    c_saved_game_scope_lock lock;
    if (content_catalogue_has_storage_device(catalogue)) {
        s_content_item *content_item = content_catalogue_content_item_try_and_get_absolute(catalogue, content_item_index);
        if (content_item != 0)
            success = content_item->get_file_reference(out_file_reference);
    }
    return success;
}

struct s_game_engine_globals;

static __forceinline c_map_variant *start_menu_game_editor_game_variant() { return &game_engine_globals->runtime_map_variant; }
static __forceinline const wchar_t *start_menu_game_editor_variant_name(const c_map_variant *variant) { return variant->m_metadata.display_name; }
static __forceinline c_content_catalogue *start_menu_game_editor_catalogue(int controller) { return &content_catalogues().user_catalogues[controller]; }

// @address 0x4c4fa0 start_menu_game_editor_post_save_map
extern "C" void start_menu_game_editor_post_save_map(c_start_menu_game_editor *p0, const c_controller_input_message *message)
{
    c_content_catalogue *catalogue = start_menu_game_editor_catalogue(message->m_controller);
    const wchar_t *variant_name = start_menu_game_editor_variant_name(start_menu_game_editor_game_variant());
    if (catalogue->find_content_item_index_from_name_and_type(variant_name, _game_content_map_variant) != -1)
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
        if (memory != 0)
        {
            long screen_name = p0->m_name;
            e_controller_index controller = message->m_controller;
            c_load_dialog_screen_message *dialog = new (memory) c_load_dialog_screen_message(
                controller, p0->get_render_window(), screen_name, _string_id_gui_dialog__confirm_saved_game_overwrite, screen_name);
            if (dialog != 0)
            {
                dialog->m_parent_screen_index = p0->m_screen_index;
                ::user_interface_messaging_post(dialog);
                p0->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
                p0->m_confirmation_action = c_start_menu_game_editor::_save;
            }
        }
    }
    else
    {
        start_menu_game_editor_begin_save_current_edited_variant(p0, message->m_controller);
        p0->m_confirmation_action = -1;
        p0->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
    }
}


extern "C" {

}

// @address 0x4c5090 start_menu_game_editor_begin_save_current_edited_variant
extern "C" void start_menu_game_editor_begin_save_current_edited_variant(c_start_menu_game_editor *editor, int controller_index)
{
    wchar_t variant_description[128];
    s_file_reference reference;
    if (editor->m_asynchronous_operation != c_start_menu_game_editor::_operation_none || editor->m_write_variant_task != -1)
        return;
    c_content_catalogue *catalogue = &content_catalogues().user_catalogues[
        controller_get((e_controller_index)controller_index)->get_controller_index()];
    if (content_catalogue_has_storage_device(catalogue)) {
        const s_gui_game_setup_storage *preferences = global_preferences_get_game_setup_storage();
        editor->m_multiplayer_setup = preferences->mapeditor;
        if (editor->m_multiplayer_setup.map_variant_settings.only_local.valid && editor->m_multiplayer_setup.map_variant_settings.only_local.location == _gui_stored_item_location_saved_game_file) {
            s_file_reference *file = file_reference_create_from_path(&reference, editor->m_multiplayer_setup.map_variant_settings.only_local.file_path, false);
            long catalogue_item_index = content_catalogue_content_item_try_and_get_from_file_reference(
                &content_catalogues().user_catalogues[controller_index], file);
            editor->m_content_item_index.set(catalogue_item_index);
            if (editor->m_content_item_index.peek() != -1) {
                const c_map_variant *variant = &game_engine_globals->runtime_map_variant;
                utf8_string_to_wchar_string((const utf8 *)variant->m_metadata.description, variant_description, 128, 0);
                start_menu_game_editor_setup_map_variant_for_write(editor, &editor->m_variant_on_disk, variant->m_metadata.display_name,
                    variant_description, variant->m_map_id, variant);
                long write_catalogue_item_index = editor->m_content_item_index.peek();
                editor->m_write_variant_task = saved_game_files_write(controller_index,
                    write_catalogue_item_index, _saved_game_map_variant, &editor->m_variant_on_disk, sizeof(editor->m_variant_on_disk),
                    &editor->m_async_success, &editor->m_async_complete);
            }
        }
        if (editor->m_write_variant_task != -1) {
            editor->m_asynchronous_operation = c_start_menu_game_editor::_operation_save;
            editor->m_asynchronous_operation_controller = (e_controller_index)controller_index;
            start_menu_game_editor_load_progress_ui(editor, (e_controller_index)controller_index);
        }
    } else {
        user_interface_offer_opportunity_to_select_storage_device(controller_index, editor->get_name(), editor->get_screen_index());
    }
}

// @address 0x4c55c8 start_menu_game_editor_load_progress_ui
extern "C" void start_menu_game_editor_load_progress_ui(c_start_menu_game_editor *editor, e_controller_index controller_index)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_load_in_progress_screen_message), 0, 0);
    if (memory != 0)
    {
        c_load_in_progress_screen_message *message = new (memory) c_load_in_progress_screen_message(controller_index, editor->get_render_window(), _string_id_gui__game_variant_save_progress_title, _string_id_gui__game_variant_save_progress_message);
        if (message != 0)
        {
            message->set_parent_screen_index(editor->get_screen_index());
            ::user_interface_messaging_post(message);
            editor->m_progress_dialog_start_time_milliseconds = start_menu_game_editor_milliseconds();
        }
    }
}

// @address 0x4cfa08 gui_start_menu_hq_screenshots_options_update_progress
extern "C" void gui_start_menu_hq_screenshots_options_update_progress(c_gui_start_menu_hq_screenshots_options *editor, bool task_still_running, bool *progress_running)
{
    if (!task_still_running)
        editor->m_progress_dialog_start_time_milliseconds = -1;
    if (editor->m_progress_dialog_start_time_milliseconds != -1)
    {
        unsigned long now = start_menu_game_editor_milliseconds();
        if (now > (unsigned long)(editor->m_progress_dialog_start_time_milliseconds + 500))
        {
            editor->m_progress_dialog_start_time_milliseconds = -1;
            editor->m_progress_dialog_show_time_milliseconds = start_menu_game_editor_milliseconds();
            void *memory = user_interface_malloc_tracked(sizeof(c_load_in_progress_screen_message), 0, 0);
            c_load_in_progress_screen_message *message = memory
                ? new (memory) c_load_in_progress_screen_message((e_controller_index)editor->m_controller_index, editor->get_render_window(), _string_id_gui__screenshot_delete_progress_title, _string_id_gui__screenshot_delete_progress_message)
                : 0;
            if (message != 0)
            {
                message->set_parent_screen_index(editor->get_screen_index());
                ::user_interface_messaging_post(message);
            }
        }
    }
    if (editor->m_progress_dialog_show_time_milliseconds == -1
        || start_menu_game_editor_milliseconds() > (unsigned long)(editor->m_progress_dialog_show_time_milliseconds + 3000))
    {
        c_gui_screen_widget *message_screen = g_window_manager.get_screen_by_name(_console_window, _string_id_gui__in_progress);
        editor->m_progress_dialog_show_time_milliseconds = -1;
        if (message_screen != 0)
            message_screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
    }
    if (progress_running != 0)
        *progress_running = editor->m_progress_dialog_start_time_milliseconds != -1 || editor->m_progress_dialog_show_time_milliseconds != -1;
}

// @address 0x51750 ??_7c_start_menu_game_editor@@6B@
// @address 0x4a91a8 ??_Ec_start_menu_game_editor@@UAAPAXI@Z
// @address 0x4a91a8 ??_Gc_start_menu_game_editor@@UAAPAXI@Z
// @address 0x55a910 ?controller_event_should_go_to_parent@c_start_menu_game_editor@@MAA_NPBVc_controller_input_message@@@Z

// @address 0x4c3398 ??0c_start_menu_game_editor@@QAA@J@Z
c_start_menu_game_editor::c_start_menu_game_editor(long name) :
    c_start_menu_pane_screen_widget(name, NONE),
    m_asynchronous_operation(c_start_menu_game_editor::_operation_none),
    m_confirmation_action(NONE),
    m_confirmation_result(c_start_menu_game_editor::_result_indeterminate),
    m_asynchronous_operation_controller(k_no_controller),
    m_keyboard_task(c_virtual_keyboard_task::get_instance(
        "..\\interface\\gui_screens\\start_menu\\panes\\game_editor\\start_menu_game_editor.cpp",
        52, k_no_controller, 0, 0, 0, 256, 0)),
    m_async_success(c_synchronized_long::s_defer_initialization()),
    m_async_complete(c_synchronized_long::s_defer_initialization()),
    m_content_item_index(c_synchronized_long::s_defer_initialization())
{
    memset(m_virtual_keyboard_results_buffer, 0, sizeof(m_virtual_keyboard_results_buffer));
    m_create_new_variant_task = NONE;
    m_write_new_variant_task = NONE;
    m_write_variant_task = NONE;
    m_async_success.c_synchronized_long::c_synchronized_long(0);
    m_async_complete.c_synchronized_long::c_synchronized_long(0);
    m_content_item_index.c_synchronized_long::c_synchronized_long(NONE);
    m_progress_dialog_start_time_milliseconds = 0;
    m_automatic_button_key = _string_id_gui__a_confirm_b_cancel;
}

// @address 0x4c34b8 ?initialize@c_start_menu_game_editor@@UAAXXZ
void c_start_menu_game_editor::initialize()
{
    c_gui_screen_widget::initialize();
    add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<lobby-privacy", this, parse_xml_ui_screen_party_privacy));
}

// @address 0x4c4f28 ?submenu_invoked@c_start_menu_game_editor@@UAAXPAVc_gui_list_widget@@@Z
void c_start_menu_game_editor::submenu_invoked(c_gui_list_widget *submenu_widget)
{
    if (submenu_widget->m_name == _string_id_global__change_teams)
    {
        const short user = controller_get(get_any_responding_controller())->get_user_index();
        if (user != NONE)
        {
            const long team = network_session_interface_get_user_team_index(user);
            if (team != NONE)
                submenu_widget->set_focused_datasource_element_from_value(_string_id_global__value, team, false);
        }
    }
}

extern "C" {

// @address 0x51820 ??_7c_gui_gametype_category_datasource@@6B@

}

// @address 0x4c3540 ?initialize_datasource@c_start_menu_game_editor@@UAAXXZ
void c_start_menu_game_editor::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    c_gui_data *data = find_data(_string_id_gui__sidebar_items, 0);
    if (data)
    {
        bool in_edit_mode = false;
        data->clear_disabled_elements();
        c_controller_interface *controller = &g_controller_globals.controller[get_any_responding_controller()];
        if (!is_change_teams_allowed(get_any_responding_controller()))
            data->set_disabled_element(_string_id_global__name, _string_id_global__change_teams);
        short user_index = controller->m_user_index;
        if (user_index != -1)
        {
            long player_index = player_mapping_get_player_for_user(user_index);
            if (player_index != -1)
                in_edit_mode = game_engine_is_player_in_edit_mode(player_index, 0, 0);
        }
        if (!::network_life_cycle_squad_local_peer_is_leader())
        {
            data->set_disabled_element(_string_id_global__name, _string_id_gui__reset_map);
            data->set_disabled_element(_string_id_global__name, _string_id_gui__end_session);
            data->set_disabled_element(_string_id_global__name, _string_id_gui__change_gametype);
            data->set_disabled_element(_string_id_global__name, _string_id_gui__select_network_mode);
        }
        else
        {
            long local_player_count = user_interface_squad_get_local_player_count();
            if (user_interface_squad_get_player_count() <= local_player_count)
                data->set_disabled_element(_string_id_global__name, _string_id_gui__leave_editor);
            if (!in_edit_mode)
                data->set_disabled_element(_string_id_global__name, _string_id_gui__change_gametype);
        }
        // TU2 (12070) 0x4c3540: both edit-mode toggles are disabled unless a sandbox game is running
        // and this player may edit (the leader, or anyone when the edit mode is not "leader only").
        bool can_toggle_edit_mode = false;
        if (game_in_progress() && game_engine_is_sandbox())
        {
            can_toggle_edit_mode = true;
            if (!::network_life_cycle_squad_local_peer_is_leader())
            {
                const c_game_engine_sandbox_variant *sandbox =
                    (const c_game_engine_sandbox_variant *)current_game_variant()->get_active_variant();
                if (sandbox->m_edit_mode == c_game_engine_sandbox_variant::_sandbox_edit_mode_leader_only)
                    can_toggle_edit_mode = false;
            }
        }
        if (!can_toggle_edit_mode)
        {
            data->set_disabled_element(_string_id_global__name, _string_id_gui__enter_editor_mode);
            data->set_disabled_element(_string_id_global__name, _string_id_gui__exit_editor_mode);
        }
        else if (in_edit_mode)
            data->set_disabled_element(_string_id_global__name, _string_id_gui__enter_editor_mode);
        else
            data->set_disabled_element(_string_id_global__name, _string_id_gui__exit_editor_mode);
        const s_gui_game_setup_storage *preferences = global_preferences_get_game_setup_storage();
        m_multiplayer_setup = preferences->mapeditor;
        if (m_multiplayer_setup.map_variant_settings.only_local.location != _gui_stored_item_location_saved_game_file)
            data->set_disabled_element(_string_id_global__name, _string_id_gui__save_map);
        if (!::network_life_cycle_squad_local_peer_is_leader())
            data->set_disabled_element(_string_id_global__name, _string_id_gui_dialog__in_game_change_network_privacy);
        if (network_squad_session_get_session_class() != _network_session_class_xbox_live)
            data->set_disabled_element(_string_id_global__name, _string_id_gui_dialog__in_game_change_network_privacy);
        e_controller_index controller_index = get_any_responding_controller();
        if (controller_index != k_no_controller)
        {
            controller = &g_controller_globals.controller[controller_index];
            if (((c_controller_interface *)controller)->is_guest() || controller->is_unsigned_in_user())
            {
                data->set_disabled_element(_string_id_global__name, _string_id_gui__save_map);
                data->set_disabled_element(_string_id_global__name, _string_id_gui__save_map_as);
            }
        }
    }
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_gametype_category_datasource), 0, 0);
    c_gui_data *category = memory ? new (memory) c_gui_gametype_category_datasource() : 0;
    if (category->initialize(_string_id_gui__gametype))
    {
        m_datasource[m_datasource_count] = category;
        ++m_datasource_count;
    }
    else
    {
        category->~c_gui_data();
        user_interface_free(category);
    }
}


// @address 0x4c39d8 start_menu_game_editor_setup_map_variant_for_write
extern "C" void start_menu_game_editor_setup_map_variant_for_write(c_start_menu_game_editor *screen,
    s_blffile_map_variant *variant_on_disk, const wchar_t *map_name, const wchar_t *map_description, e_map_id map_id,
    const c_map_variant *map_variant)
{
    e_controller_index controller = ((const c_gui_widget *)screen)->get_any_responding_controller();
    saved_game_item_metadata_initialize(&variant_on_disk->get_metadata(), controller, _saved_game_map_variant, map_name, map_description,
        map_variant_get_unique_id(map_variant), 0xe1f0);
    map_variant->save_to(&variant_on_disk->variant.map_variant);
    variant_on_disk->get_metadata().map_id = map_id;
    map_variant_validate_for_all_engines(&variant_on_disk->variant.map_variant);
    map_variant_quantize(&variant_on_disk->variant.map_variant);
    map_variant_set_metadata(&variant_on_disk->variant.map_variant, &variant_on_disk->get_metadata());
    variant_on_disk->variant.map_variant.m_map_id = map_id;
}



// @address 0x4c3a70 ?update@c_start_menu_game_editor@@UAAXK@Z
void c_start_menu_game_editor::update(unsigned long current_milliseconds)
{
    c_gui_data *data = find_data(_string_id_gui__teams, 0);
    if (data) {
        const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
        e_campaign_id campaign_id;
        e_map_id map_id;
        if (network_life_cycle_session_get_map(&campaign_id, &map_id) && game_variant) {
            data->clear_disabled_elements();
            unsigned short map_mask = game_engine_get_available_teams();
            for (long element_handle = data->get_first_element_handle(); element_handle != -1; element_handle = data->get_next_element_handle(element_handle)) {
                long element_map_id;
                if (data->get_integer_value(element_handle, _string_id_global__value, &element_map_id) && ((1 << element_map_id) & map_mask) == 0) {
                    long value = -1;
                    if (data->get_string_id_value(element_handle, _string_id_global__name, &value))
                        data->set_disabled_element(_string_id_global__name, value);
                }
            }
        }
    }
    switch (m_asynchronous_operation) {
    case _operation_none: {
        c_gui_widget *widget = get_child_widget(_gui_screen, _string_id_gui__in_progress);
        if (widget && !((c_gui_screen_widget *)widget)->transitioning_out()) {
            if (start_menu_game_editor_milliseconds() - m_progress_dialog_start_time_milliseconds >= 3000)
                ((c_gui_screen_widget *)widget)->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        }
        break;
    }
    case _operation_save:
        start_menu_game_editor_update_save_operation(this);
        break;
    case _operation_save_as_new:
        start_menu_game_editor_update_save_as_new_operation(this);
        break;
    default:
        // match: 0x4c3a70: __assume(0) omits the switch bound check; removal emits cmplwi r11,3 and renumbers the find_data loop registers
        __assume(0);
    }
    c_start_menu_pane_screen_widget::update(current_milliseconds);
}






// @address 0x4c4480 ?handle_dialog_result@c_start_menu_game_editor@@UAA_NPBVc_dialog_result_message@@@Z
bool c_start_menu_game_editor::handle_dialog_result(const c_dialog_result_message *dialog_result_message)
{
    bool handled = c_start_menu_game_multiplayer::handle_leave_game_response(this, dialog_result_message);
    if (!handled) {
        switch (dialog_result_message->get_dialog_name()) {
        case _string_id_gui_dialog__in_game_end_forge_session:
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first) {
                if (::network_life_cycle_squad_local_peer_is_leader()) network_squad_session_end_game();
                close_start_menu();
            }
            handled = true;
            break;
        case _string_id_gui_dialog__in_game_forge_reset_map:
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first) {
                c_controller_interface *controller = &g_controller_globals.controller[dialog_result_message->get_controller()];
                if (controller && (short)controller->m_user_index != -1) {
                    int player_index = player_mapping_get_player_for_user((short)controller->m_user_index);
                    if (player_index != -1) {
                        s_simulation_queue_sandbox_event_data action;
                        action.properties.flags.set_unsafe(FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
                        action.properties.game_engine_flags.clear();
                        action.properties.shape = _shape_unused;
                        action.properties.spawn_time_in_seconds = 0;
                        action.properties.shared_storage = _channel_alpha;
                        action.properties.cached_object_type = _ordinary_object;
                        action.properties.boundary_negative_height = k_real_zero_storage;
                        action.properties.boundary_positive_height = k_real_zero_storage;
                        action.properties.boundary_box_length = k_real_zero_storage;
                        action.properties.boundary_width_or_radius = k_real_zero_storage;
                        action.properties.team_affiliation = _map_variant_team_designator_invalid;
                        __int64 *p = (__int64 *)&action;
                        unsigned int count = 8;
                        do { *p++ = 0; } while (--count);
                        action.type = _sandbox_event_change_gametype;
                        int editor_index = game_engine_globals->runtime_map_variant.m_game_engine_subtype;
                        action.player_absolute_index = player_index & 0xffff;
                        action.selected_gametype = editor_index;
                        simulation_queue_sandbox_event_insert(&action);
                    }
                }
                close_start_menu();
            }
            handled = true;
            break;
        case _string_id_gui_dialog__in_game_change_network_privacy: {
            int mode = user_interface_networking_get_session_advertisement();
            switch (dialog_result_message->get_dialog_result()) {
            case _gui_dialog_choice_first: mode = _network_advertise_xbox_live_public; break;
            case _gui_dialog_choice_second: mode = _network_advertise_xbox_live_friends_only; break;
            case _gui_dialog_choice_third: mode = _network_advertise_xbox_live_invite_only; break;
            }
            user_interface_networking_set_session_advertisement(mode);
            handled = true;
            break;
        }
        case _string_id_gui_dialog__confirm_saved_game_overwrite:
            switch (dialog_result_message->get_dialog_result()) {
            case _gui_dialog_choice_first:
                m_confirmation_result = _result_confirmation;
                if (m_confirmation_action == _save) {
                    start_menu_game_editor_begin_save_current_edited_variant(this, dialog_result_message->get_controller());
                    m_confirmation_action = -1;
                    m_confirmation_result = _result_indeterminate;
                }
                break;
            case _gui_dialog_choice_second:
                m_confirmation_result = _result_cancellation;
                break;
            }
            handled = true;
            break;
        }
    }
    if (!(unsigned char)handled) {
        handled = false;
        if (dialog_result_message->get_dialog_name() == _string_id_gui_dialog__need_to_select_storage_device_to_save) {
            if (dialog_result_message->get_dialog_result() == _gui_dialog_choice_first) content_catalogue_display_device_selection_guide_interface((e_controller_index)dialog_result_message->get_controller());
            handled = true;
        }
    }
    return handled;
}



extern "C" {
// @address 0x51890 ??_7c_load_legal_screen_message@@6B@
}


// @address 0x4c5800 ?apply_initial_state@c_load_legal_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
void c_load_legal_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    c_gui_screen_forge_legal *legal_screen = static_cast<c_gui_screen_forge_legal *>(screen_widget);
    legal_screen->set_invoked_from(m_invoked_from);
    legal_screen->set_save_as(m_save_as);
}

static __forceinline void start_menu_game_editor_load_variant(c_start_menu_game_editor *screen, const c_controller_input_message *message, bool save_as)
{
    void *memory = user_interface_malloc_tracked(sizeof(c_load_legal_screen_message), 0, 0);
    c_load_legal_screen_message *load = memory
        ? new (memory) c_load_legal_screen_message(message->get_controller(), screen->get_render_window(), screen, save_as)
        : 0;
    if (load)
    {
        load->set_parent_screen_index(screen->get_screen_index());
        ::user_interface_messaging_post(load);
    }
}

// match: 0x4c4790: direct TLS slot reads preserve the original pointer/index register allocation.
// @address 0x4c4790 ?handle_list_item_chosen@c_start_menu_game_editor@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_game_editor::handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    switch (list_name)
    {
    case _string_id_gui__sidebar:
    {
        long choice = -1;
        handled = datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &choice);
        if (handled)
        {
            switch (choice)
            {
            case _string_id_gui__leave_editor:
                start_menu_game_multiplayer_handle_leave_game_choice(this, message->get_controller());
                break;
            case _string_id_gui__end_session:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(),
                              _string_id_gui_dialog__in_game_end_forge_session, get_name())
                    : 0;
                if (dialog) ::user_interface_messaging_post(dialog);
                break;
            }
            case _string_id_gui__reset_map:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(),
                              _string_id_gui_dialog__in_game_forge_reset_map, get_name())
                    : 0;
                if (dialog) ::user_interface_messaging_post(dialog);
                break;
            }
            case _string_id_gui__save_map:
            {
                e_controller_index controller_index = message->get_controller();
                c_controller_interface *controller = controller_get(controller_index);
                c_content_catalogue *catalogue = &content_catalogues().user_catalogues[controller->get_controller_index()];
                if (content_catalogue_has_storage_device(catalogue))
                {
                    if (!game_engine_globals->sandbox.legal_accepted)
                        start_menu_game_editor_load_variant(this, message, false);
                    else
                        start_menu_game_editor_post_save_map(this, message);
                }
                else
                    user_interface_offer_opportunity_to_select_storage_device(controller_index, get_name(), get_screen_index());
                break;
            }
            case _string_id_gui__save_map_as:
            {
                e_controller_index controller_index = message->get_controller();
                c_controller_interface *controller = controller_get(controller_index);
                c_content_catalogue *catalogue = &content_catalogues().user_catalogues[controller->get_controller_index()];
                if (content_catalogue_has_storage_device(catalogue))
                {
                    if (!game_engine_globals->sandbox.legal_accepted)
                        start_menu_game_editor_load_variant(this, message, true);
                    else
                    {
                        start_menu_game_editor_begin_save_as_current_edited_variant(this, controller_index);
                        m_confirmation_action = -1;
                        m_confirmation_result = _result_indeterminate;
                    }
                }
                else
                    user_interface_offer_opportunity_to_select_storage_device(controller_index, get_name(), get_screen_index());
                break;
            }
            case _string_id_gui__enter_editor_mode:
            case _string_id_gui__exit_editor_mode:
            {
                // TU2 (12070) 0x4c4790: the toggle now needs a running sandbox game, and when the
                // sandbox variant's edit mode is "leader only" a non-leader may not toggle it.
                if (!game_in_progress() || !game_engine_is_sandbox())
                    break;
                c_controller_interface *controller = &g_controller_globals.controller[message->get_controller()];
                if (controller)
                {
                    short user_index = (short)controller->m_user_index;
                    if (user_index != -1)
                    {
                        long player_index = player_mapping_get_player_for_user(user_index);
                        if (player_index != -1)
                        {
                            if (!::network_life_cycle_squad_local_peer_is_leader())
                            {
                                const c_game_engine_sandbox_variant *sandbox =
                                    (const c_game_engine_sandbox_variant *)current_game_variant()->get_active_variant();
                                if (sandbox->m_edit_mode == c_game_engine_sandbox_variant::_sandbox_edit_mode_leader_only)
                                    break;
                            }
                            s_simulation_queue_sandbox_event_data action;
                            action.properties.flags.set_unsafe(FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
                            action.properties.game_engine_flags.clear();
                            action.properties.shape = _shape_unused;
                            action.properties.spawn_time_in_seconds = 0;
                            action.properties.shared_storage = _channel_alpha;
                            action.properties.cached_object_type = _ordinary_object;
                            action.properties.boundary_negative_height = k_real_zero_storage;
                            action.properties.boundary_positive_height = k_real_zero_storage;
                            action.properties.boundary_box_length = k_real_zero_storage;
                            action.properties.boundary_width_or_radius = k_real_zero_storage;
                            action.properties.team_affiliation = _map_variant_team_designator_invalid;
                            memset(&action, 0, sizeof(action));
                            action.type = _sandbox_event_switch_mode;
                            action.player_absolute_index = player_index & 0xffff;
                            simulation_queue_sandbox_event_insert(&action);
                            close_start_menu();
                        }
                    }
                }
                break;
            }
            case _string_id_gui_dialog__in_game_change_network_privacy:
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                c_load_dialog_screen_message *dialog = memory
                    ? new (memory)
                          c_load_dialog_screen_message(message->get_controller(), get_render_window(), get_name(), _string_id_gui_dialog__in_game_change_network_privacy, get_name())
                    : 0;
                if (dialog)
                {
                    dialog->m_parent_screen_index = get_screen_index();
                    ::user_interface_messaging_post(dialog);
                }
                handled = true;
                break;
            }
            default:
                handled = false;
                break;
            }
        }
        break;
    }
    case _string_id_gui__change_gametype:
    {
        long gametype;
        if (datasource->get_integer_value(list_item_widget->get_element_handle(), _string_id_global__name, &gametype))
        {
            c_controller_interface *controller = &g_controller_globals.controller[message->get_controller()];
            if (controller)
            {
                short user_index = (short)controller->m_user_index;
                if (user_index != -1)
                {
                    long player_index = player_mapping_get_player_for_user(user_index);
                    if (player_index != -1)
                    {
                        s_simulation_queue_sandbox_event_data action;
                        action.properties.flags.set_unsafe(FLAG(_map_variant_symmetric_placement) | FLAG(_map_variant_asymmetric_placement));
                        action.properties.game_engine_flags.clear();
                        action.properties.shape = _shape_unused;
                        action.properties.spawn_time_in_seconds = 0;
                        action.properties.shared_storage = _channel_alpha;
                        action.properties.cached_object_type = _ordinary_object;
                        action.properties.boundary_negative_height = k_real_zero_storage;
                        action.properties.boundary_positive_height = k_real_zero_storage;
                        action.properties.boundary_box_length = k_real_zero_storage;
                        action.properties.boundary_width_or_radius = k_real_zero_storage;
                        action.properties.team_affiliation = _map_variant_team_designator_invalid;
                        memset(&action, 0, sizeof(action));
                        action.type = _sandbox_event_change_gametype;
                        long game_engine;
                        switch (gametype)
                        {
                        case _game_engine_type_sandbox: game_engine = _game_engine_type_infection; break;
                        case _game_engine_type_ctf: game_engine = _game_engine_type_none; break;
                        case _game_engine_type_slayer: game_engine = _game_engine_type_ctf; break;
                        case _game_engine_type_assault: game_engine = _game_engine_type_vip; break;
                        case _game_engine_type_king: game_engine = _game_engine_type_oddball; break;
                        case _game_engine_type_vip: game_engine = _game_engine_type_juggernaut; break;
                        case _game_engine_type_oddball: game_engine = _game_engine_type_slayer; break;
                        case _game_engine_type_territories: game_engine = _game_engine_type_sandbox; break;
                        case _game_engine_type_infection: game_engine = _game_engine_type_territories; break;
                        case _game_engine_type_juggernaut: game_engine = _game_engine_type_king; break;
                        case _game_engine_type_none: game_engine = _game_engine_type_infection; break;
                        // match: 0x4c4790: unreachable hint omits dead branch check
                        default: __assume(0);
                        }
                        action.selected_gametype = game_engine;
                        action.player_absolute_index = player_index & 0xffff;
                        if (game_engine != game_engine_globals->runtime_map_variant.m_game_engine_subtype)
                            simulation_queue_sandbox_event_insert(&action);
                        close_start_menu();
                    }
                }
            }
        }
        handled = true;
        break;
    }
    case _string_id_global__change_teams:
    {
        long value = -1;
        if (datasource->get_integer_value(list_item_widget->get_element_handle(), _string_id_global__value, &value))
        {
            if ((value >= 0 && value < k_maximum_teams) || value == -1)
            {
                long controller = this->get_any_responding_controller();
                start_menu_game_multiplayer_change_team(controller, value);
                close_start_menu();
            }
        }
        break;
    }
    }
    if (!handled)
        handled = c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}

extern "C" {

}

// @address 0x4c5270 start_menu_game_editor_begin_save_as_current_edited_variant
extern "C" void start_menu_game_editor_begin_save_as_current_edited_variant(c_start_menu_game_editor *screen, e_controller_index controller_index)
{
    wchar_t name[256];
    struct { wchar_t title[1024]; wchar_t description[1024]; } text;
    s_gui_single_game_setup_storage request;
    s_start_menu_game_editor_saved_context context;
    s_level_datum level;
    e_map_id map_id;

    if (screen->m_asynchronous_operation != c_start_menu_game_editor::_operation_none)
        return;
    c_virtual_keyboard_task **task_slot = &screen->m_keyboard_task;
    if (*task_slot == 0)
        return;
    short type = (*task_slot)->get_task_state();
    unsigned char busy = type == _overlapped_task_state_starting || type == _overlapped_task_state_pending || type == _overlapped_task_state_completing;
    if (busy)
        return;
    const c_map_variant *variant = start_menu_game_editor_game_variant();
    const s_gui_game_setup_storage *preferences = global_preferences_get_game_setup_storage();
    const s_gui_game_setup_storage::s_mapeditor_settings *source = &preferences->mapeditor;
    if (!source->valid)
    {
        memset(&request, 0, sizeof(request));
        e_map_id default_map = variant->m_map_id;
        request.game_mode = _gui_game_setup_mode_mapeditor;
        request.mapeditor().map_variant_settings.map_variant.create_default(default_map);
        s_gui_game_setup_storage::s_only_local *only_local = &request.mapeditor().map_variant_settings.only_local;
        memset(only_local, 0, sizeof(*only_local));
        only_local->valid = true;
        only_local->location = _gui_stored_item_location_none;
        request.mapeditor().valid = true;
        global_preferences_update_last_game_setup(&request);
    }
    text.title[0] = 0;
    text.description[0] = 0;
    map_id = variant->m_map_id;
    const wchar_t *level_name = variant->m_metadata.display_name;
    memcpy(&screen->m_multiplayer_setup, source, sizeof(screen->m_multiplayer_setup));
    if ((*level_name == 0 || map_id == _map_id_none)
        && network_life_cycle_session_get_map(&context.campaign_id, &map_id)
        && levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &level))
        level_name = level.name;
    context.name = level_name;
    context.zero8 = 0;
    context.zero12 = 0;
    context.handle = -1;
    short user_index = g_controller_globals.controller[controller_index].m_user_index;
    context.index = user_index;
#ifdef HALO3_64BIT
    // context mirrors s_saved_game_file_text_parser_input's 32-bit layout (index, first, second, third, difficulty); with
    // 8-byte string pointers its handle and campaign_id would form campaign_map_name. Build the real one.
    s_saved_game_file_text_parser_input parse_context = {};
    parse_context.user_index = context.index;
    parse_context.map_variant_name = context.name;
    parse_context.difficulty = context.handle;
    saved_game_files_register_text_parsers(&parse_context);
#else
    saved_game_files_register_text_parsers((const s_saved_game_file_text_parser_input *)&context);
#endif
    bool found = user_interface_global_string_get_and_parse_xml(user_index, 0x73617665, _string_id_saved_game__default_map_variant_save_name_format, name, 256);
    if (found)
        saved_game_files_uniquify_name(controller_index, _saved_game_map_variant, name, 256);
    saved_game_files_unregister_text_parsers();
    if (!found)
    {
        const wchar_t *src = level_name;
        for (long i = 0; i <= 255; i++, src++)
        {
            if (!(name[i] = *src))
                break;
        }
        name[255] = 0;
    }
    screen->get_string_by_string_id(_string_id_gui__save_game_settings_name, (c_static_wchar_string<1024> *)text.title);
    screen->get_string_by_string_id(_string_id_gui__save_game_settings_description, (c_static_wchar_string<1024> *)text.description);
    (*task_slot)->m_controller_index = controller_index;
    (*task_slot)->set_default_text(name);
    (*task_slot)->set_title_text(text.title);
    (*task_slot)->set_description_text(text.description);
    (*task_slot)->m_maximum_input_characters = 16;
    (*task_slot)->m_character_flags = (FLAG(_virtual_keyboard_default_bit) | FLAG(_virtual_keyboard_highlight_initial_text_bit));
    if (overlapped_task_start_internal((c_overlapped_task *)*task_slot,
            "..\\interface\\gui_screens\\start_menu\\panes\\game_editor\\start_menu_game_editor.cpp" /* __FILE__ */, 0x4d1))
    {
        screen->m_asynchronous_operation = c_start_menu_game_editor::_operation_save_as_new;
        screen->m_asynchronous_operation_controller = controller_index;
        return;
    }
    c_virtual_keyboard_task *task = *task_slot;
    task->reset();
}

extern "C" {


}

// @address 0x4c3cd0 start_menu_game_editor_update_save_operation
extern "C" void start_menu_game_editor_update_save_operation(c_start_menu_game_editor *screen)
{
    bool complete = false;
    if (screen->m_write_variant_task != -1)
    {
        if (screen->m_async_complete.peek() == 1)
        {
            complete = true;
            if (screen->m_async_success.peek() == 1)
            {
                s_gui_single_game_setup_storage request;
                const s_gui_game_setup_storage *preferences = global_preferences_get_game_setup_storage();
                request.game_mode = _gui_game_setup_mode_mapeditor;
                memcpy(request.mapeditor_storage, &preferences->mapeditor, sizeof(request.mapeditor_storage));
                start_menu_game_editor_game_variant()->save_to(&request.mapeditor().map_variant_settings.map_variant);
                map_variant_validate_for_all_engines(&request.mapeditor().map_variant_settings.map_variant);
                map_variant_quantize(&request.mapeditor().map_variant_settings.map_variant);
                request.mapeditor().dirtied_in_game = true;
                global_preferences_update_last_game_setup(&request);
            }
            else
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_game_edit_failed, 0, 0, k_any_controller, false, true);
            }
            screen->m_write_variant_task = -1;
        }
    }
    else
    {
        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
        complete = true;
    }
    if (complete)
    {
        if (screen->m_content_item_index.peek() != -1)
        {
            c_content_catalogue *catalogue = start_menu_game_editor_catalogue(screen->m_asynchronous_operation_controller);
            content_catalogue_content_item_unmount(catalogue, screen->m_content_item_index.peek(), false);
            __lwsync();
            _InterlockedExchange(&screen->m_content_item_index.value, -1);
        }
        screen->m_asynchronous_operation = c_start_menu_game_editor::_operation_none;
        screen->m_confirmation_action = -1;
        screen->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
    }
}

struct utf8;

extern "C" {
}


// @address 0x4c3e88 start_menu_game_editor_update_save_as_new_operation
extern "C" void start_menu_game_editor_update_save_as_new_operation(c_start_menu_game_editor *screen)
{
    bool complete = false;
    wchar_t name[256];
    wchar_t description[128];
    if (screen->m_keyboard_task != 0 && screen->m_keyboard_task->m_controller_index >= 0 && screen->m_keyboard_task->m_controller_index < k_number_of_controllers)
    {
        if (!screen->m_keyboard_task->busy())
        {
            complete = true;
            if (screen->m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded)
            {
                c_content_catalogue *catalogue = start_menu_game_editor_catalogue(
                    ((const c_gui_widget *)screen)->get_any_responding_controller());
                ((c_static_wchar_string<256> *)name)->set(screen->m_keyboard_task->m_result_text_buffer);
                content_catalogue_trim_whitespace((unsigned short *)name);
                if (content_catalogue_has_storage_device(catalogue))
                {
                    e_controller_index controller = ((const c_gui_widget *)screen)->get_any_responding_controller();
                    if (content_catalogue_verify_name_or_show_error(catalogue, controller, name, _game_content_map_variant))
                    {
                    ustrnzcpy(screen->m_virtual_keyboard_results_buffer, name, 256);
                    screen->m_create_new_variant_task = saved_game_files_create(screen->m_asynchronous_operation_controller,
                        screen->m_virtual_keyboard_results_buffer, _saved_game_map_variant, &screen->m_async_success, &screen->m_async_complete, &screen->m_content_item_index);
                    if (screen->m_create_new_variant_task != -1)
                    {
                        game_engine_set_map_info_name(start_menu_game_editor_game_variant(), screen->m_virtual_keyboard_results_buffer);
                        start_menu_game_editor_load_progress_ui(screen, screen->m_asynchronous_operation_controller);
                        complete = false;
                    }
                    else
                        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
                    }
                }
            }
            screen->m_keyboard_task->reset();
            screen->m_keyboard_task->m_controller_index = k_no_controller;
        }
    }
    else if (screen->m_confirmation_action == c_start_menu_game_editor::_save_as_new)
    {
        switch (screen->m_confirmation_result)
        {
        case c_start_menu_game_editor::_result_confirmation:
            screen->m_create_new_variant_task = saved_game_files_create(screen->m_asynchronous_operation_controller, screen->m_virtual_keyboard_results_buffer,
                _saved_game_map_variant, &screen->m_async_success, &screen->m_async_complete, &screen->m_content_item_index);
            if (screen->m_create_new_variant_task != -1)
                start_menu_game_editor_load_progress_ui(screen, screen->m_asynchronous_operation_controller);
            else
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
                complete = true;
            }
            screen->m_confirmation_action = -1;
            screen->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
            break;
        case c_start_menu_game_editor::_result_cancellation:
            screen->m_confirmation_action = -1;
            screen->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
            complete = true;
            break;
        }
    }
    else if (screen->m_create_new_variant_task != -1)
    {
        if (screen->m_async_complete.peek() == 1)
        {
            if (screen->m_async_success.peek() == 1)
            {
                if (screen->m_content_item_index.peek() != -1)
                {
                    const wchar_t *name = screen->m_keyboard_task->m_result_text_buffer;
                    const c_map_variant *variant = start_menu_game_editor_game_variant();
                    utf8_string_to_wchar_string((const utf8 *)variant->m_metadata.description, description, 128, 0);
                    s_blffile_map_variant *file = &screen->m_variant_on_disk;
                    start_menu_game_editor_setup_map_variant_for_write(screen, file, name, description, variant->m_map_id, variant);
                    screen->m_write_new_variant_task = saved_game_files_write(screen->m_asynchronous_operation_controller,
                        screen->m_content_item_index.peek(), _saved_game_map_variant, file, sizeof(*file), &screen->m_async_success,
                        &screen->m_async_complete);
                    if (screen->m_write_new_variant_task == -1)
                    {
                        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
                        complete = true;
                    }
                }
                else
                {
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
                    complete = true;
                }
            }
            else
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
            screen->m_create_new_variant_task = -1;
        }
    }
    else if (screen->m_write_new_variant_task != -1)
    {
        if (screen->m_async_complete.peek() == 1)
        {
            complete = true;
            if (screen->m_async_success.peek() == 1)
            {
                if (screen->m_content_item_index.peek() != -1)
                {
                    c_content_catalogue *catalogue = start_menu_game_editor_catalogue(screen->m_asynchronous_operation_controller);
                    if (screen->m_content_item_index.peek() != -1)
                    {
                        s_gui_single_game_setup_storage request;
                        const s_gui_game_setup_storage *preferences = global_preferences_get_game_setup_storage();
                        request.game_mode = _gui_game_setup_mode_mapeditor;
                        memcpy(request.mapeditor_storage, &preferences->mapeditor, sizeof(request.mapeditor_storage));
                        s_gui_game_setup_storage::s_only_local *only_local = &request.mapeditor().map_variant_settings.only_local;
                        content_catalogue_content_item_get_game_file_path(catalogue, screen->m_content_item_index.peek(), only_local->file_path, 256);
                        only_local->valid = true;
                        only_local->location = _gui_stored_item_location_saved_game_file;
                        request.mapeditor().dirtied_in_game = true;
                        start_menu_game_editor_game_variant()->save_to(&request.mapeditor().map_variant_settings.map_variant);
                        map_variant_validate_for_all_engines(&request.mapeditor().map_variant_settings.map_variant);
                        map_variant_quantize(&request.mapeditor().map_variant_settings.map_variant);
                        global_preferences_update_last_game_setup(&request);
                    }
                }
            }
            else
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
            screen->m_write_new_variant_task = -1;
        }
    }
    else
    {
        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__save_map_variant_failed, 0, 0, k_any_controller, false, true);
        complete = true;
    }
    if (complete)
    {
        if (screen->m_content_item_index.peek() != -1)
        {
            c_content_catalogue *catalogue = start_menu_game_editor_catalogue(screen->m_asynchronous_operation_controller);
            content_catalogue_content_item_unmount(catalogue, screen->m_content_item_index.peek(), false);
            __lwsync();
            _InterlockedExchange(&screen->m_content_item_index.value, -1);
        }
        screen->m_asynchronous_operation = c_start_menu_game_editor::_operation_none;
        screen->m_confirmation_action = -1;
        screen->m_confirmation_result = c_start_menu_game_editor::_result_indeterminate;
    }
}
