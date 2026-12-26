// interfacelibxbox/start_menu_settings.obj: from the records 0x4ae8c0 0x4ae980 0x4b5a88 0x4b5a98 0x4b5b80 0x4b5c60 0x4b5d48 0x4b5e30 0x4b5f18 0x4b5f38 0x4b5f90 0x4b5fd0 0x4b6018 0x4b60c0 0x4b61a8 0x4b6380 0x4b6558 0x4b6640 0x4b6688 0x4b6708 0x4b6908 0x4b6a58 0x4b6c60 0x4b6d80 0x4b7040 0x4b7140 0x4b7280 0x4b7348 0x4b9028 0x4b9030 0x4b9150 0x4ba1d8 0x4ba2b0 0x4ba588
#include "interface/c_player_marketplace.h"
// @compiler xdk6130
// @flags /TP /O2
#include "interface/c_player_profile.h"
#include "interface/gui_custom_bitmap_storage_externs.h"
#include "shell/shell.h"
#include <stddef.h>
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
// @address 0x49a5e8 ??0c_load_dialog_screen_message@@QAA@W4e_controller_index@@W4e_window_index@@JJJ@Z

#include <stdlib.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "cseries/async_xoverlapped.h"
#include "rasterizer/rasterizer_main.h"
#include "interface/gui_custom_bitmap_storage.h"
#include "interface/gui_screens/start_menu/panes/settings/start_menu_settings.h"
#include "interface/gui_screens/start_menu/panes/settings_appearance/start_menu_settings_appearance.h"
#include "interface/game_tag_parser.h"
#include "interface/user_interface_error_manager.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/ui_allocation_marker_types.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "interface/c_gui_widget.h"
#include "interface/user_interface_allocation.h"
#include "interface/custom_map_image_types.h"
#include "interface/gui_screen_widget_text.h"
#include "interface/gui_screens/start_menu/gui_screen_start_menu.h"
#include "saved_games/autosave_queue_functions.h"
#include "saved_games/autosave_queue_types.h"

#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "cseries/async_xoverlapped_types.h"
#include "interface/virtual_keyboard_task.h"
#include "interface/user_interface_sound_effect_types.h"
#include "interface/gui_data.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "tag_files/string_ids.h"

#include "interface/controller_types.h"
#include "interface/user_interface_utilities.h"
#include "interface/controller_inline.h"
#include "text/unicode_inline.h"

#include "interface/c_gui_screen_widget.h"
#include "interface/gui_screen_widget_legacy.h"


typedef bool (*t_magic_string_callback)(void *context, wchar_t *output, long capacity);

// @address 0x52458 ??_7c_player_screenshots_datasource@@6B@
// @address 0x5040a8 ??_Gc_player_screenshots_datasource@@UAAPAXI@Z
// @address 0x5040a8 ??_Ec_player_screenshots_datasource@@UAAPAXI@Z

// @address 0x52444 ??_7c_load_hq_screenshots_options_screen_message@@6B@

#include "interface/gui_screens/start_menu/panes/hq_screenshots/gui_start_menu_hq_screenshots_submenu.h"

#include "interface/c_gui_list_item_widget.h"

#include "interface/gui_list_widget_queries.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"

#include <new>

struct s_saved_screenshot_lookup
{
    s_saved_screenshot_lookup() : slot(0), handle(-1) {}
    s_saved_screenshot_lookup(const s_saved_screenshot_lookup &other)
        : slot(other.slot), handle(other.handle) {}
    ~s_saved_screenshot_lookup() {}
    c_gui_saved_screenshot_selected_item *slot;
    long handle;
};
#include "interface/c_gui_list_item_widget.h"

#include "interface/gui_data.h"

static c_gui_error_manager *const g_error_manager = &g_gui_error_manager;

#include "interface/gui_screens/start_menu/panes/hq_screenshots/load_screenshots_viewer_screen_message.h"
#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"

#include "interface/virtual_keyboard_task.h"

// @address 0x4c6698 ?parse_xml_look_sensitivity@@YA_NPAXPA_WJ@Z
bool parse_xml_look_sensitivity(void *widget, wchar_t *buffer, long buffer_length)
{
    unsigned int controller_index = ((c_gui_widget *)widget)->get_any_responding_controller();
    bool success = false;
    if (controller_index <= _controller3 && ((c_controller_interface *)&g_controller_globals.controller[controller_index])->in_use())
    {
        g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
        c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
        if (marketplace->m_subscription_info_valid && !marketplace->m_purchase_attempted_this_session && marketplace->m_subscription_next_offer_id != 0)
        {
            c_static_wchar_string<256> name(marketplace->m_subscription_message[c_player_marketplace::_message_type_headquarters_button].get_string());
            name.copy_to(buffer, buffer_length);
            success = true;
        }
    }
    return success;
}

// @address 0x4c6758 ?parse_xml_look_centering@@YA_NPAXPA_WJ@Z
bool parse_xml_look_centering(void *widget, wchar_t *buffer, long buffer_length)
{
    unsigned int controller_index = ((c_gui_widget *)widget)->get_any_responding_controller();
    bool success = false;
    if (controller_index <= _controller3 && ((c_controller_interface *)&g_controller_globals.controller[controller_index])->in_use())
    {
        g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
        c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
        if (marketplace->m_subscription_info_valid && !marketplace->m_purchase_attempted_this_session && marketplace->m_subscription_next_offer_id != 0)
        {
            c_static_wchar_string<256> name(marketplace->m_subscription_message[c_player_marketplace::_message_type_headquarters_message].get_string());
            name.copy_to(buffer, buffer_length);
            success = true;
        }
    }
    return success;
}

// @address 0x4cd8a0 ?apply_initial_state@c_load_hq_screenshots_options_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
void c_load_hq_screenshots_options_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    static_cast<c_gui_start_menu_hq_screenshots_options *>(screen_widget)->m_screenshot_index = m_screenshot_index;
}

// @address 0x4cd8b0 parse_screenshot_title
extern "C" bool parse_screenshot_title(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length)
{
    c_static_wchar_string<1024> text;
    bool success = false;
    text.m_string[0] = 0;
    if (widget)
    {
        c_gui_list_widget *list = (c_gui_list_widget *)widget->get_child_widget(_gui_list, _string_id_gui__screenshots_list);
        if (list)
        {
            c_gui_list_item_widget *item =
                (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, (list)->get_focused_element_handle());
            c_gui_data *data = ((c_gui_data *)(list)->get_data());
            if (data && item)
            {
                if (data->get_text_value(item->get_element_handle(), _string_id_global__title, &text))
                {
                    unsigned int length = buffer_length;
                    if (buffer_length > 1024)
                        length = 1024;
                    ustrnzcpy(buffer, text.m_string, length);
                    success = true;
                }
            }
        }
    }
    return success;
}

