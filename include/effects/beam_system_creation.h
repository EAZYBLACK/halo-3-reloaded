#ifndef EFFECTS_BEAM_SYSTEM_CREATION_H
#define EFFECTS_BEAM_SYSTEM_CREATION_H

#include "tag_files/tag_index.h"
extern "C" long beam_system_create(
    unsigned char priority, c_tag_index definition_index, long effect_index, unsigned char event_block_index, long event_counter, long effect_definition_index, unsigned char camera_mode);

#endif // EFFECTS_BEAM_SYSTEM_CREATION_H
