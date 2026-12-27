// port/sdk/online/playlists.h: lobby playlists. Halo 3's matchmaking playlists picked the game type and map of each
// game for the players; this brings that to the Custom Games lobby a player hosts, so a playlist can be played against
// the lobby's bots, offline. With Settings > Gameplay / HUD > Lobby Playlists on ([network] lobby_playlists in
// halo3.ini, HALO3_LOBBY_PLAYLISTS), the lobby has a Playlist row (above Start Game; A steps through Off and each
// playlist), and a game of the playlist it chooses is picked at once: a game type and a map, set as the lobby's game
// variant and map variant. Next Game (clicking the left stick, or F2; a line beneath the lobby's privacy line says so)
// picks another at once. After each game the next one is picked when the lobby comes back, and named in a notice. Off
// ends the playlist, as leaving Custom Games and turning the setting off do. The bots and every other lobby setting
// are left as they are. A playlist's games are Custom Games like any other: their results name no playlist.
//
// The playlists are <data>/playlists.ini (written with the default ones when there is none; its comments describe it),
// read again each time the row changes and before each game. Names come from a playlist folder of the Halo 3
// matchmaking archives (Gametypes/<name>/<package> and Maps/<name>/<package>, Xbox 360 STFS packages) or from the
// player's saved game types and map variants (<data>/content); a name no file has is one the game has without a file:
// one of its own game types (Slayer, Team Slayer, ...), a Custom Games preset (Team BRs, MLG Team Slayer, ...) or an
// installed map. So the default playlists need nothing but the game. playlists.cpp is the game side (the lobby, the
// variants, the game's own names); playlists_files.c the host side (the file, the packages, the row's choice).
//
// Only ints and chars cross: alike in both ABIs.
#ifndef PORT_ONLINE_PLAYLISTS_H
#define PORT_ONLINE_PLAYLISTS_H

#include "../runtime/port_abi.h"

#define PORT_PLAYLIST_NAME 64                // UTF-8 bytes, the terminator included
#define PORT_PLAYLIST_GAME_VARIANT 0x3bcu    // sizeof(s_blffile_game_variant)
#define PORT_PLAYLIST_MAP_VARIANT 0xe1f0u    // sizeof(s_blffile_map_variant)

typedef struct port_playlist_info {
    char name[PORT_PLAYLIST_NAME];
} port_playlist_info;

// A game of a playlist: its two variants as their files hold them, ready for s_blffile_*::copy_to_and_validate (the
// map variant in the native byte order; the game variant in either). A name no file has is left to the game side
// (game_builtin, map_builtin), which looks for it among the game's own.
typedef struct port_playlist_pick {
    char gametype[PORT_PLAYLIST_NAME]; // as playlists.ini names them
    char map[PORT_PLAYLIST_NAME];
    int game_builtin; // 1: no file has the game type (game_variant is not filled)
    int map_builtin;  // 1: no file has the map (map_variant is not filled)
    unsigned char game_variant[PORT_PLAYLIST_GAME_VARIANT];
    unsigned char map_variant[PORT_PLAYLIST_MAP_VARIANT];
} port_playlist_pick;

#ifdef __cplusplus
extern "C" {
#endif
// Host side (playlists_files.c). Off the hot path: called when the row changes and once after each game.
// Reads playlists.ini again. Returns how many playlists it has.
PORT_MS_ABI int port_playlists_load(void);
// Playlist `index` (0 .. count-1). Returns 1, or 0 for no such playlist.
PORT_MS_ABI int port_playlists_info(int index, port_playlist_info *info);
// Picks a game of playlist `index` (the game type by its share, then one of its maps; not the last pair again when
// there is another) and loads the variants that files have (a name no file has: game_builtin, map_builtin). `seed`
// varies the pick. Returns 1, or 0 when there is nothing to pick (logged).
PORT_MS_ABI int port_playlists_pick(int index, unsigned int seed, port_playlist_pick *pick);
// The Playlist row's choice (port_context_read and port_context_change, start_menu_settings.c), which the game side
// plays: a playlist's name, kept for this run only. Its name into `name` (size bytes), "" for Off. Returns 0 for Off,
// else 1 to 29, different from one playlist in the file to the next (for the row's string cache).
PORT_MS_ABI int port_playlists_choice(char *name, unsigned int size);
// Chooses the next playlist in the file (step 1) or the one before (step -1), with Off before the first and after the
// last; reads the file again. Returns 1 when the choice changed.
PORT_MS_ABI int port_playlists_choose(int step);
// Sets the choice back to Off: a playlist that could not start, or Custom Games left.
PORT_MS_ABI void port_playlists_choose_off(void);
// Next Game (port_context_playlist_next, start_menu_settings.c): asks for another game of the chosen playlist, now.
// Returns 1, or 0 with the choice Off.
PORT_MS_ABI int port_playlists_next(void);
// Game side: whether another game was asked for since the last call (and the choice has not changed since).
PORT_MS_ABI int port_playlists_take_next(void);

// Game side (playlists.cpp): from the session's idle, every frame, for each session.
void port_playlist_session_idle(void *network_session);
#ifdef __cplusplus
}
#endif

#endif
