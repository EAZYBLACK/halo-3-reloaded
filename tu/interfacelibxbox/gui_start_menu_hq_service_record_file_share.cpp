// interfacelibxbox/gui_start_menu_hq_service_record_file_share.obj: from the records 0x492858 0x4aeaa0 0x4aee50 0x4af8c8 0x4af8f8 0x4af930 0x4af9e8 0x4af9f0 0x4afb30 0x4afd08 0x4afd68 0x4afe88 0x4affd8 0x4b0060 0x4b03f0 0x4b04d8 0x4b0510 0x4b0ca0 0x4b0da0 0x4b1278 0x4b1508 0x4b1790 0x4b18e0 0x4b1930 0x4b1ee0 0x4b1f50 0x4b1fd0 0x4b2068 0x4b2110 0x4b21b8 0x4b2260
#include "interface/c_gui_screen_widget.h"
#include "saved_games/saved_game_item_metadata.h"
#include "saved_games/saved_game_files.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "interface/c_player_marketplace.h"
// @flags /TP /O2 /Oc
#include "interface/gui_widget_tree.h"
#include "interface/user_interface_utilities.h"
#include <stddef.h>
#include "interface/custom_map_image_types.h"
#include "math/real_math_types.h"
#include "shell/shell.h"
#include "game/game_types.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_animation_transform.h"
#include "memory/static_arrays.h"
#include "multithreading/synchronization.h"
#include "multithreading/critical_section_scope.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "text/font_cache.h"
#include "interface/gui_screens/start_menu/panes/settings/start_menu_settings.h"
#include "interface/c_controller.h"
#include "interface/controller_types.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share_choose_category.h"
#include "interface/user_interface_messages.h"
#include "interface/c_gui_list_widget.h"
#include "interface/ui_allocation_marker_types.h"
#include "interface/c_gui_widget.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/c_gui_text_widget.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share_item_selected.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share.h"
#include "networking/online/online_files.h"
#include "networking/online/online_file_work_item_types.h"
#include "interface/user_interface_allocation.h"
#include "interface/user_interface_sound_effect_types.h"
#include "interface/game_tag_parser.h"
#include "interface/c_gui_list_item_widget.h"
#include "cseries/cseries.h"
#include "interface/gui_start_menu_hq_service_record_file_share_externs.h"
#include "tag_files/string_ids.h"
class c_gui_data;
// @address 0x49b620 ?user_interface_get_bytes_size_string@@YA_NJPAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x9a3c0 ?ustrnzcpy@@YAPA_WPA_WPB_WJ@Z
// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z
// @address 0x947d0 ?internal_critical_section_leave@@YAXJ@Z
// @address 0x49bfd0 ?print@?$c_static_wchar_string@$0EAA@@@QAAPB_WPB_WZZ
// @address 0x3d1bf0 ?get_transfer_status_by_slot@c_online_files_active_transfer_tracker@@QBA_N_KJPAUs_queued_work_item_status@@@Z
// @address 0x49e1d8 ?add_game_tag_parser@c_gui_screen_widget@@IAAXPAVc_game_tag_parser@@@Z
// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x49e720 ?parse_tag@c_magic_string_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x49e790 ?get_magic_string@c_magic_string_game_tag_parser@@UAA_NPA_WJ@Z
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x49c238 ?user_interface_free@@YAXPBX@Z
// @address 0x4c7cd0 ?get_string_id_value@c_gui_file_share_slots_datasource@@UAA_NJJPAJ@Z
// @address 0x4c7830 ?get_current_item_count_internal@c_gui_file_share_slots_datasource@@MAAJXZ
// @address 0x4c7710 ?apply_initial_state@c_load_file_share_choose_category_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
// @address 0x4c7740 ?apply_initial_state@c_load_file_share_choose_item_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
// @address 0x4c7978 ?update@c_gui_file_share_slots_datasource@@UAAXXZ
// @address 0x4c7778 ?apply_initial_state@c_load_file_share_item_selected_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
// @address 0x4c7ea8 ?initialize@c_gui_start_menu_hq_service_record_file_share@@UAAXXZ
// @address 0x4c8238 ?initialize_datasource@c_gui_start_menu_hq_service_record_file_share@@UAAXXZ
// @address 0x4c9eb0 parse_xml_current_progress
// @address 0x49c2b8 ??0c_gui_screen_widget@@QAA@J@Z
// @address 0x49c600 ?dispose@c_gui_screen_widget@@UAAXXZ
// @address 0x4a9ab8 ?set_map_image@c_gui_custom_bitmap_widget@@QAAXW4e_custom_map_image_type@@W4e_map_id@@_N@Z
// @address 0x3d1ca8 ?stop@c_online_files_enumerator@@QAAXXZ
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x4a0b10 ?set_visible@c_gui_widget@@QAAX_N@Z
// @address 0x4a2408 ?set_full_animation_state@c_gui_widget@@QAAXPBUs_animation_transform@@_N@Z

#include "saved_games/saved_game_file_types.h"

// A slot holds either an enumerated file description or an active transfer.
typedef char file_share_slot_size[(sizeof(s_gui_file_share_slot) == 0x130) ? 1 : -1];
typedef char file_share_slot_transfer_offset[(offsetof(s_gui_file_share_slot, transfer) == 8) ? 1 : -1];
typedef char file_share_slot_transfer_state_offset[(offsetof(s_gui_file_share_slot, transfer) + offsetof(s_queued_work_item_status, status_state) == 0x11c) ? 1 : -1];

#include "networking/online/online_file_manager.h"



#include "networking/online/online_files_enumerator.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "cache/critical_sections_types.h"
typedef s_file_share_slot s_file_share_enumerator_slot;



class c_online_file_manager;


extern "C" {





// @address 0x51cc8 ??_7c_gui_start_menu_hq_service_record_file_share@@6B@
// @address 0x4a91a8 ??_Ec_gui_start_menu_hq_service_record_file_share@@UAAPAXI@Z
// @address 0x4a91a8 ??_Gc_gui_start_menu_hq_service_record_file_share@@UAAPAXI@Z
// @address 0x51dd8 ??_7c_gui_file_share_slots_datasource@@6B@




}


#include "interface/gui_data.h"
class c_gui_file_share_slots_datasource;


#include "interface/gui_file_share_screen_messages.h"





#include "interface/game_tag_parser.h"







#include "interface/gui_widget.h"

#include "interface/c_gui_list_item_widget.h"





#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"

#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/service_record_pane.h"



#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/gui_start_menu_hq_service_record_file_share_choose_item.h"





// @address 0x51bb8 ??_7c_gui_start_menu_hq_service_record_insignia_datasource@@6B@
// @address 0x5040a8 ??_Gc_gui_start_menu_hq_service_record_insignia_datasource@@UAAPAXI@Z
// @address 0x5040a8 ??_Ec_gui_start_menu_hq_service_record_insignia_datasource@@UAAPAXI@Z

#include <new>



#include <string.h>



