#ifndef CACHE_CACHE_FILE_HEADER_H
#define CACHE_CACHE_FILE_HEADER_H

#include <stddef.h>
#include "networking/logic/storage/network_http_request_hash.h"
#include "tag_files/file_last_modification_date.h"

#include "tag_files/tag_types.h"
#include "cache/cache_file_allocation_range_types.h"

// The cache file (.map) header and the tags header it points at (cache\cache_files.cpp).
// Both live in the cache file, so their pointers are 32-bit tag pointers on every host.

enum
{
    k_cache_file_header_signature = 'head',
    k_cache_file_footer_signature = 'foot',
    k_cache_file_version = 11
};

// One tag interop to tear down when the tags unload (March: s_cache_file_tag_interop_type_fixup, handed to
// cache_file_tag_interop_teardown(type_index, interop)).
struct s_cache_file_tag_interop_type_fixup
{
    TAG_POINTER(void) interop;
    long cache_file_interop_type;
};

// The areas a map's tags are divided into, each loaded with its own memory protection.
enum e_cache_file_allocation
{
    _cache_file_allocation_patched_tags = 0, // tags patched after loading
    _cache_file_allocation_language_read_only,
    _cache_file_allocation_language_read_write,
    _cache_file_allocation_read_write,
    _cache_file_allocation_write_combined,
    _cache_file_allocation_read_only,
    k_cache_file_allocation_count
};

struct s_cache_file_tags_header
{
    long group_count;
    TAG_POINTER(s_cache_file_tag_group) groups;
    long instance_count;
    TAG_POINTER(const cache_file_tag_instance) instances;
    long global_tag_count;
    TAG_POINTER(s_cache_file_global_tag_index) global_tags;
    long interop_fixup_count;
    TAG_POINTER(s_cache_file_tag_interop_type_fixup) interop_fixups;
    unsigned long tags_checksum;
    unsigned long signature;
};

struct s_cache_file_digest
{
    s_network_http_request_hash hashes[3];
};

// 0x3000 bytes; the 64-bit timestamp makes it 8-byte aligned.
struct s_cache_file_header
{
    unsigned long header_signature;
    long version;
    long size;
    unsigned long compressed_file_padding;
    TAG_POINTER(s_cache_file_tags_header) tags_header;
    long tags_offset;
    long total_tags_size;
    char path[256];
    char build_number[32];
    short scenario_type;
    short shared_cache_file_type;
    bool uncompressed;
    bool tracked;
    signed char valid_shared_resource_usage;
    char reserved143;
    s_file_last_modification_date slot_modification_date;
    long low_detail_texture_number;
    unsigned long low_detail_texture_offset;
    unsigned long low_detail_texture_byte_count;
    long string_id_count;
    long string_id_data_count;
    unsigned long string_id_index_offset;
    unsigned long string_id_data_offset;
    unsigned char shared_map_usage;
    long creation_date[2];
    s_file_last_modification_date shared_creation_date[3];
    char name[32];
    long language;
    char tag_path[256];
    long minor_version_number;
    long debug_tag_name_count;
    unsigned long debug_tag_name_data_offset;
    long debug_tag_name_data_size;
    unsigned long debug_tag_name_index_offset;
    long realtime_checksum;
    char creator_name[32];
    unsigned long expected_base_address;
    unsigned long xdk_version;
    cache_file_allocation_range ranges[k_cache_file_allocation_count];
    long content_hash_mask;
    unsigned __int64 signature_marker;
    s_cache_file_digest digest;
    unsigned char signature[256];
    union
    {
        long map_file_offsets[15];
        struct
        {
            long section_address_to_offsets[4];
            cache_file_allocation_range sections[4];
            long trailing_fields[4];
        };
    };
    char header_padding[0x2b50];
    unsigned long footer_signature;
};

// The original header's constructor: the names and the six ranges start empty, the rest is left alone.
__forceinline void cache_file_header_construct(s_cache_file_header *header)
{
    header->path[0] = 0;
    header->build_number[0] = 0;
    header->name[0] = 0;
    header->tag_path[0] = 0;
    header->creator_name[0] = 0;
    header->ranges[_cache_file_allocation_patched_tags].start = 0;
    header->ranges[_cache_file_allocation_patched_tags].size = 0;
    header->ranges[_cache_file_allocation_language_read_only].start = 0;
    header->ranges[_cache_file_allocation_language_read_only].size = 0;
    header->ranges[_cache_file_allocation_language_read_write].start = 0;
    header->ranges[_cache_file_allocation_language_read_write].size = 0;
    header->ranges[_cache_file_allocation_read_write].start = 0;
    header->ranges[_cache_file_allocation_read_write].size = 0;
    header->ranges[_cache_file_allocation_write_combined].start = 0;
    header->ranges[_cache_file_allocation_write_combined].size = 0;
    header->ranges[_cache_file_allocation_read_only].start = 0;
    header->ranges[_cache_file_allocation_read_only].size = 0;
}

