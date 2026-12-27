// PC only (no retail counterpart): the text chat. See include/networking/text_chat.h.
#if !defined(_XBOX) || defined(__clang__)
#include <stddef.h>
#include <string.h>
#include "cseries/cseries.h"
#include "networking/text_chat.h"
#include "game/game_engine_team.h"
#include "game/game_globals_storage.h"
#include "game/game_state_accessors.h"
#include "game/player_types.h"
#include "input/input_abstraction_keyboard.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_data.h"
#include "interface/c_gui_list_widget.h"
#include "interface/gui_location_manager.h"
#include "interface/gui_screens/pregame_lobby/gui_screen_pregame_lobby.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h"
#include "interface/user_interface_controller.h"
#include "interface/user_interface_window_manager.h"
#include "memory/tls_globals.h"
#include "networking/logic/network_life_cycle.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/messages/network_messages_test.h"
#include "networking/network_time_access.h"
#include "networking/online/voice_xenon.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session_parameter_observer.h"
#include "tag_files/string_ids.h"
#include "../../port/sdk/input/text_chat.h"
#include "../../port/sdk/input/text_chat_crypt.h"
#include "../../port/sdk/runtime/port_config.h"

namespace {

enum
{
    k_hello_identifier = 0xca42, // a machine with chat on, to those it has a channel to
    k_key_identifier = 0xca43,   // the answer: its key
    k_text_identifier = 0xca44,
    k_peer_count = 16,
    k_player_count = 16,
    k_hello_interval_msec = 5000,
    k_hello_timeout_msec = 20000,
    k_key_interval_msec = 1000, // a machine's key changes at most this often: agreeing on one takes a while
    k_line_time_msec = 10000,
    k_line_fade_msec = 1000,
    k_update_stale_msec = 500,  // no update for this long: the game is loading a map, and what it said last is over
    k_rate_window_msec = 5000,   // a player gets this many messages passed on in this long
    k_rate_message_count = 5,
};

struct s_key_message
{
    s_network_message_test header;
    unsigned char key[PORT_TEXT_CHAT_KEY_SIZE];
};
static_assert(sizeof(s_key_message) == 40, "the wire layout");

struct s_text_message
{
    s_network_message_test header;
    unsigned long counter; // the sender's, one up with each message
    unsigned char tag[PORT_TEXT_CHAT_TAG_SIZE];
    // the rest is encrypted
    unsigned char team;
    unsigned char player_index; // to the host: the machine's user; from the host: the session's player
    unsigned short length;
    unsigned short text[PORT_TEXT_CHAT_LENGTH];
};
static_assert(offsetof(s_text_message, team) == 28 && offsetof(s_text_message, text) == 32, "the wire layout");

struct s_peer
{
    s_transport_secure_address address; // whose the rest is: another machine may get the place
    unsigned long hello_time; // when it last said hello, 0: never
    unsigned long key_time;   // when it gave its key, 0: it has not
    bool key_good;
    unsigned char key[PORT_TEXT_CHAT_KEY_SIZE];
    unsigned char send_key[PORT_TEXT_CHAT_KEY_SIZE];
    unsigned char receive_key[PORT_TEXT_CHAT_KEY_SIZE];
    unsigned long received; // the counter of its last message
    unsigned long rate_start;
    long rate_count;
};

struct s_line
{
    s_text_chat_line line;
    unsigned long time;
};

struct
{
    c_network_session *session;
    bool lobby; // a lobby is the screen on top
    long roster_rows;
    bool scoreboard;
    bool hidden; // in the menus with no lobby on top
    unsigned long updated; // GetTickCount of the last update
    unsigned long hello_sent;
    bool hello_ever_sent;
    unsigned char secret[PORT_TEXT_CHAT_KEY_SIZE]; // this machine's keys, new for each session
    unsigned char key[PORT_TEXT_CHAT_KEY_SIZE];
    unsigned long sent; // the counter of its last message, whoever that was to
    s_peer peers[k_peer_count];
    s_line lines[k_text_chat_line_count]; // newest first
    long line_count;
} g_text_chat;

// The HUD's word for the overlay (text_chat_hud_drawn).
struct
{
    unsigned long color;
    bool drawn;
} g_hud = { 0xd8d8d8, false };

// The rows are written by the game's update and read by the drawing.
volatile long g_lines_lock;
struct c_lines_lock
{
    c_lines_lock() { while (__atomic_exchange_n(&g_lines_lock, 1, __ATOMIC_ACQUIRE)) {} }
    ~c_lines_lock() { __atomic_store_n(&g_lines_lock, 0, __ATOMIC_RELEASE); }
};

unsigned long text_chat_time()
{
    const unsigned long now = network_time_get();
    return now ? now : 1;
}

c_network_session *text_chat_session()
{
    c_network_session *session = 0;
    if (!network_life_cycle_in_session(&session) || !session || !session->established())
        return 0;
    return session;
}

bool text_chat_playing() { return game_in_progress_inline() && !game_is_ui_shell(); }

// The menus' screen on top, 0 while there is none or it is leaving. Alerts lie over a screen without taking its place.
c_gui_screen_widget *text_chat_top_screen()
{
    if (!g_window_manager.m_active_screens)
        return 0;
    c_gui_screen_widget *top = g_window_manager.get_topmost_screen(_console_window);
    while (top && (top->m_name == _string_id_gui__gui_alert_nonblocking || top->m_name == _string_id_gui__gui_alert_toast))
        top = g_window_manager.get_screen_below(_console_window, top);
    return top && !top->transitioning_out() ? top : 0;
}

bool text_chat_lobby_on_top(long *roster_rows)
{
    *roster_rows = 0;
    c_gui_screen_widget *top = text_chat_top_screen();
    if (!top)
        return false;
    const e_gui_location location = top->get_gui_location();
    if (location != _gui_location_pregame_lobby && location != _gui_location_postgame_lobby)
        return false;
    c_gui_list_widget *roster = top->get_child_list_widget(_string_id_gui__roster); // the postgame lobby's has the name too
    c_gui_data *players = roster ? roster->get_data() : 0;
    if (players)
        *roster_rows = players->get_current_item_count();
    return true;
}

// Whether the scoreboard shows over the first player's view, fading out too.
bool text_chat_scoreboard_shows()
{
    return text_chat_playing() && g_window_manager.m_active_screens &&
        (c_gui_screen_scoreboard::get_scoreboard_screen(k_any_controller) ||
         c_gui_screen_scoreboard::get_scoreboard_screen((e_controller_index)controller_index_from_user_index(0)));
}

// Whether a game is played or watched with no menu over it (the scoreboard is none).
bool text_chat_play_on_top()
{
    if (!text_chat_playing() || !g_window_manager.m_active_screens)
        return false;
    const c_gui_screen_widget *screen = input_abstraction_keyboard_screen(0);
    return !screen || screen->m_name == _string_id_gui__scoreboard || screen->m_name == _string_id_gui__scoreboard_half;
}

// Forgets what is known of machines that left, before anything goes by it.
void text_chat_check_peers(const c_network_session_membership &membership)
{
    for (long i = 0; i < k_peer_count; i++) {
        s_peer &peer = g_text_chat.peers[i];
        const bool valid = membership.is_peer_valid(i);
        if (valid && !memcmp(&peer.address, membership.get_peer_address(i), sizeof(peer.address)))
            continue;
        memset(&peer, 0, sizeof(peer));
        if (valid) {
            peer.address = *membership.get_peer_address(i);
            g_text_chat.hello_ever_sent = false; // a hello for the new one
        }
    }
}

// A machine's player, 0 when it has none. The index came over the network: checked.
const s_network_session_player *text_chat_player(const c_network_session_membership &membership, long peer_index, long user_index,
    long *player_index)
{
    *player_index = -1;
    if (peer_index < 0 || peer_index >= k_peer_count || user_index < 0 || user_index >= 4 || !membership.is_peer_valid(peer_index))
        return 0;
    const long index = membership.get_raw_peer(peer_index)->user_player_indices[user_index];
    if (index < 0 || index >= k_player_count || !membership.is_player_valid(index))
        return 0;
    *player_index = index;
    return membership.get_raw_player(index);
}

bool text_chat_peer_ready(long peer_index)
{
    if (peer_index < 0 || peer_index >= k_peer_count)
        return false;
    const unsigned long heard = g_text_chat.peers[peer_index].hello_time;
    return heard && g_text_chat.peers[peer_index].key_good && text_chat_time() - heard < k_hello_timeout_msec;
}

// Reliable and in order, as the campaign's log goes (simulation_campaign_state.cpp). A channel whose queue fills up is
// closed (c_network_message_queue::send_message), so a machine that is far behind misses the message instead.
void text_chat_send(c_network_session *session, long peer_index, long size, const void *message)
{
    const long observer_channel = session->m_session_membership.get_observer_channel_index(peer_index);
    if (observer_channel != -1 && session->m_observer->observer_channel_connected(session->observer_owner(), observer_channel) &&
        !session->m_observer->observer_channel_backlogged(session->observer_owner(), observer_channel, _network_message_test))
        session->m_observer->observer_channel_send_message(session->observer_owner(), observer_channel, false,
            _network_message_test, size, message);
}

void text_chat_send_key(c_network_session *session, long peer_index)
{
    s_key_message message;
    memset(&message, 0, sizeof(message));
    message.header.identifier = k_key_identifier;
    memcpy(message.key, g_text_chat.key, sizeof(message.key));
    text_chat_send(session, peer_index, sizeof(message), &message);
}

void text_chat_receive_key(s_peer &peer, const unsigned char *key)
{
    const unsigned long now = text_chat_time();
    if (peer.key_time && (!memcmp(peer.key, key, sizeof(peer.key)) || now - peer.key_time < k_key_interval_msec))
        return;
    peer.key_time = now;
    memcpy(peer.key, key, sizeof(peer.key));
    peer.key_good = port_text_chat_agree(g_text_chat.secret, g_text_chat.key, key, peer.send_key, peer.receive_key) != 0;
    peer.received = 0;
}

// To a machine that is ready (text_chat_peer_ready).
void text_chat_send_text(c_network_session *session, long peer_index, bool team, long player_index, const unsigned short *text,
    long length)
{
    s_text_message message;
    memset(&message, 0, sizeof(message));
    message.header.identifier = k_text_identifier;
    message.counter = ++g_text_chat.sent;
    message.team = team;
    message.player_index = (unsigned char)player_index;
    message.length = (unsigned short)length;
    memcpy(message.text, text, length * sizeof(message.text[0]));
    const long size = (long)offsetof(s_text_message, text) + length * (long)sizeof(message.text[0]);
    port_text_chat_encrypt(g_text_chat.peers[peer_index].send_key, message.counter, &message.team,
        size - (long)offsetof(s_text_message, team), message.tag);
    text_chat_send(session, peer_index, size, &message);
}

// Printable text only: Halo 3's fonts keep button icons and colour and font changes in the codes above, and | starts an
// escape for them where text is drawn (k_unicode_escape_table).
long text_chat_clean(const unsigned short *text, long length, wchar_t *out)
{
    long count = 0;
    for (long i = 0; i < length && i < PORT_TEXT_CHAT_LENGTH; i++) {
        const unsigned short c = text[i];
        if (c != '|' && ((c >= 0x20 && c < 0x7f) || (c >= 0xa0 && c < 0x100)))
            out[count++] = (wchar_t)c;
    }
    out[count] = 0;
    return count;
}

void text_chat_push_line(const wchar_t *text, long length, bool self, bool note)
{
    c_lines_lock lock;
    for (long i = k_text_chat_line_count - 1; i > 0; i--)
        g_text_chat.lines[i] = g_text_chat.lines[i - 1];
    s_line &line = g_text_chat.lines[0];
    memcpy(line.line.text, text, length * sizeof(wchar_t));
    line.line.text[length] = 0;
    line.line.self = self;
    line.line.note = note;
    line.time = text_chat_time();
    if (g_text_chat.line_count < k_text_chat_line_count)
        g_text_chat.line_count++;
}

// How much of `text` the next row takes: up to its last space when it does not fit.
long text_chat_row_length(const wchar_t *text, long length)
{
    if (length <= k_text_chat_line_length)
        return length;
    for (long i = k_text_chat_line_length; i > k_text_chat_line_length / 2; i--)
        if (text[i] == ' ')
            return i;
    return k_text_chat_line_length;
}

long text_chat_append(wchar_t *out, long count, long capacity, const wchar_t *text)
{
    while (*text && count < capacity - 1)
        out[count++] = *text++;
    out[count] = 0;
    return count;
}

void text_chat_push_note(const wchar_t *text)
{
    long length = 0;
    while (text[length] && length < k_text_chat_line_length)
        length++;
    text_chat_push_line(text, length, false, true);
}

// This machine's first player, whose the keyboard is, and their user.
const s_network_session_player *text_chat_local_player(c_network_session *session, long *player_index, long *user_index)
{
    const c_network_session_membership &membership = session->m_session_membership;
    for (*user_index = 0; *user_index < 4; ++*user_index)
        if (const s_network_session_player *player =
                text_chat_player(membership, membership.local_peer_index(), *user_index, player_index))
            return player;
    *user_index = 0;
    return 0;
}

void text_chat_show(c_network_session *session, long player_index, bool team, const wchar_t *text)
{
    const c_network_session_membership &membership = session->m_session_membership;
    long local_index, local_user;
    text_chat_local_player(session, &local_index, &local_user);
    const bool self = player_index == local_index;
    if (!self && local_index != -1 && voice_get_mute(local_index, player_index))
        return;
    wchar_t message[PORT_TEXT_CHAT_LENGTH + 32];
    // the name is its machine's word for it: cleaned as the text is
    unsigned short raw_name[16];
    wchar_t name[PORT_TEXT_CHAT_LENGTH + 1];
    long name_length = 0;
    const wchar_t *player_name = membership.get_raw_player(player_index)->player_data.host.name;
    for (; name_length < 16 && player_name[name_length]; name_length++)
        raw_name[name_length] = (unsigned short)player_name[name_length];
    text_chat_clean(raw_name, name_length, name);
    long length = text_chat_append(message, 0, NUMBEROF(message), team ? L"[TEAM] " : L"");
    length = text_chat_append(message, length, NUMBEROF(message), name);
    length = text_chat_append(message, length, NUMBEROF(message), L": ");
    length = text_chat_append(message, length, NUMBEROF(message), text);
    for (const wchar_t *row = message; length > 0;) {
        const long count = text_chat_row_length(row, length);
        text_chat_push_line(row, count, self, false);
        row += count;
        length -= count;
        while (length > 0 && *row == ' ')
            row++, length--;
    }
}

// Whether a machine has a player of the team.
bool text_chat_peer_on_team(const c_network_session_membership &membership, long peer_index, long team_index)
{
    for (long user = 0; user < 4; user++) {
        long player_index;
        const s_network_session_player *player = text_chat_player(membership, peer_index, user, &player_index);
        if (player && player->player_data.host.team_index == team_index)
            return true;
    }
    return false;
}

// The host: a player said something. Everyone it is for gets it, the player too.
void text_chat_host_say(c_network_session *session, long peer_index, long user_index, bool team, const unsigned short *text, long length)
{
    const c_network_session_membership &membership = session->m_session_membership;
    long player_index;
    const s_network_session_player *player = text_chat_player(membership, peer_index, user_index, &player_index);
    if (!player)
        return;
    s_peer &peer = g_text_chat.peers[peer_index];
    const unsigned long now = text_chat_time();
    if (now - peer.rate_start >= k_rate_window_msec) {
        peer.rate_start = now;
        peer.rate_count = 0;
    }
    if (peer.rate_count >= k_rate_message_count)
        return;
    peer.rate_count++;

    wchar_t clean[PORT_TEXT_CHAT_LENGTH + 1];
    const long clean_length = text_chat_clean(text, length, clean);
    if (!clean_length)
        return;
    team = team && text_chat_playing() && game_engine_has_teams();
    const long team_index = player->player_data.host.team_index;

    unsigned short clean_text[PORT_TEXT_CHAT_LENGTH];
    for (long i = 0; i < clean_length; i++)
        clean_text[i] = (unsigned short)clean[i];
    const long local_peer = membership.local_peer_index();
    for (long i = membership.get_first_peer(); i != -1; i = membership.get_next_peer(i)) {
        if (team && !text_chat_peer_on_team(membership, i, team_index))
            continue;
        if (i == local_peer)
            text_chat_show(session, player_index, team, clean);
        else if (text_chat_peer_ready(i))
            text_chat_send_text(session, i, team, player_index, clean_text, clean_length);
    }
}

void text_chat_say_hello(c_network_session *session)
{
    const unsigned long now = text_chat_time();
    if (g_text_chat.hello_ever_sent && now - g_text_chat.hello_sent < k_hello_interval_msec)
        return;
    g_text_chat.hello_ever_sent = true;
    g_text_chat.hello_sent = now;
    s_network_message_test hello;
    memset(&hello, 0, sizeof(hello));
    hello.identifier = k_hello_identifier;
    const c_network_session_membership &membership = session->m_session_membership;
    for (long i = membership.get_first_peer(); i != -1; i = membership.get_next_peer(i))
        if (i != membership.local_peer_index() && (session->is_host() || i == membership.host_peer_index()))
            text_chat_send(session, i, sizeof(hello), &hello);
}

} // namespace

