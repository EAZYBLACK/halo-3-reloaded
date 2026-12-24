#ifndef EFFECTS_BEAM_SYSTEM_CREATION_H
#define EFFECTS_BEAM_SYSTEM_CREATION_H

#include "tag_files/tag_index.h"
extern "C" long beam_system_create(
    unsigned char type, c_tag_index effect_index, long handle, unsigned char pad8, long pad_a, long unused, unsigned char pad_1a);

#endif // EFFECTS_BEAM_SYSTEM_CREATION_H
