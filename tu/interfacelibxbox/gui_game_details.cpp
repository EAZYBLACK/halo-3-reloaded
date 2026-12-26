// interfacelibxbox/gui_game_details.obj: from the records 0x95140 0x499198 0x4991a8 0x4991f8 0x499410 0x499448 0x499740 0x499be8 0x499cb8 0x49a2e0 0x49a3e8 0x49a680 0x49a710 0x49a970 0x49abc0 0x49ac40 0x49ac80 0x49acf8 0x49ad40 0x49ada8 0x49add8 0x49af58 0x49b068 0x49b070 0x49b190 0x49b1c0 0x49b270 0x49b2e0 0x49b320 0x49b360 0x49b440 0x49b470 0x49b528 0x49b558 0x4f3250
#include "objects/object_change_color_types.h"
#include "interface/user_interface_networking.h"
#include "networking/online/online_cached_user.h"
#include "networking/logic/network_search_types.h"
// @flags /TP /O2 /Oc
#include "interface/gui_screens/game_details/load_game_details_screen_message.h"
#include "interface/gui_render_data_size_types.h"
#include "interface/list_widget_definition.h"
#include "interface/gui_roster_list_externs.h"
#include <new>
#include "interface/gui_screens/player_select/player_select_screen_message.h"
#include "interface/gui_roster_data.h"
#include "networking/logic/network_squad_join_details.h"
#include "cseries/cseries_unicode.h"
#include "tag_files/tag_types.h"
#include <stddef.h>
#include "main/levels_map_datum_types.h"
#include "main/levels_globals.h"
#include "bitmaps/bitmap_group_definitions.h"
#include "interface/c_gui_bitmap_widget.h"
#include "memory/tls_globals.h"
#include "game/game_globals_storage.h"
#include "shell/shell.h"
#include "memory/static_arrays.h"
// @address 0xa4ee0 ?copy_narrow_to_wide@@YAXPBDPAFHH@Z
// @address 0x4b0498 ?get_string_id_value@c_gui_game_details_menu_datasource@@UAA_NJJPAJ@Z
// @address 0x4b0700 ?get_column_names@c_gui_game_details_info_datasource@@UAAXQAJPAJ@Z
// @address 0x4b0738 ?get_string_id_value@c_gui_game_details_info_datasource@@UAA_NJJPAJ@Z
// @address 0x4b0a30 ?show_only_necessary_fields@c_gui_game_details_info_datasource@@QAAXPBUs_network_squad_status_data@@W4e_controller_index@@J@Z
// @address 0x4b1ff0 ?parse_party_player_count@@YA_NPAXPA_WJ@Z
// @address 0x4b2038 ?parse_party_player_max@@YA_NPAXPA_WJ@Z
// @address 0x4b25d8 parse_score_to_win
// @address 0x4b2618 parse_leading_score
// @address 0x4b2658 parse_game
// @address 0x4b2568 parse_time_remaining
// @address 0x4b2360 parse_level
// @address 0x4b1978 ?create_list_widget@c_gui_game_details@@UAAPAVc_gui_list_widget@@PBUs_list_widget_block@@@Z
#include "interface/user_interface_messages.h"
#include <string.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "cseries/async_xoverlapped.h"
#include "interface/user_interface_utilities.h"
#include "networking/online/online_xenon.h"
#include "interface/gui_screens/game_details/gui_game_details.h"
#include "interface/gui_screens/game_details/gui_game_details_string_ids.h"
#include "tag_files/string_ids.h"
#include "interface/gui_render_data_size_types.h"
#include "interface/game_tag_parser.h"
#include "interface/user_interface_error_manager.h"
#include "interface/controller_types.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/ui_allocation_marker_types.h"
#include "cache/cache_files.h"
#include "interface/c_gui_widget.h"
#include "interface/user_interface_allocation.h"
#include "networking/transport/transport_security_types.h"
#include "networking/transport/transport_security.h"
#include "networking/session/network_session_types.h"
#include "networking/session/network_session_class.h"
#include "memory/data_types.h"
#include "interface/user_interface_sound_effect_types.h"
#include "interface/gui_widget.h"
#include "interface/gui_widget_enums.h"
#include "game/player_identifier_types.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_list_widget.h"
#include "game/player_configuration.h"
#include "cseries/async_xoverlapped_types.h"
#include "interface/gui_screens/game_options/gui_screen_game_options.h"

#include "interface/gui_game_details_externs.h"
#include "interface/user_interface_squad_session.h"
#include "text/text_group.h"
#include "tag_files/tag_groups.h"
#include "game/game_engine_runtime_constants.h"
// @address 0x119cb88 g_controller_globals
// @address 0x9900b8 ?g_level_globals@@3Us_level_globals@@A
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_data.h"
#include "interface/session_game_mode_types.h"
#include "networking/logic/squad_join_permission_types.h"

// @address 0x572d8 ??_7c_gui_static_squad_roster_data@@6B@
// @address 0x5040a8 ??_Gc_gui_static_squad_roster_data@@UAAPAXI@Z
// @address 0x5040a8 ??_Ec_gui_static_squad_roster_data@@UAAPAXI@Z
// @address 0x233de8 ?update@c_gui_static_squad_roster_data@@UAAXXZ
class c_gui_static_squad_roster_data : public c_gui_roster_data
{
public:
    c_gui_static_squad_roster_data() : c_gui_roster_data(k_no_controller) {}
    virtual void update() {}
};

