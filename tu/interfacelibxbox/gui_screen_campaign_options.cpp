#include "interface/gui_screens/campaign/campaign_select_difficulty_message.h"
#include "saved_games/autosave_queue_types.h"
// interfacelibxbox/gui_screen_campaign_options.obj: from the records 0x483578 0x4bfb60 0x4bfb90 0x4bfbc0 0x4bfc00 0x4bfc58 0x4bfdd0 0x4bfe10 0x4c0030 0x4c01d0 0x4c0270 0x4c0310 0x4c0380 0x4c0468 0x4c0500 0x4c0510 0x4c4b98
// @flags /TP /O2 /Oc
#include "cseries/cseries_unicode.h"
#include "interface/c_gui_widget.h"
#include "cseries/crt_xdk.h"
#include "interface/gui_screen_campaign_options_externs.h"
#include "shell/shell.h"
#include <string.h>
#include <stddef.h>
#include "interface/gui_widget_types.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "interface/utf8_types.h"
#include "interface/user_interface_utilities.h"
#include "interface/gui_custom_bitmap_storage.h"
#include "simulation/simulation_view.h"
#include "interface/gui_screens/campaign/gui_screen_campaign_options.h"
#include "interface/gui_screens/start_menu/panes/hq_screenshots/load_screenshots_viewer_screen_message.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "tag_files/string_ids.h"
// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x49e1d8 ?add_game_tag_parser@c_gui_screen_widget@@IAAXPAVc_game_tag_parser@@@Z
// @address 0x49e720 ?parse_tag@c_magic_string_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x49e790 ?get_magic_string@c_magic_string_game_tag_parser@@UAA_NPA_WJ@Z
// @address 0x4a1760 ?update_render_state@c_gui_widget@@UAAXK@Z
// @address 0x49b570 ?tint_widget_to_change_color@@YAXPAVc_gui_widget@@J_N@Z

class c_font_cache_base;


#include <new>

#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/game_tag_parser.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "interface/user_interface_error_manager.h"
#include "interface/gui_screens/campaign/gui_screen_campaign_select_difficulty.h"
#include "interface/gui_screens/campaign/gui_screen_campaign_select_level.h"
#include "interface/gui_screens/start_menu/panes/hq_screenshots/gui_start_menu_hq_screenshots_submenu.h"




#include "interface/gui_screens/campaign/campaign_select_level_message.h"



// @address 0x4ecd0 ??_7c_load_campaign_select_difficulty_screen_message@@6B@
// @address 0x549f8 ??_7c_load_campaign_select_level_screen_message@@6B@
#include "interface/gui_text_widget_colors.h"




#include "saved_games/autosave_queue.h"


#include "interface/gui_screens/campaign/gui_screen_download_widget.h"

#include "interface/user_interface_allocation.h"


// The retail compiler gave this the same code as the object property panel's message (0x4bffe8).
void c_load_screenshots_viewer_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    static_cast<c_screenshots_viewer_screen_widget *>(screen_widget)->m_desired_screenshot_index = m_screenshot_index;
}

void c_load_campaign_select_difficulty_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    long w3 = m_difficulty;
    long w2 = m_map_id;
    long w1 = m_campaign_id;
    long w0 = m_campaign_setup_mode;
    static_cast<c_gui_screen_campaign_select_difficulty *>(screen_widget)->m_campaign_setup_mode = w0;
    static_cast<c_gui_screen_campaign_select_difficulty *>(screen_widget)->m_campaign_id = w1;
    static_cast<c_gui_screen_campaign_select_difficulty *>(screen_widget)->m_map_id = w2;
    static_cast<c_gui_screen_campaign_select_difficulty *>(screen_widget)->m_difficulty = w3;
}

// @address 0x4d7918 ?parse_screenshot_title@@YA_NPAXPA_WJ@Z
bool parse_screenshot_title(void *context, wchar_t *buffer, long buffer_length)
{
    static_cast<c_screenshots_screen_widget_base *>(context)->get_screenshot_title(buffer, buffer_length);
    return true;
}