typedef char cache_file_header_size_interop_type_fixup[(sizeof(s_cache_file_tag_interop_type_fixup) == 0x8) ? 1 : -1];
typedef char cache_file_header_size_tags_header[(sizeof(s_cache_file_tags_header) == 0x28) ? 1 : -1];
typedef char cache_file_header_size_digest[(sizeof(s_cache_file_digest) == 0x3c) ? 1 : -1];
typedef char cache_file_header_size_header[(sizeof(s_cache_file_header) == 0x3000) ? 1 : -1];
typedef char cache_file_header_offset_slot_modification_date[(offsetof(s_cache_file_header, slot_modification_date) == 0x144) ? 1 : -1];
typedef char cache_file_header_offset_shared_map_usage[(offsetof(s_cache_file_header, shared_map_usage) == 0x168) ? 1 : -1];
typedef char cache_file_header_offset_creation_date[(offsetof(s_cache_file_header, creation_date) == 0x16c) ? 1 : -1];
typedef char cache_file_header_offset_realtime_checksum[(offsetof(s_cache_file_header, realtime_checksum) == 0x2c4) ? 1 : -1];
typedef char cache_file_header_offset_map_file_offsets[(offsetof(s_cache_file_header, map_file_offsets) == 0x46c) ? 1 : -1];
typedef char cache_file_header_offset_tags_header[(offsetof(s_cache_file_header, tags_header) == 0x10) ? 1 : -1];
typedef char cache_file_header_offset_total_tags_size[(offsetof(s_cache_file_header, total_tags_size) == 0x18) ? 1 : -1];
typedef char cache_file_header_offset_scenario_type[(offsetof(s_cache_file_header, scenario_type) == 0x13c) ? 1 : -1];
typedef char cache_file_header_offset_tracked[(offsetof(s_cache_file_header, tracked) == 0x141) ? 1 : -1];
typedef char cache_file_header_offset_uncompressed[(offsetof(s_cache_file_header, uncompressed) == 0x140) ? 1 : -1];
typedef char cache_file_header_offset_language[(offsetof(s_cache_file_header, language) == 0x1ac) ? 1 : -1];
typedef char cache_file_header_offset_low_detail_texture_number[
    (offsetof(s_cache_file_header, low_detail_texture_number) == 0x14c) ? 1 : -1];
typedef char cache_file_header_offset_low_detail_texture_offset[
    (offsetof(s_cache_file_header, low_detail_texture_offset) == 0x150) ? 1 : -1];
typedef char cache_file_header_offset_low_detail_texture_byte_count[
    (offsetof(s_cache_file_header, low_detail_texture_byte_count) == 0x154) ? 1 : -1];
typedef char cache_file_header_offset_shared_creation_date[(offsetof(s_cache_file_header, shared_creation_date) == 0x174) ? 1 : -1];
typedef char cache_file_header_offset_name[(offsetof(s_cache_file_header, name) == 0x18c) ? 1 : -1];
typedef char cache_file_header_offset_tag_path[(offsetof(s_cache_file_header, tag_path) == 0x1b0) ? 1 : -1];
typedef char cache_file_header_offset_minor_version_number[(offsetof(s_cache_file_header, minor_version_number) == 0x2b0) ? 1 : -1];
typedef char cache_file_header_offset_creator_name[(offsetof(s_cache_file_header, creator_name) == 0x2c8) ? 1 : -1];
typedef char cache_file_header_offset_ranges[(offsetof(s_cache_file_header, ranges) == 0x2f0) ? 1 : -1];
typedef char cache_file_header_offset_content_hash_mask[(offsetof(s_cache_file_header, content_hash_mask) == 0x320) ? 1 : -1];
typedef char cache_file_header_offset_signature_marker[(offsetof(s_cache_file_header, signature_marker) == 0x328) ? 1 : -1];
typedef char cache_file_header_offset_signature[(offsetof(s_cache_file_header, signature) == 0x36c) ? 1 : -1];
typedef char cache_file_header_offset_trailing_fields[(offsetof(s_cache_file_header, trailing_fields) == 0x49c) ? 1 : -1];
typedef char cache_file_header_offset_footer[(offsetof(s_cache_file_header, footer_signature) == 0x2ffc) ? 1 : -1];

typedef char cache_file_header_offset_valid_shared_resource_usage[(offsetof(s_cache_file_header, valid_shared_resource_usage) == 0x142) ? 1 : -1];

typedef char cache_file_header_offset_string_id_count[(offsetof(s_cache_file_header, string_id_count) == 0x158) ? 1 : -1];
typedef char cache_file_header_offset_string_id_data_count[(offsetof(s_cache_file_header, string_id_data_count) == 0x15c) ? 1 : -1];
typedef char cache_file_header_offset_string_id_indices[(offsetof(s_cache_file_header, string_id_index_offset) == 0x160) ? 1 : -1];
typedef char cache_file_header_offset_string_id_buffer[(offsetof(s_cache_file_header, string_id_data_offset) == 0x164) ? 1 : -1];
typedef char cache_file_header_offset_debug_tag_name_count[(offsetof(s_cache_file_header, debug_tag_name_count) == 0x2b4) ? 1 : -1];
typedef char cache_file_header_offset_tag_name_buffer[(offsetof(s_cache_file_header, debug_tag_name_data_offset) == 0x2b8) ? 1 : -1];
typedef char cache_file_header_offset_tag_name_size[(offsetof(s_cache_file_header, debug_tag_name_data_size) == 0x2bc) ? 1 : -1];
typedef char cache_file_header_offset_tag_name_indices[(offsetof(s_cache_file_header, debug_tag_name_index_offset) == 0x2c0) ? 1 : -1];
typedef char cache_file_header_offset_section_addresses[(offsetof(s_cache_file_header, section_address_to_offsets) == 0x46c) ? 1 : -1];
typedef char cache_file_header_offset_sections[(offsetof(s_cache_file_header, sections) == 0x47c) ? 1 : -1];

#endif // CACHE_CACHE_FILE_HEADER_H
