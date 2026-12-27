// interfacelibxbox/start_menu_settings_appearance_emblem.obj: from the records 0x4bc108 0x4bc1d0 0x4bc288 0x4bc328 0x4bc440 0x4bc5b0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "game/player_types.h"
#include "interface/gui_widget_types.h"
#include "interface/user_interface_messages.h"
#include <stddef.h>
#include "interface/user_interface_utilities.h"
#include "interface/gui_screens/start_menu/panes/settings_appearance_emblem/start_menu_settings_appearance_emblem.h"
#include "interface/c_gui_widget.h"
#include "interface/gui_widget_tree_queries.h"
#include "interface/gui_list_widget_queries.h"
#include "interface/gui_screen_widget_legacy.h"
#include "interface/c_player_profile.h"
#include "interface/controller_types.h"
#include "tag_files/string_ids.h"
enum e_emblem_list_name { _emblem_foreground = 0x10594, _emblem_background = 0x10595 };

enum e_emblem_navigation_component { _emblem_previous_color = 14, _emblem_next_color = 15 };

class c_font_cache_base;
#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"

// @address 0x49b570 ?tint_widget_to_change_color@@YAXPAVc_gui_widget@@J_N@Z
// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x4a1760 ?update_render_state@c_gui_widget@@UAAXK@Z
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x494630 ?set_emblem_info@c_player_profile_interface@@QAAXPBUs_emblem_info@@_N@Z
// @address 0x49c830 ?post_initialize@c_gui_screen_widget@@UAAXXZ
// @address 0x502888 ?handle_list_item_chosen@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
// @address 0x5024a8 ?update@c_start_menu_pane_screen_widget@@UAAXK@Z
#include "interface/gui_screen_widget_text.h"
#include "interface/controller_inline.h"
#include "cseries/cseries.h"
// @address 0x119cb88 g_controller_globals
namespace {

static __forceinline c_player_profile_interface *get_player_profile_interface(c_controller_interface *screen) {
    return screen->get_player_profile_interface();
}
static __forceinline bool get_async_io_busy(const c_player_profile_interface *profile) {
    return (profile->m_flags & FLAG(c_player_profile_interface::_settings_io_busy_bit)) != 0;
}
static __forceinline s_emblem_info get_emblem_info(const c_player_profile_interface *profile) {
    return profile->m_appearance.emblem_info;
}
static __forceinline bool emblem_foreground_is_alternate(const s_emblem_info *info) {
    bool result = (info->emblem_info_flags & FLAG(_emblem_info_flag_alternate_foreground_channel_off)) != 0;
    return result;
}
static __forceinline void emblem_foreground_set_alternate(s_emblem_info *info, bool alternate) {
    if (alternate) info->emblem_info_flags |= FLAG(_emblem_info_flag_alternate_foreground_channel_off);
    else info->emblem_info_flags &= ~FLAG(_emblem_info_flag_alternate_foreground_channel_off);
}
}
// @address 0x4d3ec0 ?post_initialize@c_start_menu_settings_appearance_emblem@@UAAXXZ
void c_start_menu_settings_appearance_emblem::post_initialize() {
    c_gui_screen_widget::post_initialize();
    e_controller_index controller_index = get_any_responding_controller();
    c_controller_interface *controller = controller_get(controller_index);
    c_player_profile_interface *profile = get_player_profile_interface(controller);
    s_emblem_info emblem = profile->m_appearance.emblem_info;
    c_gui_widget *foreground_list = get_child_widget(_gui_list, _emblem_foreground);
    c_gui_widget *background_list = get_child_widget(_gui_list, _emblem_background);
    if (foreground_list != 0 && background_list != 0) {
        ((c_gui_list_widget *)foreground_list)->set_focused_datasource_element_from_value(_string_id_gui__image_index, emblem.foreground_emblem_index, true);
        ((c_gui_list_widget *)background_list)->set_focused_datasource_element_from_value(_string_id_gui__image_index, emblem.background_emblem_index, true);
    }
}
// @address 0x4d3f88 ?update@c_start_menu_settings_appearance_emblem@@UAAXK@Z
void c_start_menu_settings_appearance_emblem::update(unsigned long current_milliseconds) {
    if (!m_suppress_focus && m_current_focused_widget) {
        c_gui_widget *list = gui_widget_get_parent_list(m_current_focused_widget);
        if (list) {
            c_gui_data *data = ((c_gui_list_widget *)list)->get_data();
            if (data) {
                long value = -1;
                if (data->get_string_id_value(0, _string_id_gui__display_group, &value)) gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_default, value);
            }
        }
    }
    c_start_menu_pane_screen_widget::update(current_milliseconds);
}
// @address 0x4d4638 ?update_render_state@c_start_menu_settings_appearance_emblem@@UAAXK@Z
void c_start_menu_settings_appearance_emblem::update_render_state(unsigned long current_milliseconds) {
    e_controller_index controller_index = get_any_responding_controller();
    c_controller_interface *controller = controller_get(controller_index);
    // match: 0x4d4638: retain the existing field-first indexed load; profile-pointer access shrinks this body by 4 bytes (check 3).
    long color = *(int *)((char *)g_controller_globals.controller + offsetof(c_controller_interface, m_player_profile) +
        offsetof(c_player_profile_interface, m_appearance.primary_change_color) + controller_index * sizeof(c_controller_interface));
    c_gui_widget::update_render_state(current_milliseconds);
    c_gui_widget *child = get_child_widget(_gui_bitmap, _string_id_gui__base_color);
    while (child != 0) {
        if (child->m_name == _string_id_gui__base_color) tint_widget_to_change_color(child, color, false);
        child = gui_widget_get_next_widget_of_type(child, _gui_bitmap);
    }
}
// @address 0x4d4040 ?handle_list_item_chosen@c_start_menu_settings_appearance_emblem@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_settings_appearance_emblem::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    bool foreground = false;
    switch (list_name) {
    case _emblem_foreground:
        foreground = true;
    case _emblem_background: {
        c_controller_interface *controller = controller_get(message->get_controller());
        c_player_profile_interface *profile = get_player_profile_interface(controller);
        s_emblem_info info = get_emblem_info(profile);
        long element = list_item_widget->get_element_handle();
        long image = -1;
        if (datasource->get_integer_value(element, _string_id_gui__image_index, &image)) {
            bool valid = image >= 0;
            if (valid) {
                if (foreground) info.foreground_emblem_index = (unsigned char)image;
                else info.background_emblem_index = (unsigned char)image;
                profile->set_emblem_info(&info, true);
            }
        }
        handled = true;
    } break;
    }
    if (!handled) handled = c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}
