#ifndef SAVED_GAMES_SAVED_FILM_GLOBALS_H
#define SAVED_GAMES_SAVED_FILM_GLOBALS_H

#include "saved_games/saved_film_recording_types.h"

struct s_film_replay_metadata
{
    union {
        unsigned long words[9];
        struct {
            long camera_type;
            long target_absolute_player_index;
            real_point3d position;
            real_vector3d forward;
            bool zoomed;
        };
    };
};

struct s_saved_film_manager_globals
{
    __forceinline s_saved_film_manager_globals() {}
    ~s_saved_film_manager_globals() {}

    union {
        unsigned char has_saved_film_name;
        char saved_film_name[64];
    };
    c_saved_film film;
    bool game_state_load_pending;
    long gamestate_file_position;
    bool film_close_in_progress;
    bool reproduction_mode_enabled;
    float playback_speed;
    unsigned char playback_locked;
    bool show_timestamp;
    bool film_ended;
    bool film_ended_sound_disabled;
    unsigned long film_ended_system_milliseconds;
    long seek_film_tick;
    unsigned char seek_and_stop;
    long desired_revert_type;
    long desired_revert_index;
    long snippet_start_tick;
    c_static_flags<32> authored_camera_users;
    unsigned long valid_camera_mask;
    s_film_replay_metadata camera_updates;
    bool playback_aborted;
    long playback_abort_reason;
    bool disable_version_checking;
    bool automatic_debug_saving_enabled;
    bool ui_screen_active;
    bool screen_saver_enabled;
    bool initialized;
};

typedef char saved_film_globals_playback_speed_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_manager_globals, playback_speed) == 0x101fc))) ? 1 : -1];
typedef char saved_film_globals_film_offset[(offsetof(s_saved_film_manager_globals, film) == 0x40) ? 1 : -1];
typedef char saved_film_globals_size[(sizeof(void *) != 4 || ((sizeof(s_saved_film_manager_globals) == 0x10258))) ? 1 : -1];

typedef char saved_film_globals_flags_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_manager_globals, authored_camera_users) == 0x1021c))) ? 1 : -1];
typedef char saved_film_globals_reset_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_film_manager_globals, screen_saver_enabled) == 0x10253))) ? 1 : -1];
typedef char saved_film_replay_metadata_size[(sizeof(s_film_replay_metadata) == 0x24) ? 1 : -1];

extern "C" s_saved_film_manager_globals g_saved_film_timer_globals;


#endif