// @address 0x4d7948 ?parse_screenshot_details@@YA_NPAXPA_WJ@Z
bool parse_screenshot_details(void *context, wchar_t *buffer, long buffer_length)
{
    static_cast<c_screenshots_screen_widget_base *>(context)->get_screenshot_description(buffer, buffer_length);
    return true;
}

// @address 0x4d7978 ?parse_screenshot_page_index@@YA_NPAXPA_WJ@Z
bool parse_screenshot_page_index(void *context, wchar_t *buffer, long buffer_length)
{
    usnzprintf(buffer, buffer_length, L"%d", static_cast<c_screenshots_viewer_screen_widget *>(context)->m_desired_screenshot_index + 1);
    return true;
}

// @address 0x4d79b8 ?parse_screenshot_page_count@@YA_NPAXPA_WJ@Z
bool parse_screenshot_page_count(void *context, wchar_t *buffer, long buffer_length)
{
    c_screenshots_handler *list = static_cast<c_screenshots_viewer_screen_widget *>(context)->m_screenshots_handler;
    long count = list ? list->m_saved_screenshot_count : 0;
    usnzprintf(buffer, buffer_length, L"%d", count);
    return true;
}


// @address 0x4d7b88 ?dispose@c_screenshots_viewer_screen_widget@@UAAXXZ
void c_screenshots_viewer_screen_widget::dispose()
{
    c_gui_screen_widget::dispose();
    if (m_screenshots_handler)
        screenshots_handler_release();
}

// @address 0x4d7e70 ?handle_controller_input_message@c_screenshots_viewer_screen_widget@@UAA_NPBVc_controller_input_message@@@Z
bool c_screenshots_viewer_screen_widget::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press)
    {
        switch (message->get_component() - 1)
        {
        case 4:
        {
            c_screenshots_handler *list = m_screenshots_handler;
            long count = 0;
            if (list)
                count = list->m_saved_screenshot_count;
            if (count > 0)
            {
                m_desired_screenshot_index = m_desired_screenshot_index - 1;
                count = list->m_saved_screenshot_count;
                if (!(m_desired_screenshot_index >= 0 && m_desired_screenshot_index < count))
                {
                    count = list->m_saved_screenshot_count;
                    m_desired_screenshot_index = count - 1;
                }
            }
            handled = true;
            break;
        }
        case 3:
        {
            c_screenshots_handler *list = m_screenshots_handler;
            if (list && list->m_saved_screenshot_count > 0)
            {
                m_desired_screenshot_index = m_desired_screenshot_index + 1;
                if (!(m_desired_screenshot_index >= 0 && m_desired_screenshot_index < list->m_saved_screenshot_count))
                    m_desired_screenshot_index = 0;
            }
            handled = true;
            break;
        }
        case 0:
            transition_out_with_transition_type(_transition_out_back_out, _screen_transition_type_normal);
            handled = true;
            break;
        case 1:
        {
            long index = m_desired_screenshot_index;
            void *storage = ::user_interface_malloc_tracked(sizeof(c_load_hq_screenshots_options_screen_message), 0, 0);
            if (storage)
            {
                long screen_name = m_name;
                e_controller_index controller = message->get_controller();
                e_window_index window = get_render_window();
                c_load_hq_screenshots_options_screen_message *load =
                    new (storage) c_load_hq_screenshots_options_screen_message(controller, window, screen_name, index);
                load->set_parent_screen_index(m_screen_index);
                ::user_interface_messaging_post(load);
            }
            handled = true;
            break;
        }
        }
    }
    if (!handled)
        handled = c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

// @address 0x4d7a10 ?initialize@c_screenshots_viewer_screen_widget@@UAAXXZ
void c_screenshots_viewer_screen_widget::initialize()
{
    c_gui_screen_widget::initialize();
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<screenshot-title", static_cast<c_screenshots_screen_widget_base *>(this), parse_screenshot_title));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<screenshot-description", static_cast<c_screenshots_screen_widget_base *>(this),
        parse_screenshot_details));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<page-index", this, parse_screenshot_page_index));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<page-count", this, parse_screenshot_page_count));
    m_screenshots_handler = screenshots_handler_acquire(get_any_responding_controller());
}

