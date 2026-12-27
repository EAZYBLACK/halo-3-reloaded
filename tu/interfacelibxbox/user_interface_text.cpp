// interfacelibxbox/user_interface_text.obj: from the records 0x3c4a70 0x3c5b30 0x487638 0x492c20 0x492fa0 0x493258 0x4932c8 0x493478 0x4934d8 0x493538 0x493590 0x493690 0x493710 0x4937a8 0x4937f0 0x493858 0x4938f0 0x4939a8 0x4939c0 0x493a70 0x493ac0 0x493b28 0x493ce8 0x493d08 0x493d18 0x493d78 0x493ec8 0x493f58 0x493fe8 0x494060 0x4943b8 0x4944c8 0x4c6af0
// @flags /TP /O2 /Oc
enum { k_number_of_users = 4 };
#include "text/font_id_types.h"
#include "interface/user_interface_shared_constants.h"
#include "interface/hopper_information_types.h"
#include "cseries/cseries_types.h"
#include "math/real_math_types.h"
#include "memory/static_arrays.h"
#include "main/levels_map_datum_types.h"
#include "tag_files/tag_types.h"
#include "tag_files/string_ids.h"
#include "game/player_types.h"
#include "game/game_types.h"
#include "shell/shell.h"
#include "interface/user_interface.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "game/multiplayer_game_hopper.h"
#include "input/input_abstraction.h"
#include "interface/user_interface_matchmaking.h"
#include "interface/user_interface_text.h"
#include "interface/user_interface_text_render.h"
#include "math/color_math.h"
#include "text/draw_string.h"
#include "game/game_engine_display.h"
#include "interface/user_interface_controller.h"
#include "interface/game_tag_parser.h"
#include "interface/controller_types.h"
#include "networking/session/network_quality.h"
#include "interface/utf8_types.h"
#include "interface/user_interface_text_parser.h"
#include "networking/logic/network_leaderboard.h"
#include "cache/cache_file_progress_types.h"
#include "input/input_abstraction_types.h"
#include "interface/user_interface_shared_globals.h"
#include "networking/session/network_session_interface_types.h"
#include "memory/data_types.h"
#include "game/game_engine_base_variant.h"
#include "game/game_variant.h"
#include "game/map_variant.h"
#include "cseries/crt_xdk.h"
#include "text/text_group.h"
#include "networking/logic/network_squad_session_countdown.h"
#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"
#include <string.h>
#include <ppcintrinsics.h>
#include "main/levels_globals.h"
#include "interface/user_interface_clock.h"
#include "main/levels.h"
#include <wchar.h>
#include "interface/user_interface_utilities.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/logic/network_leaderboard_globals_types.h"
#include <math.h>
#include "text/font_cache_lock.h"
#include "text/font_cache_types.h"
#include "text/draw_string_types.h"
#include "text/rasterizer_draw_string_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "port_cui_canvas.h"
#endif
#include "interface/user_interface_text_types.h"
#include "interface/controller_inline.h"
#include "interface/user_interface_text_character_types.h"
#include "cseries/maximum.h"
#include "game/game_globals_inline.h"
#include "networking/online/online_nat_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "../../port/sdk/input/kbm_glyph.h"

static inline bool user_interface_kbm_prompts_active(long user_index)
{
    return (user_index == -1 || user_index == controller_get(_controller0)->m_user_index) && port_input_last_source_is_kbm() != 0;
}

// A binding's key: its keycap (keycap.h), or the label in brackets when the pack has no key for it.
static bool format_kbm_literal(const char *label, wchar_t *out, long cap, e_port_keycap_color color = k_keycap_silver)
{
    unsigned glyph = port_keycap_character(label, color);
    if (glyph && cap >= 2) {
        out[0] = (wchar_t)glyph;
        out[1] = 0;
        return true;
    }
    if (!label || !label[0]) {
        if (cap < 8) return false;
        ustrnzcpy(out, L"Unbound", cap);
        return true;
    }
    if (cap < 4) return false;
    long pos = 0;
    out[pos++] = L'[';
    for (const char *s = label; *s && pos < cap - 2; ++s)
        out[pos++] = (wchar_t)(unsigned char)*s;
    out[pos++] = L']';
    out[pos] = 0;
    return true;
}

static bool format_kbm_prompt(int kbm_action, wchar_t *out, long cap, e_port_keycap_color color)
{
    char buf[32];
    if (!port_input_kbm_action_label(kbm_action, buf, sizeof(buf)))
        return false;
    return format_kbm_literal(buf, out, cap, color);
}

static bool format_kbm_static_glyph(long character, wchar_t *out, long cap)
{
    unsigned control = port_kbm_glyph_control(character);
    if (control)
        return format_kbm_literal(port_input_kbm_control_label(control), out, cap, port_kbm_control_color(control));
    if (character != _unicode_private_font_icon_left_stick && character != _unicode_private_font_icon_right_stick)
        return false;
    if (character == _unicode_private_font_icon_left_stick && cap >= 5) {
        // the four keys port_input_kbm_stick_label names, each its own keycap
        static const unsigned move[] = { k_kbm_forward, k_kbm_left, k_kbm_back, k_kbm_right };
        static const unsigned nav[] = { PORT_XINPUT_DPAD_UP, PORT_XINPUT_DPAD_LEFT, PORT_XINPUT_DPAD_DOWN, PORT_XINPUT_DPAD_RIGHT };
        const unsigned *controls = port_kbm_has_camera(port_input_keyboard_role()) ? move : nav;
        int i = 0;
        for (; i < 4; ++i) {
            unsigned glyph = port_keycap_character(port_input_kbm_control_label(controls[i]), k_keycap_silver);
            if (!glyph) break;
            out[i] = (wchar_t)glyph;
        }
        if (i == 4) {
            out[4] = 0;
            return true;
        }
    }
    char label[64];
    return format_kbm_literal(port_input_kbm_stick_label(character == _unicode_private_font_icon_right_stick, label, sizeof(label))
        ? label : NULL, out, cap);
}
#endif

struct utf8;
struct s_font_header;
struct utf32;
struct s_font_character;

// @address 0x9900b8 ?g_level_globals@@3Us_level_globals@@A
// @address 0xf84c08 g_network_session_interface_local_users
// @address 0x10a0 k_font_cache_vtable
// @address 0xa5668 ??4?$c_http_stored_buffer_downloader@$0IA@@@QAAAAV0@ABV0@@Z
// @address 0x4aa538 ?string_contains_special_characters@@YA_NPB_W@Z
// @address 0x4aa758 ?parse_variant_name_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aa7b8 ?parse_hopper_name_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aa818 ?parse_hopper_description_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aa970 ?parse_motion_sensor_enabled_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aa9f0 ?parse_teams_enabled_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aaa88 ?parse_weapon_set_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aaad0 ?parse_controller_display_name_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aab38 ?parse_player_profile_name_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aabd0 ?parse_multiplayer_game_countdown_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aac88 ?parse_matchmaking_game_countdown_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aaca0 ?parse_map_load_percent@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aaff8 ?parse_game_engine_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aafc8 ?parse_hud_quantity_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
// @address 0x4aafe8 ?parse_hud_betrayer_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z

// @address 0x11a0100 ?g_last_known_session_state@@3Us_last_known_session_state@@A
s_last_known_session_state g_last_known_session_state;


static inline bool unicode_character_is_magic_character(wchar_t character)
{
    return character >= 0xf7ff && character <= 0xf8fe;
}

bool string_contains_special_characters(const wchar_t *string)
{
    bool result = false;
    for (const wchar_t *character = string; *character; character++) {
        if (unicode_character_is_magic_character(*character)) {
            result = true;
            break;
        }
        if (*character >= 0xe000 && *character <= 0xf8ff) {
            result = true;
            break;
        }
    }
    return result;
}

namespace {
static __forceinline void user_interface_text_gamertag_ascii_to_wchar(const char *source, wchar_t *destination, long maximum_count)
{
    const char *read = source;
    wchar_t *write = destination;
    long remaining = maximum_count;
    while (remaining > 0) {
        unsigned char character = (unsigned char)*read;
        if (remaining == 1)
            *write = 0;
        else if (character <= 127)
            *write = (wchar_t)(signed char)*read;
        else
            *write = 0x25a1;
        if (*read == 0)
            break;
        ++write;
        ++read;
        --remaining;
    }
}
}

// 0x493478
void parse_variant_name_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
    if (game_variant)
        g_last_known_session_state.variant_name.set(game_variant->get_name());
    text->set(g_last_known_session_state.variant_name.get_string());
}

