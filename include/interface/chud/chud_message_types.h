#ifndef INTERFACE_CHUD_CHUD_MESSAGE_TYPES_H
#define INTERFACE_CHUD_CHUD_MESSAGE_TYPES_H

#include <stddef.h>

#include "interface/chud/chud_message_context_types.h"

struct s_normal_message
{
    wchar_t text[96];
    bool precached;
    bool valid;
    long post_time;
    long precached_time;
    float desired_line_index;
    float current_line_index;
    float vertical_offset;
    float alpha;
    float scale;
    float flash;
    e_chud_message_context context;
};

typedef char chud_message_size[(sizeof(s_normal_message) == 0xe8) ? 1 : -1];
typedef char chud_message_precached_time_offset[(offsetof(s_normal_message, precached_time) == 0xc8) ? 1 : -1];

#endif