// @address 0x4cd998 parse_screenshot_details
extern "C" bool parse_screenshot_details(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length)
{
    c_static_wchar_string<1024> text;
    bool success = false;
    text.m_string[0] = 0;
    c_gui_list_widget *list = (c_gui_list_widget *)widget->get_child_widget(_gui_list, _string_id_gui__screenshots_list);
    if (list)
    {
        c_gui_list_item_widget *item =
            (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, (list)->get_focused_element_handle());
        c_gui_data *data = ((c_gui_data *)(list)->get_data());
        if (data && item)
        {
            if (data->get_text_value(item->get_element_handle(), _string_id_global__description, &text))
            {
                unsigned int length = buffer_length;
                if (buffer_length > 1024)
                    length = 1024;
                ustrnzcpy(buffer, text.m_string, length);
                success = true;
            }
        }
    }
    return success;
}

// @address 0x4cda78 parse_screenshot_author
extern "C" bool parse_screenshot_author(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length)
{
    c_static_wchar_string<1024> text;
    bool success = false;
    text.m_string[0] = 0;
    c_gui_list_widget *list = (c_gui_list_widget *)widget->get_child_widget(_gui_list, _string_id_gui__screenshots_list);
    if (list)
    {
        c_gui_list_item_widget *item =
            (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, (list)->get_focused_element_handle());
        c_gui_data *data = ((c_gui_data *)(list)->get_data());
        if (data && item)
        {
            if (data->get_text_value(item->get_element_handle(), _string_id_gui__author, &text))
            {
                unsigned int length = buffer_length;
                if (buffer_length > 1024)
                    length = 1024;
                ustrnzcpy(buffer, text.m_string, length);
                success = true;
            }
        }
    }
    return success;
}

// @address 0x4cdb60 parse_screenshot_date
extern "C" bool parse_screenshot_date(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length)
{
    c_static_wchar_string<1024> text;
    bool success = false;
    text.m_string[0] = 0;
    c_gui_list_widget *list = (c_gui_list_widget *)widget->get_child_widget(_gui_list, _string_id_gui__screenshots_list);
    if (list)
    {
        c_gui_list_item_widget *item =
            (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, (list)->get_focused_element_handle());
        c_gui_data *data = ((c_gui_data *)(list)->get_data());
        if (data && item)
        {
            if (data->get_text_value(item->get_element_handle(), _string_id_gui__date, &text))
            {
                unsigned int length = buffer_length;
                if (buffer_length > 1024)
                    length = 1024;
                ustrnzcpy(buffer, text.m_string, length);
                success = true;
            }
        }
    }
    return success;
}

// @address 0x4cdc48 parse_screenshot_size
extern "C" bool parse_screenshot_size(c_gui_widget *widget, wchar_t *buffer, unsigned int buffer_length)
{
    c_static_wchar_string<1024> text;
    bool success = false;
    text.m_string[0] = 0;
    c_gui_list_widget *list = (c_gui_list_widget *)widget->get_child_widget(_gui_list, _string_id_gui__screenshots_list);
    if (list)
    {
        c_gui_list_item_widget *item =
            (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, (list)->get_focused_element_handle());
        c_gui_data *data = ((c_gui_data *)(list)->get_data());
        if (data && item)
        {
            if (data->get_text_value(item->get_element_handle(), _string_id_gui__size, &text))
            {
                unsigned int length = buffer_length;
                if (buffer_length > 1024)
                    length = 1024;
                ustrnzcpy(buffer, text.m_string, length);
                success = true;
            }
        }
    }
    return success;
}

// Bounds-checked row lookup; every datasource accessor re-checks the count
// through it after its own range check.
static __forceinline c_gui_saved_screenshot_selected_item *start_menu_settings_queue_entry(c_screenshots_handler *queue, long index)
{
    c_gui_saved_screenshot_selected_item *result = 0;
    if (index < queue->m_saved_screenshot_count)
        result = &queue->m_saved_screenshots[index];
    return result;
}

// @address 0x4cdd30 ?get_current_item_count_internal@c_player_screenshots_datasource@@MAAJXZ
long c_player_screenshots_datasource::get_current_item_count_internal()
{
    long result = 0;
    if (m_screenshots_handler)
        result = m_screenshots_handler->m_saved_screenshot_count;
    return result;
}

// @address 0x4cdd50 ?initialize@c_player_screenshots_datasource@@UAA_NJ@Z
bool c_player_screenshots_datasource::initialize(long name)
{
    bool result = true;
    m_name = name;
    m_screenshots_handler = screenshots_handler_acquire(m_controller_index);
    if (!m_screenshots_handler)
        result = false;
    return result;
}

// @address 0x4cdda8 ?dispose@c_player_screenshots_datasource@@UAAXXZ
void c_player_screenshots_datasource::dispose()
{
    if (m_screenshots_handler)
    {
        screenshots_handler_release();
        m_screenshots_handler = 0;
    }
}

// @address 0x4cdde8 ?get_gui_selected_item@c_player_screenshots_datasource@@UBAPBVc_gui_selected_item@@J@Z
const c_gui_selected_item *c_player_screenshots_datasource::get_gui_selected_item(long element_handle) const
{
    const c_gui_saved_screenshot_selected_item *result = 0;
    c_screenshots_handler *list = m_screenshots_handler;
    if (list && element_handle >= 0 && element_handle < list->m_saved_screenshot_count)
        result = start_menu_settings_queue_entry(m_screenshots_handler, element_handle);
    return result;
}

// @address 0x4cde30 ?get_column_names@c_player_screenshots_datasource@@UAAXQAJPAJ@Z
void c_player_screenshots_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[*column_count] = _string_id_global__name;
    (*column_count)++;
    column_names[*column_count] = _string_id_global__description;
    (*column_count)++;
    column_names[*column_count] = _string_id_gui__image_index;
    (*column_count)++;
    column_names[*column_count] = _string_id_gui__author;
    (*column_count)++;
    column_names[*column_count] = _string_id_gui__date;
    (*column_count)++;
    column_names[*column_count] = _string_id_gui__size;
    (*column_count)++;
}

// @address 0x4cded8 ?get_integer_value@c_player_screenshots_datasource@@UAA_NJJPAJ@Z
bool c_player_screenshots_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = NONE;
    c_screenshots_handler *list = m_screenshots_handler;
    if (list && element_handle >= 0 && element_handle < list->m_saved_screenshot_count)
    {
        c_gui_saved_screenshot_selected_item *entry = start_menu_settings_queue_entry(m_screenshots_handler, element_handle);
        switch (value_name)
        {
        case _string_id_gui__corrupt_file:
            *value = (unsigned char)entry->get_corrupt() != 0;
            result = true;
            break;
        case _string_id_gui__image_index:
            *value = element_handle + 1;
            result = true;
            break;
        }
    }
    return result;
}

