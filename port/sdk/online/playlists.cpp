// port/sdk/online/playlists.cpp: lobby playlists' game side (playlists.h). From the squad session's idle, every frame:
// in the Custom Games lobby this PC hosts, a playlist the Playlist row chooses has a game of it picked at once, set as
// the lobby's game variant and map variant (as choosing them in the lobby does), and Next Game (clicking the left
// stick, which the lobby screen asks for, or F2, taken here) picks another; Off ends the playlist. Once a game the
// playlist picked is under way, the next game is picked when the lobby comes back. The games are Custom Games like any
// other (their results are left as the game makes them). Leaving Custom Games, or turning Lobby Playlists off, ends the
// playlist and sets the row back to Off.
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "game/custom_game_presets.h"
#include "game/game_engine_variant_lookup.h"
#include "game/game_variant.h"
#include "game/map_variant.h"
#include "memory/static_arrays.h"
#include "saved_games/saved_game_variant_file_types.h"
#include "interface/gui_game_mode_types.h"
#include "interface/user_interface_session.h"
#include "main/levels.h"
#include "main/levels_globals.h"
#include "networking/session/network_session_types.h"
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session.h"
#include "../xam/guide_ingame.h"
#include "playlists.h"
#include <string.h>

extern "C" {
PORT_MS_ABI unsigned int port_input_function_presses(int number);
PORT_MS_ABI int port_config_lobby_playlists(void);
PORT_MS_ABI void port_write_error(const char *text);
}

typedef char playlists_game_variant_size[sizeof(s_blffile_game_variant) == PORT_PLAYLIST_GAME_VARIANT ? 1 : -1];
typedef char playlists_map_variant_size[sizeof(s_blffile_map_variant) == PORT_PLAYLIST_MAP_VARIANT ? 1 : -1];

namespace {

const unsigned long k_settle_ms = 1500; // the lobby back for this long before the next game is picked
const int k_next_key = 2;               // F2: Next Game

char g_active[PORT_PLAYLIST_NAME];      // the playlist being played, "" for none (else the row's choice)
bool g_game_picked = false;             // the game under way is the playlist's
bool g_pick_pending = false;            // pick the next game when the lobby is back
unsigned long g_idle_since = 0;         // when the lobby came back
e_network_session_mode g_last_mode = _network_session_mode_none;
unsigned int g_seed = 0;
unsigned int g_next_presses = 0;        // F2's presses so far
unsigned long g_next_presses_time = 0;  // when they were last read
port_playlist_pick g_pick;              // large: kept off the stack
s_blffile_game_variant g_game_file;
s_blffile_map_variant g_map_file;
c_game_variant g_game_variant;
c_map_variant g_map_variant;

void log_line(const char *a, const char *b, const char *c)
{
    char line[320];
    unsigned int n = 0;
    const char *parts[4] = { "playlists: ", a, b, c };
    for (int p = 0; p < 4; p++)
        for (const char *s = parts[p]; s && *s && n < sizeof(line) - 2; s++)
            line[n++] = *s;
    line[n++] = '\n';
    line[n] = 0;
    port_write_error(line);
}

// UTF-16 to UTF-8, at most `count` units.
void copy_utf8(char *out, unsigned int size, const wchar_t *text, unsigned int count)
{
    unsigned int used = 0;
    for (unsigned int i = 0; text && i < count && text[i]; i++) {
        unsigned int c = (unsigned short)text[i];
        if (c >= 0xd800 && c < 0xe000)
            c = '?';
        unsigned char bytes[3];
        unsigned int length;
        if (c < 0x80) {
            bytes[0] = (unsigned char)c;
            length = 1;
        } else if (c < 0x800) {
            bytes[0] = (unsigned char)(0xc0 | (c >> 6));
            bytes[1] = (unsigned char)(0x80 | (c & 0x3f));
            length = 2;
        } else {
            bytes[0] = (unsigned char)(0xe0 | (c >> 12));
            bytes[1] = (unsigned char)(0x80 | ((c >> 6) & 0x3f));
            bytes[2] = (unsigned char)(0x80 | (c & 0x3f));
            length = 3;
        }
        if (used + length >= size)
            break;
        memcpy(out + used, bytes, length);
        used += length;
    }
    out[used] = 0;
}

// The name a picked map goes by: its variant's, but a variant named for its map ("Rat's Nest 001", as the matchmaking
// archives' are) by the map's.
void map_name(char *out, unsigned int size, const c_map_variant &variant)
{
    copy_utf8(out, size, variant.m_metadata.display_name, 16);
    s_level_datum level;
    char base[PORT_PLAYLIST_NAME];
    if (!levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, (int)variant.m_map_id, &level))
        return;
    copy_utf8(base, sizeof(base), level.name, 32);
    const unsigned int length = (unsigned int)strlen(base);
    if (!length || strncmp(out, base, length))
        return;
    const char *rest = out + length;
    if (*rest == ' ')
        rest++;
    while (*rest >= '0' && *rest <= '9')
        rest++;
    if (!*rest)
        memcpy(out, base, length + 1);
}

