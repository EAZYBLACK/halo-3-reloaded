#ifndef CUTSCENE_RECORDED_ANIMATION_PLAYBACK_H
#define CUTSCENE_RECORDED_ANIMATION_PLAYBACK_H

// Functions defined in tu/blamlibxbox/recorded_animation_playback.cpp.

#include "math/real_math_types.h"

#pragma pack(push, 1)
struct animation_event_header
{
    unsigned char type;
    union
    {
        unsigned char byte_ticks;
        unsigned short short_ticks;
    };
};
#pragma pack(pop)

struct recorded_animation_throttle_payload
{
    real_vector2d throttle;
};
struct direction_playback_controller { short yaw, pitch; };
struct animation_playback_controller { direction_playback_controller facing_control, aiming_control, looking_control; };
struct vector_char_difference_data;
struct vector_short_difference_data;
struct unit_control_data;

extern "C" {
typedef void (*recorded_animation_apply_function)(animation_playback_controller *, unit_control_data *,
    const animation_event_header *, const char **);
extern recorded_animation_apply_function k_recorded_animation_apply_functions[];
}

extern "C" void recorded_animation_initialize_event_stream(animation_playback_controller *animation_state,
    unit_control_data *unit_control, const char **playback_stream, unsigned char unit_control_version);
extern "C" bool recorded_animation_apply_event_stream(animation_playback_controller *animation_state,
    unit_control_data *control, long *ticks, const char **playback_stream);
extern "C" void apply_vector_char_difference(animation_playback_controller *animation_state, unit_control_data *control, 
    const animation_event_header *header, vector_char_difference_data **playback_stream);
extern "C" void apply_vector_short_difference(animation_playback_controller *animation_state, unit_control_data *control, 
    const animation_event_header *header, vector_short_difference_data **playback_stream);

#endif // CUTSCENE_RECORDED_ANIMATION_PLAYBACK_H