// @address 0x4cdfc0 ?get_text_value@c_player_screenshots_datasource@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_player_screenshots_datasource::get_text_value(
    long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool result = false;
    c_screenshots_handler *list = m_screenshots_handler;
    if (list && element_handle >= 0 && element_handle < list->m_saved_screenshot_count)
    {
        switch (value_name)
        {
        case _string_id_global__title:
            buffer->set(start_menu_settings_queue_entry(m_screenshots_handler, element_handle)->get_title());
            return true;
        case _string_id_global__description:
            buffer->set(start_menu_settings_queue_entry(m_screenshots_handler, element_handle)->get_description());
            return true;
        case _string_id_gui__author:
            buffer->set_char(start_menu_settings_queue_entry(m_screenshots_handler, element_handle)->m_author);
            return true;
        case _string_id_gui__date:
            result = user_interface_get_date_string(start_menu_settings_queue_entry(m_screenshots_handler, element_handle)->m_date, buffer);
            break;
        case _string_id_gui__size:
            return user_interface_get_bytes_size_string((long)start_menu_settings_queue_entry(m_screenshots_handler, element_handle)->m_size_in_bytes, buffer);
        }
    }
    return result;
}

// @address 0x4ce198 ?initialize@c_gui_start_menu_hq_screenshots@@UAAXXZ
void c_gui_start_menu_hq_screenshots::initialize()
{
    gui_screen_widget_initialize(this);
    m_screenshots_handler = screenshots_handler_acquire(get_any_responding_controller());
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<screenshot-title", this, (t_magic_string_callback)parse_screenshot_title));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<screenshot-description", this, (t_magic_string_callback)parse_screenshot_details));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<screenshot-author", this, (t_magic_string_callback)parse_screenshot_author));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<screenshot-date", this, (t_magic_string_callback)parse_screenshot_date));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(L"<screenshot-size", this, (t_magic_string_callback)parse_screenshot_size));
}

// @address 0x4ce370 ?initialize_datasource@c_gui_start_menu_hq_screenshots@@UAAXXZ
void c_gui_start_menu_hq_screenshots::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    // match: 0x4ce370: pointer __restrict qualifier prevents alias reload
    c_player_screenshots_datasource *__restrict datasource = (c_player_screenshots_datasource *)user_interface_malloc_tracked(
        sizeof(c_player_screenshots_datasource), 0, 0);
    if (datasource)
    {
        int player_index = get_any_responding_controller();
        datasource = new (datasource) c_player_screenshots_datasource(player_index);
        if (datasource->initialize(_string_id_gui__screenshots_list))
        {
            m_datasource[m_datasource_count] = datasource;
            m_datasource_count++;
        }
        else
        {
            datasource->~c_player_screenshots_datasource();
            user_interface_free(datasource);
        }
    }
}

// @address 0x4cea78 gui_start_menu_hq_screenshots_update_screenshots_list
extern "C" void gui_start_menu_hq_screenshots_update_screenshots_list(c_gui_start_menu_hq_screenshots *screen)
{
    if (screen->m_screenshots_handler)
    {
        c_gui_list_widget *list = (c_gui_list_widget *)screen->get_child_widget(_gui_list, _string_id_gui__screenshots_list);
        c_gui_data *data = list ? ((c_gui_data *)(list)->get_data()) : 0;
        screenshots_handler_update(screen->m_screenshots_handler);
        gui_start_menu_hq_screenshots_update_screenshot_preview_images(screen);
        if (list && data)
        {
            for (c_gui_widget *item = gui_widget_get_first_child_widget_by_type((c_gui_widget *)list, _gui_list_item); item;
                item = gui_widget_get_next_list_item_widget(item, true))
            {
                long value;
                if (data->get_integer_value(
                        ((c_gui_list_item_widget *)item)->get_element_handle(), _string_id_gui__corrupt_file,
                        &value))
                {
                    bool visible = value != 0;
                    c_gui_widget *bitmap = item->get_child_widget(_gui_bitmap, _string_id_gui__corrupt_file);
                    if (bitmap)
                        bitmap->set_visible(visible);
                }
            }
        }
    }
}

// @address 0x4ce458 ?dispose@c_gui_start_menu_hq_screenshots@@UAAXXZ
void c_gui_start_menu_hq_screenshots::dispose()
{
    c_gui_screen_widget::dispose();
    if (m_screenshots_handler)
    {
        screenshots_handler_release();
        m_screenshots_handler = 0;
    }
}

// @address 0x4ce4a0 ?create_bitmap_widget@c_gui_start_menu_hq_screenshots@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_start_menu_hq_screenshots::create_bitmap_widget(
    const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier != _string_id_global__image && definition->widget_identifier != _string_id_gui__screenshots_preview)
        return c_gui_widget::create_bitmap_widget(definition);
    void *memory = user_interface_malloc_tracked(sizeof(c_gui_custom_bitmap_widget), 0, 0);
    if (memory != 0)
        return new (memory) c_gui_custom_bitmap_widget();
    return 0;
}

static __forceinline c_gui_saved_screenshot_selected_item *start_menu_settings_slot_get(c_screenshots_handler *array, int index)
{
    if (index >= 0 && index < array->m_saved_screenshot_count)
        return &array->m_saved_screenshots[index];
    return 0;
}

static __forceinline c_gui_saved_screenshot_selected_item *start_menu_settings_find_slot(c_screenshots_handler *array, long index)
{
    c_gui_saved_screenshot_selected_item *result = 0;
    if (index >= 0 && index < array->m_saved_screenshot_count)
        result = &array->m_saved_screenshots[index];
    return result;
}

static __forceinline s_saved_screenshot_lookup start_menu_settings_lookup_slot(c_screenshots_handler *array, long index)
{
    s_saved_screenshot_lookup result;
    if (index >= 0 && index < array->m_saved_screenshot_count)
        result.slot = &array->m_saved_screenshots[index];
    result.handle = result.slot ? result.slot->m_list_item_index : -1;
    return result;
}