void parse_hopper_name_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    s_hopper_information info;
    unsigned short hopper_identifier = network_squad_session_get_hopper();
    if (hopper_identifier != 0xffff)
        g_last_known_session_state.hopper_identifier = hopper_identifier;
    if (::user_interface_matchmaking_get_hopper_information(hopper_identifier, &info))
        text->set((const wchar_t *)info.name);
}

void parse_hopper_description_string(long, e_utf32, c_static_wchar_string<1024> *static_wchar_string)
{
    unsigned short hopper_identifier = network_squad_session_get_hopper();
    if (hopper_identifier != 0xffff)
        g_last_known_session_state.hopper_identifier = hopper_identifier;
    else
        hopper_identifier = g_last_known_session_state.hopper_identifier;
    const utf8 *description = multiplayer_game_hopper_get_description(hopper_identifier);
    if (description != 0)
        ::utf8_string_to_wchar_string(description, (wchar_t *)(static_wchar_string->m_string), 1024, (long *)(0));
}

namespace {
static __forceinline void user_interface_text_global_string_get(long string_id, c_static_wchar_string<1024> *string)
{
    string->m_string[0] = 0;
    if (string_id != -1) {
        const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
        if (globals) {
            long string_list_index = globals->ui_string_list.index;
            if (string_list_index != -1)
                string_list_get_interface_string(string_list_index, string_id, string);
        }
    }
}
}

// 0x493690
void parse_motion_sensor_enabled_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    if (user_interface_game_settings_get_game_variant())
        user_interface_text_global_string_get(_string_id_global__on, text);
    else
        user_interface_text_global_string_get(_string_id_global__off, text);
}

// 0x493710
void parse_teams_enabled_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
    if (game_variant != 0)
    {
        if (game_variant->get_active_variant()->get_miscellaneous_options()->get_teams_enabled())
            user_interface_text_global_string_get(_string_id_global__enabled, text);
        else
            user_interface_text_global_string_get(_string_id_global__disabled, text);
    }
    else
    {
        user_interface_text_global_string_get(_string_id_global__disabled, text);
    }
}

// 0x4937a8
void parse_weapon_set_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    user_interface_text_global_string_get(_string_id_global__normal, text);
}

// 0x4937f0
void parse_controller_display_name_string(long, e_utf32 character, c_static_wchar_string<1024> *string)
{
    long controller_index;
    switch (character) {
    case _unicode_private_use_player0_profile_name: controller_index = _controller0; break;
    case _unicode_private_use_player1_profile_name: controller_index = _controller1; break;
    case _unicode_private_use_player2_profile_name: controller_index = _controller2; break;
    case _unicode_private_use_player3_profile_name: controller_index = _controller3; break;
    // match: 0x4aaad0: __assume(0) tells c2 the default is dead so it emits no default path
    default: __assume(0);
    }
    string->set(g_controller_globals.controller[controller_index].m_display_name);
}

// 0x493858
void parse_player_profile_name_string(long, e_utf32 character, c_static_wchar_string<1024> *text)
{
    c_static_wchar_string<16> gamertag;
    long controller_index = _controller0;
    switch (character) {
    case _unicode_private_use_player0_gamertag: break;
    case _unicode_private_use_player1_gamertag: controller_index = _controller1; break;
    case _unicode_private_use_player2_gamertag: controller_index = _controller2; break;
    case _unicode_private_use_player3_gamertag: controller_index = _controller3; break;
    // match: 0x4aab38: __assume(0) tells c2 the default is dead so it emits no default path
    default: __assume(0);
    }
    if (online_user_get_gamertag(controller_index, &gamertag))
        text->set(gamertag.get_string());
}


// 0x4938f0
void parse_multiplayer_game_countdown_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    if (::user_interface_squad_in_or_after_countdown())
    {
        long seconds = maximum(::user_interface_squad_get_countdown_timer(), 0L);
        text->print(L"%d:%02d", seconds / 60, seconds % 60);
    }
    else
    {
        text->set(L"-:--");
    }
}

// 0x4939a8
void parse_matchmaking_game_countdown_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    text->print(L":%02d", 0);
}

// @address 0x4aad50 ?parse_name_of_player_who_last_delayed_countdown@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_name_of_player_who_last_delayed_countdown(long, e_utf32, c_static_wchar_string<1024> *text)
{
    long player_index = network_squad_session_get_countdown_delayed_culprit();
    if (player_index != -1)
    {
        const s_player_configuration *player_data = ::user_interface_squad_get_player_data(player_index);
        if (player_data != 0)
            text->set(player_data->host.name);
    }
}

// @address 0x4aada0 ?parse_squad_leader_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_squad_leader_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    long leader_player_index = ::user_interface_squad_get_leader_player_index();
    if (leader_player_index != -1)
    {
        const s_player_configuration *player_data = ::user_interface_squad_get_player_data(leader_player_index);
        if (player_data != 0)
            g_last_known_session_state.leader_name.set(player_data->host.name);
    }
    text->set(g_last_known_session_state.leader_name.get_string());
}

// 0x493ce8
void parse_hud_quantity_string(long, e_utf32 character, c_static_wchar_string<1024> *text)
{
    long quantity = 0;
    if (character == _unicode_private_use_hud_quantity)
        quantity = 42;
    text->print(L"%d", quantity);
}

void parse_hud_betrayer_string(long, e_utf32, c_static_wchar_string<1024> *static_wchar_string)
{
    static_wchar_string->m_string[0] = 0;
}

// 0x493d18
void parse_game_engine_string(long, e_utf32 character, c_static_wchar_string<1024> *text)
{
    if (game_is_multiplayer())
    {
        wchar_t buffer[24];
        if (character == _unicode_private_use_game_engine_round_time_left)
            game_engine_parse_utf_character(buffer);
        text->set(buffer);
    }
}

// @address 0x4ab058 ?parse_network_game_player_count@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_network_game_player_count(long, e_utf32, c_static_wchar_string<1024> *text)
{
    long strings[17] = {
        _string_id_global__0, _string_id_global__1, _string_id_global__2, _string_id_global__3, _string_id_global__4,
        _string_id_global__5, _string_id_global__6, _string_id_global__7, _string_id_global__8, _string_id_global__9,
        _string_id_global__10, _string_id_global__11, _string_id_global__12, _string_id_global__13, _string_id_global__14,
        _string_id_global__15, _string_id_global__16,
    };
    unsigned long count = 0;
    network_group_session_get_membership(0, 0, 0, 0, 0, 0, 0, (long *)&count, 0, 0);
    long player_count = maximum(user_interface_squad_get_player_count(), (long)count);
    if (player_count > 0)
        g_last_known_session_state.player_count = player_count < 16 ? player_count : 16;
    user_interface_global_string_get(strings[g_last_known_session_state.player_count], reinterpret_cast<unsigned short *>(text->m_string));
}

bool online_user_get_gamertag(long user_index, c_static_wchar_string<16> *gamertag)
{
    bool result = false;
    char name[16];
    if (XUserGetName(user_index, name, 16) == 0) {
        user_interface_text_gamertag_ascii_to_wchar(name, gamertag->m_string, 16);
        result = true;
    }
    return result;
}

// @address 0x4aa870 ?parse_mapname_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_mapname_string(long, e_utf32, c_static_wchar_string<1024> *text)
{
    s_level_datum level;
    memset(&level, 0, sizeof(level));
    e_campaign_id campaign_id;
    e_map_id map_id;
    if (!level.name[0] && network_life_cycle_session_get_map(&campaign_id, &map_id))
    {
        if (campaign_id != -1)
            levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &level);
        else
            levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &level);
    }
    if (!level.name[0])
    {
        const s_user_interface_globals *session = &g_user_interface_globals;
        long campaign = session->m_selected_campaign_id.peek();
        long map = session->m_selected_campaign_map_id.peek();
        if (campaign != -1 && map != -1)
            levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map, &level);
    }
    if (level.name[0])
        g_last_known_session_state.map_name.set(level.name);
    text->set(g_last_known_session_state.map_name.get_string());
}

void parse_map_load_percent(long, e_utf32, c_static_wchar_string<1024> *text)
{
    long map_id = g_user_interface_globals.m_selected_campaign_map_id.peek();
    float progress = 0.0f;
    s_level_datum map;
    if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels,
            map_id, &map))
        progress = ::cache_file_map_progress_helper(_scenario_type_solo, (char const *)(map.scenario_file), _cache_file_progress_completed);
    text->print(L"%d", (long)(progress * 100.0f));
}

