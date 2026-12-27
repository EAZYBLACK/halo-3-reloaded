#ifndef SOUND_SOUND_EFFECT_COLLECTION_H
#define SOUND_SOUND_EFFECT_COLLECTION_H

// The sound effect collection tag ('sfx+') and the platform playback parameters it names. Two collections are
// searched by label (sound_manager_platform_playback.cpp): the scenario's and the game globals' sound effects.

#include <stddef.h>
#include "cseries/cseries_types.h"
#include "tag_files/tag_types.h"

struct s_sound_effect_definition;
struct s_platform_sound_override_mixbin_definition;
struct s_sound_filter_definition;
struct s_sound_pitch_lfo_definition;
struct s_sound_filter_lfo_definition;

// bits of s_platform_sound_playback_definition::flags
enum e_platform_sound_playback_bit
{
    _platform_sound_playback_radio_hack_bit = 0
};

// Platform playback parameters for a sound effect.
struct s_platform_sound_playback_definition
{
    c_typed_tag_block<s_platform_sound_override_mixbin_definition> override_mixbins;
    unsigned long flags;
    long radio_channel;
    unsigned long : 32; // Serialized padding between the radio channel and filters.
    c_typed_tag_block<s_sound_filter_definition> filter;
    c_typed_tag_block<s_sound_pitch_lfo_definition> pitch_lfo;
    c_typed_tag_block<s_sound_filter_lfo_definition> filter_lfo;
    c_typed_tag_block<s_sound_effect_definition> sound_effect;
};

struct s_platform_sound_playback_named_definition
{
    string_id name;
    s_platform_sound_playback_definition playback;
};

struct sound_effect_collection_definition
{
    c_typed_tag_block<s_platform_sound_playback_named_definition> sound_effects;
};

typedef char platform_sound_playback_definition_size[(sizeof(s_platform_sound_playback_definition) == 0x48) ? 1 : -1];
typedef char sound_effect_collection_entry_size[(sizeof(s_platform_sound_playback_named_definition) == 0x4c) ? 1 : -1];

typedef char platform_sound_playback_radio_channel_offset[(offsetof(s_platform_sound_playback_definition, radio_channel) == 0x10) ? 1 : -1];

typedef char platform_sound_playback_sound_effect_offset[(offsetof(s_platform_sound_playback_definition, sound_effect) == 0x3c) ? 1 : -1];

typedef char platform_sound_playback_filter_offset[(offsetof(s_platform_sound_playback_definition, filter) == 0x18) ? 1 : -1];

#endif // SOUND_SOUND_EFFECT_COLLECTION_H
