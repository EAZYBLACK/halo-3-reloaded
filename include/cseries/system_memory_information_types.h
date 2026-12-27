#ifndef CSERIES_SYSTEM_MEMORY_INFORMATION_TYPES_H
#define CSERIES_SYSTEM_MEMORY_INFORMATION_TYPES_H

struct s_system_memory_information
{
    long free;
    long total;
    long current_tracked_heap_size;
    long current_tracked_nonheap_size;
};

#endif // CSERIES_SYSTEM_MEMORY_INFORMATION_TYPES_H