// @address 0x4ce520 ?handle_list_item_chosen@c_gui_start_menu_hq_screenshots@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_start_menu_hq_screenshots::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    c_gui_widget *list_widget;
    c_screenshots_handler *queue;
    int state;
    int element;
    c_gui_saved_screenshot_selected_item *slot;
    bool handled = false;
    if (list_name == _string_id_gui__screenshots_list)
    {
        list_widget = get_child_widget(_gui_list, _string_id_gui__screenshots_list);
        if (list_widget != 0 && ((c_gui_data *)((c_gui_list_widget *)list_widget)->get_data()) != 0)
        {
            queue = m_screenshots_handler;
            if (queue != 0)
            {
                state = queue->m_screenshots_handler_task;
                if (state == _screenshots_handler_task_none || state == _screenshots_handler_task_enumerate || state == _screenshots_handler_task_load)
                {
                    if (gui_list_widget_try_and_get_child_list_item_widget_by_element_handle((c_gui_list_widget *)list_widget,
                            ((c_gui_list_widget *)list_widget)->get_focused_element_handle()) != 0)
                    {
                        element = list_item_widget->get_element_handle();
                        queue = m_screenshots_handler;
                        slot = 0;
                        if (element >= 0 && element < queue->m_saved_screenshot_count)
                            slot = &queue->m_saved_screenshots[element];
                        if (!slot->get_corrupt() && (slot->m_list_item_index != -1 || state != _screenshots_handler_task_none))
                        {
                            if (slot->m_list_item_index == -1)
                            {
                                ::user_interface_play_sound(_ui_global_sound_effect_failure, m_definition.sound_override_reference_index);
                            }
                            else
                            {
#ifdef HALO3_64BIT
                                void *memory = ::user_interface_malloc_tracked(sizeof(c_load_screenshots_viewer_screen_message), (char const *)(0), 0);
#else
                                void *memory = ::user_interface_malloc_tracked(64, (char const *)(0), 0);
#endif
                                if (memory != 0)
                                {
                                    long screen_value = m_name;
                                    e_controller_index controller = message->get_controller();
                                    e_window_index window = get_render_window();
                                    c_load_screenshots_viewer_screen_message *load = new (memory)
                                        c_load_screenshots_viewer_screen_message(controller, window, screen_value, element);
                                    load->set_parent_screen_index(m_screen_index);
                                    ::user_interface_messaging_post(load);
                                }
                            }
                        }
                        else
                        {
                            c_gui_error_manager *error_manager = &g_gui_error_manager;
                            error_manager->post_error_with_custom_message(_string_id_gui_alert__content_item_corrupt, 0, 0, message->get_controller(), false, true);
                        }
                        handled = true;
                    }
                }
            }
        }
    }
    if (!handled)
        return c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}

template<class T> class c_robust_pointer;

// @address 0x4ceb98 gui_start_menu_hq_screenshots_update_screenshot_preview_images
extern "C" void gui_start_menu_hq_screenshots_update_screenshot_preview_images(c_gui_start_menu_hq_screenshots *screen)
{
    if (!gui_widget_get_first_child_widget_by_type(screen, _gui_screen) && screen->m_screenshots_handler)
    {
        c_gui_list_widget *list = static_cast<c_gui_list_widget *>(
            screen->get_child_widget(_gui_list, _string_id_gui__screenshots_list));
        if (list)
        {
            long scroll_position = list->m_scroll_position;
            bool forwards = screen->m_previous_scroll_position <= scroll_position;
            screen->m_previous_scroll_position = scroll_position;
            c_gui_widget *item;
            if (forwards)
                item = gui_widget_get_first_child_widget_by_type(list, _gui_list_item);
            else
            {
                c_gui_widget *child = list->get_children();
                c_gui_widget *last = 0;
                while (child)
                {
                    if (child->get_type() == _gui_list_item)
                        last = child;
                    child = child->get_next();
                }
                item = last;
            }
            while (item)
            {
                c_gui_list_item_widget *list_item = static_cast<c_gui_list_item_widget *>(item);
                long index = list_item->get_element_handle();
                s_saved_screenshot_lookup lookup = start_menu_settings_lookup_slot(screen->m_screenshots_handler, index);
                c_gui_saved_screenshot_selected_item *slot = lookup.slot;
                long previous_handle = lookup.handle;
                c_gui_widget *previous;
                if (previous_handle != -1)
                {
                    long element_handle = list->get_element_handle_from_list_item_index(previous_handle);
                    if (element_handle != -1)
                        previous = gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, element_handle);
                    else
                        previous = 0;
                }
                else
                    previous = 0;
                if (item != previous)
                {
                    if (slot && !slot->get_corrupt())
                    {
                        if (previous)
                            gui_start_menu_hq_screenshots_transfer_preview_image(screen, previous, list_item);
                        else
                        {
                            long selected_index = screen->m_screenshots_handler->m_loaded_screenshot_valid ? screen->m_screenshots_handler->m_loaded_screenshot_index : -1;
                            if (selected_index == index)
                            {
                                if (!gui_start_menu_hq_screenshots_build_preview_image(screen, list_item))
                                    slot->set_corrupt(true);
                            }
                            else
                            {
                                gui_start_menu_hq_screenshots_clear_preview_image(screen, list_item);
                                screenshots_handler_begin_screenshot_load(
                                    screen->m_screenshots_handler, static_cast<e_controller_index>(index));
                            }
                        }
                    }
                    else
                        gui_start_menu_hq_screenshots_clear_preview_image(screen, list_item);
                }
                item = forwards ? gui_widget_get_next_list_item_widget(item, false) : gui_widget_get_previous_list_item_widget(item, false);
            }
            for (long index = 0; index < screen->m_screenshots_handler->m_saved_screenshot_count; ++index)
            {
                c_gui_saved_screenshot_selected_item *slot = start_menu_settings_find_slot(screen->m_screenshots_handler, index);
                c_gui_list_item_widget *item = (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, index);
                if (slot && !item)
                    slot->m_list_item_index = -1;
            }
        }
    }
}

// @address 0x4ce720 ?handle_controller_input_message@c_gui_start_menu_hq_screenshots@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_start_menu_hq_screenshots::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    c_gui_widget *list = get_child_widget(_gui_list, _string_id_gui__screenshots_list);
    if (message->get_event_type() == _event_type_button_press)
    {
        switch (message->get_component())
        {
        case _controller_component_button_b:
            close_current_subpane();
            handled = true;
            break;
        case _controller_component_button_x:
            if (m_screenshots_handler != 0 && m_screenshots_handler->m_screenshots_handler_task != _screenshots_handler_task_enumerate)
            {
                c_gui_list_item_widget *item = (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(
                    (c_gui_list_widget *)list, ((c_gui_list_widget *)list)->get_focused_element_handle());
                if (item != 0)
                {
                    long element = item->get_element_handle();
                    if (element < m_screenshots_handler->m_saved_screenshot_count)
                    {
                        void *storage = ::user_interface_malloc_tracked(sizeof(c_load_hq_screenshots_options_screen_message), 0, 0);
                        if (storage != 0)
                        {
                            long screen_value = m_name;
                            e_controller_index controller = message->get_controller();
                            e_window_index window = get_render_window();
                            c_load_hq_screenshots_options_screen_message *load =
                                new (storage) c_load_hq_screenshots_options_screen_message(
                                    controller, window, screen_value, element);
                            load->set_parent_screen_index(m_screen_index);
                            ::user_interface_messaging_post(load);
                        }
                    }
                }
                handled = true;
            }
            break;
        }
    }
    if (!handled)
        return c_start_menu_pane_screen_widget::handle_controller_input_message(message);
    return handled;
}

