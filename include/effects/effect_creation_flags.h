#ifndef EFFECTS_EFFECT_CREATION_FLAGS_H
#define EFFECTS_EFFECT_CREATION_FLAGS_H

// March 8278e468 constructs c_flags<e_effect_creation_flags, unsigned long, 5>.
enum e_effect_creation_flags
{
    _effect_creation_create_attached_bit = 0,
    _effect_creation_create_looping_bit = 1,
    _effect_creation_create_deterministic_bit = 2
};

#endif
