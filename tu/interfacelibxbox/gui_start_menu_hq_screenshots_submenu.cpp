// interfacelibxbox/gui_start_menu_hq_screenshots_submenu.obj: from the records 0x4b7458 0x4b7498 0x4b74d8 0x4b7560 0x4b7dd0 0x4b7ee8 0x4b7f80 0x4b7fd8 0x4b80d8
// @flags /TP /O2 /Oc
#include "shell/shell.h"
#include "saved_games/content_catalogue.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"
#include "interface/gui_widget.h"
#include <ppcintrinsics.h>
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "cseries/async_xoverlapped.h"
#include "saved_games/autosave_queue.h"
#include "interface/gui_custom_bitmap_storage.h"


#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "interface/gui_screens/start_menu/panes/hq_screenshots/gui_start_menu_hq_screenshots_submenu.h"
#include "networking/online/online_globals_types.h"
#include "interface/user_interface_clock.h"
#include "cseries/async_xoverlapped_types.h"
#include "interface/virtual_keyboard_task.h"
#include <new>

#include "interface/c_gui_list_item_widget.h"


#include "saved_games/autosave_queue_types.h"

struct c_start_menu_game_editor;
struct c_content_catalogue;
#include "saved_games/content_catalogue_types.h"
#include "tag_files/string_ids.h"
extern "C" {
// @address 0x524c8 k_gui_start_menu_hq_screenshots_submenu_source_file
// @rdata 0x820524c8..0x8205252c
const char k_gui_start_menu_hq_screenshots_submenu_source_file[] =
    "..\\interface\\gui_screens\\start_menu\\panes\\"
    "hq_screenshots\\gui_start_menu_hq_screenshots_submenu.cpp";
}
// @rdata-end

static __forceinline c_gui_saved_screenshot_selected_item *gui_start_menu_hq_screenshots_submenu_item_list_get(c_screenshots_handler *list, long index)
{
    c_gui_saved_screenshot_selected_item *result = 0;
    if (index >= 0 && index < list->m_saved_screenshot_count)
        result = &list->m_saved_screenshots[index];
    return result;
}





// @address 0x4cf270 ?initialize@c_gui_start_menu_hq_screenshots_options@@UAAXXZ
void c_gui_start_menu_hq_screenshots_options::initialize()
{
    c_gui_screen_widget::initialize();
    m_screenshots_handler = screenshots_handler_acquire(get_any_responding_controller());
}

// @address 0x4cf2b0 ?dispose@c_gui_start_menu_hq_screenshots_options@@UAAXXZ
void c_gui_start_menu_hq_screenshots_options::dispose()
{
    c_gui_screen_widget::dispose();
    if (m_screenshots_handler)
        screenshots_handler_release();
}

// @address 0x4d7bc8 ?create_bitmap_widget@c_gui_screenshot_screen@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_screenshot_screen::create_bitmap_widget(
    const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__screenshots_preview)
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_custom_bitmap_widget), 0, 0);
        if (memory != 0)
        {
            return new (memory) c_gui_custom_bitmap_widget();
        }
    }
    else
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_bitmap_widget), 0, 0);
        if (memory != 0)
        {
            return new (memory) c_gui_bitmap_widget();
        }
    }
    return 0;
}

