#ifndef TAG_FILES_TAG_RESOURCE_CACHE_PAGING_H
#define TAG_FILES_TAG_RESOURCE_CACHE_PAGING_H

#include "cache/cache_file_decompressor.h"

// Functions defined in tu/blamlibxbox/tag_resource_cache_paging.cpp.

class c_tag_resource_cache_new;

class c_io_result
{
public:
    __forceinline c_io_result()
        : m_reserved(false), m_page_failed(false), m_read_failed(false), m_hash_failed(false), finished(false)
    {
    }

    __forceinline ~c_io_result() {}

    virtual void set_fail_boat();
    virtual void set_disk_failure();
    virtual void set_checksum_failure();

    __forceinline bool succeeded() const { return !m_read_failed && !m_page_failed && !m_hash_failed; }

private:
    bool m_reserved;
    bool m_page_failed;
    bool m_read_failed;
    bool m_hash_failed;

public:
    bool finished;
};
class c_tag_resource_page_table_io_listener
{
public:
    c_tag_resource_cache_new *m_resource_cache;
};
class c_tag_resource_page_table;
struct s_tag_resource_paging_partition
{
    unsigned __int64 *first;
    unsigned __int64 *second;
    s_tag_resource_paging_partition(unsigned __int64 *a, unsigned __int64 *b) : first(a), second(b) {}
};
// match: 0x2c2d08: noalias preserves caller live registers.
extern "C" __declspec(noalias) s_tag_resource_paging_partition tag_resource_partition_priorities(unsigned __int64 *first, unsigned __int64 *last);
class c_tag_resource_address_cache_control_interface;
class c_tag_resource_cache_file_prefetch_set;
class c_tag_resource_cache_controller;

extern "C" void tag_resource_cache_controller_stagnate_deferred_resources(c_tag_resource_cache_controller *controller,
    c_tag_resource_address_cache_control_interface *address_cache_control);
extern "C" unsigned char tag_resource_page_table_all_pending_pages_processed(c_tag_resource_page_table *page_table);
extern "C" void tag_resource_page_table_try_to_buyback_memory_from_optional_pages(c_tag_resource_page_table *table, unsigned int buyback);
extern "C" void tag_resource_page_table_defragment_pages(c_tag_resource_page_table *table);
extern "C" void tag_resource_page_table_get_necessary_resource_space(c_tag_resource_page_table *table,
    unsigned long *out_required_size,
    unsigned long *out_optional_size);
extern "C" void tag_resource_page_table_mark_prefetch_pages(c_tag_resource_page_table *table, c_tag_resource_cache_file_prefetch_set *prefetch_set);
extern "C" void tag_resource_page_table_flush_optional_pages(c_tag_resource_page_table *table);
extern "C" void tag_resource_page_table_try_to_load_more_pending_pages(c_tag_resource_page_table *table, c_tag_resource_page_table_io_listener *async_io_listener);

class c_tag_resource_page_datum;
struct s_cache_file_resource_checksum;

extern "C" void tag_resource_page_table_lruv_delete_tag_resource_page_thunk(void *context, long handle, bool release);
extern "C" unsigned char tag_resource_page_datum_is_always_locked(const c_tag_resource_page_datum *page);
extern "C" int cache_file_resource_checksum_compute_internal(const char *buffer, unsigned long buffer_size, bool chunk_hash_only, s_cache_file_resource_checksum *checksum);
extern "C" void tag_resource_page_table_flush_page_data(c_tag_resource_page_table *table, unsigned int handle);
extern "C" void tag_resource_page_table_lruv_move_tag_resource_page_thunk(void *context, long handle, unsigned long old_page_index, unsigned long new_page_index);
extern "C" bool tag_resource_page_table_reserve_page_data(c_tag_resource_page_table *table,
    long handle,
    c_tag_resource_page_table_io_listener *listener);

template<typename> class c_basic_buffer;
class c_tag_resource_page_datum;

extern "C" void io_result_update_from_page(c_io_result *out_result, c_tag_resource_page_datum resource_page);
extern "C" void tag_resource_page_table_restore_page(c_tag_resource_page_table *table, long handle, c_basic_buffer<void> buffer, bool verify,
    c_tag_resource_page_table_io_listener *listener);

#endif // TAG_FILES_TAG_RESOURCE_CACHE_PAGING_H
