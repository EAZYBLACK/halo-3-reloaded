// interfacelibxbox/gui_start_menu_hq_service_record.obj: from the records 0x4ae1e0 0x4aea40 0x4aeb28 0x4aeb68 0x4aeba8 0x4aec80 0x4af090 0x4af688 0x4af700 0x4af738 0x4af7b0 0x4af810 0x4af870
// @flags /TP /O2 /Oc
#include "objects/object_change_color_types.h"
#include "networking/online/online_url_version.h"
#include "cseries/cseries_unicode.h"
#include <stddef.h>
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_widget.h"
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "interface/gui_data.h"
#include "memory/static_arrays.h"
#include "game/player_types.h"
#include "interface/user_interface_messages.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "text/unicode.h"
#include "interface/user_interface_utilities.h"
#include "game/multiplayer_game_hopper.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "networking/online/online_url.h"
#include "interface/game_tag_parser.h"
#include "interface/c_gui_bitmap_widget.h"
#include "interface/c_gui_text_widget.h"
#include "networking/session/network_session_interface_types.h"
#include "interface/experience_rank_types.h"
#include "interface/experience_grade_types.h"
#include "interface/ui_allocation_marker_types.h"
#include "networking/tools/network_blf.h"
#include "networking/tools/network_blf_payload.h"
#include "interface/user_interface_allocation.h"
#include "text/text_group.h"
#include "interface/user_interface_controller.h"
#include "interface/gui_model_widget_types.h"
#include "interface/gui_start_menu_hq_service_record_externs.h"
#include "cseries/language.h"
#include "interface/c_player_marketplace.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/gui_text_widget_colors.h"
#include "networking/session/network_session_interface_user_externs.h"
#include "interface/gui_screen_widget_legacy.h"
#include "interface/controller_runtime_storage.h"
#include "shell/utility_drive.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record_file_share/service_record_pane.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "networking/tools/blf_authentication_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "interface/gui_screens/start_menu/panes/hq_service_record/gui_start_menu_hq_service_record.h"
#include "interface/gui_roster_data.h"
#include "main/player_profile_summary_types.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_globals.h"
#include "networking/network_configuration_types.h"
#include "tag_files/string_ids.h"
//  0x74b540 g_current_language
// @address 0xf84c08 g_network_session_interface_local_users
// @address 0x8c3f05 g_utility_drive_mounted
// @address 0x49b570 ?tint_widget_to_change_color@@YAXPAVc_gui_widget@@J_N@Z
// @address 0x4a0c18 ?get_any_responding_controller@c_gui_widget@@QBA?AW4e_controller_index@@XZ
// @address 0x4a1760 ?update_render_state@c_gui_widget@@UAAXK@Z
// @address 0x4a3180 ?get_child_widget@c_gui_widget@@QAAPAV1@W4e_gui_widget_type@@J@Z
// @address 0x502888 ?handle_list_item_chosen@c_start_menu_pane_screen_widget@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
// @address 0x4a91a8 ??_Ec_gui_start_menu_hq_service_record_pane@@UAAPAXI@Z
// @address 0x55a910 ?controller_event_should_go_to_parent@c_gui_start_menu_hq_service_record@@MAA_NPBVc_controller_input_message@@@Z
// @address 0x1c3400 ?controller_event_should_go_to_parent@c_gui_start_menu_hq_service_record_pane@@MAA_NPBVc_controller_input_message@@@Z

typedef char gui_service_record_user_consume_pending_offset[(offsetof(c_player_marketplace, m_purchase_attempted_this_session) == 0x104c) ? 1 : -1];

typedef char gui_service_record_user_size[(sizeof(c_player_marketplace) == 0x1050) ? 1 : -1];

typedef char gui_service_record_motd_tag_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_start_menu_hq_service_record, m_motd_tag) == 0x122dc) )) ? 1 : -1];

static __forceinline unsigned __int64 get_controller_player_xuid(const c_controller_interface *controller)
{
    unsigned __int64 xuid = 0;
    if (controller->m_user_index >= 0 && controller->m_user_index < 4)
        xuid = g_network_session_interface_local_users[controller->m_user_index].xuid;
    return xuid;
}