static __forceinline void add_name(long *names, long *count, long name)
{
    names[*count] = name;
    (*count)++;
}

void copy_narrow_to_wide(const char *source, short *destination, int maximum_count, int unused)
{
    const char *read = source;
    short *wide = destination;
    int count = maximum_count;
    if (count <= 0)
        return;
    do {
        unsigned char character = *read;
        if (count == 1)
            *wide = 0;
        else if (character <= 127)
            *wide = (signed char)character;
        else
            *wide = 0x25a1;
        if (*read == 0)
            return;
        --count;
        ++wide;
        ++read;
    } while (count > 0);
}

// @address 0x4b0488 ?get_render_data_size@c_gui_game_details@@MAA?AW4e_render_data_size@@XZ
e_render_data_size c_gui_game_details::get_render_data_size()
{
  return k_render_data_size_large;
}

bool c_gui_game_details_menu_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    switch (element_handle)
    {
    case 0:
        *value = _string_id_gui__option_join;
        result = true;
        break;
    case 1:
        *value = _string_id_gui__option_invite;
        result = true;
        break;
    case 2:
        *value = _string_id_gui__option_cantinvite;
        result = true;
        break;
    default:
        *value = _string_id_gui__option_message;
        result = true;
        break;
    }
    return result;
}

void c_gui_game_details_menu_datasource::show_only_necessary_fields(const s_network_squad_status_data *game_data, e_controller_index controller_index, long selected_player_index)
{

    bool join = false;
    bool invite = false;
    bool profile = false;
    bool online = ::online_is_connected_to_live()
        && online_cached_user_is_silver_or_gold(controller_index) && online_cached_user_is_online_enabled(controller_index);
    const s_player_information *player = &game_data->game_details.players[selected_player_index];
    bool local_player = ::user_interface_session_player_get_player_index(&player->identifier) != -1;
    bool live_player = player->configuration_data.client.is_silver_or_gold_live && player->configuration_data.client.is_online_enabled;
    if (!local_player && user_interface_remote_squad_is_joinable(game_data))
        join = true;
    if (live_player && online) {
        if (::user_interface_squad_exists() && !local_player && ::user_interface_squad_is_joinable() == _network_join_refuse_reason_none) {
            long maximum_player_count = ::network_squad_session_get_maximum_player_count();
            if (::user_interface_squad_get_player_count() < maximum_player_count && ::network_squad_session_get_session_class() == _network_session_class_xbox_live &&
                user_interface_squad_get_join_mode() != _permission_game_closed)
                invite = true;
        }
        profile = true;
    }
    clear_disabled_elements();
    if (!join)
        set_disabled_element(_string_id_global__name, _string_id_gui__option_join);
    if (!invite) {
        set_disabled_element(_string_id_global__name, _string_id_gui__option_invite);
        set_disabled_element(_string_id_global__name, _string_id_gui__option_cantinvite);
    } else {
        set_disabled_element(_string_id_global__name, _string_id_gui__option_cantinvite);
    }
    if (!profile)
        set_disabled_element(_string_id_global__name, _string_id_gui__option_message);
}

// @address 0x4d0af8 ?get_column_names@c_gui_game_details_menu_datasource@@UAAXQAJPAJ@Z
void c_gui_game_details_menu_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    add_name(column_names, column_count, _string_id_global__name);
}

// @address 0x415240 ?get_current_item_count_internal@c_gui_game_details_menu_datasource@@MAAJXZ
long c_gui_game_details_menu_datasource::get_current_item_count_internal()
{
    return 4;
}

// @address 0x476a90 ?get_current_item_count_internal@c_gui_game_details_info_datasource@@MAAJXZ
long c_gui_game_details_info_datasource::get_current_item_count_internal()
{
    return 15;
}

void c_gui_game_details_info_datasource::get_column_names(long *const column_names, long *column_count)
{
    *column_count = 0;
    add_name(column_names, column_count, _string_id_global__name);
    add_name(column_names, column_count, _string_id_global__value);
}

bool c_gui_game_details_info_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    switch (element_handle) {
    case e_gui_game_details_menu_datasource_strings_party_leader:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__party_leader_heading;
        else
            *value = _string_id_gui__party_leader_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_mode:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__mode_heading;
        else
            *value = _string_id_gui__mode_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_status:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__status_heading;
        else
            *value = _string_id_gui__status_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_level:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__level_heading;
        else
            *value = _string_id_gui__level_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_difficulty:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__difficulty_heading;
        else
            *value = _string_id_gui__difficulty_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_film:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__film_heading;
        else
            *value = _string_id_gui__film_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_playlist:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__playlist_heading;
        else
            *value = _string_id_gui__playlist_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_time_remaining:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__time_remaining_heading;
        else
            *value = _string_id_gui__time_remaining_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_score_to_win:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__score_to_win_heading;
        else
            *value = _string_id_gui__score_to_win_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_leading_score:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__leading_score_heading;
        else
            *value = _string_id_gui__leading_score_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_game:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__game_heading;
        else
            *value = _string_id_gui__game_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_game_variant:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__game_variant_heading;
        else
            *value = _string_id_gui__game_variant_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_map:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__map_heading;
        else
            *value = _string_id_gui__map_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_map_variant:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__map_variant_heading;
        else
            *value = _string_id_gui__map_variant_info;
        result = true;
        break;
    case e_gui_game_details_menu_datasource_strings_teams:
        if (value_name == _string_id_global__name)
            *value = _string_id_gui__teams_heading;
        else
            *value = _string_id_gui__teams_info;
        result = true;
        break;
    }
    return result;
}

