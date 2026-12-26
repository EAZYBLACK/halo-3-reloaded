// interfacelibxbox/start_menu_pane_screen_widget.obj: from the records 0x4b1ed8 0x4e8828 0x4e89b8 0x4e8a28 0x4e8a98 0x4e8c08 0x4e8e40 0x4e8ed8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "interface/gui_widget_tree.h"
#include "interface/gui_widget_navigation.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_data.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/c_deletable.h"
#include "interface/screen_transition_types.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_group_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_screens/start_menu/gui_screen_start_menu.h"
#include "interface/user_interface_error_manager.h"
#include "interface/gui_widget_hierarchy.h"
#include <new>
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "tag_files/string_ids.h"
#if !defined(_XBOX) || defined(__clang__)
#include "port_start_menu_settings.h"
#include "port_blam_menu.h"
#endif

class c_message;
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x49d848 ?get_render_window@c_gui_screen_widget@@QAA?AW4e_window_index@@XZ
// @address 0x502ac0 ?handle_controller_input_message@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x4a2918 gui_widget_get_parent_list
// @address 0x4a0e28 ?get_element_handle@c_gui_widget@@UAAJXZ
// @address 0x4a0b88 ?get_enabled@c_gui_widget@@UBA_NXZ

// @address 0x502420 ??0c_start_menu_custom_message@@QAA@W4e_message_type@0@W4e_controller_index@@W4e_window_index@@J@Z

// @address 0x49d400 ?handle_controller_input_message@c_gui_screen_widget@@UAA_NPBVc_controller_input_message@@@Z
// @address 0x4a2828 ?get_parent_screen@c_gui_widget@@QAAPAVc_gui_screen_widget@@XZ
// @address 0x4a2278 ?start_animation_at_time@c_gui_widget@@QAAXW4e_animation_state@@K_N@Z
// @address 0x4aba70 ?post_error_with_custom_message@c_gui_error_manager@@QAAXJPB_W0W4e_controller_index@@_N2@Z
// @address 0x4af988 ?load_pane@c_start_menu_screen_widget@@QAAXJ_NW4e_screen_transition_type@@JJMM@Z

// The debug builds do not supply a name for this forwarding entry point.
// @address 0x4c9d20 start_menu_pane_screen_widget_handle_controller_input
extern "C" void start_menu_pane_screen_widget_handle_controller_input(c_start_menu_pane_screen_widget *screen,
                          const c_controller_input_message *message)
{
    screen->c_start_menu_pane_screen_widget::handle_controller_input_message(message);
}

// @address 0x5024a8 ?update@c_start_menu_pane_screen_widget@@UAAXK@Z
void c_start_menu_pane_screen_widget::update(unsigned long current_milliseconds)
{
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__sidebar);
    if (list && list->within_focus_chain()) {
        c_gui_data *source = list->get_data();
        long value = -1;
        if (source && source->get_string_id_value(list->get_focused_element_handle(), _string_id_gui__display_group, &value))
            gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_default, value);
    }
    if (m_automatic_button_key != -1) {
        c_gui_group_widget *button_key_group = m_current_display_group_widgets[_display_group_type_button_key];
        bool selected = false;
        for (c_gui_widget *column = gui_widget_get_first_child_widget_by_type(this, _gui_group); column && !selected;
            column = gui_widget_get_next_widget_of_type(column, _gui_group))
        {
            for (c_gui_widget *item = gui_widget_get_first_child_widget_by_type(column, _gui_list); item;
                item = gui_widget_get_next_widget_of_type(item, _gui_list)) {
                if (static_cast<c_gui_list_widget *>(item)->m_submenu_item) {
                    selected = true;
                    break;
                }
            }
        }
        long shown;
        if (selected)
            shown = m_automatic_button_key;
        else
            shown = get_initial_button_key_name();
        if (button_key_group && button_key_group->get_name() != shown)
            gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_button_key, shown);
    }
    c_gui_screen_widget::update(current_milliseconds);
}

// @address 0x502638 ?close_current_subpane@c_start_menu_pane_screen_widget@@QAAXXZ
void c_start_menu_pane_screen_widget::close_current_subpane()
{
    void *storage = user_interface_malloc_tracked(sizeof(c_start_menu_custom_message), 0, 0);
    if (storage) {
        e_controller_index controller = get_any_responding_controller();
        c_start_menu_custom_message *message = new (storage) c_start_menu_custom_message(
            c_start_menu_custom_message::_message_type_close_current_pane, controller, get_render_window(), -1);
        if (message)
            ::user_interface_messaging_post((c_message const *)(c_deletable *)message);
    }
}

// @address 0x5026a8 ?close_start_menu@c_start_menu_pane_screen_widget@@QAAXXZ
void c_start_menu_pane_screen_widget::close_start_menu()
{
    void *storage = user_interface_malloc_tracked(sizeof(c_start_menu_custom_message), 0, 0);
    if (storage) {
        e_controller_index controller = get_any_responding_controller();
        c_start_menu_custom_message *message = new (storage) c_start_menu_custom_message(
            c_start_menu_custom_message::_message_type_close_start_menu, controller, get_render_window(), -1);
        if (message)
            ::user_interface_messaging_post((c_message const *)(c_deletable *)message);
    }
}