// @address 0x4c6818 ?get_owner_xuid@c_start_menu_pane_screen_widget@@IBA_KXZ
unsigned __int64 c_start_menu_pane_screen_widget::get_owner_xuid() const
{
    return get_controller_player_xuid(
        controller_get(get_any_responding_controller()));
}

// @address 0x4c6900 ?get_integer_value@c_gui_start_menu_hq_service_record_insignia_datasource@@UAA_NJJPAJ@Z
bool c_gui_start_menu_hq_service_record_insignia_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if ((unsigned long)element_handle <= 3)
        result = m_insignia_data[element_handle]->get_integer_value(m_insignia_index[element_handle], value_name, value);
    return result;
}

// @address 0x4c6940 ?get_string_id_value@c_gui_start_menu_hq_service_record_insignia_datasource@@UAA_NJJPAJ@Z
bool c_gui_start_menu_hq_service_record_insignia_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    if ((unsigned long)element_handle <= 3)
        result = m_insignia_data[element_handle]->get_string_id_value(m_insignia_index[element_handle], value_name, value);
    return result;
}

// @address 0x4c6980 ?set_sub_value@c_gui_start_menu_hq_service_record_insignia_datasource@@QAAXJJ@Z
void c_gui_start_menu_hq_service_record_insignia_datasource::set_sub_value(long element_handle, long sub_value)
{
    if (element_handle < 4)
    {
        c_gui_data *data = m_insignia_data[element_handle];
        if (data)
        {
            long item = data->get_first_element_handle();
            if (item != -1)
            {
                long integer;
                while (!data->get_integer_value(item, _string_id_global__value, &integer) || integer != sub_value)
                {
                    item = data->get_next_element_handle(item);
                    if (item == -1)
                        return;
                }
                if (item != -1)
                    m_insignia_index[element_handle] = item;
            }
        }
    }
}

// @address 0x4c74d0 ?update_render_state@c_gui_start_menu_hq_service_record_pane@@UAAXK@Z
void c_gui_start_menu_hq_service_record_pane::update_render_state(unsigned long current_milliseconds)
{
    c_gui_widget::update_render_state(current_milliseconds);
    for (c_gui_widget *child = get_child_widget(_gui_bitmap, _string_id_gui__base_color); child != 0;
        child = gui_widget_get_next_widget_of_type(child, _gui_bitmap))
    {
        if (child->m_name == _string_id_gui__base_color)
            tint_widget_to_change_color(child, m_service_record_identity.appearance.change_color_index[_object_change_color_primary], false);
    }
}

// @address 0x4c7548 ?handle_list_item_chosen@c_gui_start_menu_hq_service_record_pane@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_start_menu_hq_service_record_pane::handle_list_item_chosen(const c_controller_input_message *message, long list_name,
    c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool result = false;
    bool service_record_list = false;
    if (list_name == _string_id_gui__insignia_data)
        service_record_list = true;
    if (service_record_list == 0)
        result = c_start_menu_pane_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
    return result;
}

// @address 0x4c7580 ?handle_controller_input_message@c_gui_start_menu_hq_service_record_pane@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_start_menu_hq_service_record_pane::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (message->get_event_type() == _event_type_button_press && message->get_component() == _controller_component_button_b)
    {
        close_current_subpane();
        handled = true;
    }
    if (!handled)
        handled = c_start_menu_pane_screen_widget::handle_controller_input_message(message);
    return handled;
}

// @address 0x4c75f8 gui_start_menu_hq_service_record_pane_parse_next_rank_experience
extern "C" bool gui_start_menu_hq_service_record_pane_parse_next_rank_experience(c_start_menu_pane_screen_widget *screen, wchar_t *buffer, int buffer_length)
{
    bool result = false;
    long value = multiplayer_game_hopper_compute_experience_to_rank_up(screen->m_service_record_identity.experience, 0,
        screen->m_service_record_identity.highest_skill);
    if (value != -1)
    {
        usnzprintf(buffer, buffer_length, L"%d", value);
        result = true;
    }
    return result;
}