// @address 0x4d80b0 ?get_screenshot_description@c_screenshots_viewer_screen_widget@@UAAPA_WPA_WJ@Z
wchar_t *c_screenshots_viewer_screen_widget::get_screenshot_description(wchar_t *buffer, long buffer_length)
{
    long index = m_desired_screenshot_index;
    if (index >= 0)
    {
        c_screenshots_handler *list = m_screenshots_handler;
        long count = list->m_saved_screenshot_count;
        if (index < count && index < m_screenshots_handler->m_saved_screenshot_count)
        {
            c_gui_saved_screenshot_selected_item *item = &list->m_saved_screenshots[index];
            if (item)
            {
                ustrnzcpy(buffer, item->get_description(), buffer_length);
            }
        }
    }
    return buffer;
}

// @address 0x4d8010 ?get_screenshot_title@c_screenshots_viewer_screen_widget@@UAAPA_WPA_WJ@Z
wchar_t *c_screenshots_viewer_screen_widget::get_screenshot_title(wchar_t *buffer, long buffer_length)
{
    long index = m_desired_screenshot_index;
    if (index >= 0)
    {
        c_screenshots_handler *list = m_screenshots_handler;
        long count = list->m_saved_screenshot_count;
        if (index < count && index < m_screenshots_handler->m_saved_screenshot_count)
        {
            c_gui_saved_screenshot_selected_item *item = &list->m_saved_screenshots[index];
            if (item)
            {
                ustrnzcpy(buffer, item->get_title(), buffer_length);
            }
        }
    }
    return buffer;
}

// @address 0x4d81c0 ?initialize@c_screenshots_file_share_previewer_screen_widget@@UAAXXZ
void c_screenshots_file_share_previewer_screen_widget::initialize()
{
    c_gui_screen_widget::initialize();
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<screenshot-title", static_cast<c_screenshots_screen_widget_base *>(this), parse_screenshot_title));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<screenshot-description", static_cast<c_screenshots_screen_widget_base *>(this),
        parse_screenshot_details));
}

// @address 0x4c0818 ?dispose@c_screenshots_file_share_previewer_screen_widget@@UAAXXZ
void c_screenshots_file_share_previewer_screen_widget::dispose()
{
    c_gui_screen_widget::dispose();
}

// @address 0x4d8340 ?get_screenshot_title@c_screenshots_file_share_previewer_screen_widget@@UAAPA_WPA_WJ@Z
wchar_t *c_screenshots_file_share_previewer_screen_widget::get_screenshot_title(wchar_t *buffer, long buffer_length)
{
    return ustrnzcpy(buffer, m_description.metadata.display_name, buffer_length);
}

// @address 0x4d8350 ?get_screenshot_description@c_screenshots_file_share_previewer_screen_widget@@UAAPA_WPA_WJ@Z
wchar_t *c_screenshots_file_share_previewer_screen_widget::get_screenshot_description(wchar_t *buffer, long buffer_length)
{
    utf8_string_to_wchar_string((::utf8 const *)m_description.metadata.description, buffer, buffer_length, 0);
    return buffer;
}

void c_load_campaign_select_level_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    // match: 0x4dca30: __restrict keeps the message fields in registers across the destination stores (no alias reloads)
    c_gui_screen_campaign_select_level *__restrict destination = static_cast<c_gui_screen_campaign_select_level *>(screen_widget);
    destination->m_map_id = m_map_id;
    destination->m_campaign_id = m_campaign_id;
    destination->m_campaign_setup_mode = m_campaign_setup_mode;
}