void c_gui_game_details_info_datasource::show_only_necessary_fields(const s_network_squad_status_data *game_data, e_controller_index, long)
{
  unsigned char flags[k_game_details_info_row_count];
  short kind;
  memset(flags, 0, sizeof(flags));
  kind = game_data->game_details.game_mode;
  switch (kind) {
  case _gui_game_setup_mode_campaign:
    flags[e_gui_game_details_menu_datasource_strings_level] = 1;
    flags[e_gui_game_details_menu_datasource_strings_difficulty] = 1;
    break;
  case _gui_game_setup_mode_matchmaking:
    if (game_data->game_details.game_state == _session_game_mode_ingame) {
      flags[e_gui_game_details_menu_datasource_strings_score_to_win] = 1;
      flags[e_gui_game_details_menu_datasource_strings_leading_score] = 1;
      flags[e_gui_game_details_menu_datasource_strings_time_remaining] = 1;
    }
    flags[e_gui_game_details_menu_datasource_strings_playlist] = 1;
    break;
  case _gui_game_setup_mode_multiplayer:
    if (game_data->game_details.game_state == _session_game_mode_ingame) {
      flags[e_gui_game_details_menu_datasource_strings_score_to_win] = 1;
      flags[e_gui_game_details_menu_datasource_strings_leading_score] = 1;
      flags[e_gui_game_details_menu_datasource_strings_time_remaining] = 1;
      flags[e_gui_game_details_menu_datasource_strings_teams] = 1;
    }
    flags[e_gui_game_details_menu_datasource_strings_game] = 1;
    flags[e_gui_game_details_menu_datasource_strings_game_variant] = 1;
    flags[e_gui_game_details_menu_datasource_strings_map] = 1;
    flags[e_gui_game_details_menu_datasource_strings_map_variant] = 1;
    break;
  case _gui_game_setup_mode_mapeditor:
    flags[e_gui_game_details_menu_datasource_strings_map] = 1;
    flags[e_gui_game_details_menu_datasource_strings_map_variant] = 1;
    break;
  case _gui_game_setup_mode_theater:
    flags[e_gui_game_details_menu_datasource_strings_film] = 1;
    break;
  }
  clear_disabled_elements();
  if (!flags[e_gui_game_details_menu_datasource_strings_level]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__level_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__level_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_difficulty]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__difficulty_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__difficulty_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_film]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__film_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__film_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_playlist]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__playlist_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__playlist_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_time_remaining]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__time_remaining_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__time_remaining_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_score_to_win]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__score_to_win_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__score_to_win_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_leading_score]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__leading_score_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__leading_score_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_game]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__game_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__game_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_game_variant]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__game_variant_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__game_variant_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_map]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__map_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__map_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_map_variant]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__map_variant_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__map_variant_info);
  }
  if (!flags[e_gui_game_details_menu_datasource_strings_teams]) {
    set_disabled_element(_string_id_global__name, _string_id_gui__teams_heading);
    set_disabled_element(_string_id_global__value, _string_id_gui__teams_info);
  }
}


// @address 0x4b0ed8 ?apply_initial_state@c_load_game_details_screen_message@@UBAXPAVc_gui_screen_widget@@@Z
void c_load_game_details_screen_message::apply_initial_state(c_gui_screen_widget *screen_widget) const
{
  c_gui_game_details *game_details = static_cast<c_gui_game_details *>(screen_widget);
  game_details->m_selected_player_index = m_initial_state;
  memcpy(&game_details->m_game_data, m_game_details, sizeof(game_details->m_game_data));
}

