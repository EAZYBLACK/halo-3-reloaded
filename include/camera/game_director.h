#ifndef CAMERA_GAME_DIRECTOR_H
#define CAMERA_GAME_DIRECTOR_H

#include "shell/shell.h"

enum e_seat_state
{
    _not_in_seat = 0,
    _entering_seat,
    _seat_idle,
    _exiting_seat,
    _support_weapon_seat,
    k_seat_state_count
};

// Functions defined in tu/blamlibxbox/game_director.cpp.

class c_director;

extern "C" void director_player_switch_gui_create_or_update(c_director *director);
void player_set_desired_respawn_player(long player_index, long target_index);

enum e_director_perspective;

e_director_perspective director_game_desired_perspective(long unit_index, e_seat_state *seat_state);
extern "C" unsigned char director_player_switch_update(c_director *director);

class c_gui_screen_widget;

extern "C" c_gui_screen_widget *try_and_get_camera_list_screen_for_window(e_window_index window_index);

#endif // CAMERA_GAME_DIRECTOR_H