static __forceinline unsigned int user_interface_text_ustrnlen(const wchar_t *text, long capacity)
{
    unsigned int length;
    for (length = 0; length < (unsigned int)capacity && text[length] != 0; ++length) {}
    return length;
}
// @address 0x49e908 ?parse_magic_character@c_user_interface_text_parse_manager@@QAA_N_WPA_WJ@Z
bool c_user_interface_text_parse_manager::parse_magic_character(wchar_t character, wchar_t *result_buffer, long result_buffer_length)
{
    bool result = false;
    wchar_t replacement[1024];
    replacement[0] = 0;
    for (long parser_index = 0; parser_index < g_parse_manager.m_tag_parser_count; ++parser_index)
    {
        if (g_parse_manager.m_tag_parsers[parser_index].parser->get_magic_character() == character)
        {
            if (static_cast<c_magic_string_game_tag_parser *>(g_parse_manager.m_tag_parsers[parser_index].parser)->get_magic_string(replacement, 1024))
            {
                long replacement_length = user_interface_text_ustrnlen(replacement, 1024);
                long text_length = user_interface_text_ustrnlen(result_buffer, result_buffer_length);
                if (replacement_length == 0)
                    memmove(result_buffer, result_buffer + 1, text_length * sizeof(wchar_t));
                else if (replacement_length == 1)
                    *result_buffer = *replacement;
                else
                {
                    long total_length = text_length + replacement_length;
                    if (total_length > result_buffer_length)
                        replacement_length = replacement_length - total_length + result_buffer_length;
                    long length_delta = replacement_length - 1;
                    long new_length = text_length + length_delta + 1;
                    long shift_bytes = length_delta * sizeof(wchar_t);
                    void *destination = reinterpret_cast<char *>(result_buffer + 1) + shift_bytes;
                    const void *source = result_buffer + 1;
                    long move_count = text_length - 1 > result_buffer_length - length_delta - 1 ? result_buffer_length - length_delta - 1 : text_length - 1;
                    if (move_count > 0)
                        memmove(destination, source, move_count * sizeof(wchar_t));
                    memcpy(result_buffer, replacement, shift_bytes + sizeof(wchar_t));
                    result_buffer[new_length - 1] = 0;
                }
                result = true;
            }
            break;
        }
    }
    return result;
}

#if !defined(_XBOX) || defined(__clang__)
static const wchar_t *g_kbm_parse_context_string = 0;

static bool kbm_wcs_contains_ci(const wchar_t *haystack, const char *needle)
{
    if (!haystack || !needle || !needle[0])
        return false;
    for (const wchar_t *h = haystack; *h; ++h) {
        const wchar_t *hp = h;
        const char *np = needle;
        while (*hp && *np) {
            unsigned int hc = (unsigned int)*hp;
            unsigned int nc = (unsigned char)*np;
            if (hc >= 'A' && hc <= 'Z') hc += 'a' - 'A';
            if (nc >= 'A' && nc <= 'Z') nc += 'a' - 'A';
            if (hc != nc)
                break;
            ++hp;
            ++np;
        }
        if (*np == 0)
            return true;
    }
    return false;
}
#endif

// @address 0x4aa5a8 ?user_interface_parse_string@@YA_NJPA_WJ@Z
bool user_interface_parse_string(long user_index, wchar_t *text, long maximum_characters)
{
#if !defined(_XBOX) || defined(__clang__)
    const wchar_t *prev_context_string = g_kbm_parse_context_string;
    g_kbm_parse_context_string = text;
#endif
    bool result = true;
    long string_length = wcslen(text);
    for (wchar_t *p = text; *p; ++p) {
        if (unicode_character_is_magic_character(*p)) {
            if (!g_parse_manager.parse_magic_character(*p, p, maximum_characters - (p - text))) {
                result = false;
                break;
            }
        } else {
            c_static_wchar_string<1024> replacement;
            long characters_consumed = 0;
            long character = *p;
            replacement.m_string[0] = 0;
            if (character >= 0xe000 && character <= 0xf8ff) {
                for (unsigned int i = 0; i < 127; ++i) {
                    if (character == g_parse_text_table[i].private_character) {
                        if (g_parse_text_table[i].parser_function) {
                            g_parse_text_table[i].parser_function(user_index, (e_utf32)character, &replacement);
                            characters_consumed = 1;
                        }
                        break;
                    }
                }
#if !defined(_XBOX) || defined(__clang__)
                if (user_interface_kbm_prompts_active(user_index)) {
                    if (!characters_consumed && format_kbm_static_glyph(character, replacement.m_string, 1024))
                        characters_consumed = 1;
                    else if (character == _unicode_private_use_animating_left_thumbstick || character == _unicode_private_use_animating_right_thumbstick)
                        format_kbm_static_glyph(replacement.m_string[0], replacement.m_string, 1024);
                }
#endif
            }
            long replacement_length = wcslen(replacement.get_string());
            if (replacement_length > 0) {
                wchar_t *destination = p;
                long length_delta = replacement_length - characters_consumed;
                long position = destination - text;
                long remaining = string_length - position;
                if (string_length + length_delta < maximum_characters) {
                    if (remaining > 0)
                        memmove(destination + replacement_length, destination + characters_consumed, remaining * 2);
                    memcpy(destination, replacement.get_string(), replacement_length * 2);
                    string_length += length_delta;
                    text[string_length] = 0;
#if !defined(_XBOX) || defined(__clang__)
                    p += replacement_length - 1;
#endif
                }
            }
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    g_kbm_parse_context_string = prev_context_string;
#endif
    return result;
}

// @address 0x4ab1a8 ?parse_coop_level_name@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_coop_level_name(long user_index, e_utf32 character, c_static_wchar_string<1024> *text)
{
    e_campaign_id campaign_id = _campaign_id_none;
    e_map_id map_id = _map_id_none;
    s_level_datum level;
    text->m_string[0] = 0;
    network_life_cycle_session_get_map(&campaign_id, &map_id);
    if (campaign_id != _campaign_id_none && map_id != _map_id_none)
    {
        if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &level))
            text->set(level.name);
    }
}

// @address 0x4ab238 ?parse_coop_level_description@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_coop_level_description(long user_index, e_utf32 character, c_static_wchar_string<1024> *text)
{
    e_campaign_id campaign_id = _campaign_id_none;
    e_map_id map_id = _map_id_none;
    s_level_datum level;
    text->m_string[0] = 0;
    network_life_cycle_session_get_map(&campaign_id, &map_id);
    if (campaign_id != _campaign_id_none && map_id != _map_id_none)
    {
        if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &level))
            text->set(level.description);
    }
}

// @address 0x4ab2c8 ?parse_coop_difficulty@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_coop_difficulty(long user_index, e_utf32 character, c_static_wchar_string<1024> *text)
{
    e_campaign_difficulty_level difficulty = user_interface_game_settings_get_campaign_difficulty();
    long string_id;
    switch (difficulty)
    {
    case _campaign_difficulty_level_easy:
        string_id = _string_id_global__easy;
        break;
    case _campaign_difficulty_level_normal:
        string_id = _string_id_global__normal;
        break;
    case _campaign_difficulty_level_hard:
        string_id = _string_id_global__heroic;
        break;
    case _campaign_difficulty_level_impossible:
        string_id = _string_id_global__legendary;
        break;
    default:
        string_id = _string_id_global__normal;
        break;
    }
    user_interface_global_string_get(string_id, reinterpret_cast<unsigned short *>(text));
}

static __forceinline wchar_t user_interface_text_animated_button(wchar_t first, c_static_wchar_string<1024> *animated)
{
    unsigned long time = g_user_interface_globals.m_current_milliseconds.peek();
    unsigned long phase = time % 500;
    wchar_t glyph;
    if (phase < 166)
        glyph = first;
    else if (phase < 333)
        glyph = first + 1;
    else
        glyph = first + 2;
    wchar_t text[2];
    text[0] = glyph;
    text[1] = 0;
    animated->set(text);
    return animated->m_string[0];
}

