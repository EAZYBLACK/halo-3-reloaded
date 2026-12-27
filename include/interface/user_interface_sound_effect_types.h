#ifndef INTERFACE_USER_INTERFACE_SOUND_EFFECT_TYPES_H
#define INTERFACE_USER_INTERFACE_SOUND_EFFECT_TYPES_H

// Index into the user interface sound effects tag (its sound references in field order).
enum e_user_interface_sound_effect
{
    _user_interface_sound_effect_none = -1,
    _ui_global_sound_effect_failure,
    _ui_global_sound_effect_cursor_up_down,
    _ui_global_sound_effect_cursor_left_right,
    _ui_global_sound_effect_button_a,
    _ui_global_sound_effect_button_b,
    _ui_global_sound_effect_button_x,
    _ui_global_sound_effect_button_y,
    _ui_global_sound_effect_button_start,
    _ui_global_sound_effect_button_back,
    _ui_global_sound_effect_button_left_shoulder,
    _ui_global_sound_effect_button_right_shoulder,
    _ui_global_sound_effect_button_left_trigger,
    _ui_global_sound_effect_button_right_trigger,
    _ui_global_sound_effect_pregame_countdown_timer,
    _ui_global_sound_effect_pregame_countdown_timer_zero,
    _ui_global_sound_effect_alternate_countdown_timer,
    _ui_global_sound_effect_alternate_countdown_timer_zero,
    _ui_global_sound_effect_matchmaking,
    _ui_global_sound_effect_rank_up,
    _ui_global_sound_effect_matchmaking_party_up,
    k_number_of_global_ui_sound_effects
};

#endif // INTERFACE_USER_INTERFACE_SOUND_EFFECT_TYPES_H
