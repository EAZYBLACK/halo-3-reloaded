#ifndef SAVED_GAMES_SAVED_FILM_WORK_TYPES_H
#define SAVED_GAMES_SAVED_FILM_WORK_TYPES_H

#include <stddef.h>

// One game state kept in the history file while a film plays, so that playback can go back to it.
struct s_saved_film_history_archive_record
{
    union {
        long words[6];                          // words 0, 2 and 3 start at -1, the rest at 0
        struct {
            long film_file_position;
            long film_tick;
            long history_file_position;
            long update_number;
            unsigned long game_state_checksum;
            bool chapter;                       // one of the film's evenly spaced stops; never evicted
            bool in_window;                     // near the present tick
            bool working;                       // written, but its film position is not known until the next update
            bool valid;
        };
    };
};

typedef char saved_film_history_record_size[(sizeof(s_saved_film_history_archive_record) == 0x18) ? 1 : -1];
typedef char saved_film_history_record_film_tick_offset[(offsetof(s_saved_film_history_archive_record, film_tick) == 4) ? 1 : -1];
typedef char saved_film_history_record_chapter_offset[(offsetof(s_saved_film_history_archive_record, chapter) == 0x14) ? 1 : -1];
typedef char saved_film_history_record_valid_offset[(offsetof(s_saved_film_history_archive_record, valid) == 0x17) ? 1 : -1];

class c_async_double_buffer;

struct s_saved_film_history_globals
{
    s_saved_film_history_globals();

    c_async_double_buffer *history_buffer;
    s_saved_film_history_archive_record archive_records[16];
    long estimated_length_in_ticks;
    unsigned long last_revert_time;
    bool reverted_last_tick;
};

extern "C" s_saved_film_history_globals saved_film_history_globals;

#endif
