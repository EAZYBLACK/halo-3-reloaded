// interfacelibxbox/gui_start_menu_hq_service_record_file_share_item_selected.obj: from the records 0x4b40b0 0x4b4120 0x4b4128 0x4b4148 0x4b4270 0x4b4320 0x4b4420 0x4b48a0 0x4b4af8 0x4b4fd0 0x4b5228 0x4b52e0 0x4b4510 0x4b5700
// @flags /TP /O2
#include <xtl.h>
#include "saved_games/content_catalogue_types.h"
#include "networking/online/online_cached_user.h"
#include <stddef.h>
#include "saved_games/storage_device_types.h"
#include "shell/shell.h"
#include "interface/gui_data.h"
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "cseries/async_xoverlapped.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share_item_selected.h"
#include "interface/gui_screens/campaign/gui_screen_download_widget.h"
#include "saved_games/content_catalogue.h"
#include "interface/user_interface_error_manager.h"
#include "interface/ui_allocation_marker_types.h"
#include "networking/online/online_files.h"
#include "networking/online/online_file_work_item_types.h"
#include "networking/online/online_guide_xenon.h"
#include "interface/user_interface_allocation.h"
#include "cseries/language.h"
#include "interface/c_gui_screen_widget.h"
#include "cseries/language_types.h"
#include "interface/c_deletable.h"
#include "interface/c_gui_list_item_widget.h"
#include <string.h>
#include "networking/online/virtual_keyboard_task.h"
#include "networking/online/online_friend_xenon.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers_item_selected.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "saved_games/storage_device.h"
#include "interface/user_interface_device_selection.h"
#include <new>
#include "cseries/cseries_unicode.h"
#include "interface/gui_widget.h"
#include "interface/c_gui_text_widget.h"
#include "interface/gui_screen_widget_legacy.h"
#include "interface/file_share_category_dependencies.h"
#include "cseries/xenon_platform_api.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share_choose_item.h"
#include "tag_files/string_ids.h"
// @address 0x197538 ?print@?$c_static_wchar_string@$0BAA@@@QAAPB_WPB_WZZ
// @address 0x1cfcc8 ?set@?$c_static_wchar_string@$0BAA@@@QAAXPB_W@Z
// @address 0x1fbfc8 ?length@?$c_static_wchar_string@$0EAA@@@QBAJXZ
// @address 0x76b578 g_current_language
// @address 0x4cbef8 ?apply_initial_state@c_load_screenshots_file_share_previewer_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
// @address 0x4cbf68 ?get_current_item_count_internal@c_gui_file_share_selected_item_datasource@@MAAJXZ
// @address 0x4d0af8 ?get_column_names@c_gui_file_share_selected_item_datasource@@UAAXQAJPAJ@Z
// @address 0x4cbf70 ?initialize@c_gui_file_share_selected_item_datasource@@UAA_NJ@Z
// @address 0x4cc098 ?get_string_id_value@c_gui_file_share_selected_item_datasource@@UAA_NJJPAJ@Z
// @address 0x4cc6c8 ?handle_dialog_result@c_gui_start_menu_hq_service_record_file_share_item_selected@@UAA_NPBVc_dialog_result_message@@@Z

class c_gui_file_share_selected_item_datasource : public c_gui_ordered_data
{
public:
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool initialize(long name);
    __forceinline c_gui_file_share_selected_item_datasource(s_file_share_slot file_share_slot, bool user_is_slot_administrator);
protected:
    virtual long get_current_item_count_internal();

    s_file_share_slot m_file_share_slot;
    bool m_user_is_slot_administrator;
    long m_items[8];
    long m_item_count;
};

struct s_file_share_localized_name
{
    long language;
    c_static_wchar_string<256> text;
};

typedef bool (*t_storage_device_query)(
    unsigned long, e_storage_device_type *, unsigned __int64 *, unsigned __int64 *, wchar_t *, long);

typedef char file_share_selected_slot_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_start_menu_hq_service_record_file_share_item_selected, m_file_share_slot) == 0x1aa0) )
    ) ? 1 : -1];

typedef char gui_file_share_description_offset[(offsetof(s_file_share_slot, description) == 0x28) ? 1 : -1];

typedef char gui_file_share_request_offset[(offsetof(c_online_files_deleter, m_request_cookie) == 0x38) ? 1 : -1];

typedef char gui_file_share_overlapped_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_start_menu_hq_service_record_file_share_item_selected, m_friends_enumerator) == 0x2074) )
    ) ? 1 : -1];

static __forceinline void append_column_name(long *names, long *count, long name)
{
    names[*count] = name;
    (*count)++;
}

