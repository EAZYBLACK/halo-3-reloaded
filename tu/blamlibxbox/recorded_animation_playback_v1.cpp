// blamlibxbox/recorded_animation_playback_v1.obj: from the records 0x2b9e88 0x2b9ea8 0x2b9ec8 0x2b9ee0 0x2b9ef8 0x2b9f10 0x2b9f40 0x2b9f70 0x2b9fa0 0x2b9fd0 0x2ba068 0x2ba100 0x2ba110
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cutscene/recorded_animation_initialize.h"
#include "cutscene/recorded_animation_playback_v1.h"
#include "math/real_math.h"
#include "units/unit_control.h"

// @address 0x2cf7c8 ?apply_animation_seat@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_animation_seat(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->animation_seat = ((const animation_seat_set_event_v1 *)anim_event_v1)->animation_seat;
    *playback_stream += 6;
}

// @address 0x2cf7e8 ?apply_aiming_speed@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_aiming_speed(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->aiming_speed = ((const aiming_speed_set_event_v1 *)anim_event_v1)->aiming_speed;
    *playback_stream += 6;
}

// @address 0x2cf808 ?apply_control_flags@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_control_flags(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->control_flags = ((const control_flags_set_event_v1 *)anim_event_v1)->control_flags;
    *playback_stream += 6;
}

// @address 0x2cf820 ?apply_primary_weapon_index@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_primary_weapon_index(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->weapon_set_indices[0] = ((const recorded_weapon_event *)anim_event_v1)->index;
    *playback_stream += 6;
}

// @address 0x2cf838 ?apply_secondary_weapon_index@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_secondary_weapon_index(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->weapon_set_indices[1] = ((const recorded_weapon_event *)anim_event_v1)->index;
    *playback_stream += 6;
}

// @address 0x2cf850 ?apply_throttle@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_throttle(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    const char *next = *playback_stream;
    control->throttle.i = ((const throttle_set_event_v1 *)anim_event_v1)->throttle.i;
    control->throttle.j = ((const throttle_set_event_v1 *)anim_event_v1)->throttle.j;
    control->throttle.k = 0.0f;
    *playback_stream = next + 12;
}

// @address 0x2cf880 ?apply_facing_vector@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_facing_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->facing_vector = ((const multi_vector_set_event_v1 *)anim_event_v1)->vector;
    *playback_stream += 16;
}

// @address 0x2cf8b0 ?apply_aiming_vector@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_aiming_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->aiming_vector = ((const multi_vector_set_event_v1 *)anim_event_v1)->vector;
    *playback_stream += 16;
}

// @address 0x2cf8e0 ?apply_looking_vector@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_looking_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    control->looking_vector = ((const multi_vector_set_event_v1 *)anim_event_v1)->vector;
    *playback_stream += 16;
}

// @address 0x2cf910 ?apply_angle_vector@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_angle_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    real_vector3d vector;
    vector3d_from_euler_angles2d(&vector, &((const angle_vector_set_event_v1 *)anim_event_v1)->angles);
    if (((const angle_vector_set_event_v1 *)anim_event_v1)->type != _playback_v1_aiming_looking_angles_set) control->facing_vector = vector;
    if (((const angle_vector_set_event_v1 *)anim_event_v1)->type != _playback_v1_facing_looking_angles_set) control->aiming_vector = vector;
    if (((const angle_vector_set_event_v1 *)anim_event_v1)->type != _playback_v1_facing_aiming_angles_set) control->looking_vector = vector;
    *playback_stream += sizeof(angle_vector_set_event_v1);
}

// @address 0x2cf9a8 ?apply_multi_vector@@YAXPAUunit_control_data@@PBUanimation_event_v1@@PAPBD@Z
void apply_multi_vector(unit_control_data *control, const animation_event_v1 *anim_event_v1, const char **playback_stream)
{
    if (((const multi_vector_set_event_v1 *)anim_event_v1)->type != _playback_v1_aiming_looking_vector_set)
        control->facing_vector = ((const multi_vector_set_event_v1 *)anim_event_v1)->vector;
    if (((const multi_vector_set_event_v1 *)anim_event_v1)->type != _playback_v1_facing_looking_vector_set)
        control->aiming_vector = ((const multi_vector_set_event_v1 *)anim_event_v1)->vector;
    if (((const multi_vector_set_event_v1 *)anim_event_v1)->type != _playback_v1_facing_aiming_vector_set)
        control->looking_vector = ((const multi_vector_set_event_v1 *)anim_event_v1)->vector;
    *playback_stream += sizeof(multi_vector_set_event_v1);
}

// @address 0x2cfa40 ?recorded_animation_initialize_event_stream_v1@@YAXPAUanimation_playback_controller@@PAUunit_control_data@@PAPBDE@Z
void recorded_animation_initialize_event_stream_v1(
    animation_playback_controller *animation_state, unit_control_data *control, const char **playback_stream, unsigned char unit_control_version)
{
    recorded_animation_initialize_unit_control(control, playback_stream, unit_control_version);
}

// @address 0x2cfa50 ?recorded_animation_apply_event_stream_v1@@YA_NPAUanimation_playback_controller@@PAUunit_control_data@@PAJPAPBD@Z
bool recorded_animation_apply_event_stream_v1(
    animation_playback_controller *animation_state, unit_control_data *control, long *ticks, const char **playback_stream)
{
    bool result = true;
    const animation_event_v1 *event = (const animation_event_v1 *)*playback_stream;
    while (*ticks >= event->time_delta && event->type != _playback_v1_end) {
        if (k_recorded_animation_apply_functions_v1[event->type])
            k_recorded_animation_apply_functions_v1[event->type](control, event, playback_stream);
        else
            *playback_stream += sizeof(animation_event_v1);
        *ticks -= event->time_delta;
        event = (const animation_event_v1 *)*playback_stream;
    }
    result = event->type != _playback_v1_end || *ticks != event->time_delta;
    return result;
}

extern "C" {
// @address 0x75fe88 k_recorded_animation_apply_functions_v1
animation_event_handler_v1 k_recorded_animation_apply_functions_v1[24] =
{
    0, 0, apply_animation_seat, apply_aiming_speed, apply_control_flags, apply_primary_weapon_index,
    apply_throttle, 0, 0, apply_facing_vector, apply_aiming_vector, apply_looking_vector,
    apply_multi_vector, apply_multi_vector, apply_multi_vector, apply_multi_vector,
    apply_secondary_weapon_index,
    apply_angle_vector, apply_angle_vector, apply_angle_vector,
    apply_angle_vector, apply_angle_vector, apply_angle_vector, apply_angle_vector
};
}
