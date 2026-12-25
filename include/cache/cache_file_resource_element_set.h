#ifndef CACHE_CACHE_FILE_RESOURCE_ELEMENT_SET_H
#define CACHE_CACHE_FILE_RESOURCE_ELEMENT_SET_H

#include "memory/data_types.h"
#include "cache/cache_file_resource_span_table.h"

// Locations that are only known once a file has been opened: those of a shared map, or of the map being loaded ahead.
struct c_cache_file_resource_runtime_location_table
{
    s_data_array *m_header_file_locations;
};

// Every location a resource can have, numbered in one run: this map's own, then the shared map's, then the prefetched map's.
struct c_cache_file_resource_uber_location_table
{
    c_cache_file_resource_file_location_table *m_file_location_table;
    c_cache_file_resource_runtime_location_table *m_shared_location_table;
    c_cache_file_resource_runtime_location_table *m_prefetch_location_table;

    __forceinline bool location_index_is_file(long location_index) const { return location_index >= 0 && location_index < m_file_location_table->m_file_locations.count(); }
    __forceinline const s_cache_file_resource_file_location *get_first_element(long index) const { return m_file_location_table->m_file_locations.begin() + index; }
    __forceinline bool location_index_is_shared(long location_index) const { return location_index >= 0 && location_index < m_shared_location_table->m_header_file_locations->actual_count; }
    __forceinline bool location_index_is_prefetch(long location_index) const { return location_index >= 0 && location_index < m_prefetch_location_table->m_header_file_locations->actual_count; }
    __forceinline long get_maximum_location_count() const { return m_file_location_table->m_file_locations.count() + m_shared_location_table->m_header_file_locations->maximum_count + m_prefetch_location_table->m_header_file_locations->maximum_count; }
    __forceinline void initialize_for_new_map(c_cache_file_resource_file_location_table *file_location_table,
        c_cache_file_resource_runtime_location_table *shared_location_table, c_cache_file_resource_runtime_location_table *prefetch_location_table)
    {
        m_file_location_table = file_location_table;
        m_shared_location_table = shared_location_table;
        m_prefetch_location_table = prefetch_location_table;
    }
};

#endif // CACHE_CACHE_FILE_RESOURCE_ELEMENT_SET_H