__forceinline void c_screenshots_file_share_previewer_screen_widget::setup(
    unsigned __int64 owner_xuid, unsigned __int64 share_xuid, long slot_index, const char *server_identifier, const s_online_file_description *description)
{
    m_owner_xuid = owner_xuid;
    m_share_xuid = share_xuid;
    m_slot_index = slot_index;
    memcpy(m_server_identifier, server_identifier, sizeof(m_server_identifier));
    m_description = *description;
}

void c_load_screenshots_file_share_previewer_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    static_cast<c_screenshots_file_share_previewer_screen_widget *>(screen_widget)->setup(
        m_owner_xuid, m_share_xuid, m_slot_index, m_server_identifier, &m_description);
}

long c_gui_file_share_selected_item_datasource::get_current_item_count_internal()
{
    return m_item_count;
}

void c_gui_file_share_selected_item_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    append_column_name(column_names, column_count, _string_id_global__name);
}

bool c_gui_file_share_selected_item_datasource::initialize(long name)
{
    bool result = false;
    m_name = name;
    m_item_count = 0;
    if (m_file_share_slot.file_state == _file_share_slot_state_ready) {
        if (m_user_is_slot_administrator) {
            if (m_file_share_slot.description.metadata.file_type == _saved_game_screen_shot) {
                m_items[m_item_count++] = _string_id_gui__screenshots_preview;
            }
            m_items[m_item_count++] = _string_id_gui__recommend;
            m_items[m_item_count++] = _string_id_gui__download;
            m_items[m_item_count++] = _string_id_gui__delete;
        } else {
            if (m_file_share_slot.description.metadata.file_type == _saved_game_screen_shot) {
                m_items[m_item_count++] = _string_id_gui__screenshots_preview;
            }
            m_items[m_item_count++] = _string_id_gui__download;
            m_items[m_item_count++] = _string_id_gui__recommend;
        }
        result = true;
    }
    return result;
}

bool c_gui_file_share_selected_item_datasource::get_string_id_value(
    long element_handle, long value_name, long *value)
{
    bool found = false;
    if (element_handle >= 0 && element_handle < m_item_count && value_name == _string_id_global__name) {
        *value = m_items[element_handle];
        found = true;
    }
    return found;
}

// @address 0x3b4ba8 ?set_default_text@c_virtual_keyboard_task@@QAAXPB_W@Z
// @address 0x3b4c38 ?set_title_text@c_virtual_keyboard_task@@QAAXPB_W@Z
// @address 0x3b4cc8 ?set_description_text@c_virtual_keyboard_task@@QAAXPB_W@Z

extern "C" {
// @address 0x520d0 k_file_share_keyboard_task_name
// @address 0x52158 k_file_share_recommendation_title_format
// The task-name field spans 136 bytes and the title format 8 wchars, both including trailing zero padding.
// @rdata 0x820520d0..0x82052168
const char k_file_share_keyboard_task_name[136] = "..\\interface\\gui_screens\\start_menu\\panes\\"
    "hq_service_record_file_share\\gui_start_menu_hq_service_record_file_share_item_selected.cpp";
const wchar_t k_file_share_recommendation_title_format[8] = L"%s\r\n%s";
// @rdata-end
// @address 0x52240 ??_7c_gui_file_share_selected_item_datasource@@6B@

}
// @address 0x21eee0 ?overlapped_task_start_internal@@YA_NPAVc_overlapped_task@@PBDJ@Z
// @address 0x294128 ?content_catalogue_display_device_selection_guide_interface@@YAXW4e_controller_index@@@Z

// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x49c238 ?user_interface_free@@YAXPBX@Z
__forceinline c_gui_file_share_selected_item_datasource::c_gui_file_share_selected_item_datasource(s_file_share_slot file_share_slot, bool user_is_slot_administrator)
{
    m_file_share_slot = file_share_slot;
    m_user_is_slot_administrator = user_is_slot_administrator;
    m_item_count = 0;
}

// @address 0x4cc148 ?initialize_datasource@c_gui_start_menu_hq_service_record_file_share_item_selected@@UAAXXZ
void c_gui_start_menu_hq_service_record_file_share_item_selected::initialize_datasource()
{
    this->c_gui_screen_widget::initialize_datasource();
    c_gui_file_share_selected_item_datasource *datasource =
        new(0, 0, _ui_allocation_marker_dummy)
        c_gui_file_share_selected_item_datasource(m_file_share_slot, m_owner_xuid == m_share_xuid);
    if (datasource) {
        if (datasource->initialize(_string_id_gui__item))
            m_datasource[m_datasource_count++] = (c_gui_data *)datasource;
        else {
            datasource->~c_gui_file_share_selected_item_datasource();
            user_interface_free(datasource);
        }
    }
}

