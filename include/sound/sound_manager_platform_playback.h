#ifndef SOUND_SOUND_MANAGER_PLATFORM_PLAYBACK_H
#define SOUND_SOUND_MANAGER_PLATFORM_PLAYBACK_H

enum e_game_sound_platform_playback_type
{
    _game_sound_platform_playback_tag = 0,
    _game_sound_platform_playback_global,
    _game_sound_platform_playback_scenario,
    _game_sound_platform_playback_suppress,
    k_number_of_game_sound_platform_playback_types
};

// Functions defined in tu/blamlibxbox/sound_manager_platform_playback.cpp.

struct s_platform_sound_playback_definition;

const s_platform_sound_playback_definition *game_sound_get_platform_playback_definition(long definition_index, long playback_designator);
long game_sound_find_platform_playback_by_label(long playback_label);
long sound_effect_collection_find_playback(long sound_effect_collection_index, long name);

#endif // SOUND_SOUND_MANAGER_PLATFORM_PLAYBACK_H