// Whether F2 (Next Game) was pressed since the last frame. After a pause (no squad session for a while) the count
// starts over, so a press from then is not taken now.
bool take_next_key()
{
    const unsigned long now = GetTickCount();
    const bool fresh = g_next_presses_time != 0 && now - g_next_presses_time < 1000;
    g_next_presses_time = now | 1;
    const unsigned int count = port_input_function_presses(k_next_key);
    const bool pressed = fresh && count != g_next_presses;
    g_next_presses = count;
    return pressed;
}

// The playlist named `name` in the file as it is now (read again), -1 for none.
int find_playlist(const char *name, port_playlist_info *info)
{
    const int count = port_playlists_load();
    for (int i = 0; i < count; i++)
        if (port_playlists_info(i, info) && !strcmp(info->name, name))
            return i;
    return -1;
}

// Ends the playlist, and sets the Playlist row back to Off.
void stop()
{
    if (g_active[0])
        log_line(g_active, " stopped", 0);
    g_active[0] = 0;
    g_game_picked = false;
    g_pick_pending = false;
    port_playlists_choose_off();
}

// ---- the game's own names, for a name no file has ----

// UTF-8 to UTF-16, at most size - 1 units (a character past U+FFFF as '?').
void copy_wide(wchar_t *out, unsigned int size, const char *text)
{
    const unsigned char *s = (const unsigned char *)text;
    unsigned int used = 0;
    while (*s && used + 1 < size) {
        unsigned int c = *s++;
        int more = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : c >= 0xc0 ? 1 : 0;
        c &= more == 2 ? 0x0f : more == 1 ? 0x1f : 0xff;
        for (; more > 0 && (*s & 0xc0) == 0x80; more--)
            c = (c << 6) | (*s++ & 0x3f);
        out[used++] = (wchar_t)(c > 0xffff || more > 0 ? '?' : c);
    }
    out[used] = 0;
}

// Whether a character counts in a name: letters and digits. Case, spaces and punctuation do not, so "Rat's Nest" is
// "Rat_s Nest" (as the archives' folders spell it) and "rats nest".
bool name_character(unsigned int c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= 0xc0 && !(c >= 0x2000 && c < 0x2070));
}

bool same_name(const wchar_t *a, const wchar_t *b)
{
    for (;; a++, b++) {
        while (*a && !name_character((unsigned short)*a))
            a++;
        while (*b && !name_character((unsigned short)*b))
            b++;
        if (!*a || !*b)
            return !*a && !*b;
        unsigned int x = (unsigned short)*a, y = (unsigned short)*b;
        if ((x >= 'A' && x <= 'Z' ? x + 32 : x) != (y >= 'A' && y <= 'Z' ? y + 32 : y))
            return false;
    }
}