// @address 0x4c7658 gui_start_menu_hq_service_record_pane_parse_next_rank_skill
extern "C" bool gui_start_menu_hq_service_record_pane_parse_next_rank_skill(c_start_menu_pane_screen_widget *screen, wchar_t *buffer, int buffer_length)
{
    bool result = false;
    long value = multiplayer_game_hopper_compute_skill_to_rank_up(screen->m_service_record_identity.experience, 0, screen->m_service_record_identity.highest_skill);
    if (value != -1)
    {
        usnzprintf(buffer, buffer_length, L"%d", value);
        result = true;
    }
    return result;
}

// @address 0x4c76b8 ?try_and_get_render_data_emblem_info@c_gui_start_menu_hq_service_record_pane@@UAA_NPAVc_gui_widget@@PAUs_emblem_info@@@Z
bool c_gui_start_menu_hq_service_record_pane::try_and_get_render_data_emblem_info(c_gui_widget *bitmap_widget, s_emblem_info *emblem_info)
{
    bool result = false;
    if (bitmap_widget->m_name == _string_id_gui__player_emblem)
    {
        result = true;
        *emblem_info = m_service_record_identity.appearance.emblem_info;
    }
    if ((unsigned char)result == 0)
        return false;
    return result;
}

// @address 0x4c5f60 ?update@c_gui_start_menu_hq_service_record@@UAAXK@Z
void c_gui_start_menu_hq_service_record::update(unsigned long current_milliseconds)
{
    c_start_menu_pane_screen_widget::update(current_milliseconds);
    if (online_url_has_changed(&m_motd_tag))
    {
        c_url_string url;
        online_url_make_message_of_the_day(&url);
        m_motd_downloader.set_url(&url);
    }
    {
        const s_message_of_the_day *motd;
        long motd_status = m_motd_downloader.get_data(&motd, 0);
        if (motd_status == _http_download_status_succeeded && motd != 0)
        {
            unsigned long text_size = network_blf_payload_unsigned_long(motd->message_text_length);
            char motd_text[512];
            wchar_t wide_text[1028];
            if (text_size > 511)
                text_size = 511;
            memcpy(motd_text, motd->message_text, text_size);
            motd_text[text_size] = 0;
            ::utf8_string_to_wchar_string((utf8 const *)(const unsigned char *)motd_text, (wchar_t *)((unsigned short *)wide_text),
                (int)(text_size + 1), (long *)(0));
            gui_screen_widget_set_text_widget_text((c_gui_screen_widget *)this, _string_id_gui__message, wide_text);
        }
    }
    c_gui_custom_bitmap_widget *image_widget = (c_gui_custom_bitmap_widget *)get_child_widget(_gui_bitmap, _string_id_gui__flavor_image);
    if (g_utility_drive_mounted == 0 || image_widget == 0)
    {
        m_image_applied = false;
        c_gui_widget *spinner = get_child_widget(_gui_group, _string_id_gui__in_progress);
        if (spinner != 0)
            spinner->set_visible(false);
        c_gui_widget *busy = get_child_widget(_gui_bitmap, _string_id_gui__file_share_bungie);
        if (busy != 0)
            busy->set_visible(true);
    }
    else
    {
        long image_size = 0;
        const char *image_data = 0;
        if (online_url_has_changed(&m_image_tag))
        {
            c_url_string url;
            online_url_make_message_of_the_day_image(&url);
            m_image_downloader.set_url(&url);
        }
        long image_status = m_image_downloader.get_data(&image_data, &image_size);
        if (image_status == _http_download_status_succeeded && image_data != 0)
        {
            if (!m_image_applied)
            {
                gui_custom_bitmap_widget_load_from_buffer(image_widget, true, image_data, image_size, _custom_bitmap_desired_aspect_ratio_stretch_to_fit);
                image_widget->start_animation_at_time(_custom_animation0, 0xffffffff, true);
                m_image_applied = true;
            }
        }
        else
        {
            m_image_applied = false;
        }
        bool loading = (image_status == _http_download_status_pending || image_widget->m_async_task_id != -1) ? true : false;
        c_gui_widget *spinner = get_child_widget(_gui_group, _string_id_gui__in_progress);
        if (spinner != 0)
            spinner->set_visible(loading);
        bool failed = (image_status == _http_download_status_failed || image_status == _http_download_status_failed_file_not_found) ? true : false;
        c_gui_widget *busy = get_child_widget(_gui_bitmap, _string_id_gui__file_share_bungie);
        if (busy != 0)
            busy->set_visible(failed);
    }
    for (long datasource_index = 0; datasource_index < m_datasource_count; datasource_index++)
    {
        if (m_datasource[datasource_index]->get_name() == _string_id_gui__sidebar_items)
        {
            c_gui_data *datasource = m_datasource[datasource_index];
            if (datasource != 0)
            {
                e_controller_index controller_index = get_any_responding_controller();
                const c_controller_interface *controller = controller_get(controller_index);
                datasource->clear_disabled_elements();
                long user_index = controller->get_controller_index();
                c_player_marketplace *marketplace = &g_player_marketplace[user_index];
                marketplace->m_controller_index = (e_controller_index)user_index;
                if (!controller->is_signed_in_to_live() || !marketplace->m_subscription_info_valid || marketplace->m_purchase_attempted_this_session || marketplace->m_subscription_next_offer_id == 0)
                    datasource->set_disabled_element(_string_id_global__name, _string_id_gui__bnet_pro);
#if defined(_XBOX) && !defined(__clang__)
                if (!controller->is_signed_in_to_live())
                    datasource->set_disabled_element(_string_id_global__name, _string_id_gui__marketplace);
#endif
            }
            break;
        }
    }
}