void text_chat_update()
{
    c_network_session *session = port_config_text_chat() ? text_chat_session() : 0;
    if (session != g_text_chat.session) {
        c_lines_lock lock;
        memset(&g_text_chat, 0, sizeof(g_text_chat));
        g_text_chat.session = session;
        if (session)
            port_text_chat_make_keys(g_text_chat.secret, g_text_chat.key);
    }
    g_text_chat.updated = GetTickCount();
    if (!session) {
        port_text_chat_allow(0);
        return;
    }
    const c_network_session_membership &membership = session->m_session_membership;
    text_chat_check_peers(membership);
    text_chat_say_hello(session);

    // alone or not: who says something sees it too
    g_text_chat.lobby = text_chat_lobby_on_top(&g_text_chat.roster_rows);
    g_text_chat.scoreboard = text_chat_scoreboard_shows();
    g_text_chat.hidden = !g_text_chat.lobby && !text_chat_playing();
    long local_index, local_user;
    const bool can_talk = text_chat_local_player(session, &local_index, &local_user) != 0;
    int chats = 0;
    if (can_talk && !(g_text_chat.hidden && text_chat_top_screen())) { // (a line typed as a game starts goes on in it)
        chats = PORT_TEXT_CHAT_ALL;
        if (text_chat_playing() && game_engine_has_teams())
            chats |= PORT_TEXT_CHAT_TEAM;
        if (g_text_chat.lobby || text_chat_play_on_top())
            chats |= PORT_TEXT_CHAT_IN_MENUS;
    }
    port_text_chat_allow(chats);

    unsigned short text[PORT_TEXT_CHAT_LENGTH + 1];
    int team;
    const long length = port_text_chat_take(text, NUMBEROF(text), &team);
    if (length <= 0 || !can_talk)
        return;
    if (session->is_host()) {
        text_chat_host_say(session, membership.local_peer_index(), local_user, team != 0, text, length);
        return;
    }
    if (!text_chat_peer_ready(membership.host_peer_index())) {
        text_chat_push_note(L"Not sent: the host's text chat is off or out of date.");
        return;
    }
    text_chat_send_text(session, membership.host_peer_index(), team != 0, local_user, text, length);
}