// @address 0x41cf98 ?cancel_request@c_network_http_request_queue@@QAAXJ@Z
// @address 0x21f028 ?overlapped_task_terminate@@YAXPAVc_overlapped_task@@@Z
// @address 0x21efb0 ?overlapped_task_block_until_finished@@YAXPAVc_overlapped_task@@@Z

// @address 0x4cc248 ?dispose@c_gui_start_menu_hq_service_record_file_share_item_selected@@UAAXXZ
void c_gui_start_menu_hq_service_record_file_share_item_selected::dispose()
{
    c_online_files_deleter *deleter = &m_deleter;
    if (deleter->m_request_cookie != 0) {
        g_network_http_request_queues[_network_http_request_queue_type_optional].cancel_request(deleter->m_request_cookie);
        deleter->m_request_cookie = 0;
        deleter->m_user_xuid = 0;
        deleter->m_share_xuid = 0;
        deleter->m_slot_index = -1;
        deleter->m_request_result = _network_http_request_result_reset;
    }
    if (m_keyboard_task->busy()) {
        overlapped_task_terminate(m_keyboard_task);
        overlapped_task_block_until_finished(m_keyboard_task);
    }
    c_overlapped_task *task = &m_friends_enumerator;
    if (task->busy()) {
        overlapped_task_terminate(task);
        overlapped_task_block_until_finished(task);
    }
    c_gui_screen_widget::dispose();
}

bool c_gui_start_menu_hq_service_record_file_share_item_selected::handle_dialog_result(const c_dialog_result_message *message)
{
    s_online_file_description description;
    wchar_t title[1024];
    wchar_t description_text[1024];
    bool handled = false;
    switch (message->get_dialog_name()) {
    case _string_id_gui_dialog__file_share_confirm_delete_from_share:
        if (message->get_dialog_result() == _gui_dialog_choice_first) {
            // match: 0x4cc6c8: volatile pins the m_size load first in the deleter field schedule
            long size = ((volatile c_gui_start_menu_hq_service_record_file_share_item_selected *)this)->m_slot_index;
            unsigned __int64 file = this->m_share_xuid;
            unsigned __int64 owner = m_owner_xuid;
            m_deletion_running = true;
            c_online_files_deleter *deleter = &m_deleter;
            deleter->m_slot_index = size;
            deleter->m_share_xuid = file;
            deleter->m_user_xuid = owner;
            char *name = deleter->m_server_identifier;
            strncpy(name, m_file_share_slot.server_identifier, 33);
            name[32] = 0;
            deleter->m_request_result = _network_http_request_result_pending;
        }
        handled = true;
        break;
    case _string_id_gui_dialog__file_share_name_conflict:
        m_prepare_to_download_state = _prepare_to_download_state_none;
        switch (message->get_dialog_result()) {
        case _gui_dialog_choice_first: {
            title[0] = 0;
            description_text[0] = 0;
            get_string_by_string_id(_string_id_gui__rename_file, (c_static_wchar_string<1024> *)title);
            get_string_by_string_id(_string_id_gui__rename_file_description, (c_static_wchar_string<1024> *)description_text);
            m_keyboard_task->m_controller_index = message->get_controller();
            m_keyboard_task->set_default_text(m_requested_display_name);
            m_keyboard_task->set_title_text(title);
            m_keyboard_task->set_description_text(description_text);
            m_keyboard_task->m_maximum_input_characters = 16;
            m_keyboard_task->m_character_flags = (FLAG(_virtual_keyboard_default_bit) | FLAG(_virtual_keyboard_highlight_initial_text_bit));
            if (overlapped_task_start_internal(m_keyboard_task, k_file_share_keyboard_task_name, 364))
                m_prepare_to_download_state = _prepare_to_download_state_waiting_on_vkeyboard;
            else
                m_keyboard_task->reset();
            break;
        }
        case _gui_dialog_choice_second: {
            description = m_file_share_slot.description;
            description.overwrite_if_needed = true;
            wchar_t *destination = description.metadata.display_name;
            const wchar_t *source = m_requested_display_name;
            for (long i = 0; i <= 16; i++) {
                if (!(destination[i] = *source))
                    break;
                source++;
            }
            description.task_owner = m_owner_xuid;
            c_online_file_manager::get()->enqueue_for_transfer(_queued_work_item_type_download, &description,
                "", m_file_share_slot.server_identifier,
                m_owner_xuid, m_share_xuid, m_slot_index, false);
            m_prepare_to_download_state = _prepare_to_download_state_none;
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            break;
        }
        default:
            m_prepare_to_download_state = _prepare_to_download_state_none;
            break;
        }
        handled = true;
        break;
    }
    if (!handled) {
        handled = false;
        if (message->get_dialog_name() == _string_id_gui_dialog__need_to_select_storage_device_to_save) {
            if (message->get_dialog_result() == _gui_dialog_choice_first)
                content_catalogue_display_device_selection_guide_interface(message->get_controller());
            handled = true;
        }
    }
    return handled;
}