// A game type the game has without a file, by name: one of its own (the Game list's: Slayer, Team Slayer, Crazy King,
// ...) or else a Custom Games preset (Team BRs, MLG Team Slayer, ...; custom_game_presets.inl), as the Game list has
// them.
bool builtin_game_variant(const char *name, c_game_variant *variant)
{
    wchar_t wide[PORT_PLAYLIST_NAME];
    copy_wide(wide, PORT_PLAYLIST_NAME, name);
    for (long engine = _game_engine_type_ctf; engine < k_number_of_game_engine_types; engine++) {
        if (engine == _game_engine_type_sandbox)
            continue; // Forge's
        c_static_wchar_string<48> title;
        c_static_wchar_string<256> description;
        for (long i = 0; game_engine_tag_defined_variant_get_strings((e_game_engine_type)engine, i, &title, &description);
             i++)
            if (same_name(wide, title.get_string()))
                return game_engine_tag_defined_variant_get_built_in_variant((e_game_engine_type)engine, i, variant);
    }
    for (long i = 0; i < custom_presets::count; i++)
        if (same_name(wide, custom_presets::presets[i].name))
            return custom_presets::load_by_index(i, variant);
    return false;
}

// An installed map, by name (the Map list's: The Pit, Guardian, ...): its id, or -1. A map of a DLC pack that is not
// installed is not one.
long stock_map_id(const char *name)
{
    wchar_t wide[PORT_PLAYLIST_NAME];
    copy_wide(wide, PORT_PLAYLIST_NAME, name);
    long ids[52];
    long count = 50;
    levels_get_multiplayer_map_ids(ids, &count);
    s_level_datum level;
    for (long i = 0; i < count; i++)
        if (levels_get_multiplayer_map_is_allowed(ids[i]) &&
            levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, (int)ids[i], &level) &&
            same_name(wide, level.name))
            return ids[i];
    return -1;
}

// Picks a game of playlist `index` and sets it in the lobby, named in a notice when `notice` (the next game, after one;
// a game picked when the row changes shows in the lobby's Game and Map). A pick whose variants do not load or whose
// map is not installed is passed over for another: up to 24 times, enough for a playlist half of whose maps are a DLC
// pack's that is not installed.
bool apply(int index, const port_playlist_info &info, bool notice)
{
    for (int attempt = 0; attempt < 24; attempt++) {
        g_seed = g_seed * 1664525u + 1013904223u + (unsigned int)_time64(0) + (unsigned int)GetTickCount();
        if (!port_playlists_pick(index, g_seed, &g_pick))
            break;
        if (g_pick.game_builtin) {
            if (!builtin_game_variant(g_pick.gametype, &g_game_variant)) {
                log_line("no game type named ", g_pick.gametype, " (no file, built-in game type or preset)");
                continue;
            }
        } else {
            memcpy(&g_game_file, g_pick.game_variant, sizeof(g_game_file));
            bool game_valid = false;
            if (!g_game_file.copy_to_and_validate(&g_game_variant, &game_valid) || !game_valid) {
                log_line("game type not valid: ", g_pick.gametype, 0);
                continue;
            }
        }
        if (g_pick.map_builtin) {
            const long map_id = stock_map_id(g_pick.map);
            if (map_id < 0) {
                log_line("no map named ", g_pick.map, " (no map variant file, and no installed map)");
                continue;
            }
            g_map_variant.create_default((e_map_id)map_id);
        } else {
            memcpy(&g_map_file, g_pick.map_variant, sizeof(g_map_file));
            bool map_valid = false;
            if (!g_map_file.copy_to_and_validate(&g_map_variant, &map_valid) || !map_valid) {
                log_line("map variant not valid: ", g_pick.map, 0);
                continue;
            }
        }
        if (!user_interface_squad_set_multiplayer_map_internal(&g_map_variant, false)) {
            log_line("map not installed: ", g_pick.map, 0);
            continue;
        }
        if (!user_interface_squad_set_game_variant_internal(&g_game_variant, false)) {
            log_line("game type not set: ", g_pick.gametype, 0);
            continue;
        }
        char gametype[PORT_PLAYLIST_NAME], map[PORT_PLAYLIST_NAME], text[PORT_PLAYLIST_NAME * 2 + 8];
        copy_utf8(gametype, sizeof(gametype), g_game_variant.get_name(), 16);
        map_name(map, sizeof(map), g_map_variant);
        if (!gametype[0])
            memcpy(gametype, g_pick.gametype, sizeof(gametype));
        if (!map[0])
            memcpy(map, g_pick.map, sizeof(map));
        unsigned int n = 0;
        for (const char *parts[3] = { gametype, " on ", map }, **part = parts; part < parts + 3; part++)
            for (const char *s = *part; *s && n + 1 < sizeof(text); s++)
                text[n++] = *s;
        text[n] = 0;
        if (notice)
            guide_toast_post(GUIDE_TOAST_NOTICE, info.name, text, "", "");
        log_line(info.name, ": ", text);
        return true;
    }
    guide_toast_post(GUIDE_TOAST_NOTICE, info.name, "No game could be picked", "", "See halo3.log and playlists.ini");
    log_line(info.name, ": no game could be picked", 0);
    return false;
}

