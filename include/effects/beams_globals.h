#ifndef EFFECTS_BEAMS_GLOBALS_H
#define EFFECTS_BEAMS_GLOBALS_H

#include "effects/effect_runtime_storage.h"

// Storage and address annotations belong to m_beams.cpp.
extern "C" {
extern bool g_beam_location_last_allocation_succeeded[];
extern __declspec(thread) s_data_array *g_beam_location_data;
extern char g_beam_system_last_allocation_succeeded[];
extern bool g_beam_last_allocation_succeeded[];
}

#endif // EFFECTS_BEAMS_GLOBALS_H