static __forceinline c_content_catalogue *get_controller_content_catalogue(long controller)
{
    return &content_catalogues().user_catalogues[(controller * 0x9d0) / 0x9d0];
}
static __forceinline c_storage_device *get_controller_storage_device(long controller)
{
    return (unsigned long)controller <= _controller3 ? &content_catalogues().user_storage_devices[controller] : 0;
}
static __forceinline unsigned __int64 get_catalogue_free_bytes(c_content_catalogue *catalogue)
{
    unsigned __int64 result = 0;
    if (content_catalogue_has_storage_device(catalogue)) {
        c_storage_device *device = get_controller_storage_device(catalogue->m_controller_index);
        unsigned long id = device ? device->get_device_id() : 0xcacacaca;
        e_storage_device_type type;
        unsigned __int64 total, free;
        wchar_t name[128];
        if (((t_storage_device_query)c_storage_device::get_device_data)(id, &type, &total, &free, name, 128))
            result = free;
    }
    return result;
}
static __forceinline void copy_file_share_name(wchar_t *destination, const wchar_t *source)
{
    for (long i = 0; i <= 16; ++i) {
        if (!(destination[i] = *source)) break;
        ++source;
    }
}
// @address 0x4cc920 ?handle_list_item_chosen@c_gui_start_menu_hq_service_record_file_share_item_selected@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_start_menu_hq_service_record_file_share_item_selected::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    if (list_name == _string_id_gui__item) {
        long selected;
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_global__name, &selected)) {
            e_controller_index controller = message->get_controller();
            bool allowed = online_cached_user_can_use_file_share(controller);
            switch (selected) {
            case _string_id_gui__recommend:
                gui_start_menu_hq_service_record_file_share_item_selected_recommend_file(this);
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                break;
            case _string_id_gui__delete: {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
                if (memory) {
                    long name = get_name();
                    c_load_dialog_screen_message *dialog = new(memory) c_load_dialog_screen_message(controller,
                        get_render_window(), name, _string_id_gui_dialog__file_share_confirm_delete_from_share, name);
                    if (dialog) {
                        dialog->set_parent_screen_index(get_screen_index());
                        ::user_interface_messaging_post((c_message const *)(c_deletable *)dialog);
                    }
                }
                break;
            }
            case _string_id_gui__download: {
                unsigned __int64 required =
                    m_file_share_slot.description.metadata.size_in_bytes + 0x100000;
                c_content_catalogue *catalogue = get_controller_content_catalogue(controller);
                if (!content_catalogue_has_storage_device(catalogue)) {
                    user_interface_offer_opportunity_to_select_storage_device(controller, get_name(), get_screen_index());
                } else if (get_catalogue_free_bytes(catalogue) < required) {
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__online_files_not_enough_space_for_download, 0, 0, controller, false, true);
                } else if (allowed) {
                    copy_file_share_name(
                        m_requested_display_name, m_file_share_slot.description.metadata.display_name);
                    m_prepare_to_download_state = _prepare_to_download_state_download_running;
                } else {
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__content_download_not_allowed, 0, 0, controller, false, true);
                }
                break;
            }
            case _string_id_gui__screenshots_preview:
                if (!content_catalogue_has_storage_device(get_controller_content_catalogue(controller))) {
                    user_interface_offer_opportunity_to_select_storage_device(controller, get_name(), get_screen_index());
                } else if (allowed) {
                    copy_file_share_name(
                        m_requested_display_name, m_file_share_slot.description.metadata.display_name);
                    m_prepare_to_download_state = _prepare_to_download_state_preview_running;
                } else {
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__content_download_not_allowed, 0, 0, controller, false, true);
                }
                break;
            }
        }
        handled = true;
    }
    if (!handled) handled = false;
    return handled;
}

// 0x4b5228: fills a 256-character text from a string id, substituting one argument for "%s" when the string has it (unnamed)

// @address 0x4cd050 ?set_string_with_substitute@c_gui_start_menu_hq_service_record_file_share_item_selected@@AAA_NJW4e_saved_game_file_type@@PB_WPAV?$c_static_wchar_string@$0BAA@@@@Z
bool c_gui_start_menu_hq_service_record_file_share_item_selected::set_string_with_substitute(long format_string_id, e_saved_game_file_type saved_game_file_type,
    const wchar_t *file_type_name, c_static_wchar_string<256> *text)
{
    bool result = false;
    c_static_wchar_string<1024> string;
    if (get_string_by_string_id(format_string_id, (c_static_wchar_string<1024> *)&string))
    {
        if (string.index_of(L"%s") == -1)
            text->set(string.get_string());
        else
            text->print(string.get_string(), file_type_name);
        result = true;
    }
    return result;
}

