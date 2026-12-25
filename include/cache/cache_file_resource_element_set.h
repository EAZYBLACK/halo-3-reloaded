#ifndef CACHE_CACHE_FILE_RESOURCE_ELEMENT_SET_H
#define CACHE_CACHE_FILE_RESOURCE_ELEMENT_SET_H

#include "memory/data_types.h"
#include "cache/cache_file_resource_span_table.h"

struct c_cache_file_resource_uber_location_table
{
    c_cache_file_resource_file_location_table *m_file_location_table;
    s_data_array **m_shared_location_table;
    s_data_array **m_prefetch_location_table;

    __forceinline bool valid_first(long index) const { return index >= 0 && index < m_file_location_table->count; }
    __forceinline s_cache_file_resource_file_location *get_first_element(long index) const { return m_file_location_table->elements + index; }
    __forceinline bool valid_second(long index) const { return index >= 0 && index < (*m_shared_location_table)->actual_count; }
    __forceinline bool valid_third(long index) const { return index >= 0 && index < (*m_prefetch_location_table)->actual_count; }
    __forceinline long get_maximum_count() const { return m_file_location_table->count + (*m_shared_location_table)->maximum_count + (*m_prefetch_location_table)->maximum_count; }
    __forceinline void initialize(c_cache_file_resource_file_location_table *fixed_array, s_data_array **first_data_array,
        s_data_array **second_data_array)
    {
        m_file_location_table = fixed_array;
        m_shared_location_table = first_data_array;
        m_prefetch_location_table = second_data_array;
    }
};

#endif // CACHE_CACHE_FILE_RESOURCE_ELEMENT_SET_H
