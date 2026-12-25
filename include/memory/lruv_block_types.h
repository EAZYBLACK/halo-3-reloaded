#ifndef MEMORY_LRUV_BLOCK_TYPES_H
#define MEMORY_LRUV_BLOCK_TYPES_H

#include "memory/data_types.h"

struct s_lruv_cache_block
{
    unsigned short identifier;
    unsigned short flags;
    long page_count;
    long first_page_index;
    long next_block_index;
    long previous_block_index;
    long last_used_frame_index;
};

#endif // MEMORY_LRUV_BLOCK_TYPES_H