// @address 0x4cf2f0 ?update@c_gui_start_menu_hq_screenshots_options@@UAAXK@Z
void c_gui_start_menu_hq_screenshots_options::update(unsigned long current_milliseconds)
{
    wchar_t case4_title_text[1024];
    wchar_t case7_title_text[1024];
    wchar_t case4_description_text[1024];
    wchar_t case7_description_text[1024];
    c_gui_screen_widget::update(current_milliseconds);
    screenshots_handler_update(m_screenshots_handler);
    switch (m_state) {
    case _hq_screenshots_options_state_start_confirm_delete: {
        void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
        if (!memory)
            break;
        long screen_name = m_name;
        c_load_dialog_screen_message *message = new (memory) c_load_dialog_screen_message(
            (e_controller_index)m_controller_index, get_render_window(),
            screen_name, _string_id_gui_dialog__confirm_saved_game_delete, screen_name);
        if (!message)
            break;
        message->set_parent_screen_index(m_screen_index);
        user_interface_messaging_post((const c_message *)message);
        m_state = _hq_screenshots_options_state_none;
        break;
    }
    case _hq_screenshots_options_state_start_delete: {
        bool result = screenshots_handler_begin_screenshot_delete(m_screenshots_handler, m_screenshot_index);
        if (!result)
            break;
        unsigned long current_time = g_user_interface_globals.m_current_milliseconds.peek();
        m_progress_dialog_start_time_milliseconds = current_time;
        m_state = _hq_screenshots_options_state_doing_delete;
        break;
    }
    case _hq_screenshots_options_state_open_title: {
        if (m_keyboard_task->busy())
            break;
        if (online_guide_is_active())
            break;
        case4_title_text[0] = 0;
        case4_description_text[0] = 0;
        if (!get_string_by_string_id(
                _string_id_gui__screenshot_title_keyboard_name, (c_static_wchar_string<1024> *)case4_title_text))
            break;
        if (!get_string_by_string_id(
                _string_id_gui__screenshot_title_keyboard_description,
                (c_static_wchar_string<1024> *)case4_description_text))
            break;
        gui_start_menu_hq_screenshots_options_get_default_name(this);
        m_keyboard_task->m_controller_index = (e_controller_index)m_controller_index;
        m_keyboard_task->set_default_text(m_screenshot_name);
        m_keyboard_task->set_title_text(case4_title_text);
        m_keyboard_task->set_description_text(case4_description_text);
        m_keyboard_task->m_maximum_input_characters = 16;
        m_keyboard_task->m_character_flags = FLAG(_virtual_keyboard_highlight_initial_text_bit);
        if (!overlapped_task_start_internal((c_overlapped_task *)m_keyboard_task, k_gui_start_menu_hq_screenshots_submenu_source_file, 165))
            break;
        m_state = _hq_screenshots_options_state_getting_title;
        break;
    }
    case _hq_screenshots_options_state_getting_title: {
        if (m_keyboard_task->m_controller_index < 0 || m_keyboard_task->m_controller_index >= k_number_of_controllers || m_keyboard_task->busy())
            break;
        if (m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded) {
            c_content_catalogue *catalogue
                = (c_content_catalogue *)&content_catalogues().user_catalogues[get_any_responding_controller()];
            c_static_wchar_string<256> name_text(m_keyboard_task->m_result_text_buffer);
            content_catalogue_trim_whitespace((unsigned short *)name_text.m_string);
            if (content_catalogue_has_storage_device(catalogue) &&
                content_catalogue_verify_name_or_show_error(
                    catalogue, (e_controller_index)m_keyboard_task->m_controller_index, name_text.m_string, _game_content_saved_screen_shot))
            {
                ustrnzcpy(m_screenshot_name, name_text.m_string, 16);
                m_state = _hq_screenshots_options_state_start_write_title;
            } else
                m_state = _hq_screenshots_options_state_none;
        } else
            m_state = _hq_screenshots_options_state_none;
        m_keyboard_task->reset();
        m_keyboard_task->m_controller_index = k_no_controller;
        return;
    }
    case _hq_screenshots_options_state_start_write_title: {
        if (!screenshots_handler_begin_screenshot_change_title_description(m_screenshots_handler, m_screenshot_index, m_screenshot_name, 0))
            break;
        void *memory = user_interface_malloc_tracked(sizeof(c_load_in_progress_screen_message), 0, 0);
        if (memory) {
            c_load_in_progress_screen_message *message = new (memory) c_load_in_progress_screen_message(
                (e_controller_index)m_controller_index, get_render_window(),
                _string_id_gui__updating_metadata_title, _string_id_gui__updating_metadata_message);
            if (message) {
                message->set_parent_screen_index(m_screen_index);
                user_interface_messaging_post((const c_message *)message);
            }
        }
        unsigned long current_time = g_user_interface_globals.m_current_milliseconds.peek();
        m_progress_dialog_start_time_milliseconds = current_time;
        m_state = _hq_screenshots_options_state_writing_changes;
        break;
    }
    case _hq_screenshots_options_state_open_description: {
        if (m_keyboard_task->busy())
            break;
        if (online_guide_is_active())
            break;
        case7_title_text[0] = 0;
        case7_description_text[0] = 0;
        if (!get_string_by_string_id(
                _string_id_gui__screenshot_description_keyboard_name, (c_static_wchar_string<1024> *)case7_title_text))
            break;
        if (!get_string_by_string_id(
                _string_id_gui__screenshot_description_keyboard_description,
                (c_static_wchar_string<1024> *)case7_description_text))
            break;
        gui_start_menu_hq_screenshots_options_get_default_description(this);
        m_keyboard_task->m_controller_index = (e_controller_index)m_controller_index;
        m_keyboard_task->set_default_text(m_screenshot_description);
        m_keyboard_task->set_title_text(case7_title_text);
        m_keyboard_task->set_description_text(case7_description_text);
        m_keyboard_task->m_maximum_input_characters = 128;
        m_keyboard_task->m_character_flags = FLAG(_virtual_keyboard_highlight_initial_text_bit);
        if (!overlapped_task_start_internal((c_overlapped_task *)m_keyboard_task, k_gui_start_menu_hq_screenshots_submenu_source_file, 251))
            break;
        m_state = _hq_screenshots_options_state_getting_description;
        break;
    }
    case _hq_screenshots_options_state_getting_description: {
        if (m_keyboard_task->m_controller_index < 0 || m_keyboard_task->m_controller_index >= k_number_of_controllers || m_keyboard_task->busy())
            break;
        if (m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded) {
            ustrnzcpy_inline(m_screenshot_description, m_keyboard_task->m_result_text_buffer, 128);
            m_state = _hq_screenshots_options_state_start_write_description;
        } else
            m_state = _hq_screenshots_options_state_none;
        m_keyboard_task->reset();
        m_keyboard_task->m_controller_index = k_no_controller;
        return;
    }
    case _hq_screenshots_options_state_start_write_description: {
        if (!screenshots_handler_begin_screenshot_change_title_description(m_screenshots_handler, m_screenshot_index, 0, m_screenshot_description))
            break;
        void *memory = user_interface_malloc_tracked(sizeof(c_load_in_progress_screen_message), 0, 0);
        if (memory) {
            c_load_in_progress_screen_message *message = new (memory) c_load_in_progress_screen_message(
                (e_controller_index)m_controller_index, get_render_window(),
                _string_id_gui__updating_metadata_title, _string_id_gui__updating_metadata_message);
            if (message) {
                message->set_parent_screen_index(m_screen_index);
                user_interface_messaging_post((const c_message *)message);
            }
        }
        unsigned long current_time = g_user_interface_globals.m_current_milliseconds.peek();
        m_state = _hq_screenshots_options_state_writing_changes;
        m_progress_dialog_start_time_milliseconds = current_time;
        break;
    }
    case _hq_screenshots_options_state_doing_delete: {
        bool message_active = false;
        gui_start_menu_hq_screenshots_options_update_progress(this, m_screenshots_handler->m_screenshots_handler_task != _screenshots_handler_task_none, &message_active);
        if (message_active)
            break;
        transition_out_with_transition_type(false, _screen_transition_type_normal);
        m_state = _hq_screenshots_options_state_none;
        break;
    }
    case _hq_screenshots_options_state_writing_changes: {
        bool message_active = false;
        gui_start_menu_hq_screenshots_options_update_progress(this, m_screenshots_handler->m_screenshots_handler_task != _screenshots_handler_task_none, &message_active);
        if (message_active)
            break;
        transition_out_with_transition_type(false, _screen_transition_type_normal);
        m_state = _hq_screenshots_options_state_none;
        break;
    }
    default:
        break;
    }
}

