#pragma once
#include "port_start_menu_settings.h"

// Options embedded in existing game screens rather than PC settings pages.
enum port_context_setting {
    PORT_CONTEXT_AIMING,
    PORT_CONTEXT_VIBRATION,
    PORT_CONTEXT_GUIDE_SHORTCUT,
    PORT_CONTEXT_COOP,
    PORT_CONTEXT_BACKFILL,
    PORT_CONTEXT_PLAYLIST, // the Custom Games lobby's playlist (port/sdk/online/playlists.h), not a setting
    PORT_CONTEXT_COUNT
};

#ifdef __cplusplus
extern "C" {
#endif
// row.arg is the choice index for the text widget's string cache.
PORT_MS_ABI int port_context_read(int option, port_settings_row *row);
// Whether a screen adds the option's row now: the Playlist row only with Lobby Playlists turned on.
PORT_MS_ABI int port_context_offered(int option);
PORT_MS_ABI int port_context_change(int option, int step);
// The Custom Games lobby's Next Game (clicking the left stick; F2 is the game side's): another game of the playlist
// being played, now. Returns 1, or 0 with none being played.
PORT_MS_ABI int port_context_playlist_next(void);
// ... and the line saying so beneath the lobby's privacy line, for the input used last ("F2: Next Game" with the
// keyboard and mouse, "Left Stick Click: Next Game" with a controller). Returns 1, or 0 with none being played.
PORT_MS_ABI int port_context_playlist_hint(char *text, unsigned int size);
#ifdef __cplusplus
}
#endif