// @address 0x4ce870 ?update@c_gui_start_menu_hq_screenshots@@UAAXK@Z
void c_gui_start_menu_hq_screenshots::update(unsigned long current_milliseconds)
{
    c_start_menu_pane_screen_widget::update(current_milliseconds);
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__screenshots_list);
    c_gui_custom_bitmap_widget *bitmap = (c_gui_custom_bitmap_widget *)get_child_widget(
        _gui_bitmap, _string_id_gui__screenshots_preview);
    c_gui_list_item_widget *item =
        (c_gui_list_item_widget *)gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(list, list->get_focused_element_handle());
    c_gui_widget *button_key = get_child_widget(_gui_group, _string_id_gui__screenshots_metadata);
    c_gui_widget *no_items_button_key = get_child_widget(_gui_group, _string_id_gui__screenshots_help);
    bool busy = m_screenshots_handler && m_screenshots_handler->m_screenshots_handler_task == _screenshots_handler_task_enumerate;
    bool has_items = m_screenshots_handler && m_screenshots_handler->m_saved_screenshot_count > 0;
    gui_start_menu_hq_screenshots_update_screenshots_list(this);
    if (bitmap)
        gui_start_menu_hq_screenshots_transfer_big_preview_image(this, list, bitmap);
    if (busy)
    {
        if (button_key)
            button_key->set_visible(false);
        if (no_items_button_key)
            no_items_button_key->set_visible(!has_items);
    }
    else if (item && m_screenshots_handler)
    {
        long count = m_screenshots_handler->m_saved_screenshot_count;
        bool more_items = item->get_element_handle() < count;
        gui_screen_widget_load_display_group_by_name(this, c_gui_screen_widget::_display_group_type_button_key, more_items ? _string_id_gui__button_key_a_select_b_done_x_options : _string_id_gui__button_key_default);
    }
    if (button_key)
        button_key->set_visible(!busy && has_items);
    if (no_items_button_key)
        no_items_button_key->set_visible(!busy && !has_items);
}

// @address 0x1c3400 ?controller_event_should_go_to_parent@c_gui_start_menu_hq_screenshots@@MAA_NPBVc_controller_input_message@@@Z

static __forceinline bool start_menu_settings_rasterizer_is_widescreen()
{
    return rasterizer_get_is_widescreen()->fIsWideScreen != 0;
}

// @address 0x4cee58 gui_start_menu_hq_screenshots_build_preview_image
extern "C" bool gui_start_menu_hq_screenshots_build_preview_image(c_gui_start_menu_hq_screenshots *screen, c_gui_list_item_widget *list_item)
{
    bool result = false;
    c_gui_custom_bitmap_widget *bitmap =
        (c_gui_custom_bitmap_widget *)list_item->get_child_widget(_gui_bitmap, _string_id_global__image);
    if (bitmap && screen->m_screenshots_handler)
    {
        if (screenshots_handler_build_image(screen->m_screenshots_handler, bitmap, false,
                !start_menu_settings_rasterizer_is_widescreen() + 1))
        {
            int current = list_item->get_element_handle();
            c_screenshots_handler *array = screen->m_screenshots_handler;
            c_gui_saved_screenshot_selected_item *slot = 0;
            if (current >= 0 && current < array->m_saved_screenshot_count)
                slot = &array->m_saved_screenshots[current];
            slot->m_list_item_index = list_item->get_list_item_index();
            result = true;
        }
    }
    return result;
}

// @address 0x4cef58 gui_start_menu_hq_screenshots_transfer_preview_image
extern "C" void gui_start_menu_hq_screenshots_transfer_preview_image(c_gui_start_menu_hq_screenshots *screen,
    c_gui_widget *list_item_from, c_gui_list_item_widget *list_item_to)
{
    c_gui_custom_bitmap_widget *source = static_cast<c_gui_custom_bitmap_widget *>(list_item_from->get_child_widget(
        _gui_bitmap, _string_id_global__image));
    c_gui_custom_bitmap_widget *target = static_cast<c_gui_custom_bitmap_widget *>(
        list_item_to->get_child_widget(_gui_bitmap, _string_id_global__image));
    if (source == 0 || target == 0 || screen->m_screenshots_handler == 0)
        return;
    target->acquire_from_custom_bitmap(source);
    for (int i = 0; i < screen->m_screenshots_handler->m_saved_screenshot_count; i++)
    {
        c_gui_saved_screenshot_selected_item *slot = start_menu_settings_slot_get(screen->m_screenshots_handler, i);
        if (slot)
        {
            int id = slot->m_list_item_index;
            if (id == list_item_to->get_list_item_index())
                slot->m_list_item_index = -1;
        }
    }
    int current = list_item_to->get_element_handle();
    c_gui_saved_screenshot_selected_item *slot = start_menu_settings_slot_get(screen->m_screenshots_handler, current);
    if (slot == 0)
        return;
    slot->m_list_item_index = list_item_to->get_list_item_index();
}

// @address 0x4cf098 gui_start_menu_hq_screenshots_clear_preview_image
extern "C" void gui_start_menu_hq_screenshots_clear_preview_image(c_gui_start_menu_hq_screenshots *screen, c_gui_list_item_widget *list_item)
{
    c_gui_custom_bitmap_widget *bitmap =
        (c_gui_custom_bitmap_widget *)list_item->get_child_widget(_gui_bitmap, _string_id_global__image);
    if (bitmap && screen->m_screenshots_handler)
    {
        bitmap->reset();
        for (int i = 0; i < screen->m_screenshots_handler->m_saved_screenshot_count; i++)
        {
            c_screenshots_handler *array = screen->m_screenshots_handler;
            c_gui_saved_screenshot_selected_item *slot = 0;
            if (i >= 0 && i < array->m_saved_screenshot_count)
                slot = &array->m_saved_screenshots[i];
            int id = slot->m_list_item_index;
            if (id == list_item->get_list_item_index())
                slot->m_list_item_index = -1;
        }
    }
}