// @address 0x51a84 k_next_rank_experience_tag
// @address 0x51ab0 k_next_rank_skill_tag
// @rdata 0x82051a84..0x82051ad4
extern "C" {
const wchar_t k_next_rank_experience_tag[] = {
    '<', 'n', 'e', 'x', 't', '-', 'r', 'a', 'n', 'k', '-', 'e', 'x', 'p', 'e', 'r', 'i', 'e', 'n', 'c', 'e', 0
};
const wchar_t k_next_rank_skill_tag[] = {
    '<', 'n', 'e', 'x', 't', '-', 'r', 'a', 'n', 'k', '-', 's', 'k', 'i', 'l', 'l', 0, 0
};
}
// @rdata-end

// @address 0x4c6a58 ?initialize@c_gui_start_menu_hq_service_record_pane@@UAAXXZ
void c_gui_start_menu_hq_service_record_pane::initialize()
{
    gui_screen_widget_initialize(this);
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_next_rank_experience_tag, this, (bool (*)(void *, wchar_t *, long))gui_start_menu_hq_service_record_pane_parse_next_rank_experience));
    add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_next_rank_skill_tag, this, (bool (*)(void *, wchar_t *, long))gui_start_menu_hq_service_record_pane_parse_next_rank_skill));

    if (get_owner_xuid() == get_target_xuid() && m_service_record_identity.name[0] == 0)
    {
        s_player_configuration player_configuration;
        s_service_record_identity identity;
        user_interface_controller_get_player_configuration(get_any_responding_controller(), 0, &player_configuration);
        service_record_identity_from_player_configuration(&identity, &player_configuration);
        set_service_record_identity(&identity);
    }

    bool is_owner = get_owner_xuid() == get_target_xuid() ? true : false;
    c_gui_widget *owner_group = get_child_widget(_gui_group, _string_id_gui__owner);
    if (owner_group != 0)
        owner_group->set_visible(is_owner);

    bool is_not_owner = get_owner_xuid() != get_target_xuid() ? true : false;
    c_gui_widget *visitor_group = get_child_widget(_gui_group, _string_id_gui__not_owner);
    if (visitor_group != 0)
        visitor_group->set_visible(is_not_owner);
}

static __forceinline bool get_global_string(long string_id, c_static_wchar_string<1024> *string)
{
    bool result = false;
    string->clear();
    if (string_id != -1)
    {
        const s_user_interface_shared_globals *globals = user_interface_shared_tag_globals_try_and_get();
        if (globals != 0 && globals->ui_string_list.index != -1)
            result = string_list_get_interface_string(globals->ui_string_list.index, string_id, string);
    }
    return result;
}