// 0x499cb8
// Short tag strings are zero-padded to 4 bytes.
// @address 0x507e0 k_game_details_tag_selected_player_name
// @address 0x507fc k_game_details_tag_squad_join_status
// @address 0x5081c k_game_details_tag_party_player_count
// @address 0x50838 k_game_details_tag_party_player_max
// @address 0x50850 k_game_details_tag_first_player_name
// @address 0x50878 k_game_details_tag_game_mode_name
// @address 0x50890 k_game_details_tag_game_status_text
// @address 0x508ac k_game_details_tag_map_name_alias
// @address 0x508c4 k_magic_string_difficulty
// @address 0x508e8 k_game_details_tag_variant_name
// @address 0x50900 k_game_details_tag_description_text
// @address 0x50920 k_game_details_tag_time_remaining
// @address 0x5094c k_game_details_tag_first_detail_number
// @address 0x50974 k_game_details_tag_second_detail_number
// @address 0x5099c k_game_details_tag_campaign_name
// @address 0x509b4 k_game_details_tag_campaign_detail_text
// @address 0x509dc k_magic_string_map_name
// @address 0x509f0 k_game_details_tag_variant_short_name
// @address 0x50a14 k_game_details_tag_team_count
// @rdata 0x820507e0..0x82050a2c
extern "C" {
const wchar_t k_game_details_tag_selected_player_name[] = {
    '<', 'p', 'l', 'a', 'y', 'e', 'r', '-', 'n', 'a', 'm', 'e', 0, 0
};
const wchar_t k_game_details_tag_squad_join_status[] = {
    '<', 'p', 'a', 'r', 't', 'y', '-', 'j', 'o', 'i', 'n', 'a', 'b', 'l', 'e', 0
};
const wchar_t k_game_details_tag_party_player_count[] = {
    '<', 'p', 'l', 'a', 'y', 'e', 'r', '-', 'c', 'o', 'u', 'n', 't', 0
};
const wchar_t k_game_details_tag_party_player_max[] = {
    '<', 'p', 'l', 'a', 'y', 'e', 'r', '-', 'm', 'a', 'x', 0
};
const wchar_t k_game_details_tag_first_player_name[] = {
    '<', 'p', 'a', 'r', 't', 'y', '-', 'l', 'e', 'a', 'd', 'e', 'r', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_game_mode_name[] = {
    '<', 'm', 'o', 'd', 'e', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_game_status_text[] = {
    '<', 's', 't', 'a', 't', 'u', 's', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_map_name_alias[] = {
    '<', 'l', 'e', 'v', 'e', 'l', '-', 'i', 'n', 'f', 'o', 0
};
const wchar_t k_magic_string_difficulty[] = {
    '<', 'd', 'i', 'f', 'f', 'i', 'c', 'u', 'l', 't', 'y', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_variant_name[] = {
    '<', 'f', 'i', 'l', 'm', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_description_text[] = {
    '<', 'p', 'l', 'a', 'y', 'l', 'i', 's', 't', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_time_remaining[] = {
    '<', 't', 'i', 'm', 'e', '-', 'r', 'e', 'm', 'a', 'i', 'n', 'i', 'n', 'g', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_first_detail_number[] = {
    '<', 's', 'c', 'o', 'r', 'e', '-', 't', 'o', '-', 'w', 'i', 'n', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_second_detail_number[] = {
    '<', 'l', 'e', 'a', 'd', 'i', 'n', 'g', '-', 's', 'c', 'o', 'r', 'e', '-', 'i', 'n', 'f', 'o', 0
};
const wchar_t k_game_details_tag_campaign_name[] = {
    '<', 'g', 'a', 'm', 'e', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_game_details_tag_campaign_detail_text[] = {
    '<', 'g', 'a', 'm', 'e', '-', 'v', 'a', 'r', 'i', 'a', 'n', 't', '-', 'i', 'n', 'f', 'o', 0, 0
};
const wchar_t k_magic_string_map_name[] = {
    '<', 'm', 'a', 'p', '-', 'i', 'n', 'f', 'o', 0
};
const wchar_t k_game_details_tag_variant_short_name[] = {
    '<', 'm', 'a', 'p', '-', 'v', 'a', 'r', 'i', 'a', 'n', 't', '-', 'i', 'n', 'f', 'o', 0
};
const wchar_t k_game_details_tag_team_count[] = {
    '<', 't', 'e', 'a', 'm', 's', '-', 'i', 'n', 'f', 'o', 0
};
}
// @rdata-end
// @address 0x4b0fa8 ?initialize@c_gui_game_details@@UAAXXZ
void c_gui_game_details::initialize()
{
    c_gui_screen_widget::initialize();
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_selected_player_name, this, (bool (*)(void *, wchar_t *, long))parse_player_name));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_squad_join_status, this, (bool (*)(void *, wchar_t *, long))parse_party_joinable));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_game_details_tag_party_player_count, this, parse_party_player_count));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_game_details_tag_party_player_max, this, parse_party_player_max));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_first_player_name, this, (bool (*)(void *, wchar_t *, long))parse_party_leader));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_game_mode_name, this, (bool (*)(void *, wchar_t *, long))parse_mode));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_game_status_text, this, (bool (*)(void *, wchar_t *, long))parse_status));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_map_name_alias, this, (bool (*)(void *, wchar_t *, long))parse_level));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_difficulty, this, (bool (*)(void *, wchar_t *, long))parse_difficulty));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_game_details_tag_variant_name, this, (bool (*)(void *, wchar_t *, long))parse_film));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_description_text, this, (bool (*)(void *, wchar_t *, long))parse_playlist));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_game_details_tag_time_remaining, this, parse_time_remaining));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_first_detail_number, this, (bool (*)(void *, wchar_t *, long))parse_score_to_win));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_second_detail_number, this, (bool (*)(void *, wchar_t *, long))parse_leading_score));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_campaign_name, this, (bool (*)(void *, wchar_t *, long))parse_game));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_campaign_detail_text, this, (bool (*)(void *, wchar_t *, long))parse_game_variant));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_magic_string_map_name, this, (bool (*)(void *, wchar_t *, long))parse_map));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(
        k_game_details_tag_variant_short_name, this, (bool (*)(void *, wchar_t *, long))parse_map_variant));
    this->add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
            c_magic_string_game_tag_parser(k_game_details_tag_team_count, this, (bool (*)(void *, wchar_t *, long))parse_teams));
}

