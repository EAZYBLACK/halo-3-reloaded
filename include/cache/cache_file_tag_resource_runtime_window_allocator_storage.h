#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_WINDOW_ALLOCATOR_STORAGE_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_WINDOW_ALLOCATOR_STORAGE_H

#include "cache/tag_resource_page_allocator.h"

struct c_cache_file_resource_uber_location_table;

// The runtime's page allocator: paging asks it for the location, size, hash, position and request priority of a
// datum index's page in the runtime element set.
class c_cache_file_tag_resource_location_handler : public c_tag_resource_cache_file_location_handler
{
public:
    virtual bool get_location_sub_location(long handle, s_indirect_cache_file_sub_location *location);
    virtual long get_location_memory_size(unsigned int handle);
    virtual bool try_to_get_location_checksum(long handle, s_cache_file_resource_checksum *hash);
    virtual __int64 get_location_indirect_identifier(long handle);
    virtual unsigned long get_location_file_sort_key(long handle);

    c_cache_file_resource_uber_location_table *m_file_location_table;
};

#endif