// @address 0x4cfb60 ?handle_list_item_chosen@c_gui_start_menu_hq_screenshots_options@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_start_menu_hq_screenshots_options::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__screenshots_option) {
        long item_name;
        const bool &has_item_name = datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &item_name);
        if (has_item_name) {
            switch (item_name) {
            case _string_id_gui__cancel:
                transition_out_with_transition_type(false, _screen_transition_type_normal);
                handled = false;
                break;
            case _string_id_gui__delete: {
                int controller = message->get_controller();
                handled = true;
                m_controller_index = controller;
                m_state = _hq_screenshots_options_state_start_confirm_delete;
                break;
            }
            case _string_id_gui__edit_title: {
                int controller = message->get_controller();
                handled = true;
                m_state = _hq_screenshots_options_state_open_title;
                m_controller_index = controller;
                break;
            }
            case _string_id_gui__edit_description: {
                int controller = message->get_controller();
                handled = true;
                m_state = _hq_screenshots_options_state_open_description;
                m_controller_index = controller;
                break;
            }
            }
        }
    }
    bool result = false;
    if ((unsigned int)(handled & 0xff) != 0) {
        result = handled;
    }
    return result;
}

// @address 0x4cfc78 ?handle_controller_input_message@c_gui_start_menu_hq_screenshots_options@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_start_menu_hq_screenshots_options::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (m_state == _hq_screenshots_options_state_none) {
        if (message->get_event_type() == _event_type_button_press && message->get_component() == _controller_component_button_b) {
            transition_out_with_transition_type(true, _screen_transition_type_normal);
            handled = true;
        }
        if (!handled)
            handled = c_gui_screen_widget::handle_controller_input_message(message);
    }
    return handled;
}

