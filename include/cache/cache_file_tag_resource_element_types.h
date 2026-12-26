#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_ELEMENT_TYPES_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_ELEMENT_TYPES_H

#include <stddef.h>

#include "networking/logic/storage/network_http_request_hash.h"
#include "tag_files/tag_types.h"

// bits of s_cache_file_resource_file_location::flags
enum e_cache_file_tag_resource_location_bit
{
    _cache_file_location_all_checksums_valid_bit = 0,
    _cache_file_location_shared_required_bit,
    _cache_file_location_shared_required_dvd_only_bit,
    _cache_file_location_required_dvd_only_bit,
    _cache_file_location_referenced_in_header_bit,
    _cache_file_location_full_checksum_valid_only_bit
};

// Shared 88-byte resource element used by the fixed and dynamic page arrays.
struct s_cache_file_resource_file_location
{
    short header_salt_at_runtime;
    unsigned char flags;
    signed char codec_index;
    short shared_file_index;
    short shared_file_global_location_index;
    long file_offset;
    long file_size;
    union
    {
        long memory_size;
        TAG_POINTER(void) runtime_address;
    };
    union
    {
        unsigned char checksum[64];
        struct
        {
            // Same word as s_cache_file_resource_checksum::status: try_to_get_location_checksum copies
            // the whole 64-byte payload into that pair, so payload[0:4] is its status.
            long crc_value;
            s_network_http_request_hash hash;
        };
    };
    unsigned short resource_reference_count;
    short streaming_sublocation_table_index;
};
typedef char cache_resource_element_size[(sizeof(void *) != 4 || ((sizeof(s_cache_file_resource_file_location) == 88))) ? 1 : -1];
typedef char cache_resource_element_runtime_address_offset[(offsetof(s_cache_file_resource_file_location, runtime_address) == 16) ? 1 : -1];
typedef char cache_resource_element_checksum_offset[(sizeof(void *) != 4 || ((offsetof(s_cache_file_resource_file_location, checksum) == 20))) ? 1 : -1];
typedef char cache_resource_element_hash_offset[(sizeof(void *) != 4 || ((offsetof(s_cache_file_resource_file_location, hash) == 24))) ? 1 : -1];
typedef char cache_resource_element_first_handle_offset[
    (sizeof(void *) != 4 || ((offsetof(s_cache_file_resource_file_location, resource_reference_count) == 84))) ? 1 : -1];
typedef char cache_resource_element_shared_page_index_offset[
    (sizeof(void *) != 4 || ((offsetof(s_cache_file_resource_file_location, streaming_sublocation_table_index) == 86))) ? 1 : -1];


#endif