#include "interface/gui_custom_bitmap_widget.h"
#include "multithreading/synchronization_types.h"
#include "multithreading/synchronization_runtime.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers_item_selected.h"
#include "interface/user_interface_error_manager.h"

static __forceinline void gui_start_menu_hq_service_record_file_share_start_enumerator(
    s_file_share_enumerator_state *enumerator, unsigned __int64 owner_xuid, unsigned __int64 target_xuid)
{
    enumerator->m_user_xuid = owner_xuid;
    enumerator->m_request_result = _network_http_request_result_pending;
    enumerator->m_quota_bytes = 0;
    enumerator->m_quota_slots = 0;
    enumerator->m_share_xuid = target_xuid;
    enumerator->m_visible_slots = 0;
    enumerator->started = true;
}


// @address 0x4a9b38 gui_custom_bitmap_widget_set_map_image_from_metadata_datasource
extern "C" void gui_custom_bitmap_widget_set_map_image_from_metadata_datasource(c_gui_custom_bitmap_widget *widget, c_gui_data *datasource, long element_handle, long use_compressed_format)
{
    bool loaded = false;
    long map_id;
    long kind;
    if (element_handle >= 0 && element_handle < datasource->get_current_item_count() &&
        datasource->get_integer_value(element_handle, _string_id_gui__map_id, &map_id) &&
        datasource->get_integer_value(element_handle, _string_id_gui__type, &kind))
    {
        e_custom_map_image_type type = _custom_map_image_type_none;
        switch ((unsigned long)kind)
        {
        case _custom_map_image_type_normal:
            type = _custom_map_image_type_film;
            break;
        case _custom_map_image_type_small:
            type = _custom_map_image_type_film_clip;
            break;
        case _custom_map_image_type_variant:
            type = _custom_map_image_type_variant;
            break;
        }
        if (type != _custom_map_image_type_none)
        {
            widget->set_map_image(type, (e_map_id)map_id, true);
            loaded = true;
        }
    }
    if (!loaded)
        memset(widget->m_desired_async_file_to_display, 0, sizeof(widget->m_desired_async_file_to_display));
}

// @address 0x4c6878 ?get_column_names@c_gui_start_menu_hq_service_record_insignia_datasource@@UAAXQAJPAJ@Z
void c_gui_start_menu_hq_service_record_insignia_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[*column_count] = _string_id_global__name;
    ++*column_count;
    column_names[*column_count] = _string_id_global__image;
    ++*column_count;
    column_names[*column_count] = _string_id_global__title;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__message;
    ++*column_count;
    column_names[*column_count] = _string_id_global__enabled;
    ++*column_count;
}

// @address 0x4c6c28 ?initialize_datasource@c_gui_start_menu_hq_service_record_pane@@UAAXXZ
void c_gui_start_menu_hq_service_record_pane::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    c_gui_data *training = find_data(_string_id_gui__insignia_training, 0);
    c_gui_data *spartan = find_data(_string_id_gui__insignia_spartan, 0);
    c_gui_data *officer = find_data(_string_id_gui__insignia_officer, 0);
    c_gui_data *campaign = find_data(_string_id_gui__insignia_campaign, 0);
    if (training && spartan && officer && campaign)
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_start_menu_hq_service_record_insignia_datasource), 0, 0);
        if (memory != 0)
        {
            c_gui_start_menu_hq_service_record_insignia_datasource *datasource = new (memory) c_gui_start_menu_hq_service_record_insignia_datasource(training, spartan, officer, campaign);
            if (datasource->initialize(_string_id_gui__insignia_data))
            {
                m_datasource[m_datasource_count] = datasource;
                m_datasource_count++;
                return;
            }
            datasource->~c_gui_start_menu_hq_service_record_insignia_datasource();
            user_interface_free(datasource);
        }
    }
}

void c_load_file_share_choose_category_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    // match: 0x4c7710: __restrict lets the four message loads hoist above the screen stores
    c_gui_start_menu_hq_service_record_file_share_choose_category *__restrict destination =
        (c_gui_start_menu_hq_service_record_file_share_choose_category *)screen_widget;
    destination->m_quota_total = m_quota_total;
    destination->m_quota_used = m_quota_used;
    destination->m_slot_index = m_slot_index;
    destination->m_share_xuid = m_share_xuid;
    destination->m_user_xuid = m_user_xuid;
}

void c_load_file_share_choose_item_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    ((c_gui_start_menu_hq_service_record_file_share_choose_item *)screen_widget)->setup(m_user_xuid, m_share_xuid,
        m_slot_index, m_quota_used, m_quota_total, (e_saved_game_file_type)m_item_type);
}

void c_load_file_share_item_selected_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
    // match: 0x4c7778: __restrict lets the message loads hoist above the screen stores
    c_gui_start_menu_hq_service_record_file_share_item_selected *__restrict destination =
        (c_gui_start_menu_hq_service_record_file_share_item_selected *)screen_widget;
    destination->m_slot_index = m_slot_index;
    destination->m_share_xuid = m_share_xuid;
    destination->m_owner_xuid = m_owner_xuid;
    memcpy(&destination->m_file_share_slot, &m_file_share_slot, sizeof(m_file_share_slot));
    destination->m_identity.identity = m_service_record_identity;
}

long c_gui_file_share_slots_datasource::get_current_item_count_internal()
{
    return m_slot_count;
}

// @address 0x4c7838 ?get_column_names@c_gui_file_share_slots_datasource@@UAAXQAJPAJ@Z
void c_gui_file_share_slots_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[*column_count] = _string_id_global__name;
    ++*column_count;
    column_names[*column_count] = _string_id_global__description;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__author;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__filename;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__size;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__date;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__type;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__game_engine_index;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__map_id;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__bnet_pro;
    ++*column_count;
    column_names[*column_count] = _string_id_gui__bnet_pro_important;
    ++*column_count;
}

void c_gui_file_share_slots_datasource::update()
{
    if (!m_enumerator->is_busy())
    {
        m_slot_count = 0;
        for (long slot_index = 0; slot_index < m_enumerator->get_quota_slot_count(); ++slot_index)
        {
            const s_file_share_enumerator_slot *enumerator_slot = m_enumerator->get_file_share_slot(slot_index);
            m_slots[m_slot_count].state = _file_share_slot_state_none;
            if ((&((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker)
                    ->get_transfer_status_by_slot(
                        m_enumerator->get_file_share_xuid(), slot_index, &m_slots[m_slot_count].transfer))
            {
                m_slots[m_slot_count].state = _file_share_slot_state_partial;
            }
            else if (enumerator_slot && enumerator_slot->file_state == _file_share_slot_state_ready)
            {
                m_slots[m_slot_count].state = _file_share_slot_state_ready;
                m_slots[m_slot_count].file = enumerator_slot->description;
            }
            ++m_slot_count;
        }
        if (m_is_owner && m_slot_count > 0)
        {
            c_player_marketplace *marketplace = &g_player_marketplace[m_controller_index];
            g_player_marketplace[m_controller_index].m_controller_index = (e_controller_index)m_controller_index;
            if (marketplace->m_subscription_info_valid)
            {
                bool is_local = marketplace->m_subscription_status == c_player_marketplace::_subscription_status_subscribed;
                bool is_online = !marketplace->m_purchase_attempted_this_session && marketplace->m_subscription_next_offer_id != 0;
                if (is_local || is_online)
                {
                    m_slots[m_slot_count].state = _file_share_slot_state_invalid;
                    ++m_slot_count;
                }
            }
        }
    }
}



// @address 0x4c7b50 ?get_text_value@c_gui_file_share_slots_datasource@@UAA_NJJPAV?$c_static_wchar_string@$0EAA@@@@Z
bool c_gui_file_share_slots_datasource::get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *buffer)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_slot_count)
    {
        const s_gui_file_share_slot *slot = &m_slots[element_handle];
        if (slot->state == _file_share_slot_state_partial)
            result = (&slot->transfer.description.metadata)->get_metadata_text(value_name, buffer);
        else if (slot->state == _file_share_slot_state_ready)
            result = (&slot->file.metadata)->get_metadata_text(value_name, buffer);
    }
    return result;
}