bool text_chat_receive(c_network_channel *channel, long size, const void *storage)
{
    if (size < (long)sizeof(s_network_message_test))
        return false;
    const s_network_message_test &header = *(const s_network_message_test *)storage;
    if (header.in_sequence || header.identifier < k_hello_identifier || header.identifier > k_text_identifier)
        return false;
    c_network_session *session = g_text_chat.session;
    if (!session || session != text_chat_session())
        return true;
    const c_network_session_membership &membership = session->m_session_membership;
    text_chat_check_peers(membership);
    const long observer_channel = session->m_observer->observer_channel_find_by_network_channel(session->observer_owner(), channel);
    const long peer_index = observer_channel != -1 ? membership.get_peer_from_observer_channel(observer_channel) : -1;
    if (peer_index < 0 || peer_index >= k_peer_count || peer_index == membership.local_peer_index())
        return true;
    s_peer &peer = g_text_chat.peers[peer_index];
    if (header.identifier == k_hello_identifier) {
        peer.hello_time = text_chat_time();
        text_chat_send_key(session, peer_index);
        return true;
    }
    if (header.identifier == k_key_identifier) {
        if (size == (long)sizeof(s_key_message))
            text_chat_receive_key(peer, ((const s_key_message *)storage)->key);
        return true;
    }
    const long prefix = (long)offsetof(s_text_message, text);
    s_text_message message;
    if (size <= prefix || size > (long)sizeof(message) || !peer.key_good)
        return true;
    memcpy(&message, storage, size);
    if (message.counter <= peer.received || !port_text_chat_decrypt(peer.receive_key, message.counter, &message.team,
            size - (long)offsetof(s_text_message, team), message.tag))
        return true;
    peer.received = message.counter;
    if (!message.length || size != prefix + message.length * (long)sizeof(message.text[0]))
        return true;
    if (session->is_host()) {
        text_chat_host_say(session, peer_index, message.player_index, message.team != 0, message.text, message.length);
    } else if (peer_index == membership.host_peer_index() && message.player_index < k_player_count &&
               membership.is_player_valid(message.player_index)) {
        wchar_t clean[PORT_TEXT_CHAT_LENGTH + 1];
        if (text_chat_clean(message.text, message.length, clean))
            text_chat_show(session, message.player_index, message.team != 0, clean);
    }
    return true;
}

