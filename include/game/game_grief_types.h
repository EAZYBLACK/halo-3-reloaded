#ifndef GAME_GAME_GRIEF_TYPES_H
#define GAME_GAME_GRIEF_TYPES_H

struct s_game_grief_globals
{
    long time_of_last_betrayal_ms;
    long time_of_last_ejection_ms;
    long last_update_time_ms;
    long time_of_last_forgiveness_ms;
    bool betrayal_boot_ui_active_for_user[4];
};

extern "C" {
extern s_game_grief_globals game_grief_globals;
}

#endif
