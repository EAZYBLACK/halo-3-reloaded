#ifndef CUTSCENE_RECORDED_ANIMATION_PLAYBACK_V1_H
#define CUTSCENE_RECORDED_ANIMATION_PLAYBACK_V1_H

#include "math/real_math_types.h"

struct unit_control_data;
struct animation_playback_controller;

struct animation_event_v1
{
    short type;
    unsigned short time_delta;
};
typedef void (*animation_event_handler_v1)(unit_control_data *, const animation_event_v1 *, const char **);

struct animation_seat_set_event_v1 { short type; unsigned short time_delta; signed char animation_seat; };
struct aiming_speed_set_event_v1 { short type; unsigned short time_delta; signed char aiming_speed; };
struct control_flags_set_event_v1 { short type; unsigned short time_delta; unsigned short control_flags; };
struct recorded_weapon_event { short type; unsigned short ticks; unsigned short index; };
struct throttle_set_event_v1 { short type; unsigned short time_delta; real_vector2d throttle; };
// values of angle_vector_set_event_v1::type, multi_vector_set_event_v1::type, animation_event_v1::type
enum
{
    _playback_v1_nothing = 0,
    _playback_v1_end,
    _playback_v1_animation_seat_set,
    _playback_v1_aiming_speed_set,
    _playback_v1_control_flags_set,
    _playback_v1_primary_weapon_index_set,
    _playback_v1_throttle_set,
    _playback_v1_vectors_synchronize,
    _playback_v1_vectors_desynchronize,
    _playback_v1_facing_vector_set,
    _playback_v1_aiming_vector_set,
    _playback_v1_looking_vector_set,
    _playback_v1_facing_aiming_vector_set,
    _playback_v1_facing_looking_vector_set,
    _playback_v1_aiming_looking_vector_set,
    _playback_v1_facing_aiming_looking_vector_set,
    _playback_v1_facing_angles_set,
    _playback_v1_aiming_angles_set,
    _playback_v1_looking_angles_set,
    _playback_v1_facing_aiming_angles_set,
    _playback_v1_facing_looking_angles_set,
    _playback_v1_aiming_looking_angles_set,
    _playback_v1_facing_aiming_looking_angles_set,
    _playback_v1_secondary_weapon_index_set,
    NUMBER_OF_PLAYBACK_V1_EVENTS
};

struct angle_vector_set_event_v1 { unsigned short type; unsigned short time_delta; real_euler_angles2d angles; };
struct multi_vector_set_event_v1 { unsigned short type; unsigned short time_delta; real_vector3d vector; };

typedef char recorded_animation_event_v1_size[(sizeof(animation_event_v1) == 4) ? 1 : -1];
typedef char recorded_animation_vector_event_size[(sizeof(multi_vector_set_event_v1) == 16) ? 1 : -1];
typedef char recorded_animation_angles_event_size[(sizeof(angle_vector_set_event_v1) == 12) ? 1 : -1];

extern "C" {
extern animation_event_handler_v1 k_recorded_animation_apply_functions_v1[];
}

void apply_animation_seat(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_aiming_speed(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_control_flags(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_primary_weapon_index(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_secondary_weapon_index(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_throttle(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_facing_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_aiming_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_looking_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_angle_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void apply_multi_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream);
void recorded_animation_initialize_event_stream_v1(
    animation_playback_controller *animation_state, unit_control_data *control, const char **stream, unsigned char unit_control_version);
bool recorded_animation_apply_event_stream_v1(
    animation_playback_controller *animation_state, unit_control_data *control, long *ticks, const char **stream);

#endif // CUTSCENE_RECORDED_ANIMATION_PLAYBACK_V1_H
