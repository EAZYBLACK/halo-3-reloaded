#ifndef RASTERIZER_LENS_FLARE_GLOBALS_TYPES_H
#define RASTERIZER_LENS_FLARE_GLOBALS_TYPES_H

#include "rasterizer/lens_flare_entry_types.h"

struct lens_flare_globals
{
    long total_count;
    lens_flare_entry entries[256];
    short hash_entry_count[256];
    short original_hash_entry[256];
    int frame;
};

#endif // RASTERIZER_LENS_FLARE_GLOBALS_TYPES_H