// @address 0x4cf160 gui_start_menu_hq_screenshots_transfer_big_preview_image
extern "C" void gui_start_menu_hq_screenshots_transfer_big_preview_image(c_gui_start_menu_hq_screenshots *screen,
    c_gui_list_widget *screenshots_list, c_gui_custom_bitmap_widget *big_preview_image)
{
    long element_handle = (screenshots_list)->get_focused_element_handle();
    c_gui_list_item_widget *item;
    c_gui_custom_bitmap_widget *source;
    if (element_handle != -1)
    {
        item = static_cast<c_gui_list_item_widget *>(gui_list_widget_try_and_get_child_list_item_widget_by_element_handle(screenshots_list, element_handle));
        if (item)
            source = static_cast<c_gui_custom_bitmap_widget *>(item->get_child_widget(_gui_bitmap, _string_id_global__image));
        else
            source = 0;
    }
    else
    {
        item = 0;
        source = 0;
    }
    bool loaded = false;
    if (source && screen->m_screenshots_handler)
    {
        c_gui_saved_screenshot_selected_item *slot = start_menu_settings_slot_get(screen->m_screenshots_handler, element_handle);
        if (slot)
        {
            long id = slot->m_list_item_index;
            if (id == ((c_gui_list_item_widget *)item)->get_list_item_index())
            {
                big_preview_image->acquire_from_custom_bitmap(source);
                loaded = true;
            }
        }
    }
    if (!loaded)
        big_preview_image->reset();
    big_preview_image->set_enabled(loaded);
}

#if !defined(_XBOX) || defined(__clang__)
#include "port_start_menu_settings.h"
#include "port_display_settings.h"
#include "../../port/sdk/input/port_input.h"
#include "interface/user_interface_data.h"
#include "text/ascii_wchar_conversion.h"
#include "interface/c_gui_text_widget.h"
#include "interface/c_gui_group_widget.h"
#include "interface/list_widget_definition.h"

// Keep the tag's rows, disabled elements and column lookups. The list skin asks
// for display_name and the focused description by string ID.
class c_pc_start_menu_settings_data : public c_gui_tag_datasource
{
public:
    explicit c_pc_start_menu_settings_data(const c_gui_tag_datasource &source) :
        c_gui_tag_datasource(source), m_native_count(c_gui_tag_datasource::get_current_item_count_internal()),
        m_display_row(NONE), m_display_group(NONE)
    {
        port_settings_categories(&m_all_count);
        m_category_count = port_settings_listed_count(); // Keyboard & Mouse is Game Controls' other view
        for (long i = 0; i < m_native_count; ++i)
        {
            long pane;
            if (c_gui_tag_datasource::get_string_id_value(i, _string_id_gui__target, &pane) &&
                pane == _string_id_gui__start_menu_settings_display)
            {
                m_display_row = i;
                c_gui_tag_datasource::get_string_id_value(i, k_display_group_column, &m_display_group);
                break;
            }
        }
    }

    virtual long get_current_item_count_internal()
    {
        return m_native_count + m_category_count + 1 - (m_display_row != NONE);
    }

    virtual bool get_string_id_value(long element, long column, long *value)
    {
        if (element < 0 || element >= get_current_item_count_internal())
            return false;
        if (element < m_native_count && element != m_display_row)
            return c_gui_tag_datasource::get_string_id_value(element, column, value);

        // Reuse the native slot so focus, mouse hits and pane navigation agree.
        // Tags without Screen Settings still get Display in the appended list.
        long category = element - m_native_count;
        if (element == m_display_row)
            category = PORT_DISPLAY_CATEGORY;
        else if (m_display_row != NONE && category >= PORT_DISPLAY_CATEGORY)
            ++category;
        if (category == m_category_count)
            category = m_all_count; // Reset skips the hidden Keyboard & Mouse category
        if (column == _string_id_global__name || column == _string_id_gui__item)
            *value = PORT_SETTINGS_TITLE_ID + category;
        else if (column == _string_id_gui__target && category < m_category_count)
            *value = PORT_SETTINGS_PANE_ID + category;
        else if (column == k_display_group_column && m_display_group != NONE)
            *value = m_display_group;
        else if (column == _string_id_global__description)
            *value = PORT_SETTINGS_HINT_ID + category;
        else if (element == m_display_row)
            return c_gui_tag_datasource::get_string_id_value(element, column, value);
        else
            return false;
        return true;
    }
private:
    enum { k_display_group_column = 0x10012 };
    long m_native_count;
    long m_display_row;
    long m_display_group;
    int m_category_count, m_all_count;
};

// The consolidated list normally fits the nine retail slots. Extend the
// last row by one authored row pitch only for tags with additional entries.
// Longer datasources still scroll using the list widget's own rules.
static void start_menu_settings_add_reset_slot(c_gui_list_widget *list)
{
    const s_tag_block &slots = list->m_definition.list_items;
    long count = slots.count;
    if (count < 2 || list->get_item_count(true) != count ||
        list->get_data()->get_current_item_count() <= count || list->m_definition.gui_skin_reference_index == NONE)
        return;
    const s_list_item_widget_block *rows = (const s_list_item_widget_block *)slots.address;
    s_list_item_widget_block extra = rows[count - 1];
    for (int i = 0; i < 2; ++i)
    {
        short pitch = extra.core.bounds[i].y0 - rows[count - 2].core.bounds[i].y0;
        extra.core.bounds[i].y0 += pitch;
        extra.core.bounds[i].y1 += pitch;
    }
    c_gui_list_item_widget *item = list->get_parent_screen()->create_list_item_widget(&extra);
    if (item)
    {
        gui_widget_add_child_widget(list, item);
        item->set_list_item_index(count);
        item->initialize(&extra);
        const s_gui_skin_definition *skin = (const s_gui_skin_definition *)tag_get('skn3', list->m_definition.gui_skin_reference_index);
        item->create_and_add_children_from_skin_definition(skin, item->m_definition.animation_collection_reference_index,
            (short)item->get_core_definition()->render_depth_bias);
    }
}

void c_start_menu_settings::initialize_datasource()
{
    m_pc_reset_state = _pc_reset_idle;
    c_gui_screen_widget::initialize_datasource();
    c_gui_list_widget *list = get_child_list_widget(_string_id_gui__sidebar);
    long index;
    if (!list || !get_data(list->m_datasource_name, &index))
        return;
    c_gui_tag_datasource *tag = static_cast<c_gui_tag_datasource *>(m_datasource[index]);
    void *memory = user_interface_malloc_tracked(sizeof(c_pc_start_menu_settings_data), 0, 0);
    if (memory)
    {
        m_datasource[index] = new (memory) c_pc_start_menu_settings_data(*tag);
        tag->dispose();
        tag->~c_gui_tag_datasource();
        user_interface_free(tag);
        start_menu_settings_add_reset_slot(list);
    }
}