// @address 0x4ab340 ?parse_controller_button_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_controller_button_string(long user_index, e_utf32 character, c_static_wchar_string<1024> *text)
{
#if !defined(_XBOX) || defined(__clang__)
    if (user_interface_kbm_prompts_active(user_index) && port_kbm_uses_bindings(port_input_keyboard_role()))
    {
        int kbm_action = -1;
        switch (character)
        {
        case _unicode_private_use_button_jump:                   kbm_action = PORT_KBM_JUMP; break;
        case _unicode_private_use_button_switch_grenade:         kbm_action = PORT_KBM_SWITCH_GRENADE; break;
        case _unicode_private_use_button_action_reload:
            kbm_action = kbm_wcs_contains_ci(g_kbm_parse_context_string, "reload")
                ? PORT_KBM_RELOAD : PORT_KBM_ACTION;
            break;
        case _unicode_private_use_button_switch_weapon:          kbm_action = PORT_KBM_SWITCH_WEAPON; break;
        case _unicode_private_use_button_melee_attack:           kbm_action = PORT_KBM_MELEE; break;
        case _unicode_private_use_button_flashlight:             kbm_action = PORT_KBM_FLASHLIGHT; break;
        case _unicode_private_use_button_throw_grenade:
            kbm_action = (kbm_wcs_contains_ci(g_kbm_parse_context_string, "boost") ||
                          kbm_wcs_contains_ci(g_kbm_parse_context_string, "brake"))
                ? PORT_KBM_VEHICLE_BOOST : PORT_KBM_THROW_GRENADE;
            break;
        case _unicode_private_use_button_fire:                   kbm_action = PORT_KBM_FIRE; break;
        case _unicode_private_use_button_start:
        case _unicode_private_use_button_back:
            format_kbm_static_glyph(character == _unicode_private_use_button_start ? _unicode_private_font_icon_start_button : _unicode_private_font_icon_back_button,
                text->m_string, 1024);
            return;
        case _unicode_private_use_button_crouch:                 kbm_action = PORT_KBM_CROUCH; break;
        case _unicode_private_use_button_scope_zoom:             kbm_action = PORT_KBM_ZOOM; break;
        case _unicode_private_use_button_accept:                 kbm_action = PORT_KBM_JUMP; break;
        case _unicode_private_use_button_cancel:                 kbm_action = PORT_KBM_MELEE; break;
        case _unicode_private_use_button_fire_dual_weapon:
            if (kbm_wcs_contains_ci(g_kbm_parse_context_string, "grenade") ||
                kbm_wcs_contains_ci(g_kbm_parse_context_string, "plant"))
                kbm_action = PORT_KBM_THROW_GRENADE;
            else if ((port_input_keyboard_context() & (PORT_KBM_CONTEXT_SEAT | PORT_KBM_CONTEXT_SEAT_ARMED)) ||
                     kbm_wcs_contains_ci(g_kbm_parse_context_string, "boost") ||
                     kbm_wcs_contains_ci(g_kbm_parse_context_string, "brake"))
                kbm_action = PORT_KBM_VEHICLE_BOOST;
            else if (port_input_keyboard_context() & PORT_KBM_CONTEXT_DUAL)
                kbm_action = PORT_KBM_FIRE_LEFT;
            else
                kbm_action = PORT_KBM_THROW_GRENADE;
            break;
        case _unicode_private_use_button_action_generic:
        case _unicode_private_use_button_action_weapon_primary:  kbm_action = PORT_KBM_ACTION; break;
        case _unicode_private_use_button_action_weapon_secondary:kbm_action = PORT_KBM_SWITCH_GRENADE; break;
        case _unicode_private_use_button_use_equipment:          kbm_action = PORT_KBM_USE_EQUIPMENT; break;
        default: break;
        }
        wchar_t kbm_label[32];
        if (kbm_action >= 0)
        {
            e_port_keycap_color color = k_keycap_silver;
            switch (kbm_action) {
            case PORT_KBM_JUMP:          color = k_keycap_green; break;
            case PORT_KBM_MELEE:         color = k_keycap_red; break;
            case PORT_KBM_USE_EQUIPMENT: color = k_keycap_blue; break;
            case PORT_KBM_SWITCH_WEAPON: color = k_keycap_gold; break;
            default: break;
            }
            text->set(format_kbm_prompt(kbm_action, kbm_label, 32, color) ? kbm_label : L"Unbound");
            return;
        }
    }
#endif
    signed char action;
    switch (character)
    {
    case _unicode_private_use_button_jump: action = _button_jump; break;
    case _unicode_private_use_button_switch_grenade: action = _button_switch_grenade; break;
    case _unicode_private_use_button_action_reload: action = _button_action_weapon_primary; break;
    case _unicode_private_use_button_switch_weapon: action = _button_switch_weapon; break;
    case _unicode_private_use_button_melee_attack: action = _button_melee_attack; break;
    case _unicode_private_use_button_flashlight: action = _button_integrated_flashlight; break;
    case _unicode_private_use_button_throw_grenade: action = _button_throw_grenade; break;
    case _unicode_private_use_button_fire: action = _button_fire_primary; break;
    case _unicode_private_use_button_start: action = _button_start; break;
    case _unicode_private_use_button_back: action = _button_back; break;
    case _unicode_private_use_button_crouch: action = _button_crouch; break;
    case _unicode_private_use_button_scope_zoom: action = _button_scope_zoom; break;
    case _unicode_private_use_button_lean_left: action = _button_lean_left; break;
    case _unicode_private_use_button_lean_right: action = _button_lean_right; break;
    case _unicode_private_use_button_accept: action = _button_accept; break;
    case _unicode_private_use_button_cancel: action = _button_cancel; break;
    case _unicode_private_use_button_fire_dual_weapon: action = -1; break;
    case _unicode_private_use_button_action_generic:
    case _unicode_private_use_button_action_weapon_primary: action = _button_action_weapon_primary; break;
    case _unicode_private_use_button_action_weapon_secondary: action = _button_action_weapon_secondary; break;
    case _unicode_private_use_button_push_to_talk: action = _button_push_to_talk; break;
    case _unicode_private_use_button_use_equipment: action = _button_equipment; break;
    // match: 0x4ab340: unreachable hint omits dead branch check
    default: __assume(0);
    }
    long controller_index = controller_index_from_user_index(user_index);
    c_static_wchar_string<1024> animated;
    s_controller_look_settings preferences;
#if !defined(_XBOX) || defined(__clang__)
    bool keyboard_prompt = user_interface_kbm_prompts_active(user_index);
    if (keyboard_prompt)
        input_abstraction_get_default_preferences(&preferences.preferences);
    else
#endif
    if (controller_index != -1)
        memcpy(&preferences, &input_abstraction_globals.player_controller_settings[controller_index], sizeof(preferences));
    else
        input_abstraction_get_default_preferences(&preferences.preferences);
    wchar_t label[2];
    label[1] = 0;
    label[0] = L'?';
    unsigned long button;
    if (action != -1)
        button = preferences.preferences.control_to_gamepad_button_mapping[action];
    else if (preferences.preferences.control_to_gamepad_button_mapping[_button_fire_primary] == _gamepad_analog_button_right_trigger)
        button = _gamepad_analog_button_left_trigger;
    else
        button = _gamepad_analog_button_right_trigger;
    switch (button)
    {
    default: break;
    case _gamepad_binary_button_a: label[0] = _unicode_private_font_icon_a_button; break;
    case _gamepad_binary_button_b: label[0] = _unicode_private_font_icon_b_button; break;
    case _gamepad_binary_button_x: label[0] = _unicode_private_font_icon_x_button; break;
    case _gamepad_binary_button_y: label[0] = _unicode_private_font_icon_y_button; break;
    case _gamepad_binary_button_left_bumper: label[0] = _unicode_private_font_icon_left_bumper; break;
    case _gamepad_binary_button_right_bumper: label[0] = _unicode_private_font_icon_right_bumper; break;
    case _gamepad_analog_button_left_trigger: label[0] = _unicode_private_font_icon_left_trigger; break;
    case _gamepad_analog_button_right_trigger: label[0] = _unicode_private_font_icon_right_trigger; break;
    case _gamepad_binary_button_dpad_up: label[0] = _unicode_private_font_icon_dpad_up; break;
    case _gamepad_binary_button_dpad_down: label[0] = _unicode_private_font_icon_dpad_down; break;
    case _gamepad_binary_button_dpad_left: label[0] = _unicode_private_font_icon_dpad_left; break;
    case _gamepad_binary_button_dpad_right: label[0] = _unicode_private_font_icon_dpad_right; break;
    case _gamepad_binary_button_start: label[0] = _unicode_private_font_icon_start_button; break;
    case _gamepad_binary_button_back: label[0] = _unicode_private_font_icon_back_button; break;
    case _gamepad_binary_button_left_thumb: label[0] = user_interface_text_animated_button(_unicode_private_font_icon_animating_left_thumbstick0, &animated); break;
    case _gamepad_binary_button_right_thumb: label[0] = user_interface_text_animated_button(_unicode_private_font_icon_animating_right_thumbstick0, &animated); break;
    }
#if !defined(_XBOX) || defined(__clang__)
    if (keyboard_prompt && format_kbm_static_glyph(label[0], text->m_string, 1024))
        return;
#endif
    text->set(label);
}

