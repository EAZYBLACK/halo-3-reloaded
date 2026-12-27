#ifndef INTERFACE_PLAYER_PROFILE_TYPES_H
#define INTERFACE_PLAYER_PROFILE_TYPES_H

// Profile input presets, shared by the profile interface and its storage format.
enum e_button_presets {
    _button_preset_standard = 0,
    _button_preset_south_paw,
    _button_preset_boxer,
    _button_preset_green_thumb,
    _button_preset_professional,
    _button_preset_walkie_talkie,
    k_button_presets_count
};
enum e_joystick_presets
{
    _joystick_preset_standard = 0,
    _joystick_preset_south_paw,
    _joystick_preset_legacy,
    _joystick_preset_legacy_south_paw,
    k_joystick_presets_count
};

// XStringVerify's six-byte string descriptor, also used by profile verification.
#ifdef __XONLINE__
typedef STRING_DATA s_player_profile_string_data;
#else
#pragma pack(push, 1)
struct s_player_profile_string_data
{
    unsigned short wStringSize;
    wchar_t *pszString;
};
#pragma pack(pop)
#endif

typedef char player_profile_string_data_size[(sizeof(void *) != 4 || sizeof(s_player_profile_string_data) == 6) ? 1 : -1];

#endif // INTERFACE_PLAYER_PROFILE_TYPES_H
