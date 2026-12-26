#ifndef MEMORY_LRUV_CACHE_TYPES_H
#define MEMORY_LRUV_CACHE_TYPES_H

#include <stddef.h>
#include "memory/lruv_block_header_types.h"

class c_allocation_base;

struct s_lruv_procs
{
    void *client_data;
    void (*delete_proc)(void *, long, bool);
    bool (*locked_proc)(void *, long);
    unsigned char (*usage_proc)(void *, long);
};

// values of s_lruv_cache::hole_algorithm
enum e_hole_algorithm
{
    _lruv_hole_algorithm_age = 0,
    _lruv_hole_algorithm_fragmentation,
    _lruv_hole_algorithm_blend,
    k_number_of_lruv_hole_algorithms
};

// The paging cache installs and invokes the move callback at +0x30.
struct s_lruv_cache
{
    char name[32];
    s_lruv_procs procs;
    void (*move_block_proc)(void *, long, unsigned long, unsigned long);
    unsigned long hole_algorithm;
    unsigned long maximum_page_count;
    long page_size_bits;
    long fragmentation_threshold;          // (maximum_page_count / block capacity) << 3; -1 without blocks
    long frame_index;
    long first_block_index;
    long last_block_index;
    long failed_page_sizes[8]; // per minimum age, the smallest request that found no hole since the last idle
    s_lruv_block_header blocks;
    c_allocation_base *allocation;
    long critical_section_index;
    unsigned long flags;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char lruv_cache_move_block_proc_offset[(sizeof(void *) != 4 || (offsetof(s_lruv_cache, move_block_proc) == 0x30)) ? 1 : -1];
typedef char lruv_cache_size[(sizeof(void *) != 4 || (sizeof(s_lruv_cache) == 0x84)) ? 1 : -1];
typedef char lruv_cache_page_size_offset[(sizeof(void *) != 4 || (offsetof(s_lruv_cache, page_size_bits) == 0x3c)) ? 1 : -1];
typedef char lruv_cache_block_blocks_offset[(sizeof(void *) != 4 || (offsetof(s_lruv_cache, blocks) == 0x70)) ? 1 : -1];
#endif

#endif // MEMORY_LRUV_CACHE_TYPES_H