// @address 0x4c7bb0 ?get_integer_value@c_gui_file_share_slots_datasource@@UAA_NJJPAJ@Z
bool c_gui_file_share_slots_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_slot_count)
    {
        const s_gui_file_share_slot *slot = &m_slots[element_handle];
        switch (value_name)
        {
        case _string_id_gui__item:
            *value = element_handle + 1;
            result = true;
            break;
        case _string_id_gui__status:
            if (slot->state == _file_share_slot_state_partial)
            {
                *value = slot->transfer.status_state;
                result = true;
            }
            break;
        case _string_id_gui__bnet_pro:
            *value = slot->state == _file_share_slot_state_invalid;
            result = true;
            break;
        case _string_id_gui__bnet_pro_important:
        {
            long controller_index = m_controller_index;
            g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
            *value = slot->state == _file_share_slot_state_invalid && g_player_marketplace[controller_index].m_subscription_status == c_player_marketplace::_subscription_status_subscribed_renew;
            result = true;
            break;
        }
        default:
            if (slot->state == _file_share_slot_state_partial)
                result = saved_game_item_metadata_get_metadata_integer(&slot->transfer.description.metadata, value_name, value);
            else if (slot->state == _file_share_slot_state_ready)
                result = saved_game_item_metadata_get_metadata_integer(&slot->file.metadata, value_name, value);
            break;
        }
    }
    return result;
}

bool c_gui_file_share_slots_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < m_slot_count)
    {
        const s_gui_file_share_slot *slot = &m_slots[element_handle];
        if (value_name == _string_id_gui__status)
        {
            long type = slot->state;
            if (type == _file_share_slot_state_partial)
            {
                *value = -1;
                switch (slot->transfer.status_state)
                {
                case _queued_work_item_status_state_upload_queued: *value = _string_id_gui__upload_pending; break;
                case _queued_work_item_status_state_upload_compressing: *value = _string_id_gui__preparing_before_upload; break;
                case _queued_work_item_status_state_upload_compressed:
                case _queued_work_item_status_state_upload_uploading: *value = _string_id_gui__uploading; break;
                case _queued_work_item_status_state_download_queued: *value = _string_id_gui__download_pending; break;
                case _queued_work_item_status_state_download_downloading: *value = _string_id_gui__downloading; break;
                case _queued_work_item_status_state_download_downloaded:
                case _queued_work_item_status_state_download_decompressing: *value = _string_id_gui__preparing_after_download; break;
                }
                result = *value != -1;
            }
            else if (type == _file_share_slot_state_ready)
            {
                result = true;
                *value = _string_id_gui__download;
            }
            else if (type == _file_share_slot_state_invalid)
            {
                result = true;
                *value = _string_id_gui__bnet_pro_help;
            }
            else
            {
                result = true;
                *value = m_is_owner ? _string_id_gui__empty_owner : _string_id_gui__empty;
            }
        }
    }
    return result;
}

// @address 0x4c7e20 ??0c_gui_start_menu_hq_service_record_file_share@@QAA@J@Z
c_gui_start_menu_hq_service_record_file_share::c_gui_start_menu_hq_service_record_file_share(long name) :
    c_gui_start_menu_hq_service_record_pane(name)
{
    m_subscription_details_cookie = 0;
    m_reset_focus_on_refresh = false;
}

// @address 0x4d87f0 ?post_initialize@c_gui_start_menu_hq_service_record_file_share@@UAAXXZ
void c_gui_start_menu_hq_service_record_file_share::post_initialize()
{
    c_gui_screen_widget::post_initialize();
}

// @address 0x4cac88 ?create_bitmap_widget@c_gui_start_menu_hq_service_record_file_share@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_start_menu_hq_service_record_file_share::create_bitmap_widget(
    const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_global__map)
        return new(0, 0, _ui_allocation_marker_dummy) c_gui_custom_bitmap_widget();
    return new(0, 0, _ui_allocation_marker_dummy) c_gui_bitmap_widget();
}

// @address 0x4c9d20 ?handle_controller_input_message@c_gui_start_menu_hq_service_record_file_share@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_start_menu_hq_service_record_file_share::handle_controller_input_message(const c_controller_input_message *message)
{
    return c_start_menu_pane_screen_widget::handle_controller_input_message(message);
}

static bool parse_xml_bnet_pro_button(void *context, wchar_t *buffer, long buffer_length);
static bool parse_xml_bnet_pro_message(void *context, wchar_t *buffer, long buffer_length);
static bool parse_xml_file_share_user_name(void *context, wchar_t *buffer, long buffer_length);

void c_gui_start_menu_hq_service_record_file_share::initialize()
{
    m_owner_xuid = get_owner_xuid();
    if (m_name == _string_id_gui__start_menu_hq_service_record_file_share)
    {
        add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<quota-used", this, parse_xml_quota_used));
        add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<quota-total", this, parse_xml_quota_total));
        add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<quota-remaining", this, parse_xml_quota_remaining));
        add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
                c_magic_string_game_tag_parser(L"<current-progress", this, (bool (*)(void *, wchar_t *, long))parse_xml_current_progress));
        add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
                c_magic_string_game_tag_parser(L"<bnet-pro-button", this, parse_xml_bnet_pro_button));
        add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
                c_magic_string_game_tag_parser(L"<bnet-pro-message", this, parse_xml_bnet_pro_message));
        add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
                c_magic_string_game_tag_parser(L"<bnet-pro-help", this, parse_xml_file_share_user_name));
        m_share_xuid = m_target_player_xuid;
    }
    else if (m_name == _string_id_gui__start_menu_hq_service_record_file_share_bungie)
    {
        add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
                c_magic_string_game_tag_parser(L"<current-progress", this, (bool (*)(void *, wchar_t *, long))parse_xml_current_progress));
        m_share_xuid = -255;
    }

    if (m_owner_xuid && m_share_xuid)
    {
        gui_start_menu_hq_service_record_file_share_start_enumerator(
            &m_enumerator, m_owner_xuid, m_share_xuid);
    }
    else
    {
        transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
    }

    c_online_file_manager *manager = (c_online_file_manager *)(&g_online_file_manager);
    m_enumerator.m_active_transfer_token = manager->m_active_transfer_tracker.m_file_share_changed_dirty_token;
    e_controller_index controller_index = get_any_responding_controller();
    g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
    m_subscription_details_cookie = g_player_marketplace[controller_index].m_subscription_details_cookie;
    c_gui_start_menu_hq_service_record_pane::initialize();
}


