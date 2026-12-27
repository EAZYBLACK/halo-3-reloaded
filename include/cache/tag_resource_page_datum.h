#ifndef CACHE_TAG_RESOURCE_PAGE_DATUM_H
#define CACHE_TAG_RESOURCE_PAGE_DATUM_H

#include <stddef.h>
#include "memory/basic_buffer.h"

struct s_tag_resource_page_buffer
{
    const char *data;
    unsigned long size;
};

// Page-table datum; byte offsets are shared by paging and external access.
#pragma pack(push, 4)
// bits of s_tag_resource_page_datum::m_flags
enum e_tag_resource_page_datum_bit
{
    _tag_resource_page_allocated_bit = 0,
    _tag_resource_page_failed_to_read_bit,
    _tag_resource_page_failed_checksum_bit,
    _tag_resource_page_should_prefetch_bit,
    _tag_resource_page_dont_need_system_memory
};

// values of s_tag_resource_page_datum::m_state
enum e_tag_resource_page_datum_state
{
    _tag_resource_page_state_unready = 0,
    _tag_resource_page_state_ready_to_read,
    _tag_resource_page_state_read_in_progress,
    _tag_resource_page_state_valid,
    _tag_resource_page_state_pinned,
    k_number_of_tag_resource_page_datum_states
};

struct s_tag_resource_page_datum
{
    unsigned short identifier;
    unsigned char m_flags;
    unsigned char m_state;
    short m_pin_count;
    short m_reservation;
    short m_control_reference_count;
    union {
        struct { c_basic_buffer<void> buffer; };
        __int64 address;
    };
};
#pragma pack(pop)

typedef char tag_resource_page_size[(sizeof(void *) != 4 || ((sizeof(s_tag_resource_page_datum) == 0x14))) ? 1 : -1];
typedef char tag_resource_page_m_state_offset[(offsetof(s_tag_resource_page_datum, m_state) == 3) ? 1 : -1];
typedef char tag_resource_page_external_references_offset[(offsetof(s_tag_resource_page_datum, m_control_reference_count) == 8) ? 1 : -1];
typedef char tag_resource_page_buffer_offset[(offsetof(s_tag_resource_page_datum, buffer) == 0xc) ? 1 : -1];

#endif