// 0x4b52e0: string id of the file-share category/language key, read through the screen's get_string
// @address 0x4cd108 file_share_item_selected_get_category_text
extern "C" bool file_share_item_selected_get_category_text(
    c_gui_screen_widget *source, long language, long category, wchar_t *text)
{
    bool result = false;
    long string_id;
    if (category >= _saved_game_variant_ctf && category <= _saved_game_variant_vip)
    {
        switch (language)
        {
        case _language_japanese: string_id = _string_id_gui__recommend_game_variant_jpn; break;
        case _language_german: string_id = _string_id_gui__recommend_game_variant_de; break;
        case _language_french: string_id = _string_id_gui__recommend_game_variant_fr; break;
        case _language_spanish: string_id = _string_id_gui__recommend_game_variant_es; break;
        case _language_mexican_spanish: string_id = _string_id_gui__recommend_game_variant_mx; break;
        case _language_italian: string_id = _string_id_gui__recommend_game_variant_it; break;
        case _language_korean: string_id = _string_id_gui__recommend_game_variant_kor; break;
        case _language_traditional_chinese: case _language_simplified_chinese: string_id = _string_id_gui__recommend_game_variant_cht; break;
        case _language_portuguese: string_id = _string_id_gui__recommend_game_variant_pt; break;
        default: string_id = _string_id_gui__recommend_game_variant_en; break;
        }
    }
    else if (category == _saved_game_map_variant)
    {
        switch (language)
        {
        case _language_japanese: string_id = _string_id_gui__recommend_map_variant_jpn; break;
        case _language_german: string_id = _string_id_gui__recommend_map_variant_de; break;
        case _language_french: string_id = _string_id_gui__recommend_map_variant_fr; break;
        case _language_spanish: string_id = _string_id_gui__recommend_map_variant_es; break;
        case _language_mexican_spanish: string_id = _string_id_gui__recommend_map_variant_mx; break;
        case _language_italian: string_id = _string_id_gui__recommend_map_variant_it; break;
        case _language_korean: string_id = _string_id_gui__recommend_map_variant_kor; break;
        case _language_traditional_chinese: case _language_simplified_chinese: string_id = _string_id_gui__recommend_map_variant_cht; break;
        case _language_portuguese: string_id = _string_id_gui__recommend_map_variant_pt; break;
        default: string_id = _string_id_gui__recommend_map_variant_en; break;
        }
    }
    else if (category == _saved_game_film)
    {
        switch (language)
        {
        case _language_japanese: string_id = _string_id_gui__recommend_film_jpn; break;
        case _language_german: string_id = _string_id_gui__recommend_film_de; break;
        case _language_french: string_id = _string_id_gui__recommend_film_fr; break;
        case _language_spanish: string_id = _string_id_gui__recommend_film_es; break;
        case _language_mexican_spanish: string_id = _string_id_gui__recommend_film_mx; break;
        case _language_italian: string_id = _string_id_gui__recommend_film_it; break;
        case _language_korean: string_id = _string_id_gui__recommend_film_kor; break;
        case _language_traditional_chinese: case _language_simplified_chinese: string_id = _string_id_gui__recommend_film_cht; break;
        case _language_portuguese: string_id = _string_id_gui__recommend_film_pt; break;
        default: string_id = _string_id_gui__recommend_film_en; break;
        }
    }
    else if (category == _saved_game_film_clip)
    {
        switch (language)
        {
        case _language_japanese: string_id = _string_id_gui__recommend_film_clip_jpn; break;
        case _language_german: string_id = _string_id_gui__recommend_film_clip_de; break;
        case _language_french: string_id = _string_id_gui__recommend_film_clip_fr; break;
        case _language_spanish: string_id = _string_id_gui__recommend_film_clip_es; break;
        case _language_mexican_spanish: string_id = _string_id_gui__recommend_film_clip_mx; break;
        case _language_italian: string_id = _string_id_gui__recommend_film_clip_it; break;
        case _language_korean: string_id = _string_id_gui__recommend_film_clip_kor; break;
        case _language_traditional_chinese: case _language_simplified_chinese: string_id = _string_id_gui__recommend_film_clip_cht; break;
        case _language_portuguese: string_id = _string_id_gui__recommend_film_clip_pt; break;
        default: string_id = _string_id_gui__recommend_film_clip_en; break;
        }
    }
    else if (category == _saved_game_screen_shot)
    {
        switch (language)
        {
        case _language_japanese: string_id = _string_id_gui__recommend_screenshot_jpn; break;
        case _language_german: string_id = _string_id_gui__recommend_screenshot_de; break;
        case _language_french: string_id = _string_id_gui__recommend_screenshot_fr; break;
        case _language_spanish: string_id = _string_id_gui__recommend_screenshot_es; break;
        case _language_mexican_spanish: string_id = _string_id_gui__recommend_screenshot_mx; break;
        case _language_italian: string_id = _string_id_gui__recommend_screenshot_it; break;
        case _language_korean: string_id = _string_id_gui__recommend_screenshot_kor; break;
        case _language_traditional_chinese: case _language_simplified_chinese: string_id = _string_id_gui__recommend_screenshot_cht; break;
        case _language_portuguese: string_id = _string_id_gui__recommend_screenshot_pt; break;
        default: string_id = _string_id_gui__recommend_screenshot_en; break;
        }
    }
    else
        string_id = -1;
    if (string_id != -1)
        result = source->get_string_by_string_id(string_id, (c_static_wchar_string<1024> *)text);
    return result;
}