// @address 0x4d8150 screenshots_file_share_previewer_screen_widget_delete
extern "C" c_gui_widget *screenshots_file_share_previewer_screen_widget_delete(c_gui_widget *p0, unsigned int p1)
{
    c_http_buffer_downloader *downloader = &static_cast<c_screenshots_file_share_previewer_screen_widget *>(p0)->m_image_downloader;
    downloader->c_http_buffer_downloader::~c_http_buffer_downloader();
    downloader = &static_cast<c_screenshots_file_share_previewer_screen_widget *>(p0)->m_request_downloader;
    downloader->c_http_buffer_downloader::~c_http_buffer_downloader();
    p0->c_gui_widget::~c_gui_widget();
    if ((p1 & 1) != 0) {
        RtlFreeHeap(GetProcessHeap(), 0, p0);
    }
    return p0;
}



// @address 0x4d82a8 ?update@c_screenshots_file_share_previewer_screen_widget@@UAAXK@Z
void c_screenshots_file_share_previewer_screen_widget::update(unsigned long current_milliseconds)
{
    c_gui_custom_bitmap_widget *bitmap =
        static_cast<c_gui_custom_bitmap_widget *>(get_child_widget(_gui_bitmap, _string_id_gui__screenshots_preview));
    c_gui_screen_widget::update(current_milliseconds);
    screenshots_file_share_previewer_screen_widget_update_download(this);
    bool visible;
    if (m_state == _preview_state_done && (!bitmap || bitmap->m_async_task_id == -1))
        visible = false;
    else
        visible = true;
    c_gui_widget *widget = get_child_widget(_gui_group, _string_id_gui__in_progress);
    if (widget)
        widget->set_visible(visible);
}


static __forceinline long screenshots_viewer_get_screenshot_count(const c_screenshots_handler *list)
{
    long count;
    if (list)
        count = list->m_saved_screenshot_count;
    else
        count = 0;
    return count;
}

// @address 0x4d7c50 ?update@c_screenshots_viewer_screen_widget@@UAAXK@Z
void c_screenshots_viewer_screen_widget::update(unsigned long current_milliseconds)
{
    c_gui_custom_bitmap_widget *bitmap =
        static_cast<c_gui_custom_bitmap_widget *>(get_child_widget(_gui_bitmap, _string_id_gui__screenshots_preview));
    c_gui_screen_widget::update(current_milliseconds);
    screenshots_handler_update(m_screenshots_handler);
    bool visible;
    if (m_screenshots_handler->m_screenshots_handler_task == _screenshots_handler_task_none && (!bitmap || bitmap->m_async_task_id == -1))
        visible = false;
    else
        visible = true;
    c_gui_widget *widget = get_child_widget(_gui_group, _string_id_gui__in_progress);
    if (widget)
        widget->set_visible(visible);
    long index = m_desired_screenshot_index;
    if (index < 0 || index >= screenshots_viewer_get_screenshot_count(m_screenshots_handler)) {
        if (m_screenshots_handler->m_screenshots_handler_task == _screenshots_handler_task_none) {
            long count = screenshots_viewer_get_screenshot_count(m_screenshots_handler);
            if (count > 0)
                m_desired_screenshot_index = count - 1;
            else
                m_desired_screenshot_index = -1;
        }
        m_current_screenshot_index = -1;
    }
    long selected = m_desired_screenshot_index;
    if (selected != -1) {
        if (selected != m_current_screenshot_index && bitmap) {
            c_screenshots_handler *list = m_screenshots_handler;
            long current = list->m_loaded_screenshot_valid ? list->m_loaded_screenshot_index : -1;
            if (current == selected) {
                if (screenshots_handler_build_image(list, bitmap, true, _custom_bitmap_desired_aspect_ratio_16x9)) {
                    m_current_screenshot_index = m_desired_screenshot_index;
                } else {
                    e_controller_index controller = get_any_responding_controller();
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__content_item_corrupt, 0, 0, controller, false, true);
                    transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                    m_desired_screenshot_index = -1;
                }
            } else {
                ::screenshots_handler_begin_screenshot_load(list, (e_controller_index)selected);
                memset(bitmap->m_desired_async_file_to_display, 0, sizeof(bitmap->m_desired_async_file_to_display));
            }
        }
    } else {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
    }
}