// @address 0x4b15d0 ?update_render_state@c_gui_game_details@@UAAXK@Z
void c_gui_game_details::update_render_state(unsigned long current_milliseconds)
{
  c_gui_widget::update_render_state(current_milliseconds);
  s_network_squad_status_data_game_details *view = &m_game_data.game_details;
  c_gui_widget *widget = get_child_widget(_gui_bitmap, _string_id_gui__connection_quality);
  s_player_configuration *entry = &view->players[m_selected_player_index].configuration_data;
  if (widget) {
    if (view->session_class == _network_session_class_xbox_live) {
      short frame_count = 0;
      c_gui_bitmap_widget *frame = static_cast<c_gui_bitmap_widget *>(widget);
      bitmap_group *definition = (bitmap_group *)tag_get('bitm', frame->m_definition.bitmap_reference_index);
      if (definition) {
        long count = definition->sequences.count ? ((bitmap_group_sequence *)definition->sequences.address)->sprites.count : definition->bitmaps.count;
        frame_count = (short)count;
      }
      short *minimum = &view->connection_quality;
      short maximum = (short)(frame_count - 1);
      if (*minimum > maximum)
        minimum = &maximum;
      frame->m_override_sprite_frame = *minimum;
    } else {
      widget->set_visible(false);
    }
  }
  if (entry) {
    ::tint_widget_to_change_color(
        get_child_widget(_gui_bitmap, _string_id_gui__base_color),
        entry->client.appearance.change_color_index[_object_change_color_primary],
        false);
  }
}


// @address 0x4b1eb8 ?try_and_get_render_data_emblem_info@c_gui_game_details@@UAA_NPAVc_gui_widget@@PAUs_emblem_info@@@Z
bool c_gui_game_details::try_and_get_render_data_emblem_info(c_gui_widget *bitmap_widget, s_emblem_info *emblem_info)
{
  bool result = false;
  if (bitmap_widget->m_name == _string_id_gui__party_leader_emblem) {
    long index = m_selected_player_index;
    s_network_squad_status_data_game_details *view = &m_game_data.game_details;
    if (index >= 0 && index < view->player_count) {
      result = true;
      *emblem_info = view->players[index].configuration_data.client.appearance.emblem_info;
    }
  }
  if (result) {
    return result;
  }
  return false;
}


// @address 0x4b1f38 parse_player_name
extern "C" bool parse_player_name(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  ustrnzcpy(buffer, static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.players[
      static_cast<c_gui_game_details *>(screen)->m_selected_player_index].configuration_data.host.player_name, buffer_length);
  return true;
}

// @address 0x4b1f78 parse_party_joinable
extern "C" bool parse_party_joinable(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  c_static_wchar_string<1024> text;
  text.m_string[0] = 0;
  long string_id = user_interface_remote_squad_is_joinable(&static_cast<c_gui_game_details *>(screen)->m_game_data)
      ? _string_id_gui__joinable_yes
      : _string_id_gui__joinable_no;
  screen->get_string_by_string_id(string_id, &text);
  ustrnzcpy(buffer, text.m_string, buffer_length);
  return true;
}

// 0x49acf8
bool parse_party_player_count(void *screen, wchar_t *buffer, long buffer_length)
{
  const s_network_squad_status_data_game_details *details = &static_cast<c_gui_game_details *>(screen)->m_game_data.game_details;
  short count = details->current_private_players + details->current_public_players;
  usnzprintf(buffer, buffer_length, game_engine_number_format(), count);
  return true;
}

// 0x49ad40
bool parse_party_player_max(void *screen, wchar_t *buffer, long buffer_length)
{
  const s_network_squad_status_data_game_details *details = &static_cast<c_gui_game_details *>(screen)->m_game_data.game_details;
  short player_count = details->current_private_players + details->current_public_players;
  short maximum_player_count = player_count + details->open_private_slot_count + details->open_public_slot_count;
  usnzprintf(buffer, buffer_length, game_engine_number_format(), maximum_player_count);
  return true;
}


namespace {
static __forceinline bool gui_game_details_global_string_get(long string_id, c_static_wchar_string<1024> *string)
{
    bool result = false;
    string->m_string[0] = 0;
    if (string_id != -1) {
        const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
        if (globals) {
            long string_list_index = globals->ui_string_list.index;
            if (string_list_index != -1) {
                string_list_get_interface_string(string_list_index, string_id, string);
                result = true;
            }
        }
    }
    return result;
}

}

// @address 0x4b20a0 parse_party_leader
extern "C" bool parse_party_leader(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  ustrnzcpy(buffer, static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.players[0].configuration_data.host.player_name, buffer_length);
  return true;
}

// @address 0x4b20d0 parse_mode
extern "C" bool parse_mode(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  bool success = false;
  c_static_wchar_string<1024> text;
  switch (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_mode) {
  case _gui_game_setup_mode_campaign:
    gui_game_details_global_string_get(_string_id_gui__campaign, &text);
    break;
  case _gui_game_setup_mode_multiplayer:
    gui_game_details_global_string_get(_string_id_gui__custom_game, &text);
    break;
  case _gui_game_setup_mode_matchmaking:
    gui_game_details_global_string_get(_string_id_gui__matchmaking, &text);
    break;
  case _gui_game_setup_mode_mapeditor:
    gui_game_details_global_string_get(_string_id_gui__mapeditor, &text);
    break;
  case _gui_game_setup_mode_theater:
    gui_game_details_global_string_get(_string_id_gui__theater, &text);
    break;
  default:
    gui_game_details_global_string_get(_string_id_global__unknown, &text);
    break;
  }
  if (text.length() > 0) {
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    success = true;
  }
  return success;
}

