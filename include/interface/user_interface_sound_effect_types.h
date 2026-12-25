#ifndef INTERFACE_USER_INTERFACE_SOUND_EFFECT_TYPES_H
#define INTERFACE_USER_INTERFACE_SOUND_EFFECT_TYPES_H

// Index into the user interface sound effects tag (its sound references in field order).
enum e_user_interface_sound_effect
{
    _user_interface_sound_effect_none = -1,
    _ui_global_sound_effect_failure = 0,
    _ui_global_sound_effect_cursor_up_down = 1,
    _ui_global_sound_effect_cursor_left_right = 2,
    _ui_global_sound_effect_button_a = 3,
    _ui_global_sound_effect_button_b = 4,
    _ui_global_sound_effect_button_x = 5,
    _ui_sound_dialog = 5,
    _ui_global_sound_effect_button_y = 6,
    _ui_global_sound_effect_button_start = 7,
    _ui_global_sound_effect_button_back = 8,
    _ui_global_sound_effect_button_left_shoulder = 9,
    _ui_global_sound_effect_button_right_shoulder = 10,
    _ui_global_sound_effect_button_left_trigger = 11,
    _ui_global_sound_effect_button_right_trigger = 12,
    _ui_sound_screen_in_progress = 18,
    _ui_global_sound_effect_matchmaking_party_up = 19
};

#endif // INTERFACE_USER_INTERFACE_SOUND_EFFECT_TYPES_H
