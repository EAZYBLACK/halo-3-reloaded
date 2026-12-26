#ifndef INTERFACE_CLOSED_CAPTION_TYPES_H
#define INTERFACE_CLOSED_CAPTION_TYPES_H

#include <stddef.h>

// March closed_caption_add_caption stores the caption name and creation time at
// the start of each entry. Five 12-byte entries follow the font and justification.
struct s_caption_entry
{
    // bits of s_caption_entry::flags
    enum e_caption_entry_flags
    {
        _caption_valid_bit = 0,
        _caption_is_dialog_bit,
        _caption_fading_out_bit,
        k_number_of_caption_entry_flags
    };

    short flags;
    short vertical_position;
    long sound_definition_index;
    unsigned long entry_time_milliseconds;
};

struct s_closed_caption_globals
{
    // bits of s_closed_caption_globals::flags
    enum e_caption_globals_flags
    {
        _caption_active_bit = 0
    };

    unsigned long flags;
    long font;
    long justification;
    s_caption_entry entries[5];
};

typedef char closed_caption_entry_size[(sizeof(s_caption_entry) == 12) ? 1 : -1];
typedef char closed_caption_entry_time_offset[(offsetof(s_caption_entry, entry_time_milliseconds) == 8) ? 1 : -1];
typedef char closed_caption_globals_size[(sizeof(s_closed_caption_globals) == 72) ? 1 : -1];
typedef char closed_caption_globals_entries_offset[(offsetof(s_closed_caption_globals, entries) == 12) ? 1 : -1];

#endif // INTERFACE_CLOSED_CAPTION_TYPES_H
