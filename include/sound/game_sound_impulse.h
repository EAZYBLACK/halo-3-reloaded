#ifndef SOUND_GAME_SOUND_IMPULSE_H
#define SOUND_GAME_SOUND_IMPULSE_H

#include "sound/game_sound_deterministic_permutation.h"
#include "math/real_math_types.h"

struct s_sound_location;
struct s_game_sound_impulse_internal_parameters;

class c_game_sound_impulse_parameters {
public:
    long playback_label;
    long definition_index;
    float scale;
    const s_game_sound_deterministic_permutation *m_deterministic_permutation;
    __forceinline c_game_sound_impulse_parameters(long index, float value) {
        playback_label = -1;
        definition_index = index;
        scale = value;
        m_deterministic_permutation = 0;
    }
    __forceinline c_game_sound_impulse_parameters &set_deterministic_permutation(const s_game_sound_deterministic_permutation *deterministic_permutation) {
        m_deterministic_permutation = deterministic_permutation;
        return *this;
    }
    __forceinline c_game_sound_impulse_parameters &set_playback_label(long label) {
        playback_label = label;
        return *this;
    }
    long submit_attached_sound(long object_index, short node_index, const real_point3d *position, const real_vector3d *forward);
    long submit_attached_sound_from_marker(long object_index, long marker_label);
    __forceinline long submit_unattached_sound(const s_sound_location *location, s_game_sound_impulse_internal_parameters *storage);
    long submit_unattached_object_sound(long object_index, long marker_label);
    long submit_unspatialized_sound(void);
};

typedef char game_sound_impulse_size[(sizeof(void *) != 4 || ((sizeof(c_game_sound_impulse_parameters) == 0x10))) ? 1 : -1];

#endif