static __forceinline void gui_start_menu_hq_service_record_file_share_update_stop_enumerator(s_file_share_enumerator_state *enumerator)
{
    ((c_online_files_enumerator *)enumerator)->stop();
    enumerator->m_quota_bytes = 0;
    enumerator->m_quota_slots = 0;
    enumerator->m_visible_slots = 0;
}

static __forceinline void gui_start_menu_hq_service_record_file_share_update_reset_enumerator(
    s_file_share_enumerator_state *enumerator, unsigned __int64 owner_xuid, unsigned __int64 target_xuid)
{
    enumerator->m_user_xuid = owner_xuid;
    enumerator->m_request_result = _network_http_request_result_pending;
    enumerator->m_quota_bytes = 0;
    enumerator->m_quota_slots = 0;
    enumerator->m_share_xuid = target_xuid;
    enumerator->m_visible_slots = 0;
}

// @address 0x4c8320 ?dispose@c_gui_start_menu_hq_service_record_file_share@@UAAXXZ
void c_gui_start_menu_hq_service_record_file_share::dispose()
{
    ((c_online_files_enumerator *)&m_enumerator)->stop();
    c_gui_screen_widget::dispose();
}

__forceinline c_gui_file_share_slots_datasource::c_gui_file_share_slots_datasource(
    c_online_files_enumerator *enumerator, long controller_index, bool show_quota)
    : m_enumerator(enumerator), m_controller_index(controller_index), m_slot_count(0), m_is_owner(show_quota)
{
}

void c_gui_start_menu_hq_service_record_file_share::initialize_datasource()
{
    c_gui_start_menu_hq_service_record_pane::initialize_datasource();
    void *storage = operator new(sizeof(c_gui_file_share_slots_datasource), 0, 0, _ui_allocation_marker_dummy);
    c_gui_file_share_slots_datasource *datasource = 0;
    if (storage)
    {
        long controller_index = get_any_responding_controller();
        bool show_quota = gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(this);
        datasource = new (storage) c_gui_file_share_slots_datasource(
            (c_online_files_enumerator *)&m_enumerator, controller_index, show_quota);
    }
    if (datasource)
    {
        if (((c_gui_data *)datasource)->initialize(_string_id_gui__slots))
        {
            m_datasource[m_datasource_count++] = (c_gui_data *)datasource;
            return;
        }
        ((c_gui_data *)datasource)->~c_gui_data();
        user_interface_free(datasource);
    }
}



// @address 0x4c8ae8 ?get_bnet_status_for_slot@c_gui_start_menu_hq_service_record_file_share@@AAAXPAVc_gui_list_widget@@JPA_N1@Z
void c_gui_start_menu_hq_service_record_file_share::get_bnet_status_for_slot(
    c_gui_list_widget *slots_list, long element_handle, bool *slot_for_bnet_pro, bool *slot_bnet_pro_important)
{
    c_gui_data *data = slots_list ? (slots_list)->get_data() : 0;
    if (slot_for_bnet_pro)
        *slot_for_bnet_pro = false;
    if (slot_bnet_pro_important)
        *slot_bnet_pro_important = false;
    if (data)
    {
        long first = 0;
        long second = 0;
        if (!data->get_integer_value(element_handle, _string_id_gui__bnet_pro, &first))
            return;
        if (!data->get_integer_value(element_handle, _string_id_gui__bnet_pro_important, &second))
            return;
        if (slot_for_bnet_pro)
            *slot_for_bnet_pro = first != 0;
        if (!slot_bnet_pro_important)
            return;
        *slot_bnet_pro_important = second != 0;
    }
}



static __forceinline bool gui_start_menu_hq_service_record_file_share_is_in_progress(long state)
{
    return state == _queued_work_item_status_state_upload_queued || state == _queued_work_item_status_state_upload_compressing || state == _queued_work_item_status_state_upload_compressed || state == _queued_work_item_status_state_upload_uploading;
}

static __forceinline void gui_start_menu_hq_service_record_file_share_set_child_flag(c_gui_widget *widget, e_gui_widget_type type, long name, bool value)
{
    c_gui_widget *child = widget->get_child_widget(type, name);
    if (child)
        gui_widget_set_use_alternate_ambient_state(child, value);
}

static __forceinline void gui_start_menu_hq_service_record_file_share_show_child(c_gui_widget *widget, e_gui_widget_type type, long name, bool visible)
{
    c_gui_widget *child = widget->get_child_widget(type, name);
    if (child)
        child->set_visible(visible);
}

// @address 0x4c8be8 ?update_slots@c_gui_start_menu_hq_service_record_file_share@@AAAXXZ
void c_gui_start_menu_hq_service_record_file_share::update_slots()
{
    c_gui_widget *list = get_child_widget(_gui_list, _string_id_gui__sidebar);
    if (!list)
        return;
    c_gui_data *data = ((c_gui_list_widget *)list)->get_data();
    if (!data)
        return;
    bool image_requested = false;
    s_queued_work_item_status status;
    for (c_gui_widget *item = gui_widget_get_first_child_widget_by_type(list, _gui_list_item); item; item = gui_widget_get_next_list_item_widget(item, true))
    {
        c_gui_custom_bitmap_widget *bitmap = (c_gui_custom_bitmap_widget *)item->get_child_widget(_gui_bitmap, _string_id_global__map);
        long element_handle = item->get_element_handle();
        const s_file_share_enumerator_slot *slot;
        if (element_handle != -1)
            slot = ((const c_online_files_enumerator *)&m_enumerator)->get_file_share_slot(element_handle);
        else
            slot = 0;
        bool transferring = slot &&
            (&((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker)
                ->get_transfer_status_by_slot(m_share_xuid, element_handle, &status);
        bool occupied = !transferring && slot && slot->file_state == _file_share_slot_state_ready;
        bool has_first = false;
        bool has_second = false;
        get_bnet_status_for_slot((c_gui_list_widget *)list, element_handle, &has_first, &has_second);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_gui__type, occupied && !has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_global__game_variant, occupied && !has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_global__map, occupied && !has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_gui__transfers, transferring && !has_first);
        long frame = transferring && gui_start_menu_hq_service_record_file_share_is_in_progress(status.status_state);
        c_gui_bitmap_widget *icon =
            (c_gui_bitmap_widget *)item->get_child_widget(_gui_bitmap, _string_id_gui__transfers);
        if (icon)
            icon->m_override_sprite_frame = frame;
        gui_start_menu_hq_service_record_file_share_set_child_flag(item, _gui_bitmap,
            _string_id_gui__transfers, transferring && status.status_state != _queued_work_item_status_state_upload_queued && status.status_state != _queued_work_item_status_state_download_queued);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap,
            _string_id_gui__background_color, !occupied && !transferring && !has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_gui__empty, !occupied && !transferring && !has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_text,
            _string_id_gui__item, !occupied && !transferring && !has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_text, _string_id_gui__bnet_pro_text, has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_gui__bnet_pro_background, has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_gui__bnet_pro_logo, has_first);
        gui_start_menu_hq_service_record_file_share_show_child(item, _gui_bitmap, _string_id_gui__bnet_pro_important, has_first && has_second);
        if (bitmap && !image_requested && bitmap->m_async_task_id == -1)
        {
            gui_custom_bitmap_widget_set_map_image_from_metadata_datasource(bitmap, data, element_handle, 1);
            image_requested = bitmap->m_async_task_id != -1;
        }
    }
}