bool c_start_menu_settings::get_string_by_string_id(long id, c_static_wchar_string<1024> *text)
{
    if (id >= PORT_SETTINGS_TITLE_ID)
    {
        int count;
        const port_settings_category *categories = port_settings_categories(&count);
        bool hint = id >= PORT_SETTINGS_HINT_ID;
        long category = id - (hint ? PORT_SETTINGS_HINT_ID : PORT_SETTINGS_TITLE_ID);
        if (category >= 0 && category <= count)
        {
            const char *label = category == count ? (hint ? PORT_SETTINGS_RESET_HINT : PORT_SETTINGS_RESET_LABEL) :
                (hint ? categories[category].hint : categories[category].title);
            ascii_string_to_wchar_string(label, text->m_string, 1024, 0);
            return true;
        }
    }
    return c_gui_screen_widget::get_string_by_string_id(id, text);
}
#endif

// @address 0x4dbbd8 ?initialize@c_start_menu_settings@@UAAXXZ
void c_start_menu_settings::initialize()
{
    c_gui_screen_widget::initialize();
}

// @address 0x4d0dd8 ?update@c_start_menu_settings@@UAAXK@Z
void c_start_menu_settings::update(unsigned long current_milliseconds)
{
    int controller_name = start_menu_screen_widget_get_current_game_pane_name();
    int selected_name;
    if (controller_name != -1)
        selected_name = controller_name;
    else
        selected_name = _string_id_gui__top_menu_display_item0;
    c_gui_widget *selected = get_child_widget(_gui_text, selected_name);
    c_gui_widget *child = get_child_widget(_gui_text, _string_id_gui__top_menu_display_item0);
    if (child)
        child->set_visible(false);
    child = get_child_widget(_gui_text, _string_id_gui__start_menu_game_campaign);
    if (child)
        child->set_visible(false);
    child = get_child_widget(_gui_text, _string_id_gui__start_menu_game_saved_film);
    if (child)
        child->set_visible(false);
    child = get_child_widget(_gui_text, _string_id_gui__start_menu_game_editor);
    if (child)
        child->set_visible(false);
    child = get_child_widget(_gui_text, _string_id_gui__start_menu_game_multiplayer);
    if (child)
        child->set_visible(false);
    if (selected)
        selected->set_visible(true);
    c_start_menu_pane_screen_widget::update(current_milliseconds);
#if !defined(_XBOX) || defined(__clang__)
    c_gui_list_widget *list = get_child_list_widget(_string_id_gui__sidebar);
    c_gui_group_widget *group = m_current_display_group_widgets[_display_group_type_default];
    int count;
    port_settings_categories(&count);
    long hint = NONE;
    if (list && group && list->get_data() && list->get_data()->get_string_id_value(
        list->get_focused_element_handle(), _string_id_global__description, &hint) && hint >= PORT_SETTINGS_HINT_ID)
    {
        c_gui_text_widget *description = static_cast<c_gui_text_widget *>(gui_widget_get_first_child_widget_by_type(group, _gui_text));
        if (description)
        {
            if (m_pc_reset_state == _pc_reset_confirm && hint == PORT_SETTINGS_HINT_ID + count)
                description->set_text(L"Reset PC options to their defaults? Select again to confirm or move away to cancel.");
            else if (m_pc_reset_state == _pc_reset_done && hint == PORT_SETTINGS_HINT_ID + count)
                description->set_text(L"PC defaults restored. Keyboard & Mouse, in Game Controls, has its own reset.");
            else
                description->set_text_from_string_id(this, hint);
        }
    }
    if (hint != PORT_SETTINGS_HINT_ID + count)
        m_pc_reset_state = _pc_reset_idle;
#endif
}

// @address 0x4d0ef8 ?handle_list_item_chosen@c_start_menu_settings@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_settings::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
#if !defined(_XBOX) || defined(__clang__)
    long choice;
    if (list_name == _string_id_gui__sidebar && datasource &&
        datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &choice) && choice >= PORT_SETTINGS_TITLE_ID)
    {
        int count;
        port_settings_categories(&count);
        long category = choice - PORT_SETTINGS_TITLE_ID;
        if (category == count)
        {
            if (m_pc_reset_state == _pc_reset_confirm)
            {
                m_pc_reset_state = _pc_reset_done;
                port_settings_reset_defaults();
            }
            else
                m_pc_reset_state = _pc_reset_confirm;
            return true;
        }
    }
    m_pc_reset_state = _pc_reset_idle;
    long pane = NONE;
    if (list_name == _string_id_gui__sidebar && datasource && port_input_last_source_is_kbm() &&
        datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_gui__target, &pane) &&
        pane == _string_id_gui__start_menu_settings_controls && list_item_widget->get_enabled())
    {
        // Game Controls opens on its Keyboard & Mouse view for a player using the keyboard and mouse
        c_start_menu_screen_widget *menu = (c_start_menu_screen_widget *)get_parent_screen();
        if (menu)
        {
            menu->load_pane(PORT_SETTINGS_PANE_ID + port_settings_kbm_category(), false, _screen_transition_type_custom0,
                -1, -1, m_appearance_camera_zoom, m_appearance_camera_yaw);
            list_item_widget->start_animation_at_time(_custom_animation0, (unsigned long)-1, true);
        }
        return true;
    }
#endif
    game_globals_storage *session = tls_game_globals();
    bool handled = false;
    bool active = false;
    if (session != NULL)
    {
        if (session->game_in_progress != 0)
        {
            if (session->initializing == 0)
            {
                if (session->map_active != 0)
                    active = true;
            }
        }
    }
    bool mode = active && session->options.game_mode == _game_mode_ui_shell;
    if (list_name == _string_id_gui__sidebar)
    {
        long choice = -1;
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &choice) &&
            choice == _string_id_gui__appearance)
        {
            if (!mode)
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__can_not_view_in_game, 0, 0, message->get_controller(), false, true);
                handled = true;
            }
        }
    }
    if (!handled)
        return c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}

static __forceinline bool start_menu_settings_request_type_is_passive(short type)
{
    return type == _overlapped_task_state_starting || type == _overlapped_task_state_pending || type == _overlapped_task_state_completing;
}

__forceinline void c_start_menu_settings_appearance::cancel_service_tag_request()
{
    if (m_virtual_keyboard_task->get_task_state() == _overlapped_task_state_succeeded)
        set_service_tag((e_controller_index)m_virtual_keyboard_task->m_controller_index,
            m_virtual_keyboard_task->get_keyboard_results());
    m_virtual_keyboard_task->reset();
    m_virtual_keyboard_task->set_controller_index(k_no_controller);
}

