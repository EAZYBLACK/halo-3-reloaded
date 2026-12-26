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

// values of s_animation_event_data::dialogue_index
enum e_animation_frame_dialogue_event_types
{
    _animation_frame_dialogue_event_bump_bit = 0,
    _animation_frame_dialogue_event_dive_bit,
    _animation_frame_dialogue_event_evade_bit,
    _animation_frame_dialogue_event_lift_bit,
    _animation_frame_dialogue_event_sigh_bit,
    _animation_frame_dialogue_event_contempt_bit,
    _animation_frame_dialogue_event_anger_bit,
    _animation_frame_dialogue_event_fear_bit,
    _animation_frame_dialogue_event_relief_bit,
    k_animation_frame_dialogue_event_count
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