// @address 0x4a0b10 ?set_visible@c_gui_widget@@QAAX_N@Z


// @address 0x4c90c0 gui_start_menu_hq_service_record_file_share_update_quota
extern "C" void gui_start_menu_hq_service_record_file_share_update_quota(c_gui_start_menu_hq_service_record_file_share *screen)
{
    bool quota_text_visible = false;
    bool quota_widget_value;
    int quota_bytes_remaining = 0;
    c_gui_widget *quota_widget;
    screen->m_quota_used = -1;
    screen->m_slots_used = 0;
    if (screen->m_enumerator.m_request_cookie == 0 && (unsigned char)gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(screen) != 0) {
        long *quota_slot_count = &((c_online_files_enumerator *)&screen->m_enumerator)->m_visible_slots;
        int slot_count = *quota_slot_count;
        int slot_index = 0;
        screen->m_quota_used = 0;
        if (slot_count > 0) {
            const s_file_share_enumerator_slot *file_share_slot = ((const c_online_files_enumerator *)&screen->m_enumerator)->m_online_files;
            do {
                if (slot_index >= 0 && (unsigned int)slot_index < 25 && file_share_slot != 0 && file_share_slot->file_state == _file_share_slot_state_ready) {
                    screen->m_quota_used = (&file_share_slot->description.metadata)->size_in_bytes + (unsigned long)screen->m_quota_used;
                    screen->m_slots_used = screen->m_slots_used + 1;
                }
                slot_index = slot_index + 1;
                file_share_slot = file_share_slot + 1;
            } while (slot_index < *quota_slot_count);
        }
        int transfer_index = 0;
        if (((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker.m_active_transfer_count > 0) {
            s_queued_work_item_status transfer_status;
            do {
                if ((&((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker)
                        ->get_transfer_status(transfer_index, &transfer_status))
                {
                    int transfer_uploading = transfer_status.status_state;
                    transfer_uploading = transfer_uploading == _queued_work_item_status_state_upload_queued || transfer_uploading == _queued_work_item_status_state_upload_compressing || transfer_uploading == _queued_work_item_status_state_upload_compressed || transfer_uploading == _queued_work_item_status_state_upload_uploading;
                    if ((unsigned int)(transfer_uploading & 255) != 0) {
                        screen->m_quota_used = transfer_status.description.metadata.size_in_bytes + (unsigned long)screen->m_quota_used;
                        screen->m_slots_used = screen->m_slots_used + 1;
                    }
                }
                transfer_index = transfer_index + 1;
            } while (transfer_index < ((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker.m_active_transfer_count);
        }
        quota_bytes_remaining = (int)(screen->m_enumerator.m_quota_bytes - (unsigned long)screen->m_quota_used);
    }
    if (screen->m_quota_used == -1 || screen->m_meets_file_share_requirements == 0 || (quota_widget_value = 1, screen->m_enumeration_failed != 0)) {
        quota_widget_value = 0;
    }
    quota_widget = screen->get_child_widget(_gui_bitmap, _string_id_gui__progress);
    if (quota_widget != 0) {
        quota_widget->set_visible(quota_widget_value);
    }
    if (screen->m_quota_used == -1 || screen->m_meets_file_share_requirements == 0 || (quota_widget_value = 1, screen->m_enumeration_failed != 0)) {
        quota_widget_value = 0;
    }
    quota_widget = screen->get_child_widget(_gui_bitmap, _string_id_gui__progress_border);
    if (quota_widget != 0) {
        quota_widget->set_visible(quota_widget_value);
    }
    quota_text_visible = false;
    if (screen->m_quota_used != -1 && screen->m_meets_file_share_requirements != 0 && screen->m_enumeration_failed == 0)
        quota_text_visible = true;
    quota_widget = screen->get_child_widget(_gui_text, _string_id_gui__quota_remaining);
    if (quota_widget != 0) {
        quota_widget->set_visible(quota_text_visible);
    }
    long quota_text_name = quota_bytes_remaining > 0 ? _string_id_gui__quota_remaining : _string_id_gui__no_quota_remaining;
    c_gui_text_widget *quota_text_widget = (c_gui_text_widget *)screen->get_child_widget(_gui_text, _string_id_gui__quota_remaining);
    if (quota_text_widget != 0) {
        quota_text_widget->set_text_from_string_id(screen, quota_text_name);
    }
}

// @address 0x4c95d8 ?update_render_state@c_gui_start_menu_hq_service_record_file_share@@UAAXK@Z

static __forceinline float c_gui_start_menu_hq_service_record_file_share_quota_ratio(const c_gui_start_menu_hq_service_record_file_share *screen)
{
    float ratio = 0.0f;
    if ((long)screen->m_enumerator.m_quota_bytes != 0)
        ratio = (float)screen->m_quota_used / (float)(long)screen->m_enumerator.m_quota_bytes;
    return ratio;
}

void c_gui_start_menu_hq_service_record_file_share::update_render_state(unsigned long current_milliseconds)
{
    c_gui_start_menu_hq_service_record_pane::update_render_state(current_milliseconds);
    c_gui_widget *quota_bar = get_child_widget(_gui_bitmap, _string_id_gui__progress);
    long quota_used = get_quota_used();
    if (quota_used != -1 && quota_bar)
    {
        float ratio = MIN(MAX(c_gui_start_menu_hq_service_record_file_share_quota_ratio(this), 0.0f), 1.0f);
        s_animation_transform state;
        memcpy(&state, quota_bar->get_animated_state(), sizeof(state));
        state.scale.i *= ratio;
        quota_bar->set_full_animation_state(&state, false);
        quota_bar->set_visible(ratio > 0.0f);
    }
}
#undef MIN
#undef MAX

// @address 0x4c9728 gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user
bool gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(void *screen)
{
    c_gui_start_menu_hq_service_record_file_share *file_share_screen = (c_gui_start_menu_hq_service_record_file_share *)screen;
    unsigned __int64 owner_xuid = file_share_screen->get_owner_xuid();
    return owner_xuid != 0 && owner_xuid == file_share_screen->m_share_xuid;
}

// @address 0x4c9d28 ?parse_xml_quota_used@@YA_NPAXPA_WJ@Z
bool parse_xml_quota_used(void *context, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    c_static_wchar_string<1024> string;
    c_gui_start_menu_hq_service_record_file_share *screen = (c_gui_start_menu_hq_service_record_file_share *)context;
    long quota_used = screen->get_quota_used();
    if (quota_used != -1 && user_interface_get_bytes_size_string(quota_used, &string))
    {
        string.copy_to(buffer, buffer_length);
        success = true;
    }
    return success;
}

// @address 0x4c9d98 ?parse_xml_quota_total@@YA_NPAXPA_WJ@Z
bool parse_xml_quota_total(void *context, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    c_static_wchar_string<1024> string;
    c_gui_start_menu_hq_service_record_file_share *screen = (c_gui_start_menu_hq_service_record_file_share *)context;
    long quota_total = screen->get_quota_total();
    if (quota_total != -1 && user_interface_get_bytes_size_string(quota_total, &string))
    {
        string.copy_to(buffer, buffer_length);
        success = true;
    }
    return success;
}

// @address 0x4c9e18 ?parse_xml_quota_remaining@@YA_NPAXPA_WJ@Z
bool parse_xml_quota_remaining(void *context, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    c_static_wchar_string<1024> string;
    c_gui_start_menu_hq_service_record_file_share *screen = (c_gui_start_menu_hq_service_record_file_share *)context;
    long quota_used = screen->get_quota_used();
    long quota_total = screen->get_quota_total();
    if (quota_total != -1 && quota_used != -1 && user_interface_get_bytes_size_string((quota_total - quota_used > 0) ? quota_total - quota_used : 0, &string))
    {
        string.copy_to(buffer, buffer_length);
        success = true;
    }
    return success;
}

extern "C" bool parse_xml_current_progress(void *context, wchar_t *buffer, unsigned long buffer_length)
{
    s_queued_work_item_status status;
    c_static_wchar_string<1024> text;

    c_online_file_manager *manager = (c_online_file_manager *)(&g_online_file_manager);
    if (manager->m_active_transfer_tracker.m_active_transfer_count > 0)
    {
        internal_critical_section_enter(k_crit_section_online_files);
        status = manager->m_active_transfer_tracker.m_active_transfers[0].status;
        internal_critical_section_leave(k_crit_section_online_files);
    }

    text.print(L"%d", (long)(status.progress_ratio * 100.0f));
    text.copy_to(buffer, buffer_length);
    return true;
}

// Post-March parsers (the March 2007 build has no bnet pro or file share user name tags): only initialize()
// registers them, for the <bnet-pro-button, <bnet-pro-message and <bnet-pro-help tags. Named by
// this file's parse_xml_<tag> convention.

// @address 0x4c9f58 ?parse_xml_bnet_pro_button@@YA_NPAXPA_WJ@Z
static bool parse_xml_bnet_pro_button(void *context, wchar_t *buffer, long buffer_length)
{
    unsigned int controller_index = ((c_gui_widget *)context)->get_any_responding_controller();
    bool success = false;
    if (controller_index <= _controller3 && g_controller_globals.controller[controller_index].in_use())
    {
        g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
        c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
        if (marketplace->m_subscription_info_valid)
        {
            c_static_wchar_string<256> name(marketplace->m_subscription_message[c_player_marketplace::_message_type_file_share_button].get_string());
            name.copy_to(buffer, buffer_length);
            success = true;
        }
    }
    return success;
}

// @address 0x4ca000 ?parse_xml_bnet_pro_message@@YA_NPAXPA_WJ@Z
static bool parse_xml_bnet_pro_message(void *context, wchar_t *buffer, long buffer_length)
{
    unsigned int controller_index = ((c_gui_widget *)context)->get_any_responding_controller();
    bool success = false;
    if (controller_index <= _controller3 && g_controller_globals.controller[controller_index].in_use())
    {
        g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
        c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
        if (marketplace->m_subscription_info_valid)
        {
            c_static_wchar_string<256> name(marketplace->m_subscription_message[c_player_marketplace::_message_type_file_share_message].get_string());
            name.copy_to(buffer, buffer_length);
            success = true;
        }
    }
    return success;
}

// @address 0x4ca0a8 ?parse_xml_file_share_user_name@@YA_NPAXPA_WJ@Z
static bool parse_xml_file_share_user_name(void *context, wchar_t *buffer, long buffer_length)
{
    unsigned int controller_index = ((c_gui_widget *)context)->get_any_responding_controller();
    bool success = false;
    if (controller_index <= _controller3 && g_controller_globals.controller[controller_index].in_use())
    {
        g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
        c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
        if (marketplace->m_subscription_info_valid)
        {
            c_static_wchar_string<256> name(marketplace->m_subscription_message[c_player_marketplace::_message_type_file_share_help].get_string());
            name.copy_to(buffer, buffer_length);
            success = true;
        }
    }
    return success;
}


static __forceinline void gui_start_menu_hq_service_record_file_share_set_child_visible(c_gui_widget *screen, e_gui_widget_type widget_type, long widget_name, bool visible)
{
    c_gui_widget *child = screen->get_child_widget(widget_type, widget_name);
    if (child)
        child->set_visible(visible);
}

// @address 0x4c9350 ?update_info_pane@c_gui_start_menu_hq_service_record_file_share@@AAAXXZ
void c_gui_start_menu_hq_service_record_file_share::update_info_pane()
{
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__sidebar);
    bool has_first = false;
    bool empty_slot = false;
    if (list)
    {
        long element_handle = (list)->get_focused_element_handle();
        const s_file_share_enumerator_slot *slot;
        if (element_handle != -1)
            slot = ((const c_online_files_enumerator *)&m_enumerator)->get_file_share_slot(element_handle);
        else
            slot = 0;
        s_queued_work_item_status status;
        bool transferring = slot &&
            (&((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker)
                ->get_transfer_status_by_slot(m_share_xuid, element_handle, &status);
        bool occupied = !transferring && slot && slot->file_state == _file_share_slot_state_ready;
        get_bnet_status_for_slot(list, element_handle, &has_first, 0);
        empty_slot = !occupied && !transferring && !has_first;
    }
    gui_start_menu_hq_service_record_file_share_set_child_visible(this, _gui_group, _string_id_gui__empty_owner,
        empty_slot && gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(this) && m_meets_file_share_requirements && !m_enumeration_failed);
    gui_start_menu_hq_service_record_file_share_set_child_visible(this, _gui_group, _string_id_gui__empty,
        empty_slot && !gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(this) && m_meets_file_share_requirements && !m_enumeration_failed);
    gui_start_menu_hq_service_record_file_share_set_child_visible(this, _gui_group, _string_id_gui__bnet_pro,
        has_first && m_meets_file_share_requirements && !m_enumeration_failed);
    gui_start_menu_hq_service_record_file_share_set_child_visible(this, _gui_group, _string_id_gui__file_info_block,
        !empty_slot && !has_first && m_meets_file_share_requirements && !m_enumeration_failed);
}



// @address 0x723574 RtlLeaveCriticalSection

static __forceinline void gui_start_menu_hq_service_record_file_share_critical_section_leave(long index)
{
    _InterlockedDecrement(&g_synch_globals.critical_section[index].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_section[index].critical_section);
}

static __forceinline long gui_start_menu_hq_service_record_file_share_find_transfer(
    const c_online_files_active_transfer_tracker *tracker, unsigned __int64 owner_xuid, long slot)
{
    long transfer_index = -1;
    internal_critical_section_enter(k_crit_section_online_files);
    for (long index = 0; index < tracker->m_active_transfer_count; index++)
    {
        if (tracker->m_active_transfers[index].status.share_identifier == owner_xuid && tracker->m_active_transfers[index].status.slot_index == slot)
        {
            transfer_index = index;
            break;
        }
    }
    gui_start_menu_hq_service_record_file_share_critical_section_leave(k_crit_section_online_files);
    return transfer_index;
}

static __forceinline const s_queued_work_item_status_tracker *gui_start_menu_hq_service_record_file_share_get_transfer(
    const c_online_files_active_transfer_tracker *tracker, long transfer_index)
{
    c_critical_section_scope lock(k_crit_section_online_files);
    return &tracker->m_active_transfers[transfer_index];
}

// @address 0x3d1b20 ?get_transfer_status@c_online_files_active_transfer_tracker@@QBA_NJPAUs_queued_work_item_status@@@Z
// @address 0x49a518 ??0c_load_screen_message@@QAA@JW4e_controller_index@@W4e_window_index@@J@Z


extern "C" {
// @address 0x51d94 ??_7c_load_file_share_choose_category_screen_message@@6B@
// @address 0x51da4 ??_7c_load_file_share_choose_item_screen_message@@6B@
// @address 0x51db4 ??_7c_load_file_share_item_selected_screen_message@@6B@
// @address 0x51dc4 ??_7c_load_transfers_item_selected_screen_message@@6B@
}



// @address 0x502888 ?handle_list_item_chosen@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z

// @address 0x4c9778 ?handle_list_item_chosen@c_gui_start_menu_hq_service_record_file_share@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_start_menu_hq_service_record_file_share::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    long element_handle = list_item_widget->get_element_handle();
    if (element_handle >= 0 && element_handle < 25 && list_name == _string_id_gui__sidebar)
    {
        const s_file_share_enumerator_slot *slot = ((const c_online_files_enumerator *)&m_enumerator)->get_file_share_slot(element_handle);
        long has_saved_film = 0;
        if (!datasource->get_integer_value(element_handle, _string_id_gui__bnet_pro, &has_saved_film))
            has_saved_film = 0;

        if (!has_saved_film)
        {
            const c_online_files_active_transfer_tracker *tracker = &((c_online_file_manager *)&g_online_file_manager)->m_active_transfer_tracker;
            long transfer_index = gui_start_menu_hq_service_record_file_share_find_transfer(tracker, m_share_xuid, element_handle);
            s_queued_work_item_status status;
            if (tracker->get_transfer_status(transfer_index, &status))
            {
                c_load_transfers_item_selected_screen_message *load_message = new(NULL, 0, _ui_allocation_marker_dummy)
                    c_load_transfers_item_selected_screen_message(message->get_controller(), get_render_window(), get_name(),
                        gui_start_menu_hq_service_record_file_share_get_transfer(tracker, transfer_index)->base_filename, &status, transfer_index == 0);
                if (load_message)
                {
                    load_message->set_parent_screen_index(get_screen_index());
                    user_interface_messaging_post(load_message);
                }
            }
            else if (slot && slot->file_state == _file_share_slot_state_ready)
            {
                c_load_file_share_item_selected_screen_message *load_message = new(NULL, 0, _ui_allocation_marker_dummy)
                    c_load_file_share_item_selected_screen_message(message->get_controller(), get_render_window(), get_name(),
                        m_owner_xuid, m_share_xuid, element_handle, slot, &m_service_record_identity);
                if (load_message)
                {
                    load_message->set_parent_screen_index(get_screen_index());
                    user_interface_messaging_post(load_message);
                }
            }
            else if (gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(this))
            {
                if (gui_start_menu_hq_service_record_file_share_user_meets_file_share_requirements_for_upload(message->get_controller()))
                {
                    if (m_quota_used < (long)m_enumerator.get_quota_byte_count() && m_slots_used < (long)m_enumerator.m_quota_slots)
                    {
                        if (get_alpha_is_internal_beta())
                        {
                            c_load_file_share_choose_item_screen_message *load_message = new(NULL, 0, _ui_allocation_marker_dummy)
                                c_load_file_share_choose_item_screen_message(message->get_controller(), get_render_window(), get_name(),
                                    m_owner_xuid, m_share_xuid, element_handle, m_quota_used, (long)m_enumerator.m_quota_bytes,
                                    _saved_game_campaign);
                            if (load_message)
                            {
                                load_message->set_parent_screen_index(get_screen_index());
                                user_interface_messaging_post(load_message);
                            }
                        }
                        else
                        {
                            c_load_file_share_choose_category_screen_message *load_message = new(NULL, 0, _ui_allocation_marker_dummy)
                                c_load_file_share_choose_category_screen_message(message->get_controller(), get_render_window(), get_name(),
                                    m_owner_xuid, m_share_xuid, element_handle, m_quota_used, (long)m_enumerator.m_quota_bytes);
                            if (load_message)
                            {
                                load_message->set_parent_screen_index(get_screen_index());
                                user_interface_messaging_post(load_message);
                            }
                        }
                    }
                    else
                    {
                        e_controller_index controller_index = get_any_responding_controller();
                        g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
                        c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
                        if (marketplace->m_subscription_info_valid)
                        {
                            c_static_wchar_string<1024> name(marketplace->m_subscription_message[c_player_marketplace::_message_type_over_quota_message].get_string());
                            if (name.length() > 0)
                                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__bnet_over_limit_custom_message, 0, name.m_string, message->get_controller(), false, true);
                        }
                        else
                            user_interface_play_sound(_ui_global_sound_effect_failure, m_definition.sound_override_reference_index);
                    }
                }
                else
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__file_share_upload_requires_gold_or_pro, 0, 0, message->get_controller(), false, true);
            }
            handled = true;
        }
        else
        {
            e_controller_index controller_index = get_any_responding_controller();
            g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
            c_player_marketplace *marketplace = &g_player_marketplace[controller_index];
            if (marketplace->m_subscription_info_valid)
            {
                if (!marketplace->m_purchase_attempted_this_session && marketplace->m_subscription_next_offer_id != 0)
                {
                    marketplace->show_purchase_ui(marketplace->m_subscription_next_offer_id);
                    handled = true;
                }
                else if (marketplace->m_subscription_status == c_player_marketplace::_subscription_status_subscribed)
                {
                    e_controller_index error_controller = get_any_responding_controller();
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__bnet_currently_subscribed_custom_message, 0, marketplace->m_subscription_info_valid ? marketplace->m_subscription_message[c_player_marketplace::_message_type_currently_subscribed_message].get_string() : 0,
                        error_controller, false, true);
                    handled = true;
                }
            }
        }
    }

    bool result;
    if (!handled)
    {
        result = false;
        bool quota_list = false;
        if (list_name == _string_id_gui__insignia_data)
            quota_list = true;
        if (!quota_list)
            return ((::c_start_menu_pane_screen_widget *)this)->c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    }
    else
        result = handled;
    return result;
}

// @address 0x4c8358 ?update@c_gui_start_menu_hq_service_record_file_share@@UAAXK@Z
void c_gui_start_menu_hq_service_record_file_share::update(unsigned long current_milliseconds)
{
    c_online_file_manager *manager = (c_online_file_manager *)&g_online_file_manager;
    long dirty_token = manager->m_active_transfer_tracker.m_file_share_changed_dirty_token;
    e_controller_index controller_index = get_any_responding_controller();
    g_player_marketplace[controller_index].m_controller_index = (e_controller_index)controller_index;
    long controller_state = g_player_marketplace[controller_index].m_subscription_details_cookie;
    c_gui_widget *preview_group = get_child_widget(_gui_group, _string_id_gui__file_info_block);
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__sidebar);
    c_gui_data *data = list ? list->get_data() : 0;
    long fallback;
    e_controller_index current_controller = get_any_responding_controller();
    m_meets_file_share_requirements = gui_start_menu_hq_service_record_file_share_user_meets_file_share_requirements(current_controller, &fallback);
    if (m_meets_file_share_requirements)
    {
        if (dirty_token != m_enumerator.m_active_transfer_token ||
            (gui_start_menu_hq_service_record_file_share_file_share_is_owned_by_current_user(this) && controller_state != m_subscription_details_cookie))
        {
            ((c_online_files_enumerator *)&m_enumerator)->stop();
            gui_start_menu_hq_service_record_file_share_update_reset_enumerator(&m_enumerator, m_owner_xuid, m_share_xuid);
            long old_controller_state = m_subscription_details_cookie;
            m_enumerator.m_active_transfer_token = dirty_token;
            m_subscription_details_cookie = controller_state;
            m_enumerator.started = true;
            m_reset_focus_on_refresh = (old_controller_state - controller_state) != 0;
        }
        gui_start_menu_hq_service_record_file_share_update_enumerator(this);
        m_enumeration_failed = m_enumerator.m_request_cookie == 0 && m_enumerator.m_visible_slots == 0;
        set_child_visible(_gui_group, _string_id_gui__need_live_account, false);
        set_child_visible(_gui_group, _string_id_gui__need_hdd, false);
        set_child_visible(_gui_group, _string_id_gui__need_hdd_and_live_account, false);
        set_child_visible(_gui_group, _string_id_gui__failed, m_enumeration_failed);
    }
    else
    {
        gui_start_menu_hq_service_record_file_share_update_stop_enumerator(&m_enumerator);
        m_enumeration_failed = false;
        m_enumerator.m_active_transfer_token = 0;
        set_child_visible(_gui_group, _string_id_gui__need_live_account, fallback == 0);
        set_child_visible(_gui_group, _string_id_gui__need_hdd, fallback == 1);
        set_child_visible(_gui_group, _string_id_gui__need_hdd_and_live_account, true);
        set_child_visible(_gui_group, _string_id_gui__failed, false);
    }
    update_slots();
    gui_start_menu_hq_service_record_file_share_update_quota(this);
    update_info_pane();
    set_child_enabled(_gui_list, _string_id_gui__sidebar, !m_enumerator.is_busy());
    set_child_visible(_gui_group, _string_id_gui__in_progress, m_enumerator.is_busy());
    unsigned __int64 owner_xuid = get_owner_xuid();
    bool is_owner = owner_xuid != 0 && owner_xuid == m_share_xuid;
    c_gui_widget *owner_options = get_child_widget(_gui_group, _string_id_gui__owner);
    if (owner_options)
        owner_options->set_visible(is_owner);
    owner_xuid = get_owner_xuid();
    is_owner = owner_xuid != 0 && owner_xuid == m_share_xuid;
    c_gui_widget *other_options = get_child_widget(_gui_group, _string_id_gui__not_owner);
    if (other_options)
        other_options->set_visible(!is_owner);
    if (list && data && data->get_current_item_count() > 0)
    {
        long selected_file = -1;
        if (m_next_load_target_slot_index != -1 && !m_enumerator.is_busy())
        {
            transfer_focus_to_list(list, m_next_load_target_slot_index, false, false);
            m_next_load_target_slot_index = -1;
        }
        if (!data->get_integer_value(list->get_focused_element_handle(), _string_id_gui__map_id, &selected_file))
            selected_file = -1;
        if (preview_group)
        {
            c_gui_custom_bitmap_widget *preview = (c_gui_custom_bitmap_widget *)preview_group->get_child_widget(
                _gui_bitmap, _string_id_global__map);
            if (preview)
                gui_custom_bitmap_widget_set_map_image_from_metadata_datasource(preview, data, list->get_focused_element_handle(), 1);
        }
    }
    c_gui_start_menu_hq_service_record_pane::update(current_milliseconds);
}

typedef char gui_file_share_user_state_offset[(offsetof(c_player_marketplace, m_subscription_status) == 0x18) ? 1 : -1];
typedef char gui_file_share_user_offer_offset[(offsetof(c_player_marketplace, m_subscription_next_offer_id) == 0x20) ? 1 : -1];
typedef char gui_file_share_user_size[(sizeof(c_player_marketplace) == 0x1050) ? 1 : -1];

typedef char file_share_enumerator_busy_offset[(sizeof(void *) != 4
    || (offsetof(c_gui_start_menu_hq_service_record_file_share, m_enumerator) + offsetof(s_file_share_enumerator_state, m_request_cookie) == 6952)) ? 1 : -1];
typedef char file_share_quota_used_offset[(sizeof(void *) != 4 || (offsetof(c_gui_start_menu_hq_service_record_file_share, m_quota_used) == 31488)) ? 1 : -1];
typedef char file_share_content_available_offset[(sizeof(void *) != 4
    || (offsetof(c_gui_start_menu_hq_service_record_file_share, m_meets_file_share_requirements) == 31501)) ? 1 : -1];
typedef char file_share_quota_bytes_offset[(sizeof(void *) != 4
    || (offsetof(c_gui_start_menu_hq_service_record_file_share, m_enumerator) + offsetof(s_file_share_enumerator_state, m_quota_bytes) == 23344)) ? 1 : -1];
typedef char file_share_enumerator_slots_offset[(sizeof(void *) != 4
    || (offsetof(c_gui_start_menu_hq_service_record_file_share, m_enumerator) + offsetof(c_online_files_enumerator, m_online_files) == 23880)) ? 1 : -1];

// @address 0x74fc94 ?m_next_load_target_slot_index@c_gui_start_menu_hq_service_record_file_share@@2JA
long c_gui_start_menu_hq_service_record_file_share::m_next_load_target_slot_index = -1;

#if !defined(_XBOX) || defined(__clang__)
#include "port_blam_menu.inl"
#endif

