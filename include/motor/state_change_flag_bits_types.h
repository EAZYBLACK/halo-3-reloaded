#ifndef MOTOR_STATE_CHANGE_FLAG_BITS_TYPES_H
#define MOTOR_STATE_CHANGE_FLAG_BITS_TYPES_H

enum e_state_change_flag_bits
{
    _allow_weapon_change = 0,
    _allow_default_state,
    _animation_not_required,
    _do_not_play_animation,
    _stop_current_animation,
    _transfer_relative_frame_position,
    _transfer_inverted_relative_frame_position,
    _ignore_weapon,
    _disable_analog_blending,
    _disable_transitions,
    _allow_transition_delays,
    _disable_interpolation
};

#endif // MOTOR_STATE_CHANGE_FLAG_BITS_TYPES_H
