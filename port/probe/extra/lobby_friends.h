// port/probe/extra: the lobby's "Friends online" list, under the roster, as Halo: Reach's lobbies show it. PC-only game
// code; the console build has no such unit.
//
// lobby_friends.cpp, on the game's main thread once per UI update (port_ui_mouse_tick), says what the player is doing
// and how their nameplate looks (Live's activity, port_live_set_activity / port_live_set_look), and lays out the friends
// online (port_live_friends_online) as the roster's own rows are drawn: copies of the last row's widgets' render data
// (nameplate, emblem, gamertag, rank box), moved down and given each friend's name, colour, emblem and rank. The UI
// render pass draws them right after the console window's screens (user_interface_render), with the game's own
// widget renderer (gui_widget_render_data). The mouse (ui_mouse.cpp) asks lobby_friends_pointer first.
#ifndef PORT_PROBE_EXTRA_LOBBY_FRIENDS_H
#define PORT_PROBE_EXTRA_LOBBY_FRIENDS_H

// The main thread, once per UI update: the activity and look, and the list's layout.
void lobby_friends_update();
// The main thread: the mouse at (x, y) in the frame's pixels; `choose`: clicked. True when it was on an Invite (the
// lobby does not see the click).
bool lobby_friends_pointer(float x, float y, bool choose);

#endif
