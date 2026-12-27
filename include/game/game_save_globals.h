#ifndef GAME_GAME_SAVE_GLOBALS_H
#define GAME_GAME_SAVE_GLOBALS_H

// values of s_game_save_globals::save_priority
enum
{
    _game_save_priority_none = 0,
    _game_save_priority_safe,
    _game_save_priority_no_timeout,
    _game_save_priority_immediate,
    _game_save_priority_cinematic_skip,
    NUMBER_OF_GAME_SAVE_PRIORITIES
};

struct s_game_save_globals
{
    long save_priority;
    long ticks_until_next_save_check;
    long save_start_time;
    long safe_interval_count;
    long time_of_last_game_save;
    long unsafe_object_index;
};

extern "C" __declspec(thread) s_game_save_globals *g_game_save_globals;

#endif