// @address 0x4b2250 parse_status
extern "C" bool parse_status(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  c_static_wchar_string<1024> text;
  bool success = false;
  switch (static_cast<short>(static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_state)) {
  case _session_game_mode_none:
    screen->get_string_by_string_id(_string_id_gui__status_info_leaving, &text);
    break;
  case _session_game_mode_pregame:
    screen->get_string_by_string_id(_string_id_gui__status_info_in_pregame_lobby, &text);
    break;
  case _session_game_mode_matchmaking:
    screen->get_string_by_string_id(_string_id_gui__status_info_matchmaking, &text);
    break;
  case _session_game_mode_ingame:
    switch (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_mode) {
    case _gui_game_setup_mode_mapeditor:
      screen->get_string_by_string_id(_string_id_gui__status_info_editing_map, &text);
      break;
    case _gui_game_setup_mode_theater:
      screen->get_string_by_string_id(_string_id_gui__status_info_watching_a_film, &text);
      break;
    default:
      screen->get_string_by_string_id(_string_id_gui__status_info_game_in_progress, &text);
      break;
    }
    break;
  case _session_game_mode_postgame:
    screen->get_string_by_string_id(_string_id_gui__status_info_in_postgame_lobby, &text);
    break;
  }
  if (text.length() > 0) {
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    success = true;
  }
  return success;
}

// 0x49b068
extern "C" bool parse_level(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  return parse_map(screen, buffer, buffer_length);
}

// @address 0x4b2368 parse_difficulty
extern "C" bool parse_difficulty(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  c_static_wchar_string<1024> text;
  bool success = false;
  switch (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.campaign_difficulty_level) {
  case _campaign_difficulty_level_easy:
    gui_game_details_global_string_get(_string_id_global__easy, &text);
    break;
  case _campaign_difficulty_level_normal:
    gui_game_details_global_string_get(_string_id_global__normal, &text);
    break;
  case _campaign_difficulty_level_hard:
    gui_game_details_global_string_get(_string_id_global__heroic, &text);
    break;
  case _campaign_difficulty_level_impossible:
    gui_game_details_global_string_get(_string_id_global__legendary, &text);
    break;
  default:
    gui_game_details_global_string_get(_string_id_global__normal, &text);
    break;
  }
  if (text.length() > 0) {
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    success = true;
  }
  return success;
}

// @address 0x4b2488 parse_film
extern "C" bool parse_film(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  ustrnzcpy(buffer, static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.saved_film_name, buffer_length);
  return true;
}

static __forceinline unsigned int gui_game_details_ustrnlen(const wchar_t *text, long capacity)
{
  unsigned int length;
  for (length = 0; length < (unsigned int)capacity && text[length] != 0; ++length) {}
  return length;
}

// @address 0x4b24b8 parse_playlist
extern "C" bool parse_playlist(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  copy_narrow_to_wide(static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.playlist_name,
      (short *)buffer, buffer_length, 0);
  if (gui_game_details_ustrnlen(buffer, buffer_length) == 0) {
    c_static_wchar_string<1024> text;
    screen->get_string_by_string_id(_string_id_gui__playlist_unknown, &text);
    if (text.length() > 0) {
      ustrnzcpy(buffer, text.get_string(), buffer_length);
    }
  }
  return true;
}

// 0x49b270
bool parse_time_remaining(void *screen, wchar_t *buffer, long buffer_length)
{
  c_static_wchar_string<1024> text;
  bool success = false;
  if (user_interface_get_timespan_string(
      static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_timer_seconds,
      _user_interface_timespan_format_hours_minutes_seconds, 0, &text)) {
    text.copy_to(buffer, buffer_length);
    success = true;
  }
  return success;
}

// 0x49b2e0
extern "C" bool parse_score_to_win(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  usnzprintf(buffer, buffer_length, game_engine_number_format(), static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.target_score);
  return true;
}

// 0x49b320
extern "C" bool parse_leading_score(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  usnzprintf(buffer, buffer_length, game_engine_number_format(), static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.current_score);
  return true;
}

#if !defined(_XBOX) || defined(__clang__)
// The Xbox image places this table at 0x33614 (see gui_screen_game_options.cpp); other builds define its contents.
const long k_game_engine_type_string_ids[11] = {
    _string_id_global__unknown, _string_id_global__capture_the_flag, _string_id_global__slayer,
    _string_id_global__oddball, _string_id_global__king_of_the_hill, _string_id_global__sandbox,
    _string_id_global__vip, _string_id_global__juggernaut, _string_id_global__territories,
    _string_id_global__assault, _string_id_global__infection,
};
#endif

// 0x49b360
extern "C" bool parse_game(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  c_static_wchar_string<1024> text;
  bool success = false;
  if (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.campaign_id != -1) {
    gui_game_details_global_string_get(_string_id_gui__coop, &text);
  } else if (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_type >= _game_engine_type_ctf
      && static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_type <= _game_engine_type_infection) {
    long string_id = (unsigned long)static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_type <= _game_engine_type_infection
        ? k_game_engine_type_string_ids[static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_type]
        : _string_id_global__unknown;
    user_interface_global_string_get(string_id, (unsigned short *)text.m_string);
  } else {
    text.m_string[0] = 0;
  }
  if (text.length() > 0) {
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    success = true;
  }
  return success;
}