// @address 0x4ab698 ?parse_controller_stick_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_controller_stick_string(long user_index, e_utf32 character, c_static_wchar_string<1024> *text)
{
#if !defined(_XBOX) || defined(__clang__)
    if (user_interface_kbm_prompts_active(user_index) &&
        format_kbm_static_glyph(character == _unicode_private_use_stick_move ? _unicode_private_font_icon_left_stick : _unicode_private_font_icon_right_stick,
            text->m_string, 1024))
        return;
#endif
    long controller_index = controller_index_from_user_index(user_index);
    wchar_t label[4];
    memset(label, 0, sizeof(label));
    s_controller_look_settings preferences;
    if (controller_index != -1)
        memcpy(&preferences, &input_abstraction_globals.player_controller_settings[controller_index], sizeof(preferences));
    else
        input_abstraction_get_default_preferences(&preferences.preferences);
    if (character == _unicode_private_use_stick_move)
    {
        switch (preferences.preferences.joystick_controls)
        {
        case _joystick_preset_standard:
        case _joystick_preset_legacy:
            label[0] = _unicode_private_font_icon_left_stick;
            break;
        case _joystick_preset_south_paw:
        case _joystick_preset_legacy_south_paw:
            label[0] = _unicode_private_font_icon_right_stick;
            break;
        }
    }
    else if (character == _unicode_private_use_stick_look)
    {
        switch (preferences.preferences.joystick_controls)
        {
        case _joystick_preset_standard:
        case _joystick_preset_legacy:
            label[0] = _unicode_private_font_icon_right_stick;
            break;
        case _joystick_preset_south_paw:
        case _joystick_preset_legacy_south_paw:
            label[0] = _unicode_private_font_icon_left_stick;
            break;
        }
    }
    text->set(label);
}

// @address 0x4ab7a8 ?parse_animating_thumbstick@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_animating_thumbstick(long, e_utf32 character, c_static_wchar_string<1024> *string)
{
    const s_user_interface_globals *clock = &g_user_interface_globals;
    unsigned long time = clock->m_current_milliseconds.peek();
    unsigned long phase = time % 500;
    wchar_t text[2];
    if (phase < 166)
    {
        switch (character)
        {
        case _unicode_private_use_animating_left_thumbstick: text[0] = _unicode_private_font_icon_animating_left_thumbstick0; break;
        case _unicode_private_use_animating_right_thumbstick: text[0] = _unicode_private_font_icon_animating_right_thumbstick0; break;
        default: text[0] = L'?'; break;
        }
    }
    else if (phase < 333)
    {
        switch (character)
        {
        case _unicode_private_use_animating_left_thumbstick: text[0] = _unicode_private_font_icon_animating_left_thumbstick1; break;
        case _unicode_private_use_animating_right_thumbstick: text[0] = _unicode_private_font_icon_animating_right_thumbstick1; break;
        default: text[0] = L'?'; break;
        }
    }
    else
    {
        switch (character)
        {
        case _unicode_private_use_animating_left_thumbstick: text[0] = _unicode_private_font_icon_animating_left_thumbstick2; break;
        case _unicode_private_use_animating_right_thumbstick: text[0] = _unicode_private_font_icon_animating_right_thumbstick2; break;
        default: text[0] = L'?'; break;
        }
    }
    text[1] = 0;
    string->set(text);
}

// @address 0x4dec50 parse_xml_lobby_multiplayer_map
extern "C" bool parse_xml_lobby_multiplayer_map(long user_index, wchar_t *output, unsigned long capacity)
{
    c_static_wchar_string<1024> text;
    const c_map_variant *map_variant =
        (const c_map_variant *)user_interface_game_settings_get_map_variant();
    if (map_variant != 0 && wcslen(map_variant->m_metadata.display_name) != 0)
    {
        text.set(map_variant->m_metadata.display_name);
    }
    else
    {
        e_campaign_id campaign_id;
        e_map_id map_id;
        s_level_datum level;
        if (network_life_cycle_session_get_map(&campaign_id, &map_id)
            && levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &level))
            text.set(level.name);
    }
    unsigned long count = capacity;
    if (count > 1024)
        count = 1024;
    ustrnzcpy(output, text.get_string(), count);
    return true;
}

// @address 0x3dc0d0 network_leaderboard_add_users
// Start leaderboard tracking for every signed-in live user.

static __forceinline qword user_interface_text_controller_get_player_xuid(const c_controller_interface *controller)
{
    qword xuid = 0;
    if (controller->get_user_index() >= 0 && controller->get_user_index() < k_number_of_users)
        xuid = g_network_session_interface_local_users[controller->get_user_index()].xuid;
    return xuid;
}

void network_leaderboard_add_users()
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        c_controller_interface *controller = controller_get(controller_index);
        if (controller->is_signed_in_to_live())
        {
            long user_index = controller->get_user_index();
            s_network_leaderboard_query_user_statistics *user =
                &network_leaderboard_globals.query_user_stats[user_index];
            if (!user->valid)
            {
                user->xuid = user_interface_text_controller_get_player_xuid(controller);
                user->controller_index = controller_index;
                online_user_get_gamertag(controller_index, (c_static_wchar_string<16> *)user->gamertag);
                memset(&user->queried_stats, 0, sizeof(user->queried_stats));
                user->highest_skill_downloader = c_http_stored_buffer_downloader<128>();
                user->highest_skill_downloader.reset();
                user->highest_skill_update_state = _network_leaderboard_user_highest_skill_update_none;
                user->highest_skill = 1;
                user->valid = true;
            }
        }
    }
}
// @address 0x4aae08 ?parse_live_service_qos_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_live_service_qos_string(long, e_utf32 character, c_static_wchar_string<1024> *text)
{
    long value = _online_nat_type_unknown;
    long nat_type, bandwidth, flags;
    s_network_quality_data quality;
    float bandwidth_kilobytes = 0.0f;
    if (network_session_interface_get_live_connection_info(&quality, &nat_type, &bandwidth, &flags)) {
        switch (character) {
        case _unicode_private_use_live_service_qos_probes_sent: value = quality.probes_sent; break;
        case _unicode_private_use_live_service_qos_probes_received: value = quality.probes_received; break;
        case _unicode_private_use_live_service_qos_ping_minimum: value = quality.ping_msec_minimum; break;
        case _unicode_private_use_live_service_qos_ping_median: value = quality.ping_msec_median; break;
        case _unicode_private_use_live_service_qos_bandwidth_downstream: bandwidth_kilobytes = (float)quality.bandwidth_downstream_bps / 1024.0f; break;
        case _unicode_private_use_live_service_qos_bandwidth_upstream: bandwidth_kilobytes = (float)quality.bandwidth_upstream_bps / 1024.0f; break;
        case _unicode_private_use_live_max_machines: value = flags; break;
        case _unicode_private_use_live_estimated_bandwidth: value = (long)((float)bandwidth * (1.0f / 1024.0f)); break;
        case _unicode_private_use_live_nat_type: value = nat_type; break;
        }
    }
    if (bandwidth_kilobytes != 0.0f)
        text->print(L"%.1f", bandwidth_kilobytes);
    else
        text->print(L"%d", value);
}

static __forceinline void user_interface_text_set_font(c_draw_string *draw, long font)
{
    long clamped = (font > _terminal_font ? font : _terminal_font) < _main_menu_font ? (font > _terminal_font ? font : _terminal_font) : _main_menu_font;
    draw->m_font_id = (e_font_id)clamped;
    draw->m_styled_font_header = font_get_header(clamped);
}
#if defined(HALO3_64BIT)
void user_interface_text_fit_single_line(s_user_interface_text_render_data *data, const wchar_t *text, float panel_left, float panel_right)
{
    const float left_inset = data->bounds_rect.x0 - panel_left;
    const float available = panel_right - data->bounds_rect.x0 - left_inset;
    if (left_inset < 0.0f || available <= 0.0f || !text[0])
        return;

    // Measure the resolved text without the clipping that applies when drawing it.
    const rectangle2d measure_area = { 0, 0, 1024, 8192 };
    c_hardware_draw_string draw;
    user_interface_text_set_font(&draw, data->font);
    draw.set_style((e_text_style)data->style);
    draw.set_bounds(&measure_area);
    c_font_cache_base cache;
    rectangle2d ink;
    if (!draw.compute_wchar_string_bounds(&cache, text, &ink, nullptr) || ink.x1 <= 0)
        return;

    // Mirror the first glyph's bearing on the right and allow for pixel rounding.
    const float mirrored_span = (float)ink.x0 + (float)ink.x1 + 2.0f;
    if (mirrored_span * data->glyph_scale > available)
        data->glyph_scale = available / mirrored_span;
}
#endif

