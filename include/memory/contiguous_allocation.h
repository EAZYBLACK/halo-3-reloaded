#ifndef MEMORY_CONTIGUOUS_ALLOCATION_H
#define MEMORY_CONTIGUOUS_ALLOCATION_H

class c_allocation_base;
template<typename T> class c_wrapped_array;
struct s_allocation_description;
struct s_allocation_description_holder;

bool allocate_list_contiguous(c_allocation_base *allocator, c_wrapped_array<s_allocation_description> allocation_list,
    const char *type, void **out_allocation_base, unsigned long *out_total_size);

bool allocate_list_contiguous(c_allocation_base *allocator, c_wrapped_array<s_allocation_description_holder> allocation_list,
    const char *type, void **out_allocation_base, unsigned long *out_total_size);

#include "memory/no_allocation.h"

#endif // MEMORY_CONTIGUOUS_ALLOCATION_H
