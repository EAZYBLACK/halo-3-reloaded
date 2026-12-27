#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_SORT_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_SORT_H

#include "cache/cache_file_tag_resource_relocation.h"

struct c_rollover_address_ordering
{
    bool operator()(const s_rollover_entry_estimated &a, const s_rollover_entry_estimated &b) const
    {
        return a.page_buffer.m_address < b.page_buffer.m_address;
    }
};

extern "C" void main_game_sort_heap(s_rollover_entry_estimated *first, s_rollover_entry_estimated *last,
    c_rollover_address_ordering predicate);

extern "C" void cache_file_tag_resource_sort_adjust_heap(s_rollover_entry_estimated *first, long hole, long bottom,
    s_rollover_entry_estimated value, c_rollover_address_ordering predicate);

#endif // CACHE_CACHE_FILE_TAG_RESOURCE_SORT_H