// @address 0x502718 ?controller_event_should_go_to_parent@c_start_menu_pane_screen_widget@@MAA_NPBVc_controller_input_message@@@Z
bool c_start_menu_pane_screen_widget::controller_event_should_go_to_parent(const c_controller_input_message *message)
{
    bool result = false;
    if (message->m_event_type == _event_type_button_press && message->m_component == _controller_component_button_start) {
        result = true;
    } else {
        c_start_menu_screen_widget *parent = (c_start_menu_screen_widget *)get_parent_screen();
        c_gui_widget *focused = get_focused_widget();
        if (parent && focused && focused->m_type == _gui_list_item && gui_widget_get_parent_list(focused)) {
            c_gui_widget *list = (c_gui_widget *)gui_widget_get_parent_list(focused);
            if (list->m_name == _string_id_gui__sidebar || (unsigned long)(list->m_name - _string_id_gui__foreground_emblem) <= 1) {
                bool handle = false;
                long event = message->m_event_type;
                long component = message->m_component;
                if (parent->m_requested_pane != -1) {
                    c_gui_widget *child = parent->get_child_widget(_gui_screen, parent->m_requested_pane);
#if defined(_XBOX) && !defined(__clang__)
                    // match: 0x502718: the slot-50 call leaves r4 as it is; passing message adds
                    // `mr r4,r30` before the bctrl and a sixth saved register (__savegprlr_27).
                    if (child && ((bool (**)(c_gui_widget *))*(void **)child)[50](child))
#else
                    if (child && ((c_start_menu_pane_screen_widget *)child)->controller_event_should_go_to_parent(message))
#endif
                        handle = parent->m_breadcrumbs.count() == 1 && (event == _event_type_tab_left || event == _event_type_tab_right);
                }
                result = handle;
                // match: 0x502718: && true forces clrlwi normalization of this |= step (bare form feeds cntlzw/rlwinm into or without it).
                result |= component == _controller_component_button_start && true;
                // match: 0x502718: && true forces clrlwi normalization of this |= step (bare form feeds cntlzw/rlwinm into or without it).
                result |= component == _controller_component_button_b && true;
            }
        }
    }
    return result;
}
// @address 0x502888 ?handle_list_item_chosen@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_pane_screen_widget::handle_list_item_chosen(const c_controller_input_message *message, long list_name,
    c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__sidebar) {
        long unused = -1;
        long element = list_item_widget->get_element_handle();
        if (datasource->get_string_id_value(element, _string_id_global__name, &unused)) {
            long name = -1;
            if (datasource->get_string_id_value(element, _string_id_gui__target, &name) && name != -1 && name != 0) {
                c_start_menu_screen_widget *screen = (c_start_menu_screen_widget *)get_parent_screen();
                if (screen) {
                    screen->load_pane(name, false, _screen_transition_type_custom0, -1, -1, m_appearance_camera_zoom, m_appearance_camera_yaw);
                    list_item_widget->start_animation_at_time(_custom_animation0, (unsigned long)-1, true);
                }
                handled = true;
            } else if (datasource->get_string_id_value(element, _string_id_gui__spinner, &name) && name != -1 && name != 0 && list_item_widget->get_enabled()) {
                (gui_widget_get_parent_list(list_item_widget))->invoke_submenu(name, -1, false);
                handled = true;
            } else if (datasource->get_string_id_value(element, _string_id_gui__alert, &name) && name != -1 && name != 0 && list_item_widget->get_enabled()) {
                g_gui_error_manager.post_error_with_custom_message(name, 0, 0, message->get_controller(), false, true);
                handled = true;
            }
        }
    }
    if (!handled)
        handled = false;
    return handled;
}

// @address 0x502ac0 ?handle_controller_input_message@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@@Z
bool c_start_menu_pane_screen_widget::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (c_start_menu_pane_screen_widget::controller_event_should_go_to_parent(message) && get_parent_screen() && get_parent_screen() != this)
        handled = get_parent_screen()->handle_controller_input_message(message);
    if (!handled)
        return c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

// @address 0x502b58 gui_screen_widget_is_start_menu_pane_screen
extern "C" unsigned char gui_screen_widget_is_start_menu_pane_screen(const c_gui_widget *widget)
{
    bool result = false;
    if (widget) {
#if !defined(_XBOX) || defined(__clang__)
        if (port_settings_is_pane(widget->get_name()) || port_blam_is_pane(widget->get_name()))
            return true;
#endif
        switch (widget->get_name()) {
        case _string_id_gui__start_menu_hq:
        case _string_id_gui__start_menu_hq_service_record:
        case _string_id_gui__start_menu_hq_service_record_file_share:
        case _string_id_gui__start_menu_hq_service_record_file_share_bungie:
        case _string_id_gui__start_menu_hq_screenshots:
        case _string_id_gui__start_menu_hq_transfers:
        case _string_id_gui__start_menu_settings:
        case _string_id_gui__start_menu_settings_controls:
        case _string_id_gui__start_menu_settings_controls_button:
        case _string_id_gui__start_menu_settings_controls_thumbstick:
        case _string_id_gui__start_menu_settings_appearance:
        case _string_id_gui__start_menu_settings_appearance_model:
        case _string_id_gui__start_menu_settings_appearance_emblem:
        case _string_id_gui__start_menu_settings_appearance_colors:
        case _string_id_gui__start_menu_settings_voice:
        case _string_id_gui__start_menu_settings_camera:
        case _string_id_gui__start_menu_settings_film_autosave:
        case _string_id_gui__start_menu_settings_display:
            result = true;
            break;
        }
    }
    return result;
}
