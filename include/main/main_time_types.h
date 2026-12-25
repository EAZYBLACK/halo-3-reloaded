#ifndef MAIN_MAIN_TIME_TYPES_H
#define MAIN_MAIN_TIME_TYPES_H

#include <stddef.h>

// Main-thread timing state shared by main_time, observer and player_control.
// March main_time_mark_input_collection_time (828ea018) stores the timestamp at +0x28.
struct s_main_time_globals
{
    bool temporary_throttle_control;
    bool temporary_throttle;
    long last_game_time;
    __int64 last_milliseconds;
    __int64 last_vblank_index;
    __int64 last_initial_vblank_index;
    __int64 target_display_vblank_index;
    __int64 last_input_timestamp;
    __int64 last_publish_start_timestamp;
    __int64 last_publish_end_timestamp;
};

typedef char main_time_globals_size[(sizeof(s_main_time_globals) == 0x40) ? 1 : -1];
typedef char main_time_last_milliseconds_offset[(offsetof(s_main_time_globals, last_milliseconds) == 8) ? 1 : -1];
typedef char main_time_input_collection_offset[(offsetof(s_main_time_globals, last_input_timestamp) == 0x28) ? 1 : -1];

#endif // MAIN_MAIN_TIME_TYPES_H
