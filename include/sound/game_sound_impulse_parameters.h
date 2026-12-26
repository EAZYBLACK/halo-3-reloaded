#ifndef SOUND_GAME_SOUND_IMPULSE_PARAMETERS_H
#define SOUND_GAME_SOUND_IMPULSE_PARAMETERS_H

#include "sound/sound_source_types.h"

struct s_sound_tracker;
struct s_sound_attachment_data;
struct s_game_sound_deterministic_permutation;

enum e_game_sound_impulse_additional_override_bit
{
    _game_sound_impulse_override_playback_bit = 0,
    k_number_of_game_sound_impulse_additional_override_bits
};

// Parameters describing a single game sound impulse.
struct s_game_sound_impulse_internal_parameters
{
    s_sound_source source;
    long playback_designator;
    long object_index;
    const s_sound_tracker *tracker;
    const s_sound_attachment_data *attachment_data;
    const s_game_sound_deterministic_permutation *deterministic_permutation;
    unsigned long valid_overrides;
    long override_playback_flags;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char game_sound_impulse_parameters_size[(sizeof(void *) != 4 || sizeof(s_game_sound_impulse_internal_parameters) == 0x68) ? 1 : -1];
#endif

#endif
