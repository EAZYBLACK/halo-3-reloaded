#ifndef INTERFACE_USER_INTERFACE_DIALOG_GLOBALS_H
#define INTERFACE_USER_INTERFACE_DIALOG_GLOBALS_H
#include <stddef.h>
#include "networking/transport/transport_security_types.h"

// values of s_user_interface_networking_globals::last_game_was_started_from_main_menu_mode
enum e_last_game_was_started_from_main_menu_mode
{
    _last_game_was_started_from_main_menu_mode_none = 0,
    _last_game_was_started_from_main_menu_mode_set,
    _last_game_was_started_from_main_menu_mode_in_game
};

struct s_user_interface_networking_globals {
    short minutes_spent_in_current_state;
    short minutes_remaining_in_current_state;
    unsigned long time_entered_current_state;
    bool showing_join_dialog;
    long previous_join_alert;
    bool start_game_when_ready;
    long last_game_was_started_from_main_menu_mode;
    long start_game_when_ready_controller_index;
    bool start_game_when_ready_from_test_command;
    long start_game_when_ready_user_count;
    long current_error_priority_state;
    long current_error_controller_index;
    long current_screen_name;
    long active_alert;
    long active_dialog;
    bool guide_was_open;
    unsigned long time_the_guide_closed;
    unsigned char do_not_reset_errored_users_on_dialog_close;
    unsigned char do_not_show_dialog_until_guide_comes_up;
    long dialog_name;
    unsigned char join_to_public_slots;
    long session_class;
    s_transport_secure_identifier remote_session_id;
    s_transport_secure_address remote_host_address;
    s_transport_secure_key remote_session_key;
    bool last_known_good_matchmaking_team_setting;
};
extern "C" s_user_interface_networking_globals user_interface_networking_globals;
typedef char ui_networking_join_offset[(offsetof(s_user_interface_networking_globals, showing_join_dialog) == 0x8) ? 1 : -1];
typedef char ui_networking_start_offset[(offsetof(s_user_interface_networking_globals, last_game_was_started_from_main_menu_mode) == 0x14) ? 1 : -1];
typedef char ui_networking_start_user_count_offset[(offsetof(s_user_interface_networking_globals, start_game_when_ready_user_count) == 0x20) ? 1 : -1];
typedef char ui_networking_current_error_controller_index_offset[(offsetof(s_user_interface_networking_globals, current_error_controller_index) == 0x28) ? 1 : -1];
typedef char ui_networking_session_offset[(offsetof(s_user_interface_networking_globals, remote_session_id) == 0x50) ? 1 : -1];
typedef char ui_networking_size[(sizeof(s_user_interface_networking_globals) == 0x90) ? 1 : -1];
#endif
