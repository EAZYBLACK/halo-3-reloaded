#ifndef MAIN_GAME_PREFERENCES_SETTING_TYPES_H
#define MAIN_GAME_PREFERENCES_SETTING_TYPES_H

// values of s_global_preferences_data::subtitle_setting
enum e_subtitle_setting
{
    _subtitle_setting_automatic = 0,
    _subtitle_setting_enabled,
    _subtitle_setting_disabled,
    k_subtitle_setting_count
};

// values of s_global_preferences_data::display_brightness
enum e_display_brightness
{
    _display_brightness_lower = 0,
    _display_brightness_low,
    _display_brightness_normal,
    _display_brightness_high,
    _display_brightness_higher,
    k_number_of_display_brightness_settings
};

#endif // MAIN_GAME_PREFERENCES_SETTING_TYPES_H