bool text_chat_get_view(s_text_chat_view *view)
{
    view->count = 0;
    view->typing = false;
    view->lobby = g_text_chat.lobby;
    view->roster_rows = g_text_chat.roster_rows;
    view->scoreboard = g_text_chat.scoreboard;
    view->opacity = 1.0f - PIN(g_window_manager.m_fade_amount, 0.0f, 1.0f);
    if (!g_text_chat.session || g_text_chat.hidden || GetTickCount() - g_text_chat.updated > k_update_stale_msec)
        return false;
    long &count = view->count;
    const unsigned long now = text_chat_time();
    unsigned short typed[PORT_TEXT_CHAT_LENGTH + 1];
    int team = 0;
    view->typing = port_text_chat_entry(typed, NUMBEROF(typed), &team) != 0;
    if (view->typing) {
        s_text_chat_line &line = view->lines[count++];
        long length = text_chat_append(line.text, 0, NUMBEROF(line.text), team ? L"TEAM: " : L"SAY: ");
        long typed_length = 0;
        while (typed[typed_length])
            typed_length++;
        // the end of a line too long for the row, and the cursor
        const long room = k_text_chat_line_length - length - 1;
        for (long i = typed_length > room ? typed_length - room : 0; i < typed_length; i++)
            line.text[length++] = (wchar_t)typed[i];
        if (now / 500 % 2 == 0)
            line.text[length++] = '_';
        line.text[length] = 0;
        line.self = true;
        line.note = false;
        line.alpha = 1.0f;
    }
    const bool keep = view->typing || view->lobby; // a lobby keeps what was said
    c_lines_lock lock;
    for (long i = 0; i < g_text_chat.line_count && count < (long)NUMBEROF(view->lines); i++) {
        const unsigned long age = now - g_text_chat.lines[i].time;
        if (!keep && age >= k_line_time_msec)
            break;
        s_text_chat_line &line = view->lines[count++];
        line = g_text_chat.lines[i].line;
        line.alpha = keep || age < k_line_time_msec - k_line_fade_msec
            ? 1.0f : (float)(k_line_time_msec - age) / (float)k_line_fade_msec;
    }
    return true;
}

void text_chat_hud_drawn(unsigned long color, bool drawn)
{
    g_hud.color = color;
    g_hud.drawn = drawn;
}

bool text_chat_take_hud_drawn(unsigned long *color)
{
    const bool drawn = g_hud.drawn;
    g_hud.drawn = false;
    *color = g_hud.color;
    return drawn;
}
#endif
