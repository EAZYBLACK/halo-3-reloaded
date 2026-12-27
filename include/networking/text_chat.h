#ifndef NETWORKING_TEXT_CHAT_H
#define NETWORKING_TEXT_CHAT_H

// PC only: the text chat of lobbies and games ([network] text_chat). The line is typed in port/sdk/input/text_chat.c, goes
// to the session's host, and the host passes it on to the machines it is for. The HUD draws it with its own messages
// (chud_draw.cpp); where there is no HUD (a lobby, a dead player, the scoreboard) it is drawn over the finished frame
// (port/probe/extra/guide_ingame_ui.cpp).
//
// It travels in the channel's "test" message, which retail never sends, with in_sequence false: a build that does not
// know it ignores it (network_message_handler.cpp, simulation_campaign_state_receive). Text is longer than retail's 8
// bytes, so it only goes to a machine that has said hello, in a message of exactly that size. A hello is answered with a
// key, and the text is encrypted between each machine and the host (port/sdk/input/text_chat_crypt.h).

#if !defined(_XBOX) || defined(__clang__)

class c_network_channel;

enum
{
    k_text_chat_line_length = 56, // characters in a row
    k_text_chat_line_count = 8,   // rows kept, and drawn while a line is typed
};

struct s_text_chat_line
{
    wchar_t text[k_text_chat_line_length + 1];
    bool self;   // this machine's player said it, or is typing it
    bool note;   // not a player's: why a message was not sent
    float alpha;
};

struct s_text_chat_view
{
    s_text_chat_line lines[k_text_chat_line_count + 1]; // the lowest first
    long count;
    bool typing; // the lowest is the line being typed
    bool lobby;  // a lobby is the screen on top
    long roster_rows; // the rows of its roster
    bool scoreboard; // the scoreboard shows, or is fading
    float opacity;   // of what is drawn over the finished frame: the menus fade to black under it
};

// Once a frame, after the network's update.
void text_chat_update();
// From the channel message handler. False: not a chat message.
bool text_chat_receive(c_network_channel *channel, long message_storage_size, const void *message);
// What to draw. False: chat is off, there is no session, another menu covers the lobby, or a map is loading.
bool text_chat_get_view(s_text_chat_view *view);
// The HUD's drawing says each frame which colour its messages have (0xRRGGBB) and whether it drew the chat; the frame's
// overlay takes that, once, and draws what the HUD did not. Both on the drawing thread.
void text_chat_hud_drawn(unsigned long color, bool drawn);
bool text_chat_take_hud_drawn(unsigned long *color);

#endif

#endif // NETWORKING_TEXT_CHAT_H
