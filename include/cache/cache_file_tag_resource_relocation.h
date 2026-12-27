#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_RELOCATION_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_RELOCATION_H

#include "cseries/cseries.h"
#include "memory/basic_buffer.h"

struct s_rollover_file_location
{
    unsigned long file;
    unsigned long file_offset;
    unsigned long file_size;
    unsigned long memory_size;
};
class c_cache_file_tag_resource_runtime_buffer : public c_basic_buffer<void>
{
public:
    // match: these constructors initialize the range directly; omit base zeroing.
    __forceinline c_cache_file_tag_resource_runtime_buffer() :
        c_basic_buffer<void>(c_basic_buffer<void>::_uninitialized)
    {
        m_address = NULL;
        m_size = 0;
    }
    __forceinline c_cache_file_tag_resource_runtime_buffer(
        c_basic_buffer<void> buffer, unsigned long offset, unsigned long size) :
        c_basic_buffer<void>(buffer, offset, size) {}
    __forceinline c_cache_file_tag_resource_runtime_buffer(const c_basic_buffer<void> &buffer, void *position) :
        c_basic_buffer<void>(position, buffer.m_size - ((char *)position - (char *)buffer.m_address)) {}
    __forceinline c_cache_file_tag_resource_runtime_buffer &operator=(const c_basic_buffer<void> &buffer)
    {
        c_basic_buffer<void>::operator=(buffer);
        return *this;
    }
};
struct s_rollover_entry_estimated
{
    s_rollover_file_location rollover_location;
    c_basic_buffer<void> page_buffer;
};
struct c_cache_file_resource_rollover_table
{
    __forceinline c_cache_file_resource_rollover_table() : count(0) {}
    __forceinline s_rollover_entry_estimated *begin() { return m_estimated_rollover_entries; }
    __forceinline s_rollover_entry_estimated *end() { return m_estimated_rollover_entries + count; }
    __forceinline void reset_cursor() { m_next_moved_entry_index = 0; }
    __forceinline void prepare_for_next_map();
    __forceinline void prepare_for_restore();
    __forceinline void clear();

    s_rollover_entry_estimated m_estimated_rollover_entries[16384];
    long count;
    c_cache_file_tag_resource_runtime_buffer m_entry_bounds;
    unsigned long m_next_moved_entry_index;
};

#if defined(_M_PPC) || defined(_M_PPCBE) || defined(_XBOX)
STATIC_ASSERT(sizeof(s_rollover_file_location) == 0x10, resource_relocation_key_size);
STATIC_ASSERT_ABI32(sizeof(s_rollover_entry_estimated) == 0x18, resource_relocation_size);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_resource_rollover_table) == 0x60010, resource_relocation_list_size);
#endif

#endif // CACHE_CACHE_FILE_TAG_RESOURCE_RELOCATION_H