// @address 0x3b44f8 ?online_guide_show_file_share_recommendation@@YAXW4e_controller_index@@_KJPBDPBUs_service_record_identity@@PBUs_custom_message_text@@@Z

// @address 0x4ccdf8 gui_start_menu_hq_service_record_file_share_item_selected_recommend_file
extern "C" void gui_start_menu_hq_service_record_file_share_item_selected_recommend_file(c_gui_start_menu_hq_service_record_file_share_item_selected *screen)
{
    c_gui_screen_widget *source =
        (c_gui_screen_widget *)screen;
    struct {
        wchar_t value[256];
        wchar_t key[1024];
        wchar_t item_key[1024];
        wchar_t name[256];
        wchar_t title[256];
        wchar_t description[256];
    } l;
    l.key[0] = 0;
    e_language language = get_current_language();
    if (file_share_item_selected_get_category_text(source, language, (e_saved_game_file_type)screen->m_file_share_slot.description.metadata.file_type, l.key))
    {
        l.name[0] = 0;
        l.title[0] = 0;
        l.description[0] = 0;
        s_file_share_localized_name entries[12];
        if (screen->set_string_with_substitute(
                _string_id_gui__recommend_file_title,
                (e_saved_game_file_type)screen->m_file_share_slot.description.metadata.file_type, l.key,
                (c_static_wchar_string<256> *)l.name) &&
            screen->set_string_with_substitute(
                _string_id_gui__recommend_file_player_message,
                (e_saved_game_file_type)screen->m_file_share_slot.description.metadata.file_type, l.key,
                (c_static_wchar_string<256> *)l.description))
        {
            ((c_static_wchar_string<256> *)l.title)
                ->print(k_file_share_recommendation_title_format, screen->m_file_share_slot.description.metadata.display_name,
                    l.key);
            long i = _language_english;
            s_file_share_localized_name *entry = entries;
            for (; i < k_language_count; i++)
            {
                l.item_key[0] = 0;
                if (file_share_item_selected_get_category_text(source, i,
                    (e_saved_game_file_type)screen->m_file_share_slot.description.metadata.file_type, l.item_key))
                {
                    l.value[0] = 0;
                    long id;
                    switch (i)
                    {
                    case _language_japanese: id = _string_id_gui__recommend_file_view_file_jpn; break;
                    case _language_german: id = _string_id_gui__recommend_file_view_file_de; break;
                    case _language_french: id = _string_id_gui__recommend_file_view_file_fr; break;
                    case _language_spanish: id = _string_id_gui__recommend_file_view_file_es; break;
                    case _language_mexican_spanish: id = _string_id_gui__recommend_file_view_file_mx; break;
                    case _language_italian: id = _string_id_gui__recommend_file_view_file_it; break;
                    case _language_korean: id = _string_id_gui__recommend_file_view_file_kor; break;
                    case _language_traditional_chinese: case _language_simplified_chinese: id = _string_id_gui__recommend_file_view_file_cht; break;
                    case _language_portuguese: id = _string_id_gui__recommend_file_view_file_pt; break;
                    default: id = _string_id_gui__recommend_file_view_file_en; break;
                    }
                    if (screen->set_string_with_substitute( id, (e_saved_game_file_type)screen->m_file_share_slot.description.metadata.file_type, l.item_key,
                            (c_static_wchar_string<256> *)l.value))
                    {
                        entry->language = i;
                        entry->text.set(l.value);
                    }
                    else
                        entry->language = -1;
                    entry++;
                }
            }
            e_controller_index controller = ((c_gui_widget *)screen)->get_any_responding_controller();
            online_guide_show_file_share_recommendation(controller,
                screen->m_share_xuid, screen->m_slot_index, screen->m_file_share_slot.server_identifier,
                &screen->m_identity.identity, (const s_custom_message_text *)l.name);
        }
    }
}