static __forceinline short user_interface_text_tab_count(const c_draw_string *draw)
{
    return draw->m_tab_stop_count;
}
static __forceinline void user_interface_text_set_tabs(c_draw_string *draw, const short *tabs, short count)
{
    if (tabs)
    {
        draw->m_tab_stop_count = (unsigned short)count > 16 ? 16 : count;
        if (user_interface_text_tab_count(draw) > 0) memcpy(draw->m_tab_stops, tabs, user_interface_text_tab_count(draw) * sizeof(short));
    }
    else draw->m_tab_stop_count = 0;
}
static __forceinline void user_interface_text_offset(real_rectangle2d *bounds, float x, float y)
{
    bounds->x0 += x;
    bounds->y0 += y;
    bounds->x1 += x;
    bounds->y1 += y;
}
static __forceinline void user_interface_text_set_real_bounds(c_draw_string *draw, const real_rectangle2d *bounds, const real_rectangle2d *clip)
{
    if (!(bounds->x1 - bounds->x0 < 0.0f) && !(bounds->y1 - bounds->y0 < 0.0f)) draw->m_bounds = *bounds;
    if (!(clip->x1 - clip->x0 < 0.0f) && !(clip->y1 - clip->y0 < 0.0f)) draw->m_clip = *clip;
}
__forceinline void c_rasterizer_draw_string::set_rotation(float angle_radians)
{
    while (angle_radians > 6.2831855f) angle_radians -= 6.2831855f;
    while (angle_radians < 0.0f) angle_radians += 6.2831855f;
    m_rotation_angle_radians = angle_radians;
    if (angle_radians == 0.0f)
    {
        m_sine_rotation_angle = 0.0f;
        m_cosine_rotation_angle = 1.0f;
    }
    else
    {
        m_sine_rotation_angle = (float)sin(angle_radians);
        m_cosine_rotation_angle = (float)cos(angle_radians);
    }
}
static __forceinline void user_interface_text_apply_origin(c_rasterizer_draw_string *draw, const real_point2d *const &origin)
{
    if (origin)
        draw->m_rotation_origin = *origin;
    else
    {
        draw->m_rotation_origin.y = 0.0f;
        draw->m_rotation_origin.x = 0.0f;
    }
}

static bool match_xbox_live_at(const wchar_t *p)
{
    if (!p)
        return false;
    static const char k_lower[9] = { 'x', 'b', 'o', 'x', ' ', 'l', 'i', 'v', 'e' };
    static const char k_upper[9] = { 'X', 'B', 'O', 'X', ' ', 'L', 'I', 'V', 'E' };
    for (long i = 0; i < 9; ++i)
    {
        wchar_t ch = p[i];
        if (ch == 0)
            return false;
        if (i == 4)
        {
            if (ch != L' ' && ch != (wchar_t)0x00A0)
                return false;
        }
        else if (ch != (wchar_t)k_lower[i] && ch != (wchar_t)k_upper[i])
        {
            return false;
        }
    }
    return true;
}

