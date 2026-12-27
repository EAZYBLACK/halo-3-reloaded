#ifndef INTERFACE_HOPPER_INFORMATION_TYPES_H
#define INTERFACE_HOPPER_INFORMATION_TYPES_H

#include <stddef.h>

// user_interface_matchmaking_get_hopper_information writes this 0x54-byte result.
// The hopper list reads visibility at +0x50 and enabled at +0x51; achievements
// reads ranked at +0x52. The compiler supplies the alignment before the longs.
struct s_hopper_information
{
    unsigned short name[32];
    unsigned short hopper_identifier;
    long category_identifier;
    unsigned char presence_hopper_identifier;
    long image_index;
    bool is_visible;
    bool is_playable;
    bool is_ranked;
    unsigned char has_xp_penalty;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char hopper_information_size[(sizeof(s_hopper_information) == 0x54) ? 1 : -1];
typedef char hopper_information_image_index_offset[(offsetof(s_hopper_information, image_index) == 0x4c) ? 1 : -1];
typedef char hopper_information_is_ranked_offset[(offsetof(s_hopper_information, is_ranked) == 0x52) ? 1 : -1];
#endif

#endif // INTERFACE_HOPPER_INFORMATION_TYPES_H
