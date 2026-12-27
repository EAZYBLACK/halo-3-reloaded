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
enum e_font_package_status
{
    _font_package_unavailable = 0,
    _font_package_delayed_loading,
    _font_package_loading,
    _font_package_ready,
    k_font_package_status_count
};
struct s_font_package_cache
{
    c_synchronized_long initialized;
    long time;
    s_font_package_cache_entry entries[8];
};

struct font_cache_swap_definition
{
    byte_swap_definition type;
    unsigned long signature;
    long initialized;
};
#endif
