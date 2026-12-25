#ifndef HS_HS_THREAD_ITERATOR_TYPES_H
#define HS_HS_THREAD_ITERATOR_TYPES_H

#include "memory/data_types.h"

struct s_hs_thread_iterator {
    long raw_thread_index;
    bool iterate_deterministic;
    bool iterate_non_deterministic;
    bool non_deterministic;
};

#endif // HS_HS_THREAD_ITERATOR_TYPES_H