// @address 0x4b2738 parse_game_variant
extern "C" bool parse_game_variant(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  ustrnzcpy(buffer, static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_variant_name, buffer_length);
  return true;
}

// @address 0x4b2768 parse_map
extern "C" bool parse_map(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  bool result = false;
  long campaign_id = static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.campaign_id;
  s_level_datum level;
  c_static_wchar_string<1024> text;
  if (campaign_id != -1) {
    long map_id = static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.map_id;
    if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &level))
      text.set(level.name);
  } else if (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_type >= _game_engine_type_ctf
      && static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_engine_type <= _game_engine_type_infection) {
    long map_id = static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.map_id;
    if (levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &level))
      text.set(level.name);
  }
  if (text.length() > 0) {
    ustrnzcpy(buffer, text.get_string(), buffer_length);
    result = true;
  }
  return result;
}

// @address 0x4b2820 parse_map_variant
extern "C" bool parse_map_variant(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  ustrnzcpy(buffer, static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.map_variant_name, buffer_length);
  return true;
}

// @address 0x4b2850 parse_teams
extern "C" bool parse_teams(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length)
{
  c_static_wchar_string<1024> text;
  bool success = false;
  if (static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_has_teams == 0) {
    gui_game_details_global_string_get(_string_id_gui__teams_info_none, &text);
    if (text.length() > 0) {
      ustrnzcpy(buffer, text.get_string(), buffer_length);
      success = true;
    }
  } else {
    usnzprintf(buffer, buffer_length, game_engine_number_format(), static_cast<c_gui_game_details *>(screen)->m_game_data.game_details.game_team_count);
    success = true;
  }
  return success;
}

// @address 0x50d118 parse_xml_lobby_delaying_player


extern "C" bool parse_xml_lobby_delaying_player(void *, wchar_t *buffer, long buffer_length)
{
  bool success = false;
  if (::user_interface_squad_exists()) {
    long index = network_squad_session_get_countdown_delayed_culprit();
    if (index != -1) {
      const s_player_configuration *entry = ::user_interface_squad_get_player_data(index);
      if (entry) {
        ustrnzcpy(buffer, entry->host.player_name, buffer_length);
        success = true;
      }
    }
  }
  return success;
}

// 0x49a680 c_gui_game_details::create_list_widget
c_gui_list_widget *c_gui_game_details::create_list_widget(const s_list_widget_block *definition)
{
    if (definition->override_definition.core.widget_identifier == _string_id_gui__roster) {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_roster_list_widget), 0, 0);
        if (memory)
            return new (memory) c_gui_roster_list_widget(false, false);
    } else {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_list_widget), 0, 0);
        if (memory)
            return new (memory) c_gui_list_widget;
    }
    return 0;
}

// @address 0x4b16d8 ?initialize_datasource@c_gui_game_details@@UAAXXZ
void c_gui_game_details::initialize_datasource()
{
  c_gui_screen_widget::initialize_datasource();
  c_gui_static_squad_roster_data *roster = (c_gui_static_squad_roster_data *)user_interface_malloc_tracked(sizeof(c_gui_static_squad_roster_data), 0, 0);
  if (roster) {
    roster = new (roster) c_gui_static_squad_roster_data;
    if (roster->initialize(_string_id_gui__roster)) {
      const s_network_squad_status_data_game_details *details = &m_game_data.game_details;
      for (long i = 0; i < details->player_count; i++) {
        s_player_configuration *configuration = &m_player_configuration_storage[i];
        memcpy(configuration, &details->players[i].configuration_data, sizeof(*configuration));
        roster
            ->add_player_internal(c_gui_roster_data::_player_row_type_player, -1, &details->players[i].identifier,
                (const s_player_configuration *)configuration, k_no_controller, c_gui_roster_data::_voice_state_none, c_gui_roster_data::_special_status_none, false, false);
      }
      add_datasource(roster);
    } else {
      roster->~c_gui_static_squad_roster_data();
      user_interface_free(roster);
    }
  }
  c_gui_game_details_menu_datasource *menu =
      (c_gui_game_details_menu_datasource *)user_interface_malloc_tracked(sizeof(c_gui_game_details_menu_datasource), 0, 0);
  if (menu) {
    menu = new (menu) c_gui_game_details_menu_datasource;
    if (menu->initialize(_string_id_gui__game_details_menu)) {
      const s_network_squad_status_data *data = &m_game_data;
      add_datasource(menu);
      menu->show_only_necessary_fields(data, get_any_responding_controller(), m_selected_player_index);
    } else {
      menu->~c_gui_game_details_menu_datasource();
      user_interface_free(menu);
    }
  }
  c_gui_game_details_info_datasource *info =
      (c_gui_game_details_info_datasource *)user_interface_malloc_tracked(sizeof(c_gui_game_details_info_datasource), 0, 0);
  if (info) {
    info = new (info) c_gui_game_details_info_datasource;
    if (info->initialize(_string_id_gui__game_details_info)) {
      const s_network_squad_status_data *data = &m_game_data;
      add_datasource(info);
      info->show_only_necessary_fields(data, get_any_responding_controller(), m_selected_player_index);
    } else {
      info->~c_gui_game_details_info_datasource();
      user_interface_free(info);
    }
  }
}

