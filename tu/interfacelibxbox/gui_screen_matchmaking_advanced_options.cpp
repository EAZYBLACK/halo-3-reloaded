// interfacelibxbox/gui_screen_matchmaking_advanced_options.obj: from the records 0x4cad88 0x4caef8 0x4caff8 0x4cb120 0x4cb200 0x4cb4c0 0x4cb5d8 0x4cb660 0x4cb6d8 0x4cb790 0x4cb858
// @flags /TP /O2 /J /Oc
#include "interface/gui_widget_types.h"
#include "cseries/language.h"
#include <stddef.h>
#include "memory/static_arrays.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "interface/user_interface_matchmaking.h"
#include "networking/logic/network_life_cycle.h"
#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "interface/user_interface_allocation.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"
#include "networking/logic/storage/dynamic_matchmaking_hopper_statistics_types.h"
#include "interface/c_gui_list_widget.h"
#include "interface/gui_data.h"
#include "interface/gui_widget.h"
#include "interface/gui_screens/pregame_lobby/advanced_screen/gui_screen_matchmaking_advanced_options.h"
#include "game/player_types.h"
#include "interface/game_tag_parser.h"
#include "interface/user_interface_error_manager.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/ui_allocation_marker_types.h"
#include "interface/gui_screens/pregame_lobby/advanced_screen/matchmaking_advanced_options_parser.h"
#include "interface/user_interface_matchmaking_statistics.h"
#include "interface/hopper_information_types.h"
#include "networking/online/online_url.h"
#include "interface/gui_custom_bitmap_widget.h"
#include <new>
#include "interface/c_gui_list_item_widget.h"
#include "interface/user_interface_messages.h"
#include "cseries/crt_xdk.h"
#include "tag_files/string_ids.h"
#include "networking/online/online_service_record.h"


struct s_hopper_information;

enum { k_histogram_reveal_animation = 30 };

static bool parse_xml_hopper_name(void *context, wchar_t *buffer, long buffer_length);
static bool parse_xml_search_preference(void *context, wchar_t *buffer, long buffer_length);
static bool parse_xml_hopper_population(void *context, wchar_t *buffer, long buffer_length);

// @address 0x4e2f70 ?initialize@c_gui_screen_matchmaking_advanced_options@@UAAXXZ
void c_gui_screen_matchmaking_advanced_options::initialize()
{
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<hopper-name", this, parse_xml_hopper_name));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<hopper-population", this, parse_xml_hopper_population));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<search-preference", this, parse_xml_search_preference));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        L"<search-preference-description", this, parse_xml_search_preference_description));
    c_gui_screen_widget::initialize();
}

// @address 0x4e3848 ?parse_xml_hopper_name@@YA_NPAXPA_WJ@Z
static bool parse_xml_hopper_name(void *context, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    s_hopper_information info;
    if (::user_interface_matchmaking_get_hopper_information(network_squad_session_get_hopper(), &info))
    {
        wchar_t name[256];
        name[0] = 0;
        ((c_static_wchar_string<256> *)name)->set((const wchar_t *)info.name);
        unsigned long size = buffer_length;
        if (size > 256)
            size = 256;
        ustrnzcpy(buffer, name, size);
        success = true;
    }
    return success;
}

// @address 0x4e3978 ?parse_xml_search_preference@@YA_NPAXPA_WJ@Z
static bool parse_xml_search_preference(void *context, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    wchar_t text[1024];
    text[0] = 0;
    long string_id;
    switch (user_interface_matchmaking_squad_get_search_preference())
    {
    case _matchmaking_search_preference_none: string_id = _string_id_gui__search_preference_none; break;
    case _matchmaking_search_preference_skill: string_id = _string_id_gui__search_preference_skill; break;
    case _matchmaking_search_preference_good_connection: string_id = _string_id_gui__search_preference_connection; break;
    case _matchmaking_search_preference_language: string_id = _string_id_gui__search_preference_language; break;
    // match: 0x4e3978: hint omits the switch range check (cmplwi r3,3 + bgt) and the string_id stack spill (frame stays 0x880)
    default: __assume(0);
    }
    c_gui_screen_widget *source = (c_gui_screen_widget *)context;
    if (source->get_string_by_string_id(string_id, (c_static_wchar_string<1024> *)text))
    {
        unsigned long size = buffer_length;
        if (size > 1024)
            size = 1024;
        ustrnzcpy(buffer, text, size);
        success = true;
    }
    return success;
}

