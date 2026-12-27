// port/sdk/input (all hosts): the line being typed into the text chat of lobbies and games ([network] text_chat). The Chat
// bindings open it (keyboard_mouse.c); while it is open the game window's keys come here instead of the game, the way they go to
// the in-game guide (guide_ingame.c), so every host's window code serves both. The game side sends what was typed and
// draws it (tu/networkinglibxbox/text_chat.cpp).
//
// Text is UTF-16 in unsigned short: wchar_t differs between the two ABIs.
#ifndef PORT_INPUT_TEXT_CHAT_H
#define PORT_INPUT_TEXT_CHAT_H

#include "../runtime/port_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_TEXT_CHAT_LENGTH = 100, // characters in a message, without the terminator
    PORT_TEXT_CHAT_ALL = 1,      // port_text_chat_allow
    PORT_TEXT_CHAT_TEAM = 2,
    PORT_TEXT_CHAT_IN_MENUS = 4, // chat opens though the keyboard is a menu's: a lobby, the scoreboard
};

// ---- the game's side (its thread) ----

// Which chats can open now (PORT_TEXT_CHAT_* bits; 0: none, and a line being typed is dropped).
PORT_MS_ABI void port_text_chat_allow(int chats);
// The line being typed (capacity > PORT_TEXT_CHAT_LENGTH) and whether it is for the team. Returns 0 when none is open.
PORT_MS_ABI int port_text_chat_entry(unsigned short *text, int capacity, int *team);
// The line Enter sent, once. Returns its length, 0 when there is none.
PORT_MS_ABI int port_text_chat_take(unsigned short *text, int capacity, int *team);

// ---- the host's side (any thread) ----

// (the team's opens the chat to all where there are no teams)
void port_text_chat_open(int team);
// Whether chat may open while the keyboard is a menu's.
int port_text_chat_in_menus(void);
void port_text_chat_cancel(void);
int port_text_chat_typing(void);
// A key of the game window while a line is typed (guide_key_action's keys and actions). Returns 1 when chat took it.
int port_text_chat_key(int key, unsigned long character, int action);

#ifdef __cplusplus
}
#endif

#endif
