#ifndef ANIMATIONS_MIXING_BOARD_CHANNELS_FACIAL_ANIMATION_CHANNEL_TYPES_H
#define ANIMATIONS_MIXING_BOARD_CHANNELS_FACIAL_ANIMATION_CHANNEL_TYPES_H

#include <string.h>
#include "cseries/cseries_wrapped.h"
#include "math/short_fixed.h"
#include "animations/animation_id.h"
#include "animations/mixing_board/channels/channel_base.h"
#include "game/facial_animation_settings_flags_types.h"

enum e_facial_animation_state_flags
{
    k_facial_animation_state_lipsync_weights_nonzero_bit,
    k_facial_animation_state_emotion_weights_nonzero_bit,
    k_facial_animation_state_switching_on_bit,
    k_facial_animation_state_cinematic_bit,

    k_number_of_facial_animation_state_bits
};

#include "animations/mixing_board/channels/facial_animation_value.h"

enum e_facial_animation_track_list
{
    k_facial_animation_track_silence = 0,
    k_facial_animation_track_eat,
    k_facial_animation_track_earth,
    k_facial_animation_track_if,
    k_facial_animation_track_ox,
    k_facial_animation_track_oat,
    k_facial_animation_track_wet,
    k_facial_animation_track_size,
    k_facial_animation_track_church,
    k_facial_animation_track_fave,
    k_facial_animation_track_though,
    k_facial_animation_track_told,
    k_facial_animation_track_bump,
    k_facial_animation_track_new,
    k_facial_animation_track_roar,
    k_facial_animation_track_cage,
    k_facial_animation_track_eyebrow_raise,
    k_facial_animation_track_blink,
    k_facial_animation_track_orientation_head_pitch,
    k_facial_animation_track_orientation_head_roll,
    k_facial_animation_track_orientation_head_yaw,
    k_facial_animation_track_emphasis_head_pitch,
    k_facial_animation_track_emphasis_head_roll,
    k_facial_animation_track_emphasis_head_yaw,
    k_facial_animation_track_eyes_pitch,
    k_facial_animation_track_eyes_yaw,
    k_facial_animation_track_happy,
    k_facial_animation_track_sad,
    k_facial_animation_track_angry,
    k_facial_animation_track_disgusted,
    k_facial_animation_track_scared,
    k_facial_animation_track_surprised,
    k_facial_animation_track_pain,
    k_facial_animation_track_shout,
    k_facial_animation_track_count
};

enum e_facial_animation_gesture_frame_list
{
    k_gesture_frame_head_pitch_pos = 185,
    k_gesture_frame_head_pitch_neg,
    k_gesture_frame_head_roll_pos,
    k_gesture_frame_head_roll_neg,
    k_gesture_frame_head_yaw_pos,
    k_gesture_frame_head_yaw_neg,
    k_gesture_frame_eye_pitch_pos,
    k_gesture_frame_eye_pitch_neg,
    k_gesture_frame_eye_yaw_pos,
    k_gesture_frame_eye_yaw_neg,
    k_gesture_frame_eyebrow_raise_left,
    k_gesture_frame_eyebrow_lower_left,
    k_gesture_frame_eyebrow_raise_right,
    k_gesture_frame_eyebrow_lower_right,
    k_gesture_frame_count
};

extern "C" const long g_facial_animation_emotion_names[9];

class c_facial_animation_channel : public c_channel_base
{
    friend class c_animation_manager;
public:
    __forceinline void set_target_emotion_by_name(long emotion_name, float input_weight, float input_seconds)
    {
        for (long emotion_index = 0; emotion_index < 9; ++emotion_index)
        {
            if (emotion_name == g_facial_animation_emotion_names[emotion_index])
            {
                m_emotions[emotion_index].m_target.m_value = (signed char)(long)(MIN(MAX(input_weight * 127.0f, -127.0f), 127.0f));
                m_emotions[emotion_index].m_transition.m_value = (short)(input_seconds * 256.0f);
                break;
            }
        }
    }

    void initialize_base()
    {
        m_parent_slider_index = -1;
        m_parent_slider_type = _mixing_board_parent_slider_unused;
        m_initialized = true;
        clear();
    }

    void initialize();

    __forceinline void initialize_inline()
    {
        clear();
        memset(m_emotions, 0, sizeof(m_emotions));
        m_sound_definition_index = -1;
        m_permutation_info_index = -1;
        m_time_position = 0.0f;
        m_blink_countdown = 0;
        m_blink_countdown_limit = 0;
        m_blink_weight = 0;
        m_state_flags.clear();
        m_settings_flags.clear();
        m_animation_ids[0].clear();
        m_animation_ids[1].clear();
        m_speaking_scale = 0.0f;
        m_cinematic_scale = 1.0f;
    }

    __forceinline bool call_setup_channel_base(const c_base_channel_settings *settings)
    {
        return setup_channel_base(settings);
    }

    __forceinline void set_animations(c_animation_id animation_a, c_animation_id animation_b)
    {
        m_animation_ids[0] = animation_a;
        m_animation_ids[1] = animation_b;
    }

    bool facial_animation_in_progress() const;
    bool lipsync_in_progress() const { return m_blink_weight.m_value > 0; }

    c_animation_id m_animation_ids[2];
    c_facial_animation_emotion m_emotions[9];
    long m_sound_definition_index;
    long m_permutation_info_index;
    float m_time_position;
    float m_speaking_scale;
    float m_cinematic_scale;
    t_short_fixed<8> m_blink_countdown;
    t_short_fixed<8> m_blink_countdown_limit;
    t_short_fixed<8> m_blink_weight;
    c_flags_no_init<e_facial_animation_settings_flags, unsigned char, 3> m_settings_flags;
    c_flags_no_init<e_facial_animation_state_flags, unsigned char, k_number_of_facial_animation_state_bits> m_state_flags;

protected:
    bool update();
    void apply_gesture_orientations(const render_model_definition *model, float weight, long pos_frame,
        long neg_frame, const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *out_node_orientations,
        animation_node_orientations_callback profile_callback, long profile_user_data);
    void apply_node_orientations(const render_model_definition *render_model, float weight, const c_static_flags<255> *static_flags,
        long node_orientations_count, real_orientation *out_node_orientations,
        animation_node_orientations_callback profile_callback, long profile_user_data);
};

typedef char facial_emotion_size[(sizeof(c_facial_animation_emotion) == 4) ? 1 : -1];
typedef char facial_animation_channel_size[(sizeof(c_facial_animation_channel) == 92) ? 1 : -1];

#endif // ANIMATIONS_MIXING_BOARD_CHANNELS_FACIAL_ANIMATION_CHANNEL_TYPES_H
