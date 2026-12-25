#ifndef SOUND_SOUND_DEFINITION_INLINE_H
#define SOUND_SOUND_DEFINITION_INLINE_H
#include "sound/sound_cache_file_definitions.h"
#include "sound/sound_cache_file_gestalt.h"
#include "sound/sound_cache_file_gestalt_globals.h"

static __forceinline const s_sound_definition_playback_parameters *sound_definition_get_playback_parameters(const s_cache_file_sound_definition *definition) {
    return &g_sound_cache_file_gestalt.sound_gestalt->playback_parameters[definition->playback_index];
}

static __forceinline float sound_definition_map_pitch(const s_cache_file_sound_definition *sound, float pitch, float scale)
{
    const s_sound_definition_scale_modifiers *modifiers = &g_sound_cache_file_gestalt.sound_gestalt->scale_parameters[sound->scale_index];
    float lower = (float)modifiers->pitch_bounds.lower_bound;
    float upper = (float)modifiers->pitch_bounds.upper_bound;
    return pitch + (lower + (upper - lower) * scale);
}
#endif
