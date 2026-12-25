#ifndef CACHE_TAG_RESOURCE_PAGE_ALLOCATOR_H
#define CACHE_TAG_RESOURCE_PAGE_ALLOCATOR_H

#include <stddef.h>
#include "networking/logic/storage/network_http_request_hash.h"

#pragma pack(push, 1)
struct s_cache_file_resource_checksum
{
    long crc_value;
    s_network_http_request_hash complete;
    s_network_http_request_hash head;
    s_network_http_request_hash tail;
};
#pragma pack(pop)

struct s_indirect_cache_file_sub_location
{
    unsigned long offset;
    unsigned long unaligned_read_size;
    unsigned long used_storage_size;
    long decompressor_identifier;
    bool valid_checksum;
    s_network_http_request_hash checksum;
};

// Paging uses one interface for locations, hashes, and synchronous request priorities, in this slot order.
class c_tag_resource_cache_file_location_handler
{
public:
    virtual bool get_location_sub_location(long handle, s_indirect_cache_file_sub_location *location) = 0;
    virtual long get_location_memory_size(unsigned int handle) = 0;
    virtual bool try_to_get_location_checksum(long handle, s_cache_file_resource_checksum *hash) = 0;
    virtual __int64 get_location_indirect_identifier(long handle) = 0;
    virtual unsigned long get_location_file_sort_key(long handle) = 0;
};

typedef char paging_page_location_size[(sizeof(s_indirect_cache_file_sub_location) == 40) ? 1 : -1];
typedef char paging_page_location_hash_offset[(offsetof(s_indirect_cache_file_sub_location, checksum) == 17) ? 1 : -1];
typedef char paging_page_hash_pair_size[(sizeof(s_cache_file_resource_checksum) == 64) ? 1 : -1];

#endif
