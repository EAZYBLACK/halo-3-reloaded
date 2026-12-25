#ifndef CACHE_RENDER_MODEL_REGION_TYPES_H
#define CACHE_RENDER_MODEL_REGION_TYPES_H

#include "tag_files/tag_types.h"

struct render_model_permutation;

struct s_render_model_region {
    long name;
    long permutation_count;
    TAG_POINTER(render_model_permutation) permutations;
    TAG_POINTER(void) permutations_definition;
};

struct render_model_permutation
{
    long name;
    short mesh_start_index;
    unsigned short mesh_count;
    unsigned long instance_bitmask[2];
};

typedef char render_model_permutation_size[(sizeof(render_model_permutation) == 16) ? 1 : -1];
#endif // CACHE_RENDER_MODEL_REGION_TYPES_H