// @address 0x4cfd10 ?handle_dialog_result@c_gui_start_menu_hq_screenshots_options@@UAA_NPBVc_dialog_result_message@@@Z
bool c_gui_start_menu_hq_screenshots_options::handle_dialog_result(const c_dialog_result_message *message)
{
    bool handled = false;
    if (message->get_dialog_name() == _string_id_gui_dialog__confirm_saved_game_delete) {
        handled = true;
        switch (message->get_dialog_result()) {
        case _gui_dialog_choice_first:
            m_state = _hq_screenshots_options_state_start_delete;
            break;
        case _gui_dialog_choice_second:
            m_state = _hq_screenshots_options_state_none;
            break;
        }
    }
    if (!handled)
        return c_gui_screen_widget::process_message(message);
    return handled;
}

// @address 0x4cfd68 gui_start_menu_hq_screenshots_options_get_default_name
void gui_start_menu_hq_screenshots_options_get_default_name(c_gui_start_menu_hq_screenshots_options *screen)
{
    c_gui_saved_screenshot_selected_item *item = gui_start_menu_hq_screenshots_submenu_item_list_get(screen->m_screenshots_handler, screen->m_screenshot_index);
    if (item) {
        wchar_t *name = screen->m_screenshot_name;
        ustrnzcpy_inline(name, item->get_title(), 16);
    }
    else
        screen->m_screenshot_name[0] = 0;
}

// @address 0x4cfe68 gui_start_menu_hq_screenshots_options_get_default_description
void gui_start_menu_hq_screenshots_options_get_default_description(c_gui_start_menu_hq_screenshots_options *screen)
{
    c_gui_saved_screenshot_selected_item *item = gui_start_menu_hq_screenshots_submenu_item_list_get(screen->m_screenshots_handler, screen->m_screenshot_index);
    if (item) {
        wchar_t *name = screen->m_screenshot_description;
        ustrnzcpy_inline(name, item->get_description(), 128);
    }
    else
        screen->m_screenshot_description[0] = 0;
}
