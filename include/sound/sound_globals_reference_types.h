#ifndef SOUND_SOUND_GLOBALS_REFERENCE_TYPES_H
#define SOUND_SOUND_GLOBALS_REFERENCE_TYPES_H

#include <stddef.h>

#include "tag_files/tag_types.h"

// Game sounds resolve their acoustics through the default acoustics reference.
struct s_sound_globals_definition
{
    s_tag_reference sound_classes_reference;
    s_tag_reference sound_effect_collection_reference;                // sound effect collection ('sfx+'), searched by label
    union
    {
        s_tag_reference sound_mix;
        s_tag_reference sound_mix_reference;
    };
    s_tag_reference sound_combat_dialogue_constants_reference;
    s_tag_reference sound_propagation_reference;
};

typedef char sound_globals_reference_size[(sizeof(s_sound_globals_definition) == 0x50) ? 1 : -1];
typedef char sound_globals_reference_sound_effect_collection_reference_offset[(sizeof(void *) != 4 || offsetof(s_sound_globals_definition, sound_effect_collection_reference) == 0x10) ? 1 : -1];

typedef char sound_globals_reference_mix_offset[(offsetof(s_sound_globals_definition, sound_mix.index) == 0x2c) ? 1 : -1];

typedef char sound_globals_reference_dialogue_constants_offset[
    (offsetof(s_sound_globals_definition, sound_combat_dialogue_constants_reference.index) == 0x3c) ? 1 : -1];

typedef char sound_globals_reference_acoustics_offset[(offsetof(s_sound_globals_definition, sound_propagation_reference.index) == 0x4c) ? 1 : -1];

#endif // SOUND_SOUND_GLOBALS_REFERENCE_TYPES_H
