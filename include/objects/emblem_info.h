#ifndef OBJECTS_EMBLEM_INFO_H
#define OBJECTS_EMBLEM_INFO_H

// bits of s_emblem_info::emblem_info_flags
enum e_emblem_info_flags
{
    _emblem_info_flag_alternate_foreground_channel_off = 0,
    _emblem_info_flag_flip_foreground,
    _emblem_info_flag_flip_background
};

struct s_emblem_info {
    unsigned char foreground_emblem_index;
    unsigned char background_emblem_index;
    unsigned char emblem_info_flags;
    signed char primary_color_index;
    signed char secondary_color_index;
    signed char background_color_index;
    unsigned short pad;
};

typedef char emblem_info_size[(sizeof(s_emblem_info) == 8) ? 1 : -1];

// Preview bytes written by emblem_set_render_constants_from_user_interface, defined in
// tu/objectslibxbox/emblems.cpp (March objectslibxbox emblems.obj defines this name).
extern "C" s_emblem_info g_user_interface_emblem_info;

#endif // OBJECTS_EMBLEM_INFO_H