// Plays the playlist the row now shows.
void start(const char *name)
{
    port_playlist_info info;
    const int index = find_playlist(name, &info);
    if (index < 0) {
        log_line(name, " is no longer in playlists.ini", 0);
        stop();
        return;
    }
    memcpy(g_active, info.name, sizeof(g_active));
    g_game_picked = false;
    g_pick_pending = false;
    if (!apply(index, info, false))
        stop();
}

} // namespace

extern "C" void port_playlist_session_idle(void *network_session)
{
    if (!network_session)
        return;
    c_network_session *session = (c_network_session *)network_session;
    if (session->m_session_type != _network_session_type_squad)
        return;
    const bool next_key = take_next_key(); // (every frame: a press anywhere else is not kept for the lobby)
    if (!port_config_lobby_playlists()) {
        stop(); // turned off
        return;
    }
    if (!session->is_host() || !session->established())
        return;
    c_network_session_parameters *params = session->get_session_parameters();
    if (!params || !params->m_parameters.session_mode.get_allowed() || !params->m_parameters.ui_game_mode.get_allowed())
        return; // a lobby in transition
    const e_network_session_mode mode = params->m_parameters.session_mode.get();
    const e_gui_game_mode *ui_mode = params->m_parameters.ui_game_mode.get();
    const bool custom_games = ui_mode && *ui_mode == _gui_game_setup_mode_multiplayer;
    const e_network_session_mode last_mode = g_last_mode;
    g_last_mode = mode;

    if (!custom_games) {
        stop(); // left Custom Games
        return;
    }
    if (mode == _network_session_mode_in_game && g_active[0] && !g_game_picked) {
        g_game_picked = true; // the playlist's game is under way
        g_pick_pending = true;
    }
    if (mode != _network_session_mode_idle)
        return;

    // The lobby.
    const unsigned long now = GetTickCount();
    if (last_mode != _network_session_mode_idle)
        g_idle_since = now;
    g_game_picked = false;
    char chosen[PORT_PLAYLIST_NAME];
    port_playlists_choice(chosen, sizeof(chosen));
    if (strcmp(chosen, g_active)) {
        // The Playlist row changed: the playlist it shows now, or Off.
        if (g_active[0])
            log_line(g_active, " stopped", 0);
        g_active[0] = 0;
        g_pick_pending = false;
        if (chosen[0])
            start(chosen);
        return;
    }
    // Another game: Next Game asked for one now (not in the countdown), or a game has ended (once the lobby has been
    // back a moment).
    const bool next = (port_playlists_take_next() != 0 || next_key) && !user_interface_squad_in_or_after_countdown();
    if (g_active[0] && (next || (g_pick_pending && now - g_idle_since >= k_settle_ms))) {
        g_pick_pending = false;
        port_playlist_info info;
        const int index = find_playlist(g_active, &info);
        if (index < 0) {
            guide_toast_post(GUIDE_TOAST_NOTICE, g_active, "Playlist stopped", "", "It is no longer in playlists.ini");
            log_line(g_active, " is no longer in playlists.ini", 0);
            stop();
            return;
        }
        if (!apply(index, info, !next))
            stop();
    }
}
