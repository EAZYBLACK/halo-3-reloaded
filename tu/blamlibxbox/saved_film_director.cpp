// @address 0x8e62f8 ?g_camera_globals@@3Us_camera_globals@@A
// blamlibxbox/saved_film_director.obj: from the records 0x281e18
// @flags /TP /O2 /Oc
#include "interface/controller_types.h"
#include "game/player_control_globals.h"

#include "shell/shell.h"
#include "memory/tls_globals.h"
#include <math.h>
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "game/game.h"
#include "game/player_control.h"
#include "interface/user_interface_controller.h"
#include "saved_games/saved_film.h"
#include "saved_games/saved_film_timing.h"
#include "saved_games/saved_film_tick.h"
// @address 0x97040c g_universal_saved_film_tick
// @address 0x970410 saved_film_manager_globals
#include "camera/director.h"
#include "camera/camera.h"
#include "camera/camera_globals.h"
#include "input/input_abstraction.h"
#include "interface/user_interface_utilities.h"
#include "input/input_abstraction_types.h"
#include "game/player_control_types.h"


#include "interface/c_window_manager.h"
#include "interface/user_interface_window_manager.h"
#include "camera/camera_mode_types.h"
#include "interface/c_gui_screen_widget.h"
#include "camera/camera_types.h"
#include "camera/saved_film_director_internals.h"
#include "interface/user_interface_messages.h"
#include <new>
#include "camera/saved_film_director_storage.h"
#include "tag_files/string_ids.h"
// @address 0x120205c g_director_camera_scripted
// @address 0x1201f0c g_director_globals

// @address 0x293258 ?update@c_saved_film_director@@UAAXM@Z
void c_saved_film_director::update(float elapsed_time)
{
    long controller = controller_index_from_user_index(m_user_index);
    if (controller != -1 && !camera_input_inhibited((e_controller_index)controller))
    {
        s_game_input_state *input = &input_abstraction_globals.input_state[controller];
        bool menu_open = g_window_manager.get_screen_by_name(_console_window, _string_id_gui__saved_film_control_pad) != 0
            || g_window_manager.get_screen_by_name(_console_window, _string_id_gui__saved_film_snippet) != 0;
        if (game_is_authoritative_playback())
        {
            float amount = input->abstract_gamepad_buttons[_gamepad_analog_button_right_trigger].down_amount();
            if (!player_control_get_machinima_camera_use_old_controls() && !(amount <= 0.0f))
            {
                m_speed_controlled_by_trigger = true;
                float speed = (float)pow((double)(float)(g_camera_globals.saved_film_director_max_playback_speed + 1.0f), (double)amount) - 1.0f;
                saved_film_manager_set_playback_game_speed(speed);
            }
            else if (m_speed_controlled_by_trigger)
            {
                m_speed_controlled_by_trigger = false;
                saved_film_manager_set_playback_game_speed(0.0f);
            }
        }
        if (!menu_open)
        {
            bool show_menu = false;
            bool film_finished = false;
            if (input->abstract_gamepad_buttons[_gamepad_binary_button_x].down_frames() == 1)
            {
                if (game_is_authoritative_playback())
                    show_menu = true;
                else
                    user_interface_play_sound(_ui_global_sound_effect_failure, -1);
            }
            if (game_is_authoritative_playback() && saved_film_manager_globals.saved_film.get_ticks_remaining() == 0 && saved_film_manager_get_snippet_state() == _saved_film_snippet_state_none)
            {
                show_menu = true;
                film_finished = true;
            }
            if (saved_film_manager_film_is_ended(0))
                show_menu = false;
            if (show_menu)
            {
                void *memory = user_interface_malloc_tracked(sizeof(c_load_screen_message), 0, 0);
                if (memory)
                {
                    c_load_screen_message *message = new (memory) c_load_screen_message(_string_id_gui__saved_film_control_pad, k_any_controller, _console_window, _string_id_gui__top_most);
                    if (message)
                    {
                        long mode = saved_film_manager_get_snippet_state();
                        long item;
                        if (mode == _saved_film_snippet_state_previewing_waiting_for_seek || mode == _saved_film_snippet_state_previewing)
                            item = _string_id_gui__end_preview;
                        else if (mode == _saved_film_snippet_state_recording || mode == _saved_film_snippet_state_recording_waiting_for_seek)
                            item = _string_id_gui__stop_recording;
                        else if (film_finished)
                            item = _string_id_gui__eject;
                        else if (!(saved_film_manager_globals.playback_game_speed <= 0.0f))
                            item = _string_id_gui__pause_film;
                        else
                            item = _string_id_gui__play_film;
                        user_interface_play_sound(_ui_global_sound_effect_button_x, -1);
                        message->set_focus_on_load_by_name(_string_id_gui__button_list, _string_id_gui__item, item);
                        user_interface_messaging_post(message);
                        menu_open = true;
                    }
                }
            }
        }
        if (!menu_open)
        {
            if (input->abstract_gamepad_buttons[_gamepad_binary_button_a].down_frames() == 1)
            {
                if (game_is_authoritative_playback())
                {
                    if (saved_film_manager_globals.playback_game_speed == 0.0f)
                    {
                        saved_film_manager_set_playback_game_speed(1.0f);
                        m_speed_controlled_by_trigger = false;
                    }
                    else
                        saved_film_manager_set_playback_game_speed(0.0f);
                }
                else
                    user_interface_play_sound(_ui_global_sound_effect_failure, -1);
            }
            bool input_inhibited = player_control_machinima_available() && player_control_globals->machinima_camera_enabled;
            if (!input_inhibited && input->abstract_gamepad_buttons[_gamepad_binary_button_dpad_up].down_amount() == 0.0f && input->abstract_gamepad_buttons[_gamepad_binary_button_dpad_down].down_amount() == 0.0f)
            {
                if (input->abstract_gamepad_buttons[_gamepad_binary_button_dpad_left].down_frames() == 1)
                {
                    if (game_is_authoritative_playback() && saved_film_manager_can_revert(_saved_film_revert_backwards))
                        saved_film_manager_request_revert(_saved_film_revert_backwards);
                    else
                        user_interface_play_sound(_ui_global_sound_effect_failure, -1);
                }
                else if (input->abstract_gamepad_buttons[_gamepad_binary_button_dpad_right].down_frames() == 1)
                {
                    if (game_is_authoritative_playback() && saved_film_manager_can_revert(_saved_film_revert_forwards))
                        saved_film_manager_request_revert(_saved_film_revert_forwards);
                    else
                        user_interface_play_sound(_ui_global_sound_effect_failure, -1);
                }
            }
        }
    }
    long target_tick = saved_film_manager_get_snippet_start_tick();
    if (target_tick != -1 && g_universal_saved_film_tick.peek() < target_tick)
    {
        s_director_globals *globals = g_director_globals;
        globals->fade_timer = -1.0f;
        globals->fade_maximum = -1.0f;
    }
    c_observer_director::update(elapsed_time);
    if (get_camera()->get_type() == _camera_mode_authored)
    {
        s_director_globals *globals = g_director_globals;
        s_director_info *user = &globals->director_info[m_user_index];
        user->perspective = director_get_effective_perspective(this);
    }
    if (*g_director_camera_scripted)
        set_camera_mode(_camera_mode_scripted, 0.0f);
    else if (get_camera()->get_type() == _camera_mode_scripted)
        set_camera_mode(_camera_mode_first_person, 0.0f);
}

