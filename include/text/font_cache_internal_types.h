#ifndef INCLUDE_TEXT_FONT_CACHE_INTERNAL_TYPES_H
#define INCLUDE_TEXT_FONT_CACHE_INTERNAL_TYPES_H

#include "multithreading/synchronized_value.h"
#include "memory/byte_swapping_types.h"
struct s_font_package_cache_entry
{
    int package_index;
    long package_allocation_time;
    long package_loaded_time;
    int package_last_used_time;
    int async_task;
    c_synchronized_long async_task_bytes_read;
    c_synchronized_long async_task_complete;
    int status;
    char package[32768];
};
struct s_font_cache_channel_block { c_synchronized_long active; long reserved; s_font_package_cache_entry channels[8]; };

struct font_cache_swap_definition
{
    element_type_t type;
    unsigned long signature;
    long initialized;
};
#endif
