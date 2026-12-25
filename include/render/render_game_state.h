#ifndef RENDER_RENDER_GAME_STATE_H
#define RENDER_RENDER_GAME_STATE_H

#include "render/camera_fx_settings_types.h"
#include "render/camera_fx_values.h"

// What rendering keeps in the game state: each player window's camera effect settings and their current values.
struct s_render_game_state
{
    struct s_player_window
    {
        c_camera_fx_settings m_camera_fx_settings;
        c_camera_fx_values m_camera_fx_values;
    };
    s_player_window player_window[4];

    static void initialize();
    static void initialize_for_new_map();
};

typedef char player_camera_values_offset[(offsetof(s_render_game_state::s_player_window, m_camera_fx_values) == 0xe4) ? 1 : -1];
typedef char player_camera_settings_size[(sizeof(s_render_game_state::s_player_window) == 0x244) ? 1 : -1];
typedef char render_game_state_size[(sizeof(s_render_game_state) == 0x910) ? 1 : -1];

#endif