// @address 0x4b1a08 ?handle_controller_input_message@c_gui_game_details@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_game_details::handle_controller_input_message(const c_controller_input_message *input) {
    bool handled = false;
    c_gui_widget *focused = get_focused_widget();
    c_gui_list_widget *parent = focused && focused->get_type() == _gui_list_item ? gui_widget_get_parent_list(focused) : 0;
    c_gui_list_widget *menu = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__game_details_menu);
    c_gui_list_widget *players = (c_gui_list_widget *)get_child_widget(_gui_list, _string_id_gui__roster);
    const s_network_squad_status_data_game_details *details = &m_game_data.game_details;
    switch (input->get_event_type()) {
    case _event_type_tab_left:
        if (parent == players) {
            transfer_focus_to_list(
                    menu, (menu)->get_focused_element_handle(), true, false);
            handled = true;
        }
        break;
    case _event_type_tab_right:
        if (parent == menu && details->session_class == _network_session_class_xbox_live) {
            transfer_focus_to_list(
                    players, (players)->get_focused_element_handle(), true, false);
            handled = true;
        }
        break;
    case _event_type_button_press:
        if (input->get_component() == _controller_component_button_a && parent == players) {
            void *controller = &g_controller_globals.controller[input->get_controller()];
            if (controller) {
                const s_player_identifier *identifier = &details->players[(players)->get_focused_element_handle()].identifier;
                const s_player_configuration *configuration = &details->players[(players)->get_focused_element_handle()].configuration_data;
                s_player_identifier local_identifier;
                ((const void *)((c_controller_interface const *)controller)->get_player_identifier(&local_identifier));
                if (identifier && configuration) {
                    void *storage = ::user_interface_malloc_tracked(sizeof(c_load_player_select_screen_message), (char const *)(0), 0);
                    if (storage) {
                        long name = tls_game_globals()->options.game_mode == _game_mode_ui_shell
                            ? _string_id_gui__player_select
                            : _string_id_gui__scoreboard_player_select;
                        long screen_name = get_name();
                        long controller_index = input->get_controller();
                        long render_window = get_render_window();
                        c_load_player_select_screen_message *message = new (storage) c_load_player_select_screen_message(name,
                            (e_controller_index)controller_index, (e_window_index)render_window, screen_name,
                            &local_identifier, identifier, configuration);
                        handled = true;
                        message->set_parent_screen_index(get_screen_index());
                        ::user_interface_messaging_post(message);
                    }
                }
            }
        }
        break;
    }
    if (!(unsigned char)handled)
        return c_gui_screen_widget::handle_controller_input_message(input);
    return handled;
}
// @address 0x490770 ?user_interface_join_remote_session@@YAX_NW4e_network_session_class@@PBUs_transport_secure_identifier@@PBUs_transport_secure_address@@PBUs_transport_secure_key@@@Z
// @address 0x21eee0 ?overlapped_task_start_internal@@YA_NPAVc_overlapped_task@@PBDJ@Z
// @address 0x4b1c68 ?handle_list_item_chosen@c_gui_game_details@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_game_details::handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
    bool handled = false;
    long action = -1;
    long selected_player = m_selected_player_index;
    const s_player_information *player = &m_game_data.game_details.players[selected_player];
    unsigned __int64 xuid = player->configuration_data.client.xuid;
    if (list_name == _string_id_gui__game_details_menu) {
        if (datasource->get_string_id_value(list_item_widget->get_element_handle(), _string_id_gui__options_list, &action)) {
            switch (action) {
            case _string_id_gui__option_join: {
                const s_network_squad_status_data_game_details *details = &m_game_data.game_details;
                if (details->player_count < 16 && details->session_class != _network_session_class_offline) {
                    user_interface_join_remote_session(false, (e_network_session_class)details->session_class,
                        &details->session_id, &details->secure_address,
                        &details->session_key);
                    transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                } else {
                    ::user_interface_play_sound(_ui_global_sound_effect_failure, m_definition.sound_override_reference_index);
                }
                handled = 1;
                break;
            }
            case _string_id_gui__option_invite:
                if (!m_invite_task.busy()) {
                    c_invite_task *task = &m_invite_task;
                    task->reset();
                    m_invite_task.m_controller_index = message->get_controller();
                    m_invite_task.m_target_xuid = xuid;
                    m_invite_task.m_message_text[0] = 0;
                    overlapped_task_start_internal(&m_invite_task, "..\\interface\\gui_screens\\game_details\\gui_game_details.cpp", 681);
                    datasource->set_disabled_element(_string_id_global__name, _string_id_gui__option_invite);
                    datasource->enable_element(_string_id_global__name, _string_id_gui__option_cantinvite);
                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__toast_invite_sent, 0, 0, k_any_controller, false, false);
                }
                handled = 1;
                break;
            case _string_id_gui__option_message: {
                long controller = message->get_controller();
                unsigned __int64 target = xuid;
                if (g_controller_globals.controller[controller].is_signed_in_to_live())
                    XShowMessageComposeUI(controller, &target, 1, 0);
                handled = 1;
                break;
            }
            }
        }
    }
    bool result = false;
    if ((unsigned char)handled) result = handled;
    return result;
}
