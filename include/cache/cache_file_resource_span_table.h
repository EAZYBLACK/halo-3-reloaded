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
struct s_cache_file_span
{
    unsigned long offset;
    unsigned long size;
};
// A shared page: its total size (the runtime address once the page is resident) and its 16-byte subpage table.
struct s_cache_file_resource_shared_page
{
    long total_memory_size;
    c_typed_tag_block<s_cache_file_span> stream_locations;
};
struct c_cache_file_resource_file_location_table
{
    c_wrapped_array<s_cache_file_resource_shared_page> shared_pages;
    long count;
    s_cache_file_resource_file_location *elements;
    long m_handle_count;
    s_cache_file_resource_sections_location *handles;

    unsigned char find_direct(long index, unsigned long offset, long unused, unsigned char *alternate, unsigned long *result);
    unsigned char find_with_offset(long index, unsigned long offset, long unused, unsigned char *alternate, unsigned long *result);
    bool find_span(long list_index, unsigned long offset, long unused, unsigned long *result);
};
STATIC_ASSERT_ABI32(sizeof(c_cache_file_resource_file_location_table) == 0x18, cache_file_resource_fixed_array_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_file_location_table, elements) == 0xc, cache_file_resource_elements_offset);

#endif