static __forceinline void set_named_text_widget(c_gui_widget *screen, long name, const wchar_t *text)
{
    c_gui_text_widget *widget = static_cast<c_gui_text_widget *>(screen->get_child_widget(_gui_text, name));
    if (widget != 0)
        widget->set_text(text);
}

// TU2 (12070): network_configuration_get_player_class is gone; this pane inlines its own copy, which (unlike
// c_spartan_program_handler::update_player_state) still checks the first rank table for the officer milestone.
static __forceinline long service_record_get_player_class(const s_player_profile_summary *profile)
{
    long result = 0;
    if (profile->highest_skill != -1 && !g_network_configuration_globals.last_download_failed && g_network_configuration_globals.has_downloaded_network_configuration) {
        if (profile->global_rank >= _experience_rank_lieutenant && profile->highest_skill >= g_network_configuration.skill_for_rank[_experience_rank_lieutenant])
            result = 4;
        else if (profile->global_rank >= _experience_rank_sergeant)
            result = 3;
        else if (profile->experience_base >= g_network_configuration.basic_training_completion_minimum_experience
            || profile->games_completed >= g_network_configuration.basic_training_completion_minimum_games_completed)
            result = 2;
        else if (profile->global_rank >= _experience_rank_recruit || profile->games_completed > 0)
            result = 1;
    }
    return result;
}

