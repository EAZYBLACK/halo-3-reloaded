#ifndef ANIMATIONS_ANIMATION_EVENT_DATA_H
#define ANIMATIONS_ANIMATION_EVENT_DATA_H

// bits of s_animation_event_data::event_flags
enum e_animation_key_event_flags
{
    _key_event_allow_on_player = 0,
    _key_event_left_arm_only,
    _key_event_right_arm_only,
    _key_event_first_person_only,
    _key_event_forward_only,
    _key_event_backwards_only,
    _key_event_fp_no_aged_weapons
};

// values of s_animation_event_data::event_type
enum e_animation_key_event_types
{
    _animation_event_key_frame = 0,
    _animation_event_sound_trigger,
    _animation_event_effect_trigger,
    _animation_event_dialogue_trigger,
    _animation_event_playback_ending,
    _animation_event_playback_looping,
    k_total_animation_key_event_types
};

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