// @address 0x4e3a40 ?parse_xml_search_preference_description@@YA_NPAXPA_WJ@Z
bool parse_xml_search_preference_description(void *context, wchar_t *buffer, long buffer_length)
{
    bool success = false;
    wchar_t text[1024];
    text[0] = 0;
    long string_id;
    switch (user_interface_matchmaking_squad_get_search_preference())
    {
    case _matchmaking_search_preference_none: string_id = _string_id_gui__search_preference_none_description; break;
    case _matchmaking_search_preference_skill: string_id = _string_id_gui__search_preference_skill_description; break;
    case _matchmaking_search_preference_good_connection: string_id = _string_id_gui__search_preference_connection_description; break;
    case _matchmaking_search_preference_language: string_id = _string_id_gui__search_preference_language_description; break;
    // match: 0x4e3a40: hint omits the switch range check (cmplwi r3,3 + bgt) and the string_id stack spill (frame stays 0x880)
    default: __assume(0);
    }
    c_gui_screen_widget *source = (c_gui_screen_widget *)context;
    if (source->get_string_by_string_id(string_id, (c_static_wchar_string<1024> *)text))
    {
        unsigned long size = buffer_length;
        if (size > 1024)
            size = 1024;
        ustrnzcpy(buffer, text, size);
        success = true;
    }
    return success;
}

// @address 0x4e30e0 ?post_initialize@c_gui_screen_matchmaking_advanced_options@@UAAXXZ
void c_gui_screen_matchmaking_advanced_options::post_initialize()
{
    c_gui_screen_widget::post_initialize();
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__search_preference);
    c_gui_data *data = list != 0 ? list->get_data() : 0;
    update_choices();
    if (list != 0 && data != 0) {
        for (long element_handle = data->get_first_element_handle(); element_handle != NONE; element_handle = data->get_next_element_handle(element_handle)) {
            long search_preference;
            if (data->get_integer_value(element_handle, _string_id_global__value, &search_preference)) {
                if (::user_interface_matchmaking_squad_get_search_preference() == search_preference)
                    transfer_focus_to_list(list, element_handle, 0, 0);
            }
        }
    }
}

// @address 0x4c0818 ?dispose@c_gui_screen_matchmaking_advanced_options@@UAAXXZ
void c_gui_screen_matchmaking_advanced_options::dispose()
{
    c_gui_screen_widget::dispose();
}

// @address 0x4e31e0 ?update@c_gui_screen_matchmaking_advanced_options@@UAAXK@Z
void c_gui_screen_matchmaking_advanced_options::update(unsigned long current_milliseconds)
{
    bool enabled = ::network_life_cycle_squad_local_peer_is_leader();
    c_gui_widget *widget = get_child_widget(_gui_list, _string_id_gui__search_preference);
    if (widget)
        widget->set_enabled(enabled);
    update_choices();
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__search_preference);
    c_gui_data *data = list ? list->get_data() : 0;
    long description = NONE;
    if (list && data && data->get_string_id_value(list->get_focused_element_handle(), _string_id_global__description, &description))
        set_text_widget_string_id(_string_id_global__description, description);
    else
        set_text_widget_string_id(_string_id_global__description, _string_id_gui__search_preference_value_description);
    update_histogram();
    ::user_interface_matchmaking_update_hopper_statistics_for_screen(&m_hopper_stats_downloader, &m_current_hopper_id, &m_statistics_current_statistics);
    c_gui_screen_widget::update(current_milliseconds);
}

// @address 0x4e3308 ?update_choices@c_gui_screen_matchmaking_advanced_options@@AAAXXZ
void c_gui_screen_matchmaking_advanced_options::update_choices()
{
    c_gui_data **entry;
    int index = 0;
    s_hopper_information buf;
    if (0 < m_datasource_count)
    {
        entry = m_datasource;
        do
        {
            if ((*entry)->get_name() == _string_id_gui__search_preference)
            {
                c_gui_data *data = m_datasource[index];
                if (!data)
                    return;
                unsigned short hopper = network_squad_session_get_hopper();
                data->clear_disabled_elements();
                if (::user_interface_matchmaking_get_hopper_information(hopper, &buf) && buf.is_ranked)
                    return;
                data->set_disabled_element(_string_id_global__name, _string_id_gui__search_preference_skill);
                return;
            }
            index = index + 1;
            entry = entry + 1;
        } while (index < m_datasource_count);
    }
}

// ---- record 0x4cb4c0 ----

// @address 0x4e36a8 ?handle_list_item_chosen@c_gui_screen_matchmaking_advanced_options@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_screen_matchmaking_advanced_options::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool result = false;
    if (list_name == _string_id_gui__search_preference) {
        if ((unsigned char)::network_life_cycle_squad_local_peer_is_leader() != 0) {
            if (this->get_child_widget(_gui_list, _string_id_gui__search_preference) != 0) {
                long selection = -1;
                if (datasource->get_integer_value(list_item_widget->get_element_handle(), _string_id_global__value, &selection)) {
                    if ((unsigned int)selection <= _matchmaking_search_preference_language)
                        user_interface_matchmaking_squad_set_search_preference(selection);
                }
                transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
            }
        } else {
            g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__party_leader_only, 0, 0, message->get_controller(), false, true);
        }
        result = true;
    }
    if (!result)
        result = c_gui_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return result;
}

