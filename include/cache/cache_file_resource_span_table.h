#ifndef CACHE_CACHE_FILE_RESOURCE_SPAN_TABLE_H
#define CACHE_CACHE_FILE_RESOURCE_SPAN_TABLE_H

#include "cseries/cseries.h"
#include "memory/wrapped_array.h"
#include "tag_files/tag_types.h"
#include "cache/cache_file_tag_resource_element_types.h"

struct s_cache_file_resource_sections_location
{
    short pageable_file_location_index;
    short optional_file_location_index;
    long pageable_location_offset;
    long optional_location_offset;
    short pageable_sublocation_table_index;
    short optional_sublocation_table_index;
};
// The parts of a resource that are loaded when it is streamed: they are read as one run and spread out in memory.
struct s_tag_resource_streaming_sublocation
{
    unsigned long memory_offset;
    unsigned long memory_size;
    __forceinline unsigned long end() const { unsigned long result = memory_size; result += memory_offset; return result; }
};
struct s_cache_file_resource_streaming_sublocation_table
{
    long total_memory_size;
    c_typed_tag_block<s_tag_resource_streaming_sublocation> stream_locations;
};
struct c_cache_file_resource_file_location_table
{
    c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> m_streaming_sublocation_tables;
    c_wrapped_array<const s_cache_file_resource_file_location> m_file_locations;
    c_wrapped_array<const s_cache_file_resource_sections_location> m_resource_sections;

    __forceinline void initialize_for_new_map(c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> streaming_sublocation_tables,
        c_wrapped_array<const s_cache_file_resource_file_location> file_locations,
        c_wrapped_array<const s_cache_file_resource_sections_location> resource_sections)
    {
        m_streaming_sublocation_tables = streaming_sublocation_tables;
        m_file_locations = file_locations;
        m_resource_sections = resource_sections;
    }

    unsigned char get_streaming_location_cached_offset(long resource_sections_index, unsigned long offset, long size, unsigned char *out_use_optional_stream, unsigned long *out_actual_offset);
    unsigned char get_streaming_location_io_offset(long index, unsigned long offset, long unused, unsigned char *alternate, unsigned long *result);
    bool get_streaming_sublocation_offset(long sublocation_table_index, unsigned long offset, long size, unsigned long *out_actual_offset);
};
STATIC_ASSERT_ABI32(sizeof(c_cache_file_resource_file_location_table) == 0x18, cache_file_resource_fixed_array_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_file_location_table, m_file_locations) == 8, cache_file_resource_elements_offset);

#endif