// @address 0x4d1f80 ?update@c_start_menu_settings_appearance@@UAAXK@Z
void c_start_menu_settings_appearance::update(unsigned long current_milliseconds)
{
    c_virtual_keyboard_task *request = m_virtual_keyboard_task;
    if (request && request->m_controller_index >= 0 && request->m_controller_index < k_number_of_controllers)
    {
        if (!start_menu_settings_request_type_is_passive(request->get_task_state()))
            cancel_service_tag_request();
    }
    c_start_menu_pane_screen_widget::update(current_milliseconds);
}

static __forceinline unsigned char start_menu_settings_char_is_lowercase(int character)
{
    return character >= 'a' && character <= 'z';
}

static __forceinline int start_menu_settings_char_to_uppercase(int character)
{
    if (start_menu_settings_char_is_lowercase(character))
        return character - ('a' - 'A');
    return character;
}

static __forceinline void start_menu_settings_uppercase(char *string)
{
    for (long index = 0; index < 256; index++)
        string[index] = start_menu_settings_char_to_uppercase(string[index]);
}

// @address 0x4d2058 ?set_service_tag@c_start_menu_settings_appearance@@AAAXW4e_controller_index@@PB_W@Z
void c_start_menu_settings_appearance::set_service_tag(e_controller_index controller_index, const wchar_t *service_tag)
{
    char ascii_code[4];
    wchar_t code[4];
    ustrnzcpy_inline(code, service_tag, 4);
    ustrnupr(code, 4);
    wchar_string_to_ascii_string(code, ascii_code, 4, 0);
    wchar_t tag[4];
    ustrnzcpy_inline(tag, code, 4);
    if (c_player_profile_interface::is_service_tag_validly_formatted(tag))
    {
        c_static_wchar_string<1024> name;
        name.m_string[0] = 0;
        if (!get_string_by_string_id(_string_id_gui_alert__service_tag_reserved, &name))
            return;
        c_static_string<256> upper_name;
        upper_name.m_string[0] = 0;
        upper_name.set_wchar(name.m_string);
        start_menu_settings_uppercase(upper_name.m_string);
        if (upper_name.index_of(ascii_code) == -1)
        {
            if (!get_string_by_string_id(_string_id_gui_alert__service_tag_disallowed, &name))
                return;
            c_static_string<256> upper_description;
            upper_description.m_string[0] = 0;
            upper_description.set_wchar(name.m_string);
            start_menu_settings_uppercase(upper_description.m_string);
            if (upper_description.index_of(ascii_code) == -1)
            {
                c_controller_interface *controller = controller_get(controller_index);
                c_player_profile_interface *profile = controller->get_player_profile_interface();
                if (profile)
                    profile->set_desired_service_tag(tag, true);
                return;
            }
            g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__service_tag_disallowed, 0, 0, (e_controller_index)controller_index, false, true);
        }
        else
        {
            g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__service_tag_reserved, 0, 0, (e_controller_index)controller_index, false, true);
        }
    }
    else
    {
        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__service_tag_invalid_format, 0, 0, (e_controller_index)controller_index, false, true);
    }
}

static __forceinline bool start_menu_settings_unsigned_in_user(const c_controller_interface *controller)
{
    return (_rotl(controller->m_state_flags, 32 - _temporary_bit) & 1) != 0;
}

// @address 0x4d2330 ?handle_list_item_chosen@c_start_menu_settings_appearance@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_start_menu_settings_appearance::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    game_globals_storage *session = tls_game_globals();
    bool handled = false;
    bool active = false;
    if (session != NULL)
    {
        if (session->game_in_progress != 0)
        {
            if (session->initializing == 0)
            {
                if (session->map_active != 0)
                    active = true;
            }
        }
    }
    bool mode = active && session->options.game_mode == _game_mode_ui_shell;
    if (list_name == _string_id_gui__sidebar)
    {
        long choice = -1;
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &choice))
        {
            if ((unsigned long)(choice - _string_id_gui__gender) != 0)
            {
                if ((unsigned long)(choice - _string_id_gui__gender) == (_string_id_gui__service_tag - _string_id_gui__gender))
                {
                    if (mode)
                    {
                        if (m_virtual_keyboard_task != 0 &&
                            !start_menu_settings_request_type_is_passive(m_virtual_keyboard_task->get_task_state()))
                        {
                            c_controller_interface *controller = controller_get(message->get_controller());
                            if (!start_menu_settings_unsigned_in_user(controller))
                            {
                                c_static_wchar_string<1024> title;
                                c_static_wchar_string<1024> description;
                                title.m_string[0] = 0;
                                description.m_string[0] = 0;
                                if (get_string_by_string_id(_string_id_gui__service_tag_keyboard_name, &title) && get_string_by_string_id(_string_id_gui__service_tag_keyboard_description, &description))
                                {
                                    c_player_profile_interface *profile = controller->get_player_profile_interface();
                                    m_virtual_keyboard_task->m_controller_index = message->get_controller();
                                    m_virtual_keyboard_task->set_default_text(profile->get_desired_service_tag());
                                    m_virtual_keyboard_task->set_title_text(title.m_string);
                                    m_virtual_keyboard_task->set_description_text(description.m_string);
                                    m_virtual_keyboard_task->m_maximum_input_characters = 4;
                                    m_virtual_keyboard_task->m_character_flags = (FLAG(_virtual_keyboard_latin_gamertag_bit) | FLAG(_virtual_keyboard_highlight_initial_text_bit));
                                    if (overlapped_task_start_internal((c_overlapped_task *)m_virtual_keyboard_task,
                                        "..\\interface\\gui_screens\\start_menu\\panes\\"
                                        "settings_appearance\\start_menu_settings_appearance.cpp" /* __FILE__ */, 248))
                                        handled = true;
                                }
                            }
                            else
                            {
                                ::user_interface_play_sound(_ui_global_sound_effect_failure, -1);
                            }
                        }
                    }
                    else
                    {
                        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__can_not_view_in_game, 0, 0, message->get_controller(), false, true);
                        handled = true;
                    }
                }
            }
            else
            {
                c_load_dialog_screen_message *dialog =
                    (c_load_dialog_screen_message *)::user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), (char const *)(0), 0);
                if (dialog != 0)
                {
                    long value = m_name;
                    e_controller_index controller = message->get_controller();
                    long dialog_name = _string_id_gui_dialog__settings_pick_gender;
                    c_load_dialog_screen_message *posted = new (dialog)
                        c_load_dialog_screen_message(controller, get_render_window(), value, dialog_name, value);
                    if (posted != 0)
                    {
                        posted->m_parent_screen_index = m_screen_index;
                        ::user_interface_messaging_post(posted);
                    }
                }
            }
        }
    }
    if (!handled)
        return c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return handled;
}