// @address 0x52230 ??_7c_load_screenshots_file_share_previewer_screen_message@@6B@
// @address 0x49a518 ??0c_load_screen_message@@QAA@JW4e_controller_index@@W4e_window_index@@J@Z
// @address 0x1f88a8 ?saved_game_file_type_to_game_content_type@@YA?AW4e_game_content_type@@W4e_saved_game_file_type@@@Z
// @address 0x295638 ?find_content_item_index_from_name_and_type@c_content_catalogue@@QAAJPB_WW4e_game_content_type@@@Z

// @address 0x3d2738 ?update@c_online_files_deleter@@QAAXXZ
// @address 0x9af20 ?is_signed_in_to_live@c_controller_interface@@QBA_NXZ
// @address 0x9a698 ?is_guest@c_controller_interface@@QBA_NXZ

static __forceinline bool file_share_item_selected_online(e_controller_index controller)
{
    bool result = false;
    if (content_file_share_enabled())
        result = controller_get(controller)->is_signed_in_to_live() && !controller_get(controller)->is_guest();
    return result;
}

static __forceinline void file_share_selected_screen_dismiss(c_gui_start_menu_hq_service_record_file_share_item_selected *screen)
{
    screen->m_prepare_to_download_state = c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_none;
    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}

static __forceinline wchar_t *file_share_item_selected_ustrncpy(wchar_t *dest, const wchar_t *source, long count)
{
    for (long index = 0; index <= count; ++index) {
        if (!(dest[index] = *source))
            break;
        ++source;
    }
    return dest;
}
// @address 0x4cd528 gui_start_menu_hq_service_record_file_share_item_selected_update_prepare_to_download
extern "C" void gui_start_menu_hq_service_record_file_share_item_selected_update_prepare_to_download(c_gui_start_menu_hq_service_record_file_share_item_selected * screen)
{
    switch (screen->m_prepare_to_download_state)
    {
    case c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_waiting_on_vkeyboard:
    {
        if (!screen->m_keyboard_task || screen->m_keyboard_task->busy()) return;
        if (screen->m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded)
        {
            file_share_item_selected_ustrncpy(screen->m_requested_display_name, screen->m_keyboard_task->m_result_text_buffer, 16);
            screen->m_prepare_to_download_state = c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_download_running;
        }
        else screen->m_prepare_to_download_state = c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_none;
        screen->m_keyboard_task->reset();
        screen->m_keyboard_task->m_controller_index = k_no_controller;
        return;
    }
    case c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_preview_running:
    {
        s_online_file_description description = screen->m_file_share_slot.description;
        description.overwrite_if_needed = false;
        file_share_item_selected_ustrncpy(description.metadata.display_name, screen->m_requested_display_name, 16);
        description.task_owner = screen->m_owner_xuid;
        void *memory = user_interface_malloc_tracked(sizeof(c_load_screenshots_file_share_previewer_screen_message), 0, 0);
        if (memory)
        {
            long name = screen->m_name;
            e_controller_index active = screen->get_any_responding_controller();
            c_load_screenshots_file_share_previewer_screen_message *load = new (memory)
                c_load_screenshots_file_share_previewer_screen_message(active, screen->get_render_window(), name,
                screen->m_owner_xuid, screen->m_share_xuid, screen->m_slot_index, &description, screen->m_file_share_slot.server_identifier);
            load->m_parent_screen_index = screen->get_parent_screen()->get_screen_index();
            ::user_interface_messaging_post(load);
        }
        file_share_selected_screen_dismiss(screen);
        return;
    }
    case c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_download_running:
    {
        e_saved_game_file_type file_type = (e_saved_game_file_type)screen->m_file_share_slot.description.metadata.file_type;
        e_game_content_type type = saved_game_file_type_to_game_content_type(file_type);
        e_controller_index controller = screen->get_any_responding_controller();
        bool exists = false;
        if (type != _game_content_type_unknown)
            exists = content_catalogues().user_catalogues[controller]
                         .find_content_item_index_from_name_and_type(screen->m_requested_display_name, type) != -1;
        if (exists)
        {
            void *memory = user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), 0, 0);
            if (memory)
            {
                long name = screen->m_name;
                e_controller_index active = screen->get_any_responding_controller();
                c_load_dialog_screen_message *dialog = new (memory) c_load_dialog_screen_message(active,
                    screen->get_render_window(), name, _string_id_gui_dialog__file_share_name_conflict, name);
                if (dialog) { dialog->m_parent_screen_index = screen->get_screen_index(); ::user_interface_messaging_post(dialog); screen->m_prepare_to_download_state = c_gui_start_menu_hq_service_record_file_share_item_selected::_prepare_to_download_state_waiting_on_dialog; }
            }
            return;
        }
        s_online_file_description description = screen->m_file_share_slot.description;
        description.overwrite_if_needed = false;
        file_share_item_selected_ustrncpy(description.metadata.display_name, screen->m_requested_display_name, 16);
        unsigned __int64 requester;
        XNetRandom((unsigned char *)&requester, 8);
        description.metadata.unique_id = requester;
        description.task_owner = screen->m_owner_xuid;
        c_online_file_manager::get()->enqueue_for_transfer(_queued_work_item_type_download, &description, "", screen->m_file_share_slot.server_identifier,
            screen->m_owner_xuid, screen->m_share_xuid, screen->m_slot_index, false);
        file_share_selected_screen_dismiss(screen);
        return;
    }
    default: return;
    }
}

