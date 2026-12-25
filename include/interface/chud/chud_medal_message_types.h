#ifndef INTERFACE_CHUD_CHUD_MEDAL_MESSAGE_TYPES_H
#define INTERFACE_CHUD_CHUD_MEDAL_MESSAGE_TYPES_H

#include <stddef.h>

struct s_chud_medal_message
{
    bool valid;
    long medal_index;
    long post_time;
    long update_time;
    unsigned char updated;
    float desired_slot_index;
    float current_slot_index;
    float horizontal_offset;
    float alpha;
};

typedef char chud_medal_message_size[(sizeof(s_chud_medal_message) == 0x24) ? 1 : -1];
typedef char chud_medal_message_update_time_offset[(offsetof(s_chud_medal_message, update_time) == 0xc) ? 1 : -1];
typedef char chud_medal_message_alpha_offset[(offsetof(s_chud_medal_message, alpha) == 0x20) ? 1 : -1];

#endif // INTERFACE_CHUD_CHUD_MEDAL_MESSAGE_TYPES_H