// ---- record 0x4cb200 ----


// @address 0x4e33e8 ?update_histogram@c_gui_screen_matchmaking_advanced_options@@AAAXXZ
void c_gui_screen_matchmaking_advanced_options::update_histogram()
{
    unsigned short hopper = network_squad_session_get_hopper();
    c_gui_custom_bitmap_widget *histogram = (c_gui_custom_bitmap_widget *)this->get_child_widget(
        _gui_bitmap, _string_id_gui__statistics);
    if (!histogram)
        return;
    if (m_current_hopper_id != 0xffff && m_current_hopper_id != hopper)
    {
        m_downloader.reset();
        m_current_hopper_id = hopper;
    }
    if (hopper != 0xffff)
    {
        const char *buffer = 0;
        long buffer_size = 0;
        c_url_string url;
        long user_hopper_skill = 0;
        long player_index = user_interface_squad_get_player_at_local_controller(this->get_any_responding_controller());
        if (player_index != -1)
        {
            s_hopper_information hopper_information;
            if (::user_interface_matchmaking_get_hopper_information(hopper, &hopper_information) && hopper_information.is_ranked)
            {
                const s_player_configuration *player = user_interface_squad_get_player_data(player_index);
                if (player && player->host.hopper_stats_valid)
                    user_hopper_skill = player->host.hopper_skill_display;
            }
        }
        online_url_make_matchmaking_histogram(&url, network_squad_session_get_hopper(), user_hopper_skill);
        m_downloader.set_url(&url);
        if (m_downloader.get_data(&buffer, &buffer_size) == _http_download_status_succeeded && buffer && buffer_size > 0)
        {
            if (!m_histogram_download_completed)
            {
                m_histogram_download_completed = true;
                gui_custom_bitmap_widget_load_from_buffer(histogram, true, buffer, buffer_size, _custom_bitmap_desired_aspect_ratio_stretch_to_fit);
                ((c_gui_widget *)histogram)->start_animation_at_time((e_animation_state)k_histogram_reveal_animation, -1, true);
            }
        }
        else
        {
            m_histogram_download_completed = false;
        }
        set_child_visible(_gui_group, _string_id_gui__in_progress, m_downloader.get_download_status() == _http_download_status_pending || histogram->m_async_task_id != -1);
        long status = m_downloader.get_download_status();
        set_child_visible(_gui_bitmap, _string_id_gui__failed, status == _http_download_status_failed || status == _http_download_status_failed_file_not_found);
    }
    else
    {
        set_child_visible(_gui_group, _string_id_gui__in_progress, false);
        set_child_visible(_gui_bitmap, _string_id_gui__failed, false);
    }
}

// ---- record 0x4cb6d8 ----

// @address 0x4e38c0 ?parse_xml_hopper_population@@YA_NPAXPA_WJ@Z
static bool parse_xml_hopper_population(void *context, wchar_t *buffer, long buffer_length)
{
    long population;
    const s_matchmaking_single_hopper_statistics *statistics =
        ((c_gui_screen_matchmaking_advanced_options *)context)->get_hopper_statistics();
    if (statistics && statistics->current_hopper_population >= 0)
        population = statistics->current_hopper_population;
    else
        population = 0;

    c_static_wchar_string<256> string;
    string.print(L"%d", population);
    string.copy_to(buffer, buffer_length);
    return true;
}

// ---- record 0x4cb5d8 ----
// @address 0x4e37c0 ?create_bitmap_widget@c_gui_screen_matchmaking_advanced_options@@UAAPAVc_gui_bitmap_widget@@PBUs_runtime_bitmap_widget_definition@@@Z
c_gui_bitmap_widget *c_gui_screen_matchmaking_advanced_options::create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition)
{
    if (definition->widget_identifier == _string_id_gui__statistics)
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_custom_bitmap_widget), 0, 0);
        if (memory != 0)
            return new (memory) c_gui_custom_bitmap_widget();
    }
    else
    {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_bitmap_widget), 0, 0);
        if (memory != 0)
            return new (memory) c_gui_bitmap_widget();
    }
    return 0;
}

typedef char advanced_options_hopper_image_index_offset[(offsetof(s_hopper_information, image_index) == 0x4c) ? 1 : -1];
typedef char advanced_options_hopper_size[(sizeof(s_hopper_information) == 0x54) ? 1 : -1];