// @address 0x4cc338
void c_gui_start_menu_hq_service_record_file_share_item_selected::update(unsigned long current_milliseconds)
{
    gui_screen_widget_update(this, current_milliseconds);
    c_gui_text_widget *text = get_child_text_widget(_string_id_global__title);
    if (text)
        text->set_text(m_file_share_slot.description.metadata.display_name);

    m_deleter.update();

    if (m_deletion_running)
    {
        c_gui_screen_widget *child = static_cast<c_gui_screen_widget *>(get_child_widget(_gui_screen, _string_id_gui__in_progress));
        if (m_deleter.m_request_cookie != 0)
        {
            if (!child)
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_in_progress_screen_message), 0, 0);
                c_load_in_progress_screen_message *message = memory
                    ? new (memory) c_load_in_progress_screen_message(k_any_controller, _console_window,
                        _string_id_gui__file_share_deleting_title, _string_id_gui__file_share_deleting_message)
                    : 0;
                if (message)
                {
                    message->set_parent_screen_index(m_screen_index);
                    ::user_interface_messaging_post(message);
                }
            }
        }
        else
        {
            if (child)
                child->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            c_online_file_manager *manager = c_online_file_manager::get();
            manager->m_upload_directory_dirty = false;
            manager->m_active_transfer_tracker.m_need_refresh = true;
            manager->m_active_transfer_tracker.m_file_share_changed_dirty_token++;
            transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            m_deletion_running = false;
        }
    }

    long state = m_prepare_to_download_state;
    if ((state == _prepare_to_download_state_enumerating_friends_for_download || state == _prepare_to_download_state_enumerating_friends_for_preview) && !m_friends_enumerator.busy())
    {
        bool was_upload = state == _prepare_to_download_state_enumerating_friends_for_preview;
        m_prepare_to_download_state = _prepare_to_download_state_none;
        c_gui_screen_widget *child = static_cast<c_gui_screen_widget *>(get_child_widget(_gui_screen, _string_id_gui__in_progress));
        if (child)
            child->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
        if (m_friends_enumerator.get_task_state() != _overlapped_task_state_succeeded)
        {
            g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__content_download_friends_check_failed, 0, 0, m_friends_enumerator.get_controller_index(), false, true);
        }
        else
        {
            bool found = false;
            XONLINE_FRIEND record;
            unsigned long count = m_friends_enumerator.get_friends_count();
            for (unsigned long index = 0; index < count; ++index)
            {
                record = *m_friends_enumerator.get_friend(index);
                // skip pending friend requests
                bool sent_request = (record.dwFriendState & XONLINE_FRIENDSTATE_FLAG_SENTREQUEST) != 0;
                bool received_request = (record.dwFriendState & XONLINE_FRIENDSTATE_FLAG_RECEIVEDREQUEST) != 0;
                if (record.xuid == m_share_xuid && !sent_request && !received_request)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                file_share_item_selected_ustrncpy(m_requested_display_name, m_file_share_slot.description.metadata.display_name, 16);
                m_prepare_to_download_state = was_upload ? _prepare_to_download_state_preview_running : _prepare_to_download_state_download_running;
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            }
            else
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__content_download_restricted_to_friends, 0, 0, m_friends_enumerator.get_controller_index(), false, true);
            }
        }
        m_friends_enumerator.reset();
    }

    gui_start_menu_hq_service_record_file_share_item_selected_update_prepare_to_download(this);

    bool online = file_share_item_selected_online(get_any_responding_controller());
    if (!online)
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}
