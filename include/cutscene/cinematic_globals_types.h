#ifndef CUTSCENE_CINEMATIC_GLOBALS_TYPES_H
#define CUTSCENE_CINEMATIC_GLOBALS_TYPES_H

#include <stddef.h>
#include "cutscene/cinematic_title_types.h"

// The subtitle on screen: its string, its full display time, and the time it has left.
struct s_subtitle
{
    long string;
    union
    {
        float total_duration;
        long total_duration_bits;
    };
    union
    {
        float current_duration;
        long current_duration_bits;
    };
};

// Global cinematic playback state: letterbox, titles, subtitles, and skip control.
struct s_cinematic_globals_definition
{
    float letter_box_amount;
    bool letter_box;
    bool cinematic_in_progress;
    bool cinematic_skip_in_progress;
    bool cinematic_suppress_bsp_object_creation;
    s_cinematic_title_datum active_titles[4];
    s_subtitle subtitle;
    short letter_box_type;
    bool cinematic_is_outro;
    char one_more_bool;
    bool cinematic_fade_out_in_progress;
    long cinematic_fade_out_start_time;
    long cinematic_fade_out_stop_time;
};

typedef char cinematic_globals_cinematic_in_progress_offset[(offsetof(s_cinematic_globals_definition, cinematic_in_progress) == 5) ? 1 : -1];
typedef char cinematic_globals_suppress_offset[(offsetof(s_cinematic_globals_definition, cinematic_suppress_bsp_object_creation) == 7) ? 1 : -1];
typedef char cinematic_globals_active_titles_offset[(offsetof(s_cinematic_globals_definition, active_titles) == 8) ? 1 : -1];
typedef char cinematic_globals_subtitle_offset[(offsetof(s_cinematic_globals_definition, subtitle) == 0x20) ? 1 : -1];
typedef char cinematic_globals_cinematic_is_outro_offset[(offsetof(s_cinematic_globals_definition, cinematic_is_outro) == 0x2e) ? 1 : -1];
typedef char cinematic_globals_cinematic_fade_out_in_progress_offset[(offsetof(s_cinematic_globals_definition, cinematic_fade_out_in_progress) == 0x30) ? 1 : -1];
typedef char cinematic_globals_cinematic_fade_out_start_time_offset[(offsetof(s_cinematic_globals_definition, cinematic_fade_out_start_time) == 0x34) ? 1 : -1];
typedef char cinematic_globals_size[(sizeof(s_cinematic_globals_definition) == 0x3c) ? 1 : -1];

// March 2007 TLS slot 0x831df6b8.
extern __declspec(thread) s_cinematic_globals_definition *cinematic_globals;

#endif // CUTSCENE_CINEMATIC_GLOBALS_TYPES_H
