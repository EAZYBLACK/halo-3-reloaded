#ifndef ANIMATIONS_ANIMATION_EVENT_DATA_H
#define ANIMATIONS_ANIMATION_EVENT_DATA_H

struct s_animation_event_data
{
    long frame_index;
    long event_type;
    union {
        long event_tag_index;
        short keyframe_type;
        unsigned short dialogue_index;
    };
    long event_flags;
    long marker_name;
};

#endif
