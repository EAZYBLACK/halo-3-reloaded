#ifndef INTERFACE_GUI_PREGAME_SETUP_TYPES_H
#define INTERFACE_GUI_PREGAME_SETUP_TYPES_H

#include <stddef.h>
#include "game/game_options.h"
#include "game/player_types.h"
#include "saved_games/saved_film_description.h"

// What was last set up in each kind of lobby. It is kept in the settings file,
// so that a lobby opens the way it was left.
struct s_gui_game_setup_storage
{
    // Where the chosen game type or map came from; it means nothing to the other consoles in the lobby.
    struct s_only_local
    {
        bool valid;
        long location; // e_gui_selected_item_location
        s_player_identifier owner;
        char file_path[256];
    };
    struct s_game_variant_settings
    {
        c_game_variant variant;
        s_only_local only_local;
    };
    struct s_map_variant_settings
    {
        c_map_variant map_variant;
        s_only_local only_local;
    };

    struct s_campaign_settings
    {
        bool valid;
        long campaign_id;
        long map_id;
        long difficulty;
        long DEPRECATED_metagame_scoring_policy;
        long DEPRECATED_active_primary_skulls;
        long DEPRECATED_active_secondary_skulls;
    };
    struct s_matchmaking_settings
    {
        bool valid;
        unsigned short hopper_id;
    };
    struct s_multiplayer_settings
    {
        s_multiplayer_settings();

        bool valid;
        s_game_variant_settings game_variant_settings;
        s_map_variant_settings map_variant_settings;
    };
    struct s_mapeditor_settings
    {
        bool valid;
        bool dirtied_in_game;
        s_map_variant_settings map_variant_settings;
    };
    struct s_theater_settings
    {
        bool valid;
        long location; // e_gui_selected_item_location
        s_player_identifier owner;
        s_saved_film_description film_description;
        game_options game_options;
        long length_in_ticks;
        long start_tick;
    };

    s_gui_game_setup_storage();

    s_campaign_settings campaign;
    s_matchmaking_settings matchmaking;
    s_multiplayer_settings multiplayer;
    s_mapeditor_settings mapeditor;
    s_theater_settings theater;
};

// The set-up of one kind of lobby.
struct s_gui_single_game_setup_storage
{
    long game_mode; // e_gui_game_mode; says which of the settings below is stored
    // XDK C++03 unions cannot hold settings with constructors, so this is only the room for them.
    union
    {
        char campaign_storage[sizeof(s_gui_game_setup_storage::s_campaign_settings)];
        char matchmaking_storage[sizeof(s_gui_game_setup_storage::s_matchmaking_settings)];
        char multiplayer_storage[sizeof(s_gui_game_setup_storage::s_multiplayer_settings)];
        char mapeditor_storage[sizeof(s_gui_game_setup_storage::s_mapeditor_settings)];
        char theater_storage[sizeof(s_gui_game_setup_storage::s_theater_settings)];
    };

    __forceinline s_gui_game_setup_storage::s_campaign_settings &campaign() { return *(s_gui_game_setup_storage::s_campaign_settings *)campaign_storage; }
    __forceinline s_gui_game_setup_storage::s_matchmaking_settings &matchmaking() { return *(s_gui_game_setup_storage::s_matchmaking_settings *)matchmaking_storage; }
    __forceinline s_gui_game_setup_storage::s_multiplayer_settings &multiplayer() { return *(s_gui_game_setup_storage::s_multiplayer_settings *)multiplayer_storage; }
    __forceinline s_gui_game_setup_storage::s_mapeditor_settings &mapeditor() { return *(s_gui_game_setup_storage::s_mapeditor_settings *)mapeditor_storage; }
    __forceinline s_gui_game_setup_storage::s_theater_settings &theater() { return *(s_gui_game_setup_storage::s_theater_settings *)theater_storage; }
};

typedef char gui_game_setup_campaign_size[(sizeof(s_gui_game_setup_storage::s_campaign_settings) == 0x1c) ? 1 : -1];
typedef char gui_game_setup_matchmaking_size[(sizeof(s_gui_game_setup_storage::s_matchmaking_settings) == 4) ? 1 : -1];
typedef char gui_game_setup_game_variant_size[(sizeof(s_gui_game_setup_storage::s_game_variant_settings) == 0x374) ? 1 : -1];
typedef char gui_game_setup_map_variant_size[(sizeof(s_gui_game_setup_storage::s_map_variant_settings) == 0xe1a0) ? 1 : -1];
typedef char gui_game_setup_multiplayer_size[(sizeof(s_gui_game_setup_storage::s_multiplayer_settings) == 0xe518) ? 1 : -1];
typedef char gui_game_setup_mapeditor_size[(sizeof(s_gui_game_setup_storage::s_mapeditor_settings) == 0xe1a8) ? 1 : -1];
typedef char gui_game_setup_theater_size[(sizeof(s_gui_game_setup_storage::s_theater_settings) == 0xfa40) ? 1 : -1];
typedef char gui_game_setup_multiplayer_offset[(offsetof(s_gui_game_setup_storage, multiplayer) == 0x20) ? 1 : -1];
typedef char gui_game_setup_mapeditor_offset[(offsetof(s_gui_game_setup_storage, mapeditor) == 0xe538) ? 1 : -1];
typedef char gui_game_setup_theater_offset[(offsetof(s_gui_game_setup_storage, theater) == 0x1c6e0) ? 1 : -1];
typedef char gui_game_setup_size[(sizeof(s_gui_game_setup_storage) == 0x2c120) ? 1 : -1];
typedef char gui_single_game_setup_size[(sizeof(s_gui_single_game_setup_storage) == 0xfa44) ? 1 : -1];

#endif