// @address 0x4c6e68 ?update@c_gui_start_menu_hq_service_record_pane@@UAAXK@Z
void c_gui_start_menu_hq_service_record_pane::update(unsigned long current_milliseconds)
{
    c_start_menu_pane_screen_widget::update(current_milliseconds);
    const s_service_record_identity *dynamic_identity = &m_service_record_identity;
    set_named_text_widget(this, _string_id_global__player_name, dynamic_identity->name);

    bool model_name_valid = false;
    c_static_wchar_string<1024> model_name;
    if (dynamic_identity->appearance.player_model_choice == _player_model_choice_elite)
        model_name_valid = get_global_string(_string_id_global__dervish, &model_name);
    else
        model_name_valid = get_global_string(_string_id_global__masterchief, &model_name);
    if (model_name_valid)
    {
        c_static_wchar_string<256> model_and_service_tag;
        model_and_service_tag.print(L"%s - %s", model_name.get_string(), dynamic_identity->appearance.service_tag);
        set_named_text_widget(this, _string_id_gui__service_tag, model_and_service_tag.get_string());
    }

    c_gui_model_widget *model = static_cast<c_gui_model_widget *>(get_child_widget(_gui_model, _string_id_gui__player_model));
    if (model != 0)
        model->set_player_appearance(&dynamic_identity->appearance, -1);

    c_gui_bitmap_widget *rank_bitmap = static_cast<c_gui_bitmap_widget *>(get_child_widget(_gui_bitmap, _string_id_gui__experience));
    if (rank_bitmap != 0)
    {
        long rank_image = -1;
        e_experience_rank rank = dynamic_identity->experience_rank;
        e_experience_grade grade = dynamic_identity->experience_grade;
        if (static_cast<unsigned long>(rank) <= _experience_rank_general && static_cast<unsigned long>(grade) <= _experience_grade_four)
            rank_image = g_experience_rank_icon_element_handles[rank][grade];
        rank_bitmap->set_sprite_frame(rank_image);
    }
    c_gui_bitmap_widget *skill_bitmap = static_cast<c_gui_bitmap_widget *>(get_child_widget(_gui_bitmap, _string_id_gui__skill_level));
    if (skill_bitmap != 0)
        skill_bitmap->set_sprite_frame(dynamic_identity->highest_skill);

    c_gui_text_widget *rank_text = static_cast<c_gui_text_widget *>(get_child_widget(_gui_text, _string_id_gui__player_rank_and_grade));
    if (rank_text != 0)
    {
        c_static_wchar_string<1024> rank_string;
        if (user_interface_get_player_rank_and_grade_string(dynamic_identity->experience_rank, dynamic_identity->experience_grade, true, &rank_string))
        {
            rank_text->set_visible(true);
            rank_text->set_text(rank_string.get_string());
        }
        else
            rank_text->set_visible(false);
    }
    c_gui_text_widget *experience_text = static_cast<c_gui_text_widget *>(get_child_widget(_gui_text, _string_id_gui__total_xp));
    if (experience_text != 0)
    {
        c_static_wchar_string<1024> experience_string;
        if (user_interface_get_player_total_xp(dynamic_identity->experience, &experience_string))
        {
            experience_text->set_visible(true);
            experience_text->set_text(experience_string.get_string());
        }
        else
            experience_text->set_visible(false);
    }
    c_gui_text_widget *next_rank_text = static_cast<c_gui_text_widget *>(get_child_widget(_gui_text, _string_id_gui__next_rating));
    if (next_rank_text != 0)
    {
        c_static_wchar_string<1024> next_rank_string;
        long experience = dynamic_identity->experience;
        long highest_skill = dynamic_identity->highest_skill;
        long next_rank_experience = multiplayer_game_hopper_compute_experience_to_rank_up(experience, 0, highest_skill);
        long next_rank_skill = multiplayer_game_hopper_compute_skill_to_rank_up(experience, 0, highest_skill);
        if (next_rank_experience != -1 && next_rank_skill != -1)
            get_string_by_string_id(_string_id_gui__next_rating_both, &next_rank_string);
        else if (next_rank_experience != -1)
            get_string_by_string_id(_string_id_gui__next_rating_xp, &next_rank_string);
        else if (next_rank_skill != -1)
            get_string_by_string_id(_string_id_gui__next_rating_skill, &next_rank_string);
        else
            get_string_by_string_id(_string_id_gui__next_rating_neither, &next_rank_string);
        next_rank_text->set_visible(true);
        next_rank_text->set_text(next_rank_string.get_string());
    }

    c_gui_start_menu_hq_service_record_insignia_datasource *insignia_data = 0;
    for (long i = 0; i < m_datasource_count; ++i)
    {
        if (m_datasource[i]->get_name() == _string_id_gui__insignia_data)
        {
            insignia_data = static_cast<c_gui_start_menu_hq_service_record_insignia_datasource *>(m_datasource[i]);
            break;
        }
    }
    c_gui_widget *list = get_child_widget(_gui_list, _string_id_gui__insignia_data);
    if (insignia_data != 0 && list != 0)
    {
        s_player_profile_summary profile;
        profile.global_rank = dynamic_identity->experience_rank;
        profile.global_grade = dynamic_identity->experience_grade;
        profile.highest_skill = dynamic_identity->highest_skill;
        profile.games_completed = dynamic_identity->games_completed;
        profile.experience_base = dynamic_identity->experience_base;
        long player_class = service_record_get_player_class(&profile);
        bool has_rank = player_class >= 2;
        bool has_grade = player_class >= 3;
        const long &has_skill = static_cast<unsigned char>(player_class >= 4);
        long color_index = dynamic_identity->campaign_progress;
        insignia_data->set_sub_value(0, has_rank);
        insignia_data->set_sub_value(1, has_grade);
        const unsigned char &skill_value = static_cast<unsigned char>(has_skill);
        insignia_data->set_sub_value(2, skill_value);
        insignia_data->set_sub_value(3, color_index);
        list->set_visible(true);
        c_gui_widget *item = gui_widget_get_first_child_widget_by_type(list, _gui_list_item);
        while (item != 0)
        {
            for (long i = 0; i < 4; ++i)
            {
                c_gui_bitmap_widget *bitmap = static_cast<c_gui_bitmap_widget *>(item->get_child_widget(_gui_bitmap, insignia_data->get_image_id(i)));
                if (bitmap != 0)
                {
                    long name = bitmap->get_name();
                    bool visible = insignia_data->get_image_visible(name, item->get_element_handle());
                    bitmap->set_visible(visible);
                    if (visible)
                    {
                        long frame = -1;
                        if (insignia_data->get_integer_value(item->get_element_handle(), _string_id_global__image, &frame))
                            bitmap->set_sprite_frame(frame);
                    }
                }
            }
            gui_widget_set_use_alternate_ambient_state(item, !insignia_data->get_insignia_enabled(item->get_element_handle()));
            item = gui_widget_get_next_widget_of_type(item, _gui_list_item);
        }
    }
}