// @address 0x4d4158 ?handle_controller_input_message@c_start_menu_settings_appearance_emblem@@UAA_NPBVc_controller_input_message@@@Z
bool c_start_menu_settings_appearance_emblem::handle_controller_input_message(const c_controller_input_message *message) {
    bool handled = false;
    switch (message->get_event_type()) {
    case _event_type_tab_left:
    case _event_type_tab_right: {
        c_gui_widget *focused = get_focused_widget();
        if (focused) {
            c_gui_widget *list = gui_widget_get_parent_list(focused);
            if (list) {
                c_gui_widget *next_list = 0;
                if (message->get_event_type() == _event_type_tab_left)
                    next_list = gui_widget_get_previous_widget_of_type(list, _gui_list);
                else if (message->get_event_type() == _event_type_tab_right)
                    next_list = gui_widget_get_next_widget_of_type(list, _gui_list);
                if (next_list) {
                    long element = ((c_gui_list_widget *)next_list)->get_focused_element_handle();
                    if (element != -1) {
                        c_gui_widget *item = gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(next_list, element);
                        if (item) {
                            gui_screen_widget_transfer_focus_without_animations(this, item, true, true);
                            handled = true;
                        }
                    }
                }
            }
        }
    } break;
    case _event_type_button_press:
        switch (message->get_component()) {
        case _controller_component_button_x:
            player_emblem_toggle_alternate_emblem_foreground(message->get_controller());
            handled = true;
            break;
        case _controller_component_button_b:
            close_current_subpane();
            handled = true;
            break;
        case _emblem_previous_color:
            handled = true;
            break;
        case _emblem_next_color:
            handled = true;
            break;
        }
        break;
    }
    if (!handled)
        handled = c_start_menu_pane_screen_widget::handle_controller_input_message(message);
    return handled;
}
// @address 0x4d42c8 ?player_emblem_toggle_alternate_emblem_foreground@@YAXW4e_controller_index@@@Z
void player_emblem_toggle_alternate_emblem_foreground(e_controller_index controller_index) {
    c_controller_interface *controller = controller_get(controller_index);
    c_player_profile_interface *profile = get_player_profile_interface(controller);
    if (!get_async_io_busy(profile)) {
        s_emblem_info info = get_emblem_info(profile);
        bool alternate = emblem_foreground_is_alternate(&info);
        emblem_foreground_set_alternate(&info, !alternate);
        profile->set_emblem_info(&info, true);
    }
}