static bool is_ascii_alpha_wchar(wchar_t ch)
{
    return (ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z');
}

static const wchar_t *rebrand_xbox_live_text(const wchar_t *src, wchar_t *dst, long dst_cap)
{
    if (!src || !dst || dst_cap <= 1)
        return src;
    bool found = false;
    for (const wchar_t *p = src; *p != 0; ++p)
    {
        if ((*p == L'X' || *p == L'x') && match_xbox_live_at(p))
        {
            found = true;
            break;
        }
    }
    if (!found)
        return src;
    long out = 0;
    const wchar_t *p = src;
    while (*p != 0 && out + 1 < dst_cap)
    {
        if ((*p == L'X' || *p == L'x') && match_xbox_live_at(p))
        {
            // "an Xbox Live" -> "a Halo 3 Online" ("An" -> "A", "AN" -> "A")
            if (out >= 3 &&
                (dst[out - 1] == L' ' || dst[out - 1] == (wchar_t)0x00A0) &&
                (dst[out - 2] == L'n' || dst[out - 2] == L'N') &&
                (dst[out - 3] == L'a' || dst[out - 3] == L'A') &&
                (out == 3 || !is_ascii_alpha_wchar(dst[out - 4])))
            {
                wchar_t space = dst[out - 1];
                dst[out - 2] = space;
                out -= 1;
            }
            const wchar_t *repl = (p[1] == L'B') ? L"HALO 3 ONLINE" : L"Halo 3 Online";
            while (*repl != 0 && out + 1 < dst_cap)
                dst[out++] = *repl++;
            p += 9;
        }
        else
        {
            dst[out++] = *p++;
        }
    }
    dst[out] = 0;
    return dst;
}

// match: 0x4a9f00: inline_depth(0) keeps c_draw_string::set_shadow_color a call; default depth inlines it
#pragma inline_depth(0)
// @address 0x4a9f00 user_interface_text_render
#if !defined(_XBOX) || defined(__clang__)
extern "C" void user_interface_text_render(const s_user_interface_text_render_data *render_data, const rectangle2d *window_bounds)
{
    port_cui_widget_scissor scissor(*window_bounds, port_cui_canvas(*window_bounds));
    port_overlay_text_render(render_data, window_bounds);
}

// Guide panels are positioned against the display edges, outside the centred CUI canvas.
extern "C" void port_overlay_text_render(const s_user_interface_text_render_data *data, const rectangle2d *viewport)
#else
extern "C" void user_interface_text_render(const s_user_interface_text_render_data *data, const rectangle2d *viewport)
#endif
{
    const wchar_t *raw_text = static_cast<const s_gui_text_widget_extra_large_render_data *>(data)->text;
    wchar_t rebranded_text[1024];
    const wchar_t *text = rebrand_xbox_live_text(raw_text, rebranded_text, 1024);
    c_rasterizer_draw_string rasterizer_draw;
    c_draw_string &draw = rasterizer_draw;
    c_font_cache_base cache;
    real_rectangle2d bounds = data->bounds_rect;
    real_rectangle2d clip = data->clip_rect;
    float vertical_offset = (float)viewport->y0;
    float horizontal_offset = (float)viewport->x0;
    user_interface_text_offset(&bounds, horizontal_offset, vertical_offset);
    user_interface_text_offset(&clip, horizontal_offset, vertical_offset);
    user_interface_text_set_font(&draw, data->font);
    draw.m_style = (e_text_style)data->style;
    draw.m_justification = (e_text_justification)data->justification;
    draw.m_drop_shadow_style = data->drop_shadow_style;
    real_argb_color color;
    real_argb_color *converted_color = pixel32_to_real_argb_color(data->color, &color);
    draw.set_color_deprecated(converted_color, true);
    draw.set_shadow_color(pixel32_to_real_argb_color(data->shadow_color, &color));
    draw.m_flags.set(c_draw_string::_draw_text_wrap_horizontally_bit, data->wrap_horizontally);
    draw.m_flags.set(c_draw_string::_draw_text_align_bottom_vertically_bit, data->align_vertically);
    user_interface_text_set_tabs(&draw, data->tab_stops, data->tab_stop_count);
    const real_point2d *origin = &data->rotation_origin;
    user_interface_text_apply_origin(&rasterizer_draw, origin);
    rasterizer_draw.set_rotation(data->rotation_angle_radians);
    draw.m_scale = data->glyph_scale;
    user_interface_text_set_real_bounds(&draw, &bounds, &clip);
    draw.m_flags.set(c_draw_string::_draw_text_precache_string_before_draw_bit, true);

    const wchar_t *split = 0;
    for (const wchar_t *p = text; p && *p != 0; ++p)
    {
        if (*p == (wchar_t)0xE406)
        {
            split = p;
            break;
        }
    }
    if (split != 0)
    {
        wchar_t left_text[1024];
        long left_len = (long)(split - text);
        const long left_cap = (long)(sizeof(left_text) / sizeof(left_text[0]));
        if (left_len >= left_cap)
            left_len = left_cap - 1;
        for (long i = 0; i < left_len; ++i)
            left_text[i] = text[i];
        left_text[left_len] = 0;

        const wchar_t *right_text = split + 1;
        real_rectangle2d left_bounds = bounds;
        real_rectangle2d left_clip = clip;
        if (right_text[0] != 0)
        {
            draw.m_justification = _text_justification_right;
            rectangle2d right_px_bounds;
            if (draw.compute_wchar_string_bounds(&cache, right_text, &right_px_bounds, 0) &&
                right_px_bounds.x1 > right_px_bounds.x0)
            {
                float max_left_x1 = (float)right_px_bounds.x0 - 12.0f * data->glyph_scale;
                if (max_left_x1 < bounds.x0)
                    max_left_x1 = bounds.x0;
                if (max_left_x1 < left_bounds.x1)
                    left_bounds.x1 = max_left_x1;
                if (max_left_x1 < left_clip.x1)
                    left_clip.x1 = max_left_x1;
            }
            user_interface_text_set_real_bounds(&draw, &bounds, &clip);
            draw.c_draw_string::draw(&cache, right_text);
        }

        draw.m_justification = (e_text_justification)data->justification;
        user_interface_text_set_real_bounds(&draw, &left_bounds, &left_clip);
        draw.c_draw_string::draw(&cache, left_text);
        return;
    }

    draw.c_draw_string::draw(&cache, text);
}

static __forceinline void user_interface_text_copy(wchar_t *destination, const wchar_t *source, long capacity)
{
    for (long i = 0; i <= capacity - 1; ++i, ++source)
    {
        if ((destination[i] = *source) == 0) break;
    }
    destination[capacity - 1] = 0;
}
static __forceinline void user_interface_text_real_bounds(const rectangle2d *source, real_rectangle2d *destination)
{
    destination->x0 = (float)source->x0;
    destination->y0 = (float)source->y0;
    destination->x1 = (float)source->x1;
    destination->y1 = (float)source->y1;
}
static __forceinline void user_interface_text_short_bounds(const real_rectangle2d *source, rectangle2d *destination)
{
    destination->x0 = (short)source->x0;
    destination->y0 = (short)source->y0;
    destination->x1 = (short)source->x1;
    destination->y1 = (short)source->y1;
}
// @address 0x4aa280 ?compute_bounds_internal@c_user_interface_text@@IAA_NPAVc_font_cache_base@@JPBTrectangle2d@@M1FPAT3@2@Z
bool c_user_interface_text::compute_bounds_internal(c_font_cache_base *font_cache, long user_index, const rectangle2d *text_rect, float depth,
    const rectangle2d *window_bounds, short caret_position_characters, rectangle2d *out_caret_bounds, rectangle2d *out_text_bounds)
{
    const wchar_t *source = get_string();
    c_hardware_draw_string draw;
    wchar_t text[1024];
    if (source && *source)
    {
        user_interface_text_copy(text, source, 1024);
        if (m_flags & FLAG(_interface_text_render_uppercase_bit)) ustrnupr(text, 1024);
    }
    else text[0] = 0;
    text[caret_position_characters] = 0;
    user_interface_parse_string(0, text, 1024);
    wchar_t rebranded_text[1024];
    const wchar_t *measured_text = rebrand_xbox_live_text(text, rebranded_text, 1024);
    rectangle2d scaled_bounds;
    real_rectangle2d real_bounds;
    user_interface_text_real_bounds(text_rect, &real_bounds);
    user_interface_text_short_bounds(&real_bounds, &scaled_bounds);
    user_interface_text_set_font(&draw, m_font);
    draw.m_drop_shadow_style = m_drop_shadow_style;
    draw.m_style = (e_text_style)m_style;
    draw.m_justification = (e_text_justification)m_justification;
    draw.m_flags.set(c_draw_string::_draw_text_align_bottom_vertically_bit, (m_flags & FLAG(_align_vertically_bit)) != 0);
    draw.m_flags.set(c_draw_string::_draw_text_wrap_horizontally_bit, (m_flags & FLAG(_wrap_horizontally_bit)) != 0);
    user_interface_text_set_tabs(&draw, m_tabs, (short)m_tab_count);
    draw.set_bounds(&scaled_bounds);
    return draw.compute_wchar_string_bounds(font_cache, measured_text, out_text_bounds, out_caret_bounds);
}


// @address 0x233de8 ?parse_vehicle_set_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_vehicle_set_string(long, e_utf32, c_static_wchar_string<1024> *)
{
}

// @address 0x233de8 ?parse_build_number_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_build_number_string(long, e_utf32, c_static_wchar_string<1024> *)
{
}

// @address 0x233de8 ?parse_hud_scoreboard_string@@YAXJW4e_utf32@@PAV?$c_static_wchar_string@$0EAA@@@@Z
void parse_hud_scoreboard_string(long, e_utf32, c_static_wchar_string<1024> *)
{
}

// @address 0x74fe38 g_parse_text_table
s_parse_text_table_entry g_parse_text_table[127] = {
    { L"&", L'&', 0 },
    { L"a_button", _unicode_private_font_icon_a_button, 0 },
    { L"b_button", _unicode_private_font_icon_b_button, 0 },
    { L"x_button", _unicode_private_font_icon_x_button, 0 },
    { L"y_button", _unicode_private_font_icon_y_button, 0 },
    { L"left_bumper", _unicode_private_font_icon_left_bumper, 0 },
    { L"right_bumper", _unicode_private_font_icon_right_bumper, 0 },
    { L"left_trigger", _unicode_private_font_icon_left_trigger, 0 },
    { L"right_trigger", _unicode_private_font_icon_right_trigger, 0 },
    { L"dpad_up", _unicode_private_font_icon_dpad_up, 0 },
    { L"dpad_down", _unicode_private_font_icon_dpad_down, 0 },
    { L"dpad_left", _unicode_private_font_icon_dpad_left, 0 },
    { L"dpad_right", _unicode_private_font_icon_dpad_right, 0 },
    { L"start_button", _unicode_private_font_icon_start_button, 0 },
    { L"back_button", _unicode_private_font_icon_back_button, 0 },
    { L"left_thumb", _unicode_private_font_icon_left_thumb, 0 },
    { L"right_thumb", _unicode_private_font_icon_right_thumb, 0 },
    { L"left_stick", _unicode_private_font_icon_left_stick, 0 },
    { L"right_stick", _unicode_private_font_icon_right_stick, 0 },
    { L"mapname", _unicode_private_use_mapname, parse_mapname_string },
    { L"variant", _unicode_private_use_variant, parse_variant_name_string },
    { L"hopper_name", _unicode_private_use_hopper_name, parse_hopper_name_string },
    { L"hopper_description", _unicode_private_use_hopper_description, parse_hopper_description_string },
    { L"motion_sensor_enabled", _unicode_private_use_motion_sensor_enabled, parse_motion_sensor_enabled_string },
    { L"teams_enabled", _unicode_private_use_teams_enabled, parse_teams_enabled_string },
    { L"vehicle_set", _unicode_private_use_vehicle_set, parse_vehicle_set_string },
    { L"weapon_set", _unicode_private_use_weapon_set, parse_weapon_set_string },
    { L"player0_profile_name", _unicode_private_use_player0_profile_name, parse_controller_display_name_string },
    { L"player1_profile_name", _unicode_private_use_player1_profile_name, parse_controller_display_name_string },
    { L"player2_profile_name", _unicode_private_use_player2_profile_name, parse_controller_display_name_string },
    { L"player3_profile_name", _unicode_private_use_player3_profile_name, parse_controller_display_name_string },
    { L"player0_gamertag", _unicode_private_use_player0_gamertag, parse_player_profile_name_string },
    { L"player1_gamertag", _unicode_private_use_player1_gamertag, parse_player_profile_name_string },
    { L"player2_gamertag", _unicode_private_use_player2_gamertag, parse_player_profile_name_string },
    { L"player3_gamertag", _unicode_private_use_player3_gamertag, parse_player_profile_name_string },
    { L"countdown", _unicode_private_use_countdown, parse_multiplayer_game_countdown_string },
    { L"name_of_last_person_to_delay_countdown", _unicode_private_use_name_of_last_person_to_delay_countdown, parse_name_of_player_who_last_delayed_countdown },
    { L"build_number", _unicode_private_use_build_number, parse_build_number_string },
    { L"leader", _unicode_private_use_leader, parse_squad_leader_string },
    { L"qprs", _unicode_private_use_live_service_qos_probes_sent, parse_live_service_qos_string },
    { L"qprr", _unicode_private_use_live_service_qos_probes_received, parse_live_service_qos_string },
    { L"qpimi", _unicode_private_use_live_service_qos_ping_minimum, parse_live_service_qos_string },
    { L"qpime", _unicode_private_use_live_service_qos_ping_median, parse_live_service_qos_string },
    { L"qbwd", _unicode_private_use_live_service_qos_bandwidth_downstream, parse_live_service_qos_string },
    { L"qbwu", _unicode_private_use_live_service_qos_bandwidth_upstream, parse_live_service_qos_string },
    { L"qmaxm", _unicode_private_use_live_max_machines, parse_live_service_qos_string },
    { L"qebw", _unicode_private_use_live_estimated_bandwidth, parse_live_service_qos_string },
    { L"qnat", _unicode_private_use_live_nat_type, parse_live_service_qos_string },
    { L"assault_rifle", _unicode_private_font_icon_weapon_assault_rifle, 0 },
    { L"ball", _unicode_private_font_icon_weapon_ball, 0 },
    { L"battle_rifle", _unicode_private_font_icon_weapon_battle_rifle, 0 },
    { L"bomb", _unicode_private_font_icon_weapon_bomb, 0 },
    { L"brute_shot", _unicode_private_font_icon_weapon_brute_shot, 0 },
    { L"carbine", _unicode_private_font_icon_weapon_carbine, 0 },
    { L"claymore_grenade", _unicode_private_font_icon_weapon_claymore_grenade, 0 },
    { L"energy_sword", _unicode_private_font_icon_weapon_energy_sword, 0 },
    { L"excavator", _unicode_private_font_icon_weapon_excavator, 0 },
    { L"firebomb_grenade", _unicode_private_font_icon_weapon_firebomb_grenade, 0 },
    { L"flag", _unicode_private_font_icon_weapon_flag, 0 },
    { L"flamethrower", _unicode_private_font_icon_weapon_flamethrower, 0 },
    { L"frag_grenade", _unicode_private_font_icon_weapon_frag_grenade, 0 },
    { L"fuel_rod_gun", _unicode_private_font_icon_weapon_fuel_rod_gun, 0 },
    { L"gravity_hammer", _unicode_private_font_icon_weapon_gravity_hammer, 0 },
    { L"guardian_eye_beam", _unicode_private_font_icon_weapon_guardian_eye_beam, 0 },
    { L"machinegun_turret", _unicode_private_font_icon_weapon_machinegun_turret, 0 },
    { L"magnum", _unicode_private_font_icon_weapon_magnum, 0 },
    { L"missile_launcher", _unicode_private_font_icon_weapon_missile_launcher, 0 },
    { L"needler", _unicode_private_font_icon_weapon_needler, 0 },
    { L"particle_beam_rifle", _unicode_private_font_icon_weapon_particle_beam_rifle, 0 },
    { L"plasma_grenade", _unicode_private_font_icon_weapon_plasma_grenade, 0 },
    { L"plasma_mortar_turret", _unicode_private_font_icon_weapon_plasma_mortar_turret, 0 },
    { L"plasma_pistol", _unicode_private_font_icon_weapon_plasma_pistol, 0 },
    { L"plasma_rifle", _unicode_private_font_icon_weapon_plasma_rifle, 0 },
    { L"plasma_turret", _unicode_private_font_icon_weapon_plasma_turret, 0 },
    { L"pump_laser", _unicode_private_font_icon_weapon_pump_laser, 0 },
    { L"rocket_launcher", _unicode_private_font_icon_weapon_rocket_launcher, 0 },
    { L"sentinel_beam", _unicode_private_font_icon_weapon_sentinel_beam, 0 },
    { L"shotgun", _unicode_private_font_icon_weapon_shotgun, 0 },
    { L"smg", _unicode_private_font_icon_weapon_smg, 0 },
    { L"sniper_rifle", _unicode_private_font_icon_weapon_sniper_rifle, 0 },
    { L"spike_rifle", _unicode_private_font_icon_weapon_spike_rifle, 0 },
    { L"hud_quantity", _unicode_private_use_hud_quantity, parse_hud_quantity_string },
    { L"hud_betraying_player", _unicode_private_use_hud_betraying_player, parse_hud_betrayer_string },
    { L"ge_round_time_left", _unicode_private_use_game_engine_round_time_left, parse_game_engine_string },
    { L"target_player_gamertag", _unicode_private_use_target_player_gamertag, 0 },
    { L"game_player_count", _unicode_private_use_network_game_player_count, parse_network_game_player_count },
    { L"coop_level_name", _unicode_private_use_coop_level_name, parse_coop_level_name },
    { L"coop_level_description", _unicode_private_use_coop_level_description, parse_coop_level_description },
    { L"coop_difficulty", _unicode_private_use_coop_difficulty, parse_coop_difficulty },
    { L"hud_scoreboard_player_score", _unicode_private_use_hud_scoreboard_player_score, parse_hud_scoreboard_string },
    { L"hud_scoreboard_other_player_score", _unicode_private_use_hud_scoreboard_other_player_score, parse_hud_scoreboard_string },
    { L"hud_scoreboard_variant_name", _unicode_private_use_hud_scoreboard_variant_name, parse_hud_scoreboard_string },
    { L"hud_scoreboard_time_left", _unicode_private_use_hud_scoreboard_time_left, parse_hud_scoreboard_string },
    { L"hour_12", _unicode_private_use_hour_12, 0 },
    { L"hour_24", _unicode_private_use_hour_24, 0 },
    { L"minute", _unicode_private_use_minute, 0 },
    { L"day", _unicode_private_use_day, 0 },
    { L"month", _unicode_private_use_month, 0 },
    { L"year", _unicode_private_use_year, 0 },
    { L"button_jump", _unicode_private_use_button_jump, parse_controller_button_string },
    { L"button_switch_grenade", _unicode_private_use_button_switch_grenade, parse_controller_button_string },
    { L"button_action_reload", _unicode_private_use_button_action_reload, parse_controller_button_string },
    { L"button_switch_weapon", _unicode_private_use_button_switch_weapon, parse_controller_button_string },
    { L"button_melee_attack", _unicode_private_use_button_melee_attack, parse_controller_button_string },
    { L"button_flashlight", _unicode_private_use_button_flashlight, parse_controller_button_string },
    { L"button_throw_grenade", _unicode_private_use_button_throw_grenade, parse_controller_button_string },
    { L"button_fire", _unicode_private_use_button_fire, parse_controller_button_string },
    { L"button_start", _unicode_private_use_button_start, parse_controller_button_string },
    { L"button_back", _unicode_private_use_button_back, parse_controller_button_string },
    { L"button_crouch", _unicode_private_use_button_crouch, parse_controller_button_string },
    { L"button_scope_zoom", _unicode_private_use_button_scope_zoom, parse_controller_button_string },
    { L"button_lean_left", _unicode_private_use_button_lean_left, parse_controller_button_string },
    { L"button_lean_right", _unicode_private_use_button_lean_right, parse_controller_button_string },
    { L"button_accept", _unicode_private_use_button_accept, parse_controller_button_string },
    { L"button_cancel", _unicode_private_use_button_cancel, parse_controller_button_string },
    { L"stick_move", _unicode_private_use_stick_move, parse_controller_stick_string },
    { L"stick_look", _unicode_private_use_stick_look, parse_controller_stick_string },
    { L"animating_left_thumbstick", _unicode_private_use_animating_left_thumbstick, parse_animating_thumbstick },
    { L"animating_right_thumbstick", _unicode_private_use_animating_right_thumbstick, parse_animating_thumbstick },
    { L"matchmaking_countdown", _unicode_private_use_matchmaking_countdown, parse_matchmaking_game_countdown_string },
    { L"map_load_percent", _unicode_private_use_map_load_percent, parse_map_load_percent },
    { L"button_dual_fire", _unicode_private_use_button_fire_dual_weapon, parse_controller_button_string },
    { L"button_action_generic", _unicode_private_use_button_action_generic, parse_controller_button_string },
    { L"button_action_weapon_primary", _unicode_private_use_button_action_weapon_primary, parse_controller_button_string },
    { L"button_action_weapon_secondary", _unicode_private_use_button_action_weapon_secondary, parse_controller_button_string },
    { L"button_push_to_talk", _unicode_private_use_button_push_to_talk, parse_controller_button_string },
    { L"button_use_equipment", _unicode_private_use_button_use_equipment, parse_controller_button_string },
};
