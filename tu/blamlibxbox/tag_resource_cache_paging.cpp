// blamlibxbox/tag_resource_cache_paging.obj: from the records 0x852b0 0x86370 0x13fad8 0x1414e0 0x141690 0x1418c0 0x141c80 0x2aab20 0x2aacf8 0x2aae18 0x2aaf90 0x2ab0c8 0x2ab1c0 0x2ab1e0 0x2ab250 0x2ab280 0x2ab290 0x2ab380 0x2ab6f8 0x2ab8e0 0x2ab988 0x2aba70 0x2abbf8 0x2abd18 0x2abe48 0x2abf40 0x2ac040 0x2ac118 0x2ac2f8 0x2ac478 0x2ac568 0x2ac628 0x2ac770 0x2ac808 0x2ac868 0x2ac8e0 0x2ac9d0 0x2acaa8 0x2acab0 0x2acb90 0x2acb98 0x2acc70 0x2acc78 0x2acd30 0x2acdf8 0x2aceb0 0x2ad008 0x2ad068 0x2ad0e0 0x2ad230 0x2ad420 0x2ad5f8 0x2ad798 0x2af250 0x2af530 0x2af548 0x2af5f0 0x2af618 0x2af668 0x2af678 0x2af688 0x2af6c8 0x2af730 0x2af740 0x2af7d8 0x2af918 0x2afa38 0x2afa48 0x2afab8 0x2ffb18 0x314928 0x314990 0x314a50 0x314ae8 0x314bb0 0x314c98 0x314db0 0x314ee8 0x315170 0x315408 0x315b70 0x3163b8 0x316440 0x316758 0x3168c0 0x3169f8 0x316a00 0x316dc0 0x317108 0x317388 0x317420
// @flags /TP /O2 /Oc
// @address 0x5b5db0 GetCurrentFiber
// @address 0x5b5dc0 ConvertThreadToFiber
// @address 0x5b5ea0 CreateFiber
// @address 0x5b5f80 DeleteFiber
// @address 0x5b5fe0 SwitchToFiber
#include <xtl.h>
#include "cache/tag_resource_cache_address_cache.h"
#include "memory/data_types.h"
#include "cache/asynchronous_io_marker_types.h"
#include "memory/contiguous_allocation.h"
#include "cache/tag_resource_cache_internal_handle.h"
#include "cache/tag_resource_page_reservation_types.h"
#include "cseries/crt_xdk.h"
#include "cseries/algorithm_internal.h"
#include <string.h>
#include <ppcintrinsics.h>
#include "multithreading/synchronized_value.h"
#include "cache/security_functions.h"
#include "memory/lruv_cache.h"
#include "tag_files/tag_resource_cache_external_access.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "cache/cache_file_eslib_codec.h"
#include "tag_files/tag_groups.h"
#include "memory/data.h"
#include "main/loading.h"
#include "main/loading_progress.h"
#include "networking/session/network_session_parameters.h"
#include "memory/data_types.h"
#include "memory/data_types.h"
#include "game/cached_resource_state_types.h"
#include "memory/lruv_block_types.h"
#include "memory/lruv_block_header_types.h"
// @address 0x14fb48 tag_resource_cache_controller_stagnate_deferred_resources
// @address 0x151cf0 ?request_data@?$c_tag_resource_page_table_io_wrapper@$1?request_page_async@c_tag_resource_page_table@@AAA_NJPBUs_indirect_cache_file_read_request@@@Z@@UAA_NJPBUs_indirect_cache_file_read_request@@@Z
// @address 0x914 ??_7?$c_tag_resource_page_table_io_wrapper@$1?request_page_async@c_tag_resource_page_table@@AAA_NJPBUs_indirect_cache_file_read_request@@@Z@@6B@
// @address 0x2c11c8 ?request_page_async@c_tag_resource_page_table@@AAA_NJPBUs_indirect_cache_file_read_request@@@Z
// @address 0x2c2d08 tag_resource_partition_priorities
// @address 0x2c28f0 tag_resource_page_datum_get_file_size
// @address 0x2c2ee0 ??$_Median@PA_K@std@@YAXPA_K00@Z
// @address 0x2c3080 ??$_Adjust_heap@PA_KH_K@std@@YAXPA_KHH_K@Z
// @address 0x2c4b28 ?dispose_resource_address@c_tag_resource_address_cache@@QAAXJPAX@Z
// @address 0x3159c0 cache_file_resource_checksum_compute_internal
// @address 0x1aefc8 ?security_calculate_hash@@YA_NPBDK_NPAUs_network_http_request_hash@@@Z
// @address 0x1113e0 ?lruv_idle@@YAXPAUs_lruv_cache@@@Z
// @address 0xbac50 ?datum_new@@YAJPAUs_data_array@@@Z
// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z
// @address 0x2c1358 tag_resource_page_table_get_necessary_resource_space
// @address 0x2c1600 tag_resource_page_table_prefetch_paging_progress
// @address 0x2c1a00 tag_resource_page_table_mark_valid_page_internal
// @address 0x2c1be0 tag_resource_page_table_mark_prefetch_pages
// @address 0x2c26e0 tag_resource_lruv_cache_shrink
#include "cache/tag_resource_cache_paging_constants.h"
#include "main/main_crash_support.h"

// @address 0x2a92c k_deflate_code_length_order
#if !defined(_XBOX) || defined(__clang__)
const unsigned char k_deflate_code_length_order[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
#endif

#include "cache/tag_resource_page_allocator.h"

#include "cache/tag_resource_page_datum.h"
#include "cache/cache_file_globals.h"
#include "cache/cache_file_byte_swap.h"

#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_lruv_cache_calls.h"
#include "cache/tag_resource_cache_new.h"
#include "cache/tag_resource_cache_thread_lock_externs.h"
#include "memory/allocation_description.h"
#include "memory/wrapped_arrays.h"
#include <new>
#include "cseries/pointer_utilities.h"
#include "cache/tag_resource_cache_published_interface.h"
typedef char paging_cache_controller_offset[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_cache_controller) == 108))) ? 1 : -1];
typedef char paging_cache_inverse_offset[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_cache_inverse_page_table) == 276))) ? 1 : -1];






struct s_tag_resource_paging_async_header
{
    long identifier;
    long page_handle;
    c_synchronized_long bytes_read;
};
struct s_tag_resource_async_io_marker : c_asynchronous_io_marker
{
    long get_io_status() const { long result = ((const c_interlocked_long *)&io_status)->peek(); __lwsync(); return result; }
    bool request_completed() const { return get_io_status() == _asynchronous_io_in_progress && (unsigned long)internal[0] != 259; }
};
struct s_tag_resource_cache_file_async_read_datum : s_tag_resource_paging_async_header, s_tag_resource_async_io_marker
{
};
typedef char paging_async_request_size[(sizeof(void *) != 4 || ((sizeof(s_tag_resource_cache_file_async_read_datum) == 40))) ? 1 : -1];

#include "memory/lruv_cache_types.h"

// Unpacks sections whose bytes were only xored with a fixed value.
class c_xor_cache_file_decompressor : public c_cache_file_decompressor
{
public:
    __forceinline c_xor_cache_file_decompressor(signed char xor_value) : m_output_buffer(), m_buffer_left(), m_xor_value(xor_value) {}

    virtual bool begin(c_basic_buffer<void> output_buffer);
    virtual bool decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer);
    virtual bool finish(c_basic_buffer<void> *out_decompressed_buffer);

    c_basic_buffer<void> m_output_buffer;
    c_basic_buffer<void> m_buffer_left;
    signed char m_xor_value;
};
typedef char xor_decompressor_size[(sizeof(void *) != 4 || ((sizeof(c_xor_cache_file_decompressor) == 24))) ? 1 : -1];
typedef char xor_decompressor_value_offset[(sizeof(void *) != 4 || ((offsetof(c_xor_cache_file_decompressor, m_xor_value) == 20))) ? 1 : -1];

#ifdef HALO3_64BIT
typedef c_single_instance_cache_file_decompressor_service<c_xor_cache_file_decompressor, 0x30, 2> c_xor_cache_file_decompressor_service_base;
#else
typedef c_single_instance_cache_file_decompressor_service<c_xor_cache_file_decompressor, 0x18, 2> c_xor_cache_file_decompressor_service_base;
#endif

class c_xor_cache_file_decompressor_service : public c_xor_cache_file_decompressor_service_base
{
public:
    __forceinline c_xor_cache_file_decompressor_service(signed char xor_value) : m_xor_value(xor_value) {}
    virtual void initialize_decompressor(t_decompressor_storage *in_out_decompressor_storage);

    signed char m_xor_value;
};
typedef char xor_decompressor_service_value_offset[(sizeof(void *) != 4 || offsetof(c_xor_cache_file_decompressor_service, m_xor_value) == 0x28) ? 1 : -1];

struct s_tag_resource_sync_reader
{
    virtual c_basic_buffer<void> get_buffer() const = 0;
    virtual bool next_page(long *out_handle, c_basic_buffer<void> *out_buffer, bool *out_verify) = 0;
};

// RFC 1951 code-length repeat codes and fixed Huffman table extents.
enum e_deflate_code_length_repeat
{
    _deflate_repeat_previous_length = 16,
    _deflate_repeat_zero_short = 17,
    _deflate_repeat_zero_long = 18
};
enum e_deflate_fixed_table_extents
{
    _deflate_fixed_8bit_literal_count = 144,
    _deflate_fixed_9bit_literal_count = 112,
    _deflate_fixed_7bit_literal_count = 24,
    _deflate_fixed_trailer_literal_count = 8
};

struct s_tag_resource_paging_async_read
{
    long identifier;
    long page_handle;
    long bytes_read;
    __forceinline long peek_bytes_read() const { long result = bytes_read; __lwsync(); return result; }
};


namespace {
template <typename T, long Count> class resource_io_array
{
public:
    T elements[Count];
    long element_count;
    __forceinline T *new_element()
    {
        long index = element_count;
        element_count++;
        return &elements[index];
    }
    __forceinline long count() const { return element_count; }
    __forceinline T &operator[](long index) { return elements[index]; }
};
}

static __forceinline void push_heap(unsigned __int64 *first, int hole, int top, unsigned __int64 value)
{
    for (int index = (hole - 1) / 2; top < hole && first[index] < value; index = (hole - 1) / 2) {
        first[hole] = first[index];
        hole = index;
    }
    first[hole] = value;
}

void c_tag_resource_page_table_control_interface::pin_page(long handle) { m_page_table->pin_page(handle); }

extern "C" void tag_resource_cache_controller_stagnate_deferred_resources(
    c_tag_resource_cache_controller *controller, c_tag_resource_address_cache_control_interface *address_cache_control)
{
    if (controller->m_optional_caching_enabled)
    {
        controller->m_prediction_can_occur = 1;
        controller->m_usage_frame_index = (controller->m_usage_frame_index + 1) & 0x7fffffff;
        controller->m_demanded_deferred_resources.clear();
        address_cache_control->m_address_cache->m_demanded_external_resources.clear();
        controller->m_any_deferred_demands_pending = 1;
        controller->m_update_since_demand_frame_counter = 0;
        lruv_idle(controller->m_resource_page_table->m_page_table->m_resource_page_lruv_cache.m_lruv_cache);
    }
}



// @address 0x2c0b78 io_result_update_from_page
extern "C" void io_result_update_from_page(c_io_result *out_result, c_tag_resource_page_datum resource_page)
{
  s_tag_resource_page_datum *p = resource_page.m_resource_datum;
  bool b1 = (p->m_flags & FLAG(_tag_resource_page_failed_checksum_bit)) != 0 || (p->m_flags & FLAG(_tag_resource_page_failed_to_read_bit)) != 0;
  if (b1) {
   bool b2 = p->m_reservation >= _tag_resource_page_necessary;
   if (b2) {
    out_result->set_fail_boat();
    if ((p->m_flags & FLAG(_tag_resource_page_failed_to_read_bit)) != 0) {
      out_result->set_disk_failure();
    }
    if ((p->m_flags & FLAG(_tag_resource_page_failed_checksum_bit)) != 0) {
      out_result->set_checksum_failure();
    }
   }
  }
}

bool c_tag_resource_page_table::request_page_async(long page_handle, const s_indirect_cache_file_read_request *request)
{
    bool result = false;
    long index = datum_new(m_pending_resource_requests);
    if (index != -1)
    {
        s_tag_resource_cache_file_async_read_datum *entry = datum_get<s_tag_resource_cache_file_async_read_datum>(m_pending_resource_requests, index);
        entry->page_handle = page_handle;
        c_asynchronous_io_marker &marker = *entry;
        result = m_cache_file_reader->request_data_async(request, &entry->bytes_read, &marker);
        if (!result)
            ::datum_delete(m_pending_resource_requests, index);
    }
    return result;
}


namespace {
static __forceinline void swap_request_priority(unsigned __int64 &left, unsigned __int64 &right)
{
    unsigned __int64 temporary = left;
    left = right;
    right = temporary;
}
static __forceinline void median_of_three(unsigned __int64 *first, unsigned __int64 *middle, unsigned __int64 *last)
{
    if (*middle < *first)
        swap_request_priority(*middle, *first);
    if (*last < *middle)
        swap_request_priority(*last, *middle);
    if (*middle < *first)
        swap_request_priority(*middle, *first);
}
}

namespace {
static __forceinline bool page_should_actually_prefetch(const s_tag_resource_page_datum *page)
{
    return page->m_reservation == _tag_resource_page_unused && (page->m_flags & FLAG(_tag_resource_page_should_prefetch_bit)) != 0;
}
}

// @address 0x2c1730 tag_resource_page_table_all_pending_pages_processed
extern "C" unsigned char tag_resource_page_table_all_pending_pages_processed(c_tag_resource_page_table *page_table)
{
    c_tag_resource_page_table *table = page_table;
    unsigned char cache_loaded;
    cache_loaded = 0;
    if (table->finished_pending_iteration)
    {
        if (table->m_current_prefetch_bytes >= table->m_total_prefetch_bytes)
            cache_loaded = 1;
        else
        {
            unsigned char has_unreferenced;
            has_unreferenced = 0;
            c_data_iterator<s_tag_resource_cache_file_async_read_datum> iterator;
            iterator.begin(table->m_pending_resource_requests);
            while (iterator.next())
            {
                s_tag_resource_cache_file_async_read_datum *request = iterator.get_datum();
                s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(table->m_resource_page_data, request->page_handle);
                unsigned char page_unreferenced = page_should_actually_prefetch(page);
                if (page_unreferenced != 0)
                    has_unreferenced = 1;
            }
            cache_loaded = has_unreferenced == 0;
        }
    }
    return cache_loaded;
}

// @address 0x2c1828 tag_resource_page_table_advance_to_next_unread_allocated_pending_page
extern "C" void tag_resource_page_table_advance_to_next_unread_allocated_pending_page(c_tag_resource_page_table *cursor)
{
    if (!cursor->finished_pending_iteration)
    {
        do
        {
            if (cursor->m_pending_state.next())
            {
                s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(cursor->m_resource_page_data, cursor->m_pending_state.get_index());
                if (cursor->m_prefetching_can_run || !page_should_actually_prefetch(page))
                {
                    if (page->m_state < _tag_resource_page_state_read_in_progress)
                    {
                        if (page->m_reservation == _tag_resource_page_pending || page_should_actually_prefetch(page))
                            break;
                    }
                }
            }
            else
                cursor->finished_pending_iteration = true;
        } while (!cursor->finished_pending_iteration);
    }
}

// @address 0x2c1928 tag_resource_page_table_prefetching_is_idle
extern "C" int tag_resource_page_table_prefetching_is_idle(c_tag_resource_page_table *table)
{
    int is_idle = 0;
    if (!table->m_prefetching_can_run)
    {
        int still_idle = 1;
        c_data_iterator<s_tag_resource_cache_file_async_read_datum> iterator;
        iterator.begin(table->m_pending_resource_requests);
        while (iterator.next())
        {
            s_tag_resource_cache_file_async_read_datum *request = iterator.get_datum();
            s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(table->m_resource_page_data, request->page_handle);
            unsigned char page_unreferenced = page_should_actually_prefetch(page);
            if (page_unreferenced != 0)
                still_idle = 0;
        }
        is_idle = still_idle;
    }
    return is_idle;
}

namespace {
static __forceinline bool page_is_potentially_active(const s_tag_resource_page_datum *page)
{
    return page->m_reservation == _tag_resource_page_optional || page->m_reservation == _tag_resource_page_necessary;
}
static __forceinline bool page_is_necessary(const s_tag_resource_page_datum *page)
{
    return page->m_reservation >= _tag_resource_page_necessary;
}
static __forceinline bool page_is_always_locked(const s_tag_resource_page_datum *page)
{
    return (page_is_necessary(page) || page->m_reservation == _tag_resource_page_pending || page_should_actually_prefetch(page)) && page->m_reservation != _tag_resource_page_optional;
}
}


static __forceinline void tag_resource_cache_paging_block_until_async_requests_done(
    c_tag_resource_page_table *table, c_tag_resource_page_table_io_listener *page_io_listener)
{
    while (table->m_pending_resource_requests->count > 0)
        table->update_async_requests(page_io_listener);
}

// @address 0x2c20f0 ?cancel_async_and_block_until_async_done@c_tag_resource_page_table@@QAAXPAVc_tag_resource_page_table_io_listener@@@Z
void c_tag_resource_page_table::cancel_async_and_block_until_async_done(c_tag_resource_page_table_io_listener *page_io_listener)
{
    tag_resource_cache_paging_block_until_async_requests_done(this, page_io_listener);
}

// @address 0x2c1d60 tag_resource_page_table_flush_all_unnecessary_pages
extern "C" void tag_resource_page_table_flush_all_unnecessary_pages(c_tag_resource_page_table *table)
{
    c_data_iterator<s_tag_resource_page_datum> iterator;
    iterator.begin(table->m_resource_page_data);
    while (iterator.next())
    {
        unsigned int handle = iterator.get_index();
        s_tag_resource_page_datum *page = &((s_tag_resource_page_datum *)table->m_resource_page_data->data)[(unsigned short)handle];
        if (!page_is_potentially_active(page) && page->m_reservation != _tag_resource_page_pending && !page_should_actually_prefetch(page))
            tag_resource_page_table_flush_page_data(table, handle);
    }
}

__forceinline unsigned long c_tag_resource_page_datum::get_file_size() const
{
    s_indirect_cache_file_sub_location location;
    unsigned long size = 0;
    if (m_resource_location_handler->get_location_sub_location(m_internal_resource_handle, &location))
        size = location.unaligned_read_size;
    return size;
}

// @address 0x2c1f10 tag_resource_page_table_try_to_buyback_memory_from_optional_pages
extern "C" void tag_resource_page_table_try_to_buyback_memory_from_optional_pages(c_tag_resource_page_table *table, unsigned int buyback)
{
    unsigned int total_size = 0;
    c_data_iterator<s_tag_resource_page_datum> iterator;
    iterator.begin(table->m_resource_page_data);
    if (buyback != 0)
    {
        do
        {
            if (!iterator.next())
                break;
            unsigned int handle = iterator.get_index();
            c_tag_resource_cache_file_location_handler *allocator = table->m_resource_location_handler;
            s_tag_resource_page_datum *page = &((s_tag_resource_page_datum *)table->m_resource_page_data->data)[(unsigned short)handle];
            if (!page_is_always_locked(page) && (page->m_flags & FLAG(_tag_resource_page_allocated_bit)) != 0)
            {
                tag_resource_page_table_flush_page_data(table, handle);
                long size = allocator->get_location_memory_size(handle);
                unsigned long alignment_bits = table->m_resource_page_lruv_cache.m_allocation_alignment;
                total_size += ((1 << alignment_bits) + size - 1) & (-1 << alignment_bits);
            }
        } while (total_size < buyback);
    }
}

// @address 0x2c2058 tag_resource_page_table_defragment_pages
extern "C" void tag_resource_page_table_defragment_pages(c_tag_resource_page_table *table)
{
    tag_resource_page_table_flush_all_unnecessary_pages(table);
    s_lruv_cache *cache = table->m_resource_page_lruv_cache.m_lruv_cache;
    unsigned long page_index = 0;
    for (long handle = cache->first_block_index; handle != -1;
         handle = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, handle)->next_block_index)
    {
        s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, handle);
        if ((unsigned long)block->first_page_index > page_index)
        {
            if (cache->move_block_proc)
                cache->move_block_proc(cache->procs.client_data, handle, block->first_page_index, page_index);
            block->first_page_index = page_index;
        }
        page_index += block->page_count;
    }
}


// @address 0x2c21c8 tag_resource_page_table_flush_page_data_no_notification
extern "C" void tag_resource_page_table_flush_page_data_no_notification(c_tag_resource_page_table *table, long handle)
{
    long index = handle & 0xffff;
    s_tag_resource_page_datum *page = &((s_tag_resource_page_datum *)table->m_resource_page_data->data)[index];
    if (((s_tag_resource_page_datum *)table->m_resource_page_data->data)[index].m_flags & FLAG(_tag_resource_page_should_prefetch_bit))
    {
        page->m_flags &= ~FLAG(_tag_resource_page_should_prefetch_bit);
    }
    if (page->m_flags & FLAG(_tag_resource_page_allocated_bit))
    {
        lruv_block_delete(table->m_resource_page_lruv_cache.m_lruv_cache, handle, false);
        page->m_flags &= ~FLAG(_tag_resource_page_allocated_bit);
    }
    long old_state = ((s_tag_resource_page_datum *)table->m_resource_page_data->data)[index].m_state;
    ((s_tag_resource_page_datum *)table->m_resource_page_data->data)[index].m_state = _tag_resource_page_state_unready;
    if (old_state > _tag_resource_page_state_unready)
    {
        if (old_state >= _tag_resource_page_state_pinned)
            table->m_pinned_pages_flags.set(index, false);
        if (old_state >= _tag_resource_page_state_valid)
            table->m_ready_pages_flags.set(index, false);
    }
}


// @address 0x2c2390 tag_resource_page_table_lruv_delete_tag_resource_page_thunk
extern "C" void tag_resource_page_table_lruv_delete_tag_resource_page_thunk(void *context, long handle, bool release)
{
    c_tag_resource_page_table::lruv_delete_tag_resource_page_thunk(context, handle, release);
}

void c_tag_resource_page_table_control_interface::unpin_page(long handle) { m_page_table->unpin_page(handle); }

namespace {
static __forceinline unsigned long resource_align_up(unsigned long value, long alignment_bits)
{
    return (value + (1 << alignment_bits) - 1) & (-1 << alignment_bits);
}
static __forceinline unsigned long resource_lruv_get_used_size(s_lruv_cache *cache)
{
    long used_pages = 0;
    if (cache->first_block_index != -1)
    {
        s_data_array *data = (s_data_array *)cache->blocks.block_data;
        s_lruv_cache_block *block = datum_get<s_lruv_cache_block>(data, cache->last_block_index);
        used_pages = block->first_page_index + block->page_count;
    }
    return used_pages << cache->page_size_bits;
}
static __forceinline void resource_lruv_resize_non_destructive(s_lruv_cache *cache, long page_count)
{
    cache->maximum_page_count = page_count;
    long pages_per_block_ratio = -1;
    // match: 0x2c26e0 (+0x2aceb0, +0x2aacf8 inlined): the long-typed null check emits cmpwi; comparing the pointer emits cmplwi
    if (cache->maximum_page_count != 0 && (intptr_t)cache->blocks.block_data != 0)
        pages_per_block_ratio = (cache->maximum_page_count / ((s_data_array *)cache->blocks.block_data)->maximum_count) << 3;
    cache->fragmentation_threshold = pages_per_block_ratio;
}
}

// @address 0x2c2798 ?resize@c_tag_resource_lruv_cache@c_tag_resource_page_table@@QAA_NKKJ_NPA_N@Z
bool c_tag_resource_page_table::c_tag_resource_lruv_cache::resize(
    unsigned long required_storage_size, unsigned long optional_storage_size, long minimum_free_size, bool resource_prediction_enabled, bool *out_can_completely_load_optional_resources)
{
    bool result = false;
    unsigned long size = required_storage_size + optional_storage_size;
    unsigned long aligned_size = resource_align_up(size, m_allocation_alignment);
    if (aligned_size >= resource_lruv_get_used_size(m_lruv_cache) &&
        m_storage_allocator->try_to_resize_contiguous_range(&m_lruv_data, required_storage_size, aligned_size, minimum_free_size) &&
        (resource_prediction_enabled || m_lruv_data.m_size >= aligned_size))
    {
        resource_lruv_resize_non_destructive(m_lruv_cache, m_lruv_data.m_size >> m_allocation_alignment);
        result = true;
    }
    if (out_can_completely_load_optional_resources)
        *out_can_completely_load_optional_resources = result && m_lruv_data.m_size >= required_storage_size + optional_storage_size;
    return result;
}

extern "C" unsigned long tag_resource_page_datum_get_file_size(const c_tag_resource_page_datum *page)
{
    return page->get_file_size();
}

// @address 0x2c2950 tag_resource_page_datum_is_always_locked
extern "C" unsigned char tag_resource_page_datum_is_always_locked(const c_tag_resource_page_datum *page)
{
    return page_is_always_locked(page->m_resource_datum);
}

namespace {
static __forceinline bool cache_file_resource_checksum_validate_fast(
    const c_basic_buffer<void> &buffer, unsigned long buffer_size, const s_cache_file_resource_checksum &input_checksum)
{
    s_cache_file_resource_checksum actual;
    bool result = false;
    if ((unsigned char)cache_file_resource_checksum_compute_internal(static_cast<const char *>(buffer.m_address), buffer_size, true, &actual))
    {
        if (memcmp(&input_checksum.head, &actual.head, sizeof(input_checksum.head)) == 0)
        {
            if (memcmp(&input_checksum.tail, &actual.tail, sizeof(input_checksum.tail)) == 0)
                result = true;
        }
    }
    return result;
}
}
// @address 0x2c29c8 tag_resource_page_datum_validate_buffer
extern "C" bool tag_resource_page_datum_validate_buffer(c_tag_resource_page_datum *query)
{
    s_cache_file_resource_checksum expected;
    bool has_hash = query->m_resource_location_handler->try_to_get_location_checksum(query->m_internal_resource_handle, &expected);
    c_basic_buffer<void> buffer = query->m_resource_datum->buffer;
    unsigned long size = query->m_resource_location_handler->get_location_memory_size(query->m_internal_resource_handle);
    bool result = false;
    if (has_hash)
        result = cache_file_resource_checksum_validate_fast(buffer, size, expected);
    if (!result && !has_hash)
    {
        if (query->m_resource_datum->m_reservation == _tag_resource_page_unused)
        {
            bool locked = query->m_resource_datum->m_control_reference_count > 0;
            if (!locked)
                result = true;
        }
    }
    return result;
}

namespace {
static __forceinline void tag_resource_cache_paging_make_heap(unsigned __int64 *first, unsigned __int64 *last)
{
    if (1 < last - first)
    {
        int bottom = last - first;
        for (int hole = bottom / 2; 0 < hole; )
        {
            --hole;
            std::_Adjust_heap(first, hole, bottom, *(first + hole));
        }
    }
}
static __forceinline void tag_resource_cache_paging_sort_heap(unsigned __int64 *first, unsigned __int64 *last)
{
    for (; 1 < last - first; --last)
    {
        if (1 < last - first)
        {
            unsigned __int64 value = *(last - 1);
            *(last - 1) = *first;
            std::_Adjust_heap(first, (ptrdiff_t)0, (last - 1) - first, value);
        }
    }
}
static __forceinline void tag_resource_cache_paging_insertion_sort(unsigned __int64 *first, unsigned __int64 *last)
{
    if (first != last)
    {
        for (unsigned __int64 *next = first; ++next != last; )
        {
            unsigned __int64 *hole = next;
            unsigned __int64 value = *next;
            if (value < *first)
            {
                ++hole;
                int count = next - first;
                if (0 < count)
                {
                    unsigned int size = count * sizeof(*first);
                    memmove_s(hole - count, size, first, size);
                }
                *first = value;
            }
            else
            {
                for (unsigned __int64 *previous = hole; value < *--previous; hole = previous)
                    *hole = *previous;
                *hole = value;
            }
        }
    }
}
}
// @address 0x2c2b18 ??$_Sort@PA_KH@std@@YAXPA_K0H@Z
namespace std {
template <> void _Sort<unsigned __int64 *, int>(unsigned __int64 *first, unsigned __int64 *last, int ideal)
{
    int count;
    for (; 32 < (count = last - first) && 0 < ideal; )
    {
        s_tag_resource_paging_partition middle = tag_resource_partition_priorities(first, last);
        ideal /= 2;
        ideal += ideal / 2;
        if (middle.first - first < last - middle.second)
        {
            _Sort(first, middle.first, ideal);
            first = middle.second;
        }
        else
        {
            _Sort(middle.second, last, ideal);
            last = middle.first;
        }
    }
    if (32 < count)
    {
        tag_resource_cache_paging_make_heap(first, last);
        tag_resource_cache_paging_sort_heap(first, last);
    }
    else if (1 < count)
        tag_resource_cache_paging_insertion_sort(first, last);
}
#ifdef HALO3_64BIT
template <> void _Sort<unsigned __int64 *, __int64>(unsigned __int64 *first, unsigned __int64 *last, __int64 ideal)
{
    _Sort<unsigned __int64 *, int>(first, last, (int)ideal);
}
#endif
}


namespace std {
template <> inline void _Median<unsigned __int64 *>(unsigned __int64 *first, unsigned __int64 *middle, unsigned __int64 *last)
{
    if (last - first > 40)
    {
        unsigned int step = (last - first + 1) / 8;
        median_of_three(first, first + step, first + 2 * step);
        median_of_three(middle - step, middle, middle + step);
        median_of_three(last - 2 * step, last - step, last);
        median_of_three(first + step, middle, last - step);
    }
    else
        median_of_three(first, middle, last);
}
}

static __forceinline void tag_resource_cache_paging_partition_swap(unsigned __int64 *a, unsigned __int64 *b)
{
    unsigned __int64 tmp = *a;
    *a = *b;
    *b = tmp;
}
extern "C" s_tag_resource_paging_partition tag_resource_partition_priorities(unsigned __int64 *first, unsigned __int64 *last)
{
    unsigned __int64 *mid = first + (last - first) / 2;
    std::_Median(first, mid, last - 1);
    unsigned __int64 *pfirst = mid;
    unsigned __int64 *plast = pfirst + 1;
    while (first < pfirst && !(*(pfirst - 1) < *pfirst) && !(*pfirst < *(pfirst - 1)))
        --pfirst;
    while (plast < last && !(*plast < *pfirst) && !(*pfirst < *plast))
        ++plast;
    unsigned __int64 *gfirst = plast;
    unsigned __int64 *glast = pfirst;
    for (;;)
    {
        for (; gfirst < last; ++gfirst)
        {
            if (*pfirst < *gfirst)
                continue;
            else if (*gfirst < *pfirst)
                break;
            else
            {
                unsigned __int64 *p = plast++;
                tag_resource_cache_paging_partition_swap(p, gfirst);
            }
        }
        for (; first < glast; --glast)
        {
            if (*(glast - 1) < *pfirst)
                continue;
            else if (*pfirst < *(glast - 1))
                break;
            else
                tag_resource_cache_paging_partition_swap(--pfirst, glast - 1);
        }
        if (glast == first && gfirst == last)
            return s_tag_resource_paging_partition(pfirst, plast);
        if (glast == first)
        {
            if (plast != gfirst)
                tag_resource_cache_paging_partition_swap(pfirst, plast);
            ++plast;
            unsigned __int64 *p = pfirst++;
            unsigned __int64 *g = gfirst++;
            tag_resource_cache_paging_partition_swap(p, g);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                tag_resource_cache_paging_partition_swap(glast, pfirst);
            tag_resource_cache_paging_partition_swap(pfirst, --plast);
        }
        else
            tag_resource_cache_paging_partition_swap(gfirst++, --glast);
    }
}

namespace std {
template<typename Iterator, typename Difference, typename Value>
void _Adjust_heap(Iterator first, Difference hole, Difference bottom, Value value)
{
    int top = hole;
    int index = 2 * hole + 2;
    for (; index < bottom; index = 2 * index + 2) {
        if (first[index] < first[index - 1])
            --index;
        first[hole] = first[index];
        hole = index;
    }
    if (index == bottom) {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    push_heap(first, hole, top, value);
}

}


static __forceinline bool tag_resource_cache_paging_handle_is_optional(long handle)
{
    return c_tag_resource_cache_internal_handle(handle).m_is_optional;
}

static __forceinline long tag_resource_cache_paging_handle_get_external_handle(long handle)
{
    return c_tag_resource_cache_internal_handle(handle).m_external_resource_handle;
}


void c_tag_resource_address_cache::dispose_resource_address(long resource_handle, void *resource_address)
{
    long external_handle = tag_resource_cache_paging_handle_get_external_handle(resource_handle);
    long index = (unsigned short)external_handle;
    if (tag_resource_cache_paging_handle_is_optional(resource_handle))
        { s_cached_resource_state *s = m_cached_access_datums.begin() + index; s->optional_address = 0; }
    else
        { s_cached_resource_state *s = m_cached_access_datums.begin() + index; s->required_address = 0; }
    long bit = resource_handle & 0xffff;
    m_required_resource_addresses.m_bit_storage[bit >> 5] &= ~(1 << (bit & 31));
}

// @address 0x2c4e08 ?begin@c_xor_cache_file_decompressor@@UAA_NV?$c_basic_buffer@X@@@Z
bool c_xor_cache_file_decompressor::begin(c_basic_buffer<void> output_buffer)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x2c4e08: the buffer arrives in one register and is stored twice as a doubleword
    *(unsigned __int64 *)&m_output_buffer = *(unsigned __int64 *)&output_buffer;
    *(unsigned __int64 *)&m_buffer_left = *(unsigned __int64 *)&output_buffer;
#else
    m_output_buffer = output_buffer;
    m_buffer_left = output_buffer;
#endif
    return true;
}

// @address 0x2c4e20 ?decompress_buffer@c_xor_cache_file_decompressor@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
bool c_xor_cache_file_decompressor::decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer)
{
    unsigned int size = input_buffer.m_size;
    c_basic_buffer<void> region = m_buffer_left;
    char *destination = (char *)region.m_address;
    memcpy(destination, input_buffer.m_address, size);
    int xor_value = m_xor_value;
    unsigned int count = size;
    unsigned char *cursor = (unsigned char *)destination;
    if (count != 0) {
        do {
            --count;
            *cursor ^= xor_value;
            ++cursor;
        } while (count != 0);
    }
    m_buffer_left.m_address = (char *)m_buffer_left.m_address + size;
    m_buffer_left.m_size -= size;
    if (out_decompressed_buffer) {
        c_basic_buffer<void> decompressed_buffer(destination, size);
        *out_decompressed_buffer = decompressed_buffer;
    }
    return true;
}

// @address 0x2c4ec8 ?finish@c_xor_cache_file_decompressor@@UAA_NPAV?$c_basic_buffer@X@@@Z
bool c_xor_cache_file_decompressor::finish(c_basic_buffer<void> *out_decompressed_buffer)
{
    if (m_buffer_left.m_size == 0) {
        out_decompressed_buffer->m_address = 0;
        out_decompressed_buffer->m_size = 0;
    }
    return m_buffer_left.m_size == 0;
}

// @address 0x41cb4 ??_7c_xor_cache_file_decompressor@@6B@
// @address 0x41cc0 ??_7c_xor_cache_file_decompressor_service@@6B@
// @address 0x2c4ef0 ?initialize_decompressor@c_xor_cache_file_decompressor_service@@UAAXPAV?$c_typed_opaque_data@Vc_xor_cache_file_decompressor@@$0DA@$01@@@Z
void c_xor_cache_file_decompressor_service::initialize_decompressor(t_decompressor_storage *in_out_decompressor_storage)
{
    // match: 0x2c4ef0: reading the value before the placement-new null test keeps the lbz ahead of the clrrwi
    in_out_decompressor_storage->construct(m_xor_value);
}

// @address 0x7b3a98 ?g_xor_cache_file_runtime_decompressor_service@@3Vc_xor_cache_file_decompressor_service@@A
c_xor_cache_file_decompressor_service g_xor_cache_file_runtime_decompressor_service = c_xor_cache_file_decompressor_service(0x55);

// @address 0x2c4f40 get_xor_cache_file_runtime_decompressor_service
extern "C" c_cache_file_decompressor_service *get_xor_cache_file_runtime_decompressor_service(void)
{
    return &g_xor_cache_file_runtime_decompressor_service;
}

// The xor service's instantiation:
// @address 0x2c4f50 ?decompressor_available@?$c_single_instance_cache_file_decompressor_service@Vc_xor_cache_file_decompressor@@$0DA@$01@@UAA_NXZ
// @address 0x2c4f60 ?create_decompressor@?$c_single_instance_cache_file_decompressor_service@Vc_xor_cache_file_decompressor@@$0DA@$01@@UAAPAVc_cache_file_decompressor@@XZ
// @address 0x2c4fa0 ?begin_decompression@?$c_single_instance_cache_file_decompressor_service@Vc_xor_cache_file_decompressor@@$0DA@$01@@UAAPAVc_cache_file_decompressor@@V?$c_basic_buffer@X@@@Z
// @address 0x2c5008 ?dispose_decompressor@?$c_single_instance_cache_file_decompressor_service@Vc_xor_cache_file_decompressor@@$0DA@$01@@UAAXPAVc_cache_file_decompressor@@@Z
#ifdef HALO3_64BIT
template class c_single_instance_cache_file_decompressor_service<c_xor_cache_file_decompressor, 0x30, 2>;
#else
template class c_single_instance_cache_file_decompressor_service<c_xor_cache_file_decompressor, 0x18, 2>;
#endif

// @address 0x7b3ac8 ?g_eslib_cache_file_runtime_decompressor_service@@3Vc_eslib_cache_file_decompressor_service@@A
c_eslib_cache_file_decompressor_service g_eslib_cache_file_runtime_decompressor_service;

// @address 0x2c5310 get_eslib_cache_file_runtime_decompressor_service
extern "C" c_cache_file_decompressor_service *get_eslib_cache_file_runtime_decompressor_service(void)
{
    return &g_eslib_cache_file_runtime_decompressor_service;
}

// @address 0x151d58 ?initialize_decompressor@c_eslib_cache_file_decompressor_service@@UAAXPAV?$c_typed_opaque_data@Vc_eslib_cache_file_decompressor@@$0JJAA@$02@@@Z
void c_eslib_cache_file_decompressor_service::initialize_decompressor(t_decompressor_storage *in_out_decompressor_storage)
{
    in_out_decompressor_storage->construct();
}

extern "C" {
int cache_file_resource_checksum_compute_internal(const char *buffer, unsigned long buffer_size, bool chunk_hash_only, s_cache_file_resource_checksum *checksum)
{
    checksum->crc_value = -1;
    int head_ok = 1;
    memset(&checksum->complete, 0, sizeof(checksum->complete));
    unsigned long chunk = buffer_size > 0x400 ? 0x400 : buffer_size;
    const char *tail = buffer - chunk + buffer_size;
    if (!security_calculate_hash(buffer, chunk, true, &checksum->head))
        head_ok = 0;
    if (!security_calculate_hash(tail, chunk, true, &checksum->tail))
        return 0;
    return head_ok;
}
}

namespace std { template void _Adjust_heap<unsigned __int64 *, int, unsigned __int64>(unsigned __int64 *, int, int, unsigned __int64); }

extern "C" {
// @address 0x41934 ??_7c_data_array_allocation_description@@6B@
// @address 0x41bfc k_wrapped_flags_allocation_description_vtable
// @address 0x41bfc ??_7c_wrapped_flags_allocation_description@@6B@
}
static __forceinline void tag_resource_cache_paging_lruv_set_function_pointers(s_lruv_cache *cache, void (*delete_proc)(void *, long, bool),
    bool (*locked_proc)(void *, long), void (*move_proc)(void *, long, unsigned long, unsigned long))
{
    cache->procs.delete_proc = delete_proc;
    cache->procs.locked_proc = locked_proc;
    cache->move_block_proc = move_proc;
}


__forceinline void c_tag_resource_page_table::c_tag_resource_lruv_cache::initialize_for_new_map(long maximum_block_count,
    unsigned long allocation_alignment, c_tag_resource_page_range_allocator *storage_allocator, void *lruv_context,
    void (*delete_proc)(void *, long, bool), bool (*locked_proc)(void *, long),
    void (*move_proc)(void *, long, unsigned long, unsigned long), c_allocation_base *allocator)
{
    m_storage_allocator = storage_allocator;
    m_allocation_alignment = allocation_alignment;
    m_lruv_cache = lruv_new("tag resource cache", 0, allocation_alignment, maximum_block_count, lruv_context, delete_proc, locked_proc, 0, allocator, -1);
    tag_resource_cache_paging_lruv_set_function_pointers(m_lruv_cache, delete_proc, locked_proc, move_proc);
}

// @address 0x2c0408 ?initialize_for_new_map@c_tag_resource_page_table@@QAAXKPAVc_tag_resource_cache_file_reader@@PAVc_tag_resource_cache_file_datum_handler@@PAVc_tag_resource_cache_file_location_handler@@PAVc_tag_resource_cache_published_location_interface@@PAVc_allocation_base@@PAVc_tag_resource_page_range_allocator@@@Z
void c_tag_resource_page_table::initialize_for_new_map(unsigned long maximum_tracked_page_count, c_tag_resource_cache_file_reader *cache_file_reader,
    c_tag_resource_cache_file_datum_handler *resource_datum_handler, c_tag_resource_cache_file_location_handler *resource_location_handler,
    c_tag_resource_cache_published_location_interface *published_resource_interface, c_allocation_base *tracking_data_allocator,
    c_tag_resource_page_range_allocator *storage_allocator)
{
    m_tracking_data_allocator = tracking_data_allocator;
    m_resource_page_lruv_cache.initialize_for_new_map(maximum_tracked_page_count, 12, storage_allocator, this, tag_resource_page_table_lruv_delete_tag_resource_page_thunk,
        c_tag_resource_page_table::lruv_is_tag_resource_page_locked_thunk, tag_resource_page_table_lruv_move_tag_resource_page_thunk, tracking_data_allocator);
    m_cache_file_reader = cache_file_reader;
    m_resource_location_handler = resource_location_handler;
    m_published_resource_interface = published_resource_interface;
    s_allocation_description_holder descriptions[] = {
        { c_data_array_allocation_description(m_resource_page_data, "tag resource cache page state", maximum_tracked_page_count, sizeof(s_tag_resource_page_datum), 2) },
        { c_data_array_allocation_description(m_pending_resource_requests, "tag resource async requests", 1, sizeof(s_tag_resource_cache_file_async_read_datum), 2) },
        { c_wrapped_flags_allocation_description(m_ready_pages_flags, maximum_tracked_page_count) },
        { c_wrapped_flags_allocation_description(m_pinned_pages_flags, maximum_tracked_page_count) }
    };
    c_wrapped_array_no_init<s_allocation_description_holder> list_storage;
    c_wrapped_array<s_allocation_description_holder> *list =
        new (&list_storage) c_wrapped_array<s_allocation_description_holder>(descriptions);
    allocate_list_contiguous(tracking_data_allocator, *list, "tag resource cache page table", &m_tracking_allocation_base, 0);
    m_ready_pages_flags.clear();
    m_pinned_pages_flags.clear();
    data_make_valid(m_resource_page_data);
    data_make_valid(m_pending_resource_requests);
    finished_pending_iteration = true;
    m_page_table_control_interface.m_page_table = this;
}

// 0x2aba70
static __forceinline unsigned long tag_resource_cache_paging_align_to_page_size(c_tag_resource_page_table *table, unsigned long size)
{
    return ((1 << table->m_resource_page_lruv_cache.m_allocation_alignment) + size - 1) & (-1 << table->m_resource_page_lruv_cache.m_allocation_alignment);
}
extern "C" void tag_resource_page_table_get_necessary_resource_space(
    c_tag_resource_page_table *table, unsigned long *out_required_size, unsigned long *out_optional_size)
{
    unsigned long necessary_size = 0;
    unsigned long reading_size = 0;
    c_data_iterator<s_tag_resource_page_datum> iterator;
    iterator.begin(table->m_resource_page_data);
    while (iterator.next())
    {
        c_tag_resource_page_datum page = table->get_resource_page_from_handle(iterator.get_index());
        if (page.should_actually_prefetch())
            reading_size += tag_resource_cache_paging_align_to_page_size(table, page.m_resource_location_handler->get_location_memory_size(page.m_internal_resource_handle));
        else if (tag_resource_page_datum_is_always_locked(&page))
            necessary_size += tag_resource_cache_paging_align_to_page_size(table, page.m_resource_location_handler->get_location_memory_size(page.m_internal_resource_handle));
        else if (page_is_potentially_active(page.m_resource_datum) && page.get_reservation() == _tag_resource_page_optional)
            reading_size += tag_resource_cache_paging_align_to_page_size(table, page.m_resource_location_handler->get_location_memory_size(page.m_internal_resource_handle));
    }
    *out_required_size = necessary_size;
    *out_optional_size = reading_size;
}

// 0x2abd18
extern "C" float tag_resource_page_table_prefetch_paging_progress(c_tag_resource_page_table *table)
{
    float progress = 1.0f;
    if (!table->finished_pending_iteration && table->m_total_prefetch_bytes != 0)
    {
        unsigned long loaded_bytes = table->m_current_prefetch_bytes;
        c_data_iterator<s_tag_resource_paging_async_read> iterator;
        iterator.begin(table->m_pending_resource_requests);
        while (iterator.next())
        {
            s_tag_resource_paging_async_read *request = iterator.get_datum();
            if (page_should_actually_prefetch(datum_get<s_tag_resource_page_datum>(table->m_resource_page_data, request->page_handle)))
                loaded_bytes += request->peek_bytes_read();
        }
        progress = (float)loaded_bytes / (float)table->m_total_prefetch_bytes;
    }
    return MIN(MAX(progress, 0.0f), 1.0f);
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" void __cdecl port_write_error(const char *text);

static void trace_resource_page(const char *event, c_tag_resource_page_datum *page, unsigned failed = 0xffffffffu)
{
    if (!port_resource_trace_enabled())
    {
        static unsigned reports;
        if (failed == 0xffffffffu || __atomic_load_n(&reports, __ATOMIC_RELAXED) >= 16 ||
            __atomic_fetch_add(&reports, 1u, __ATOMIC_RELAXED) >= 16) return;
    }
    char text[192];
    csnzprintf(text, sizeof(text), "tags:resources:cache:%s page=%08x bytes=%u resource=%08x\n",
        event, (unsigned)page->m_internal_resource_handle, (unsigned)page->m_resource_location_handler->get_location_memory_size(page->m_internal_resource_handle), failed);
    port_write_error(text);
}

// Same retry state as a failed hash. The next request must read fresh bytes.
static void reject_resource_page(c_tag_resource_page_table *table, c_tag_resource_page_datum *page)
{
    table->set_page_state(page->m_internal_resource_handle, 1);
    page->set_flag(_tag_resource_page_failed_checksum_bit, true);
}
#endif

extern "C" void tag_resource_page_table_mark_valid_page_internal(
    c_tag_resource_page_table *table, long handle, bool verify, c_tag_resource_page_table_io_listener *listener)
{
    c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
    if (verify && !tag_resource_page_datum_validate_buffer(&page))
    {
#if !defined(_XBOX) || defined(__clang__)
        trace_resource_page("read:hash_failed", &page);
#endif
        table->set_page_state(handle, 1);
        page.set_flag(_tag_resource_page_failed_checksum_bit, true);
    }
    else
    {
#if !defined(_XBOX) || defined(__clang__)
        unsigned failed;
        if (!cache_file_resource_page_to_host(&g_cache_file_globals.header, g_cache_file_globals.tag_cache_base_address, &page, &failed))
        {
            trace_resource_page("animation:reject:to_host", &page, failed);
            reject_resource_page(table, &page);
            return;
        }
        trace_resource_page(verify ? "read:ready" : "restore:ready", &page);
#else
        cache_file_resource_page_to_host(&g_cache_file_globals.header, g_cache_file_globals.tag_cache_base_address, &page);
#endif
        table->set_page_state(handle, 3);
        c_tag_resource_cache_new *owner = listener->m_resource_cache;
        long index = handle & 0xffff;
        long resource_count = ((s_page_resource_reference_range *)owner->m_cache_inverse_page_table.page_resource_references->data)[index].used_resource_handle_count;
        for (long resource_index = 0; resource_index < resource_count; resource_index++)
        {
            c_tag_resource_inverse_page_table *map = &owner->m_cache_inverse_page_table;
            long resource_handle =
                map->m_resource_handle_storage.begin()[((s_page_resource_reference_range *)map->page_resource_references->data)[index].first_resource_handle_index +
                    resource_index];
            c_wrapped_flags *ready = (c_wrapped_flags *)&owner->m_cache_controller.m_pages_ready_resources.m_bit_storage;
            ready->set(resource_handle & 0xffff, true);
        }
    }
}

extern "C" void tag_resource_page_table_mark_prefetch_pages(c_tag_resource_page_table *table, c_tag_resource_cache_file_prefetch_set *prefetch_set)
{
    table->m_total_prefetch_bytes = 0;
    table->m_current_prefetch_bytes = 0;
    c_data_iterator<s_tag_resource_page_datum> iterator;
    iterator.begin(table->m_resource_page_data);
    while (iterator.next())
    {
        c_tag_resource_page_datum page = table->get_resource_page_from_handle(iterator.get_index());
        if (prefetch_set->should_prefetch_location(page.m_internal_resource_handle))
        {
            page.set_flag(_tag_resource_page_should_prefetch_bit, true);
            if (page.should_actually_prefetch())
            {
                table->m_total_prefetch_bytes += page.get_file_size();
                if (page.is_usable())
                    table->m_current_prefetch_bytes += tag_resource_page_datum_get_file_size(&page);
            }
        }
        else
            page.set_flag(_tag_resource_page_should_prefetch_bit, false);
    }
}

// 0x2acab0
class c_tag_resource_cache_new;

// @address 0x2c1e50 tag_resource_page_table_flush_optional_pages
extern "C" void tag_resource_page_table_flush_optional_pages(c_tag_resource_page_table *table)
{
    c_data_iterator<s_tag_resource_page_datum> iterator;
    iterator.begin(table->m_resource_page_data);
    while (iterator.next())
    {
        long handle = iterator.get_index();
        c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
        if (page.get_reservation() == _tag_resource_page_optional)
        {
            if (page.get_state() >= 3)
                table->m_published_resource_interface->release_address(handle);
            tag_resource_page_table_flush_page_data_no_notification(table, handle);
        }
    }
}

// @address 0x2c2150 tag_resource_page_table_flush_page_data
extern "C" void tag_resource_page_table_flush_page_data(c_tag_resource_page_table *table, unsigned int handle)
{
    c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
    if (page.get_state() >= 3)
        table->m_published_resource_interface->release_address(handle);
    tag_resource_page_table_flush_page_data_no_notification(table, handle);
}

// @address 0x2c22b8 ?lruv_delete_tag_resource_page_thunk@c_tag_resource_page_table@@CAXPAXJ_N@Z
void c_tag_resource_page_table::lruv_delete_tag_resource_page_thunk(void *context, long block_index, bool deleting_during_block_alloc)
{
    c_tag_resource_page_table *table = (c_tag_resource_page_table *)context;
    c_tag_resource_page_datum page = table->get_resource_page_from_handle(block_index);
    if (deleting_during_block_alloc)
        table->m_published_resource_interface->release_address(block_index);
    page.set_flag(_tag_resource_page_allocated_bit, false);
    table->set_page_state(block_index, 0);
    page.m_resource_datum->buffer.m_address = 0;
    page.m_resource_datum->buffer.m_size = 0;
}
__forceinline bool c_tag_resource_page_datum::address_is_locked() const
{
    return address_is_pinned() && m_published_resource_interface->address_is_locked_externally(m_internal_resource_handle);
}
// @address 0x2c2398 ?lruv_is_tag_resource_page_locked@c_tag_resource_page_table@@AAA_NJ@Z
bool c_tag_resource_page_table::lruv_is_tag_resource_page_locked(long page_lruv_block_index)
{
    bool locked = false;
    c_tag_resource_page_datum page = get_resource_page_from_handle(page_lruv_block_index);
    if (page.address_is_locked())
        locked = true;
    else if (tag_resource_page_datum_is_always_locked(&page))
        locked = true;
    else if (page.get_state() == _tag_resource_page_state_read_in_progress)
        locked = true;
    return locked;
}

// @address 0x2c2478 ?lruv_is_tag_resource_page_locked_thunk@c_tag_resource_page_table@@CA_NPAXJ@Z
bool c_tag_resource_page_table::lruv_is_tag_resource_page_locked_thunk(void *context, long block_index)
{
    return ((c_tag_resource_page_table *)context)->lruv_is_tag_resource_page_locked(block_index);
}


// @address 0x2c2558 tag_resource_page_table_lruv_move_tag_resource_page_thunk
extern "C" void tag_resource_page_table_lruv_move_tag_resource_page_thunk(void *context, long handle, unsigned long old_page_index, unsigned long new_page_index)
{
    ((c_tag_resource_page_table *)context)->lruv_move_tag_resource_page(handle, old_page_index, new_page_index);
}

// 0x2acc78
static __forceinline void tag_resource_cache_paging_lruv_set_block_locked(s_lruv_cache *cache, long block_index, bool locked)
{
    s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, block_index);
    if (locked)
        block->flags |= FLAG(_lruv_cache_block_always_locked_bit);
    else
        block->flags &= ~FLAG(_lruv_cache_block_always_locked_bit);
}
__forceinline void c_tag_resource_page_table::set_page_reservation(long handle, e_tag_resource_page_reservation reservation)
{
    c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
    long old_reservation = page.get_reservation();
    page.set_reservation(reservation);
    if (page.test_flag(_tag_resource_page_allocated_bit))
    {
        if (old_reservation < k_tag_resource_page_always_locked_priority && reservation >= k_tag_resource_page_always_locked_priority)
            tag_resource_cache_paging_lruv_set_block_locked(m_resource_page_lruv_cache.m_lruv_cache, handle, true);
        else if (reservation < k_tag_resource_page_always_locked_priority && old_reservation >= k_tag_resource_page_always_locked_priority)
            tag_resource_cache_paging_lruv_set_block_locked(m_resource_page_lruv_cache.m_lruv_cache, handle, false);
    }
}
// @address 0x2c2560 ?set_page_reservation@c_tag_resource_page_table_control_interface@@QAAXJW4e_tag_resource_page_reservation@@@Z
void c_tag_resource_page_table_control_interface::set_page_reservation(long handle, e_tag_resource_page_reservation reservation)
{
    m_page_table->set_page_reservation(handle, reservation);
}

// 0x2acdf8
extern "C" void tag_resource_lruv_cache_shrink(c_tag_resource_page_table::c_tag_resource_lruv_cache *cache, unsigned long new_size)
{
    cache->m_storage_allocator->shrink_for_buyback(&cache->m_lruv_data, resource_align_up(new_size, cache->m_allocation_alignment));
    resource_lruv_resize_non_destructive(cache->m_lruv_cache, cache->m_lruv_data.m_size >> cache->m_allocation_alignment);
}

__forceinline void BStateSwitcher::switch_to_primary(int status)
{
    *(volatile int *)&mStatus = status;
    void *primary_fiber = *(void *volatile *)&mpPrimaryFiber;
    if (primary_fiber != 0)
        SwitchToFiber(primary_fiber);
}

// @address 0x32d1c0 ?init@BStateSwitcher@@QAAHP6AXPAX@Z0HHHH@Z
int BStateSwitcher::init(void (__stdcall *init_function)(void *), void *init_function_data, int, int, int, int)
{
    LPFIBER_START_ROUTINE fiber_proc = BInflate::inflate_main_func;
    LPFIBER_START_ROUTINE *param_pointer = &init_function;
    deinit();
    if (mpPrimaryFiber == 0)
    {
        mpPrimaryFiber = GetCurrentFiber();
        if ((uintptr_t)mpPrimaryFiber < 0x10000)
            mpPrimaryFiber = ConvertThreadToFiber(0);
        if (mpPrimaryFiber == 0)
            return 0;
    }
    mpFiber = CreateFiber(0x8000, fiber_proc, init_function_data);
    return mpFiber != 0;
}

// @address 0x32d258 ?deinit@BStateSwitcher@@QAAXXZ
void BStateSwitcher::deinit()
{
    if (mpFiber)
    {
        DeleteFiber(mpFiber);
        mpFiber = 0;
    }
    if (mpPrimaryFiber)
        mpPrimaryFiber = 0;
}

__forceinline int BInflate::decompress(const void *input, unsigned long *input_size, void *output, unsigned long *output_size,
    unsigned char end_of_input_flag, void *output_start)
{
    mPInBufBytes = input_size;
    mpInBuf = (const unsigned char *)input;
    mInBufLeft = *input_size;
    mFlags = (mFlags & (unsigned char)~(_inflate_eof | _inflate_buffered)) | end_of_input_flag;
    mPOutBufBytes = output_size;
    if (!output_start)
        output_start = output;
    mpOutBufStart = (unsigned char *)output_start;
    mpOutBuf = (unsigned char *)output;
    mOutBufLeft = *output_size;
    if (mSSD.mpFiber)
        SwitchToFiber(mSSD.mpFiber);
    return mSSD.mStatus;
}

// @address 0x2c5018 ?begin@c_eslib_cache_file_decompressor@@UAA_NV?$c_basic_buffer@X@@@Z
bool c_eslib_cache_file_decompressor::begin(c_basic_buffer<void> output_buffer)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x2c5018: the buffer arrives in one register and is stored twice as a doubleword
    *(unsigned __int64 *)&m_output_buffer = *(unsigned __int64 *)&output_buffer;
    *(unsigned __int64 *)&m_buffer_left = *(unsigned __int64 *)&output_buffer;
#else
    m_output_buffer = output_buffer;
    m_buffer_left = output_buffer;
#endif
    BInflate *inflate = &m_inflate;
    inflate->mSSD.deinit();
    inflate->mDictOfs = 0;
    inflate->mNumEOFPadBytes = 0;
    inflate->mFlags |= _inflate_use_fast_mem_cpy;
#if !defined(_XBOX) || defined(__clang__)
    // begin_decompression keeps the decompressor even if this fails.
    // A zero result would make finish wait for a fiber that cannot run.
    compression_result = _inflate_status_more_input_or_room;
    inflate->mSSD.mStatus = 0;
    if (!inflate->mSSD.init(BInflate::inflate_main_func, inflate, 0, 0x8000, 0x20000, 0))
    {
        compression_result = -1;
        return false;
    }
#else
    inflate->mSSD.init(BInflate::inflate_main_func, inflate, 0, 0x8000, 0x20000, 0);
#endif
    return true;
}

// @address 0x2c50b0 ?decompress_buffer@c_eslib_cache_file_decompressor@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
bool c_eslib_cache_file_decompressor::decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer)
{
    char *decompressed_start = (char *)m_buffer_left.m_address;
    c_basic_buffer<void> input_left = input_buffer;
    int &result = compression_result;
    if (result == _inflate_status_more_input_or_room && input_buffer.m_size != 0)
    {
        BInflate *inflate = &m_inflate;
        do
        {
            unsigned long input_size = input_left.m_size;
            unsigned long output_size = m_buffer_left.m_size;
            result = inflate->decompress(
                input_left.m_address, &input_size, m_buffer_left.m_address, &output_size, 0, m_output_buffer.m_address);
            input_left.m_address = (char *)input_left.m_address + input_size;
            input_left.m_size -= input_size;
            char *next = (char *)m_buffer_left.m_address + output_size;
            unsigned long size_left = m_buffer_left.m_size - output_size;
            m_buffer_left.m_address = next;
            m_buffer_left.m_size = size_left;
        } while (result == _inflate_status_more_input_or_room && input_left.m_size != 0);
    }
    if (out_decompressed_buffer && result >= 0)
    {
        char *decompressed_end = (char *)m_buffer_left.m_address;
        out_decompressed_buffer->m_address = decompressed_start;
        out_decompressed_buffer->m_size = decompressed_end - decompressed_start;
    }
    return result >= 0;
}

// @address 0x2c51f0 ?finish@c_eslib_cache_file_decompressor@@UAA_NPAV?$c_basic_buffer@X@@@Z
bool c_eslib_cache_file_decompressor::finish(c_basic_buffer<void> *out_decompressed_buffer)
{
    int &result = compression_result;
    char *decompressed_start = (char *)m_buffer_left.m_address;
    if (result == _inflate_status_more_input_or_room)
    {
        BInflate *inflate = &m_inflate;
        do
        {
            unsigned long output_size = m_buffer_left.m_size;
            unsigned long input_size = 0;
            result = inflate->decompress(
                0, &input_size, m_buffer_left.m_address, &output_size, _inflate_eof, m_output_buffer.m_address);
            if (result < 0)
                break;
            char *next = (char *)m_buffer_left.m_address + output_size;
            unsigned long size_left = m_buffer_left.m_size - output_size;
            m_buffer_left.m_address = next;
            m_buffer_left.m_size = size_left;
        } while (result != _inflate_status_done);
    }
    if (out_decompressed_buffer && result == _inflate_status_done)
    {
        char *decompressed_end = (char *)m_buffer_left.m_address;
        out_decompressed_buffer->m_address = decompressed_start;
        out_decompressed_buffer->m_size = decompressed_end - decompressed_start;
    }
    m_inflate.mSSD.deinit();
    return result == _inflate_status_done;
}

// The eslib service's instantiation:
// @address 0x151cf8 ?decompressor_available@?$c_single_instance_cache_file_decompressor_service@Vc_eslib_cache_file_decompressor@@$0JJAA@$02@@UAA_NXZ
// @address 0x151d10 ?create_decompressor@?$c_single_instance_cache_file_decompressor_service@Vc_eslib_cache_file_decompressor@@$0JJAA@$02@@UAAPAVc_cache_file_decompressor@@XZ
// @address 0x2c5320 ?begin_decompression@?$c_single_instance_cache_file_decompressor_service@Vc_eslib_cache_file_decompressor@@$0JJAA@$02@@UAAPAVc_cache_file_decompressor@@V?$c_basic_buffer@X@@@Z
// @address 0x95070 ?dispose_decompressor@?$c_single_instance_cache_file_decompressor_service@Vc_eslib_cache_file_decompressor@@$0JJAA@$02@@UAAXPAVc_cache_file_decompressor@@@Z
template class c_single_instance_cache_file_decompressor_service<c_eslib_cache_file_decompressor,
    k_eslib_cache_file_decompressor_storage_size, k_eslib_cache_file_decompressor_alignment_bits>;
// @address 0x2c5390 ?destruct_if_alive@?$c_typed_opaque_data@Vc_eslib_cache_file_decompressor@@$0JJAA@$02@@QAAXXZ
template void c_typed_opaque_data<c_eslib_cache_file_decompressor,
    k_eslib_cache_file_decompressor_storage_size, k_eslib_cache_file_decompressor_alignment_bits>::destruct_if_alive();

// @address 0x32a7c8 ?get_byte@BInflate@@QAAHXZ
int BInflate::get_byte()
{
    while (--mInBufLeft < 0)
    {
        mInBufLeft++;
        if ((mFlags & _inflate_eof) != 0)
        {
            mNumEOFPadBytes++;
            return 0xff;
        }
        *mPInBufBytes -= mInBufLeft;
        *mPOutBufBytes -= mOutBufLeft;
        mSSD.switch_to_primary(_inflate_status_more_input_or_room);
    }
    return *mpInBuf++;
}

// @address 0x32a888 ?get_dword@BInflate@@QAAHXZ
int BInflate::get_dword()
{
    int &bytes_left = mInBufLeft;
    if ((bytes_left -= 4) < 0) {
        bytes_left += 4;
        unsigned int result = get_byte();
        result |= get_byte() << 8;
        result |= get_byte() << 16;
        result |= get_byte() << 24;
        return result;
    } else {
        unsigned int *read_pointer = (unsigned int *)mpInBuf;
        unsigned int result = __loadwordbytereverse(0, read_pointer);
        mpInBuf = (const unsigned char *)(read_pointer + 1);
        return result;
    }
}

// @rdata 0x8202a940..0x8202abc4
static const int g_inflate_length_extra_bits[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 0, 0, 0 };
static const int g_inflate_length_base[32] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258, 0, 0, 0 };
static const int g_inflate_distance_extra_bits[32] = {
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
    7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 0, 0 };
static const int g_inflate_distance_base[32] = {
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
    257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577, 0, 0 };
static const unsigned long g_inflate_bit_masks[33] = {
    0x00000000, 0x00000001, 0x00000003, 0x00000007, 0x0000000f, 0x0000001f, 0x0000003f, 0x0000007f,
    0x000000ff, 0x000001ff, 0x000003ff, 0x000007ff, 0x00000fff, 0x00001fff, 0x00003fff, 0x00007fff,
    0x0000ffff, 0x0001ffff, 0x0003ffff, 0x0007ffff, 0x000fffff, 0x001fffff, 0x003fffff, 0x007fffff,
    0x00ffffff, 0x01ffffff, 0x03ffffff, 0x07ffffff, 0x0fffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff,
    0xffffffff };
// @rdata-end

// @address 0x32a9e8 ?get_bits@BInflate@@QAAKH@Z
unsigned long BInflate::get_bits(int count)
{
    unsigned long result = (unsigned long)(g_inflate_bit_masks[count] & mBitBuf);
    mBitBufLen -= count;
    mBitBuf >>= count;
    if (mBitBufLen < 0) {
        unsigned __int64 word;
        if ((mInBufLeft -= 4) < 0) {
            mInBufLeft += 4;
            word = (unsigned int)get_byte();
            word |= (unsigned int)(get_byte() << 8);
            word |= (unsigned int)(get_byte() << 16);
            word |= (unsigned int)(get_byte() << 24);
        } else {
            unsigned int *read_pointer = (unsigned int *)mpInBuf;
            unsigned int next_word = __loadwordbytereverse(0, read_pointer);
            mpInBuf = (const unsigned char *)(read_pointer + 1);
            word = next_word;
        }
        mBitBufLen += 32;
        mBitBuf |= word << mBitBufLen;
    }
    return result;
}

// @address 0x32a920 ?refill_bits@BInflate@@QAAXXZ
void BInflate::refill_bits()
{
    unsigned __int64 word;
    if ((mInBufLeft -= 4) < 0) {
        mInBufLeft += 4;
        word = (unsigned int)get_byte();
        word |= (unsigned int)(get_byte() << 8);
        word |= (unsigned int)(get_byte() << 16);
        word |= (unsigned int)(get_byte() << 24);
    } else {
        unsigned int *read_pointer = (unsigned int *)mpInBuf;
        unsigned int next_word = __loadwordbytereverse(0, read_pointer);
        mpInBuf = (const unsigned char *)(read_pointer + 1);
        word = next_word;
    }
    mBitBufLen += 32;
    mBitBuf |= word << mBitBufLen;
}

// @address 0x32a760 ?error@BInflate@@QAAXH@Z
void BInflate::error(int status)
{
    if (status == 0)
        status = -9;
    *mPInBufBytes -= mInBufLeft;
    *mPOutBufBytes -= mOutBufLeft;
    mSSD.switch_to_primary(status);
    abort();
}

// @address 0x32aad0 ?get_symbol@BInflate@@QAAJPBH0@Z
long BInflate::get_symbol(const int *short_lookup, const int *long_lookup)
{
    unsigned __int64 bits = mBitBuf;
    int value = short_lookup[bits & 0xff];
    if (value < 0) {
        unsigned int bit_source = (unsigned int)(bits >> 8);
        do {
            value = long_lookup[(int)(bit_source & 1) - value - 1];
            bit_source >>= 1;
        } while (value < 0);
    }
    long result = value & 0xffff;
    unsigned int bit_count = value >> 16;
    mBitBufLen -= bit_count;
    mBitBuf = bits >> bit_count;
    if (mBitBufLen < 0) {
        unsigned __int64 word;
        if ((mInBufLeft -= 4) < 0) {
            mInBufLeft += 4;
            word = (unsigned int)get_byte();
            word |= (unsigned int)(get_byte() << 8);
            word |= (unsigned int)(get_byte() << 16);
            word |= (unsigned int)(get_byte() << 24);
        } else {
            unsigned int *read_pointer = (unsigned int *)mpInBuf;
            unsigned int next_word = __loadwordbytereverse(0, read_pointer);
            mpInBuf = (const unsigned char *)(read_pointer + 1);
            word = next_word;
        }
        mBitBufLen += 32;
        mBitBuf |= word << mBitBufLen;
    }
    return result;
}

// @address 0x151930 ?allocate_page_data@c_tag_resource_page_table@@QAAPAXJPAK@Z
static __forceinline s_lruv_cache_block *tag_resource_cache_paging_lruv_block(s_lruv_cache *cache, long index)
{
    return datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, index);
}
static __forceinline void *tag_resource_cache_paging_lruv_block_address(c_tag_resource_page_table::c_tag_resource_lruv_cache *lruv, long index)
{
    s_lruv_cache *cache = lruv->m_lruv_cache;
    return (char *)lruv->m_lruv_data.m_address + (tag_resource_cache_paging_lruv_block(cache, index)->first_page_index << cache->page_size_bits);
}
static __forceinline unsigned long tag_resource_cache_paging_lruv_block_size(c_tag_resource_page_table::c_tag_resource_lruv_cache *lruv, long index)
{
    s_lruv_cache *cache = lruv->m_lruv_cache;
    return tag_resource_cache_paging_lruv_block(cache, index)->page_count << cache->page_size_bits;
}
void *c_tag_resource_page_table::allocate_page_data(long handle, unsigned long *out_size)
{
    c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
    unsigned long size = m_resource_location_handler->get_location_memory_size(handle);
    c_tag_resource_lruv_cache *lruv = &m_resource_page_lruv_cache;
    void *address = 0;
    long block_index = lruv_block_new(lruv->m_lruv_cache, handle, size, 0);
    if (block_index != -1)
    {
        address = tag_resource_cache_paging_lruv_block_address(lruv, block_index);
        *out_size = tag_resource_cache_paging_lruv_block_size(lruv, block_index);
        if (address != 0)
        {
            page.set_flag(_tag_resource_page_allocated_bit, true);
            if (tag_resource_page_datum_is_always_locked(&page))
                tag_resource_cache_paging_lruv_block(m_resource_page_lruv_cache.m_lruv_cache, handle)->flags |= FLAG(_lruv_cache_block_always_locked_bit);
        }
    }
    return address;
}

// @address 0x151700 tag_resource_page_table_reserve_page_data
extern "C" bool tag_resource_page_table_reserve_page_data(c_tag_resource_page_table *table, long handle, c_tag_resource_page_table_io_listener *listener)
{
    bool result = false;
    c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
    if (page.get_state() == _tag_resource_page_state_unready)
    {
        c_tag_resource_cache_file_location_handler *allocator = page.m_resource_location_handler;
        if ((unsigned long)allocator->get_location_memory_size(handle) != 0)
        {
            unsigned long size;
            void *address = table->allocate_page_data(handle, &size);
            if (address != 0)
            {
                page.m_resource_datum->buffer.m_address = address;
                page.m_resource_datum->buffer.m_size = size;
                table->set_page_state(handle, 1);
                result = true;
            }
            else if ((unsigned long)allocator->get_location_memory_size(handle) == 0)
            {
                page.m_resource_datum->buffer.m_address = 0;
                page.m_resource_datum->buffer.m_size = 0;
                table->set_page_state(handle, 1);
                result = true;
            }
        }
        else
        {
            tag_resource_page_table_mark_valid_page_internal(table, handle, true, listener);
            result = true;
        }
    }
    return result;
}

// @address 0x151550 tag_resource_page_table_request_page_internal
static __forceinline bool tag_resource_cache_paging_build_read_request(
    c_tag_resource_page_table *table, long handle, s_indirect_cache_file_read_request *request)
{
    bool valid = false;
    c_tag_resource_cache_file_location_handler *allocator = table->m_resource_location_handler;
    request->storage.m_address = 0;
    request->storage.m_size = 0;
    c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
    if (page.get_state() == _tag_resource_page_state_ready_to_read)
    {
        s_indirect_cache_file_sub_location location;
        allocator->get_location_sub_location(handle, &location);
        request->storage = page.m_resource_datum->buffer;
        request->location_identifier = allocator->get_location_indirect_identifier(handle);
        memcpy(&request->offset, &location, sizeof(location));
        valid = true;
    }
    return valid;
}
extern "C" void tag_resource_page_table_request_page_internal(c_tag_resource_page_table *table, long handle, c_tag_resource_page_table::c_page_io_interface *reader,
    c_tag_resource_page_table_io_listener *listener)
{
    if (handle != -1)
    {
        c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
        tag_resource_page_table_reserve_page_data(table, handle, listener);
        if (page.get_state() == _tag_resource_page_state_ready_to_read)
        {
            s_indirect_cache_file_read_request request;
            if (tag_resource_cache_paging_build_read_request(table, handle, &request) && reader->request_data(handle, &request))
            {
                table->set_page_state(handle, 2);
                page.set_flag(_tag_resource_page_failed_checksum_bit, false);
                unsigned char *flags = &page.m_resource_datum->m_flags;
                *flags &= ~FLAG(_tag_resource_page_failed_to_read_bit);
            }
        }
    }
}

static __forceinline bool tag_resource_cache_paging_async_requests_available(c_tag_resource_page_table *table)
{
    return table->m_pending_resource_requests->actual_count < table->m_pending_resource_requests->maximum_count;
}
// @address 0x2c1270 ?demand_page@c_tag_resource_page_table@@QAAXJPAVc_tag_resource_page_table_io_listener@@@Z
void c_tag_resource_page_table::demand_page(long page_handle, c_tag_resource_page_table_io_listener *listener)
{
    if (page_handle != -1)
    {
        s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(m_resource_page_data, page_handle);
        if ((page_is_potentially_active(page) || page->m_reservation == _tag_resource_page_pending || page_should_actually_prefetch(page)) &&
            tag_resource_cache_paging_async_requests_available(this))
        {
            c_tag_resource_page_table_io_wrapper<&c_tag_resource_page_table::request_page_async> io_wrapper(this);
            tag_resource_page_table_request_page_internal(this, page_handle, &io_wrapper, listener);
        }
    }
}

// @address 0x2c14e0 tag_resource_page_table_try_to_load_more_pending_pages
extern "C" void tag_resource_page_table_try_to_load_more_pending_pages(c_tag_resource_page_table *table, c_tag_resource_page_table_io_listener *async_io_listener)
{
    if (!table->finished_pending_iteration && table->m_pending_state.get_index() == -1)
        tag_resource_page_table_advance_to_next_unread_allocated_pending_page((c_tag_resource_page_table *)table);
    if (!table->finished_pending_iteration)
    {
        bool started = false;
        long handle = table->m_pending_state.get_index();
        c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
        if (page.get_state() < 2 && tag_resource_cache_paging_async_requests_available(table))
        {
            started = true;
            table->demand_page(handle, async_io_listener);
        }
        bool advance = false;
        if (started)
        {
            if (page.get_state() < 2)
                table->m_current_prefetch_bytes += tag_resource_page_datum_get_file_size(&page);
            advance = true;
        }
        else if (page.get_state() >= 3)
            advance = true;
        if (advance)
            tag_resource_page_table_advance_to_next_unread_allocated_pending_page((c_tag_resource_page_table *)table);
    }
}

// @address 0x952b0 ?update_async_requests@c_tag_resource_page_table@@QAAXPAVc_tag_resource_page_table_io_listener@@@Z


void c_tag_resource_page_table::update_async_requests(c_tag_resource_page_table_io_listener *page_io_listener)
{
    bool any_completed = false;
    {
        c_data_iterator<s_tag_resource_cache_file_async_read_datum> iterator;
        iterator.begin(m_pending_resource_requests);
        do
        {
            if (!iterator.next())
                break;
            s_tag_resource_cache_file_async_read_datum *request = iterator.get_datum();
            any_completed = request->request_completed();
        } while (!any_completed);
    }
    if (any_completed)
        m_cache_file_reader->update_io_state();
    c_data_iterator<s_tag_resource_cache_file_async_read_datum> iterator;
    iterator.begin(m_pending_resource_requests);
    while (iterator.next())
    {
        s_tag_resource_cache_file_async_read_datum *request = iterator.get_datum();
        long status = request->get_io_status();
        long handle = request->page_handle;
        c_tag_resource_page_datum page(handle, &((s_tag_resource_page_datum *)m_resource_page_data->data)[(unsigned short)handle], m_resource_location_handler, m_published_resource_interface);
        if (status == 1)
        {
            tag_resource_page_table_mark_valid_page_internal(this, handle, true, page_io_listener);
            if (page.should_actually_prefetch())
                { long size = (long)page.get_file_size(); m_current_prefetch_bytes += size; }
            ::datum_delete(m_pending_resource_requests, iterator.get_index());
        }
        else if (status == 0)
        {
            set_page_state(handle, 1);
            page.set_flag(_tag_resource_page_failed_to_read_bit, true);
            if (page.should_actually_prefetch())
                m_current_prefetch_bytes += tag_resource_page_datum_get_file_size(&page);
            ::datum_delete(m_pending_resource_requests, iterator.get_index());
        }
    }
}

static __forceinline bool tag_resource_page_datum_failed(const c_tag_resource_page_datum &page)
{
    return page.test_flag(_tag_resource_page_failed_checksum_bit) || page.test_flag(_tag_resource_page_failed_to_read_bit);
}
// @address 0x2c0fe0 tag_resource_page_table_load_required_pages_nonblocking_io
extern "C" bool tag_resource_page_table_load_required_pages_nonblocking_io(c_tag_resource_page_table *table,
    c_tag_resource_page_table_io_listener *async_io_listener, bool load_optional_too, bool load_pending_data,
    c_io_result *out_io_error)
{
    bool result = true;
    c_data_iterator<s_tag_resource_page_datum> iterator;
    iterator.begin(table->m_resource_page_data);
    c_tag_resource_page_table_io_wrapper<&c_tag_resource_page_table::request_page_async> io_wrapper(table);
    while (iterator.next())
    {
        long handle = iterator.get_index();
        c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
        if (page.get_state() < 2)
        {
            if (page_is_necessary(page.m_resource_datum) || (load_optional_too && page_is_potentially_active(page.m_resource_datum)))
                tag_resource_page_table_request_page_internal(table, handle, &io_wrapper, async_io_listener);
            else if (page.m_resource_datum->m_reservation == _tag_resource_page_pending)
            {
                if (load_pending_data)
                    tag_resource_page_table_request_page_internal(table, handle, &io_wrapper, async_io_listener);
                else
                    tag_resource_page_table_reserve_page_data(table, handle, async_io_listener);
            }
        }
        while (page.get_state() == _tag_resource_page_state_read_in_progress)
        {
            table->m_cache_file_reader->spinning_for_blocking_io();
            table->update_async_requests(async_io_listener);
        }
#if !defined(_XBOX) || defined(__clang__)
        // Reservation 3 needs data now. Allocation or submission can fail
        // before there is a completion to set a read or hash error.
        const bool required_now = page_is_necessary(page.m_resource_datum);
        if (required_now && !page.is_usable() && !tag_resource_page_datum_failed(page))
        {
            out_io_error->set_fail_boat();
            result = false;
        }
#endif
        if (page_is_necessary(page.m_resource_datum) && tag_resource_page_datum_failed(page))
            result = false;
        io_result_update_from_page(out_io_error, page);
    }
    return result;
}

// @address 0x41be8 ??_7c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@6Bc_page_io_interface@2@@
// @address 0x41bec ??_7c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@6Bc_indirect_cache_file_bulk_read_iterator@@@
// @address 0x2c0878 ?request_data@c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@UAA_NJPBUs_indirect_cache_file_read_request@@@Z
// @address 0x2c09b0 ?block_until_done@c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@QAA_NXZ
// @address 0x2c0aa8 ?reset@c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@EAAXXZ
// @address 0x2c0ac8 ?next@c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@EAA_NPAUs_indirect_cache_file_read_request@@PAH@Z
// @address 0x2c0b38 ?read_progress@c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@EAAXK1@Z
// @address 0x2c0b68 ?finished@c_synchronous_resource_io@?1??load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z@EAAXKJ@Z
// @address 0x2c0c68 ?load_required_pages@c_tag_resource_page_table@@QAA_NPAVc_tag_resource_page_table_io_listener@@_N1PAVc_io_result@@@Z
// The request iterator is local to this member, as in the development source.
bool c_tag_resource_page_table::load_required_pages(c_tag_resource_page_table_io_listener *async_io_listener,
    bool load_optional_too, bool load_pending_data, c_io_result *out_io_result)
{
    class c_synchronous_resource_io : public c_page_io_interface, public c_indirect_cache_file_bulk_read_iterator
    {
    public:
        __forceinline c_synchronous_resource_io(c_tag_resource_page_table *page_table, c_tag_resource_cache_file_reader *reader,
            c_tag_resource_cache_file_location_handler *datum_handler)
        {
            m_request_priorities.element_count = 0;
            s_indirect_cache_file_read_request *element = m_requests.elements;
            long remaining = 1499;
            do
            {
                remaining--;
                element->storage.m_address = 0;
                element->storage.m_size = 0;
                element++;
            } while (remaining >= 0);
            m_requests.element_count = 0;
            m_page_handles.element_count = 0;
            m_request_results.element_count = 0;
            m_total_bytes = 0;
            m_next_request = 0;
            m_overflow_count = 0;
            m_page_table = page_table;
            m_reader = reader;
            m_datum_handler = datum_handler;
        }

        virtual bool request_data(long page_handle, const s_indirect_cache_file_read_request *request)
        {
            bool result = false;
            if (m_requests.count() != 1500)
            {
                long request_index = m_page_handles.count();
                *m_requests.new_element() = *request;
                *m_page_handles.new_element() = page_handle;
                unsigned long priority = m_datum_handler->get_location_file_sort_key(page_handle);
                *m_request_priorities.new_element() = ((unsigned __int64)priority << 32) | (unsigned long)request_index;
                *m_request_results.new_element() = 5;
                m_total_bytes += request->unaligned_read_size;
                result = true;
            }
            else
                m_overflow_count++;
            return result;
        }

        bool block_until_done()
        {
            bool has_more_requests;
            if (m_requests.count() > 0)
            {
                int progress_bytes = m_total_bytes;
                if (loading_globals.visible)
                {
                    loading_globals.stage = _basic_loading_phase_resource_load;
                    loading_basic_progress_update_size(progress_bytes);
                }
                progress_new("loading resources (blocking)");
                // match: 0x2c09b0: reading the count through the array pointer keeps the m_completed_bytes store ahead of the count load
                resource_io_array<unsigned __int64, 1500> *key_array = &m_request_priorities;
                unsigned __int64 *first = key_array->elements;
                m_completed_bytes = 0;
                unsigned __int64 *last = first + key_array->count();
                std::_Sort(first, last, last - first);
                has_more_requests = m_reader->request_data(this);
                progress_done();
                if (loading_globals.visible)
                {
                    loading_basic_progress_update_size(0);
                    loading_globals.stage = -1;
                }
            }
            else
                has_more_requests = true;
            return has_more_requests;
        }

        __forceinline unsigned long get_request_count() { return m_requests.count(); }
        __forceinline long get_page_handle(unsigned long index) { return m_page_handles[index]; }
        __forceinline long get_request_result(unsigned long index) { return m_request_results[index]; }
        __forceinline bool any_outstanding_requests() const { return (unsigned long)m_overflow_count != 0; }

    private:
        __forceinline unsigned long get_actual_request_index(unsigned long index)
        {
            unsigned __int64 priority = m_request_priorities[index];
            unsigned long actual_index = (unsigned long)priority;
            return actual_index;
        }

        virtual void reset()
        {
            m_next_request = 0;
            m_completed_bytes = 0;
        }
        virtual bool next(s_indirect_cache_file_read_request *out_read_request, int *out_request_identifier)
        {
            bool result = false;
            if (m_next_request < (unsigned long)m_request_priorities.count())
            {
                unsigned long actual_index = get_actual_request_index(m_next_request);
                *out_read_request = m_requests[actual_index];
                *out_request_identifier = actual_index;
                ++m_next_request;
                result = true;
            }
            return result;
        }
        virtual void finished(unsigned long request_identifier, long result)
        {
            m_request_results[request_identifier] = result;
        }
        virtual void read_progress(unsigned long bytes_read, bool complete)
        {
            m_completed_bytes += bytes_read;
            progress_update_with_description(m_completed_bytes, m_total_bytes, 0);
        }

        resource_io_array<unsigned __int64, 1500> m_request_priorities;
        resource_io_array<s_indirect_cache_file_read_request, 1500> m_requests;
        resource_io_array<long, 1500> m_page_handles;
        resource_io_array<long, 1500> m_request_results;
        long m_total_bytes;
        long m_completed_bytes;
        unsigned long m_next_request;
        long m_overflow_count;
        c_tag_resource_page_table *m_page_table;
        c_tag_resource_cache_file_reader *m_reader;
        c_tag_resource_cache_file_location_handler *m_datum_handler;
    };

    bool complete = true;
    bool more_requests;
    bool done;
    do
    {
        c_synchronous_resource_io io(this, m_cache_file_reader, m_resource_location_handler);
        c_data_iterator<s_tag_resource_page_datum> iterator;
        iterator.begin(m_resource_page_data);
        while (iterator.next())
        {
            long handle = iterator.get_index();
            c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
            if (page.get_state() < 2)
            {
                if (page_is_necessary(page.m_resource_datum) || (load_optional_too && page_is_potentially_active(page.m_resource_datum)))
                    tag_resource_page_table_request_page_internal(this, handle, &io, async_io_listener);
                else if (page.m_resource_datum->m_reservation == _tag_resource_page_pending)
                {
                    if (load_pending_data)
                        tag_resource_page_table_request_page_internal(this, handle, &io, async_io_listener);
                    else
                        tag_resource_page_table_reserve_page_data(this, handle, async_io_listener);
                }
            }
#if !defined(_XBOX) || defined(__clang__)
            // State 0 has no storage. A full batch leaves overflow pages in
            // state 1 for the next pass. Finish all accepted reads either way.
            if (page_is_necessary(page.m_resource_datum) && page.get_state() == _tag_resource_page_state_unready)
                complete = false;
#endif
        }
        more_requests = io.block_until_done();
#if !defined(_XBOX) || defined(__clang__)
        if (!complete)
            out_io_result->set_fail_boat();
#endif
        unsigned long request_count = io.get_request_count();
        for (unsigned long index = 0; index < request_count; index++)
        {
            long handle = io.get_page_handle(index);
            long result = io.get_request_result(index);
            c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
            if (result == 0)
                tag_resource_page_table_mark_valid_page_internal(this, handle, true, async_io_listener);
            else
            {
                set_page_state(handle, 1);
                page.set_flag(_tag_resource_page_failed_to_read_bit, true);
                complete = false;
            }
            if (tag_resource_page_datum_failed(page))
                complete = false;
            io_result_update_from_page(out_io_result, page);
        }
        done = !more_requests || !io.any_outstanding_requests();
    } while (complete && !done);
    return complete;
}

// @address 0x32abe8 ?flushDict@BInflate@@QAAXXZ
void BInflate::flushDict()
{
    int offset = 0;
    int pending = mDictOfs;
    while (pending != 0)
    {
        int count = mOutBufLeft;
        if (pending < count)
            count = pending;
        if ((mFlags & _inflate_use_fast_mem_cpy) != 0)
            XMemCpy(mpOutBuf, mDict + offset, count);
        else
            memcpy(mpOutBuf, mDict + offset, count);
        pending -= count;
        offset += count;
        mOutBufLeft -= count;
        mpOutBuf += count;
        if (mOutBufLeft == 0)
        {
            *mPInBufBytes -= mInBufLeft;
            *mPOutBufBytes -= mOutBufLeft;
            mSSD.switch_to_primary(_inflate_status_more_input_or_room);
            if (pending > 0 && mOutBufLeft == 0)
            {
                *mPInBufBytes -= mInBufLeft;
                *mPOutBufBytes -= mOutBufLeft;
                mSSD.switch_to_primary(_inflate_status_output_full);
            }
        }
    }
    mDictOfs = 0;
}

__forceinline void BInflate::return_status(int status)
{
    int bytes_left = mInBufLeft;
    *mPInBufBytes -= bytes_left;
    *mPOutBufBytes -= mOutBufLeft;
    mSSD.switch_to_primary(status);
}

__forceinline void BInflate::error_inline(int status)
{
    return_status(status);
    abort();
    // match: 0x32afa8: drops the epilogue after abort(); without it the caller saves r25 not r26
    __assume(0);
}

// @address 0x32afa8 ?raw_block_unbuffered@BInflate@@QAAXXZ
void BInflate::raw_block_unbuffered()
{
    long discard = mBitBufLen & 7;
    mBitBufLen -= discard;
    mBitBuf >>= discard;
    if (mBitBufLen < 0)
        refill_bits();
    unsigned long length = get_bits(16);
    unsigned long complement = get_bits(16);
    if ((unsigned short)~length != complement)
        error_inline(_inflate_status_bad_stored_block);
    if (length > (unsigned long)mOutBufLeft)
        error_inline(_inflate_status_output_full);
    long buffered_bits = mBitBufLen + 32;
    while (length != 0)
    {
        if (buffered_bits != 0)
        {
            *mpOutBuf++ = (unsigned char)mBitBuf;
            mOutBufLeft--;
            buffered_bits -= 8;
            length--;
            mBitBuf >>= 8;
        }
        else
        {
            while (mInBufLeft == 0)
            {
                if ((mFlags & _inflate_eof) != 0)
                    error_inline(_inflate_status_bad_stored_block);
                return_status(_inflate_status_more_input_or_room);
            }
            unsigned long count = mInBufLeft;
            if (length < count)
                count = length;
            XMemCpy(mpOutBuf, mpInBuf, count);
            length -= count;
            mOutBufLeft -= count;
            mpOutBuf += count;
            mpInBuf += count;
            mInBufLeft -= count;
        }
    }
    while (buffered_bits < 32)
    {
        mBitBuf |= (unsigned int)(get_byte() << buffered_bits);
        buffered_bits += 8;
    }
    mBitBufLen = buffered_bits - 32;
}

static __forceinline uintptr_t inflate_prefetch(uintptr_t address, uintptr_t limit)
{
    uintptr_t base = address & -128;
    uintptr_t end = base + 0x180;
    if (end > limit)
    {
        if (base > limit)
        {
            limit = base + 0x180;
            end = limit + 0x180;
        }
        uintptr_t span = end - limit;
        uintptr_t offset = 0;
        if (span != 0)
        {
            do
            {
                __dcbt(0, (const void *)(limit + offset));
                offset += 128;
            } while (offset < span);
        }
        limit = end;
    }
    return limit;
}
// @address 0x32b240 ?decompress_block_buffered@BInflate@@QAAXXZ
void BInflate::decompress_block_buffered()
{
    unsigned int extra = 7;
    const unsigned char *read_pointer = mpInBuf;
    unsigned __int64 bits = mBitBuf;
    int bit_count = mBitBufLen;
    int bytes_left = mInBufLeft;
    int window_count = mDictOfs;
    uintptr_t read_aligned = (uintptr_t)read_pointer & -128;
    __dcbt(0x180, (void *)read_aligned);
    uintptr_t read_end = read_aligned + 0x200;
    uintptr_t window_aligned = (uintptr_t)&mDict[window_count] & -128;
    __dcbt(0x180, (void *)window_aligned);
    uintptr_t window_end = window_aligned + 0x200;
    unsigned char *window = mDict;
    for (;;)
    {
        read_end = inflate_prefetch((uintptr_t)read_pointer, read_end);
        window_end = inflate_prefetch((uintptr_t)(window + window_count), window_end);
        int sym;
        unsigned int len;
        for (;;)
        {
            unsigned long next = (unsigned long)(bits >> extra);
            int node = mLookUp1[bits & 0xff];
            if (node < 0)
            {
                unsigned long rest = (unsigned long)(bits >> 8);
                do
                {
                    node = mTree1[(int)(rest & 1) - node - 1];
                    rest >>= 1;
                } while (node < 0);
            }
            sym = (unsigned short)node;
            len = node >> 16;
            if (sym >= 0x100)
                break;
            if (len != extra)
                next = (unsigned long)(bits >> len);
            int node2 = mLookUp1[next & 0xff];
            if (node2 < 0)
            {
                unsigned long rest2 = next >> 8;
                do
                {
                    node2 = mTree1[(int)(rest2 & 1) - node2 - 1];
                    rest2 >>= 1;
                } while (node2 < 0);
            }
            int sym2 = (unsigned short)node2;
            extra = (unsigned int)(node2 >> 16);
            len += extra;
            if (sym2 >= 0x100)
            {
                window[window_count] = (unsigned char)sym;
                window_count++;
                if (window_count == 0x8000)
                {
                    mDictOfs = 0x8000;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    flushDict();
                    window_count = mDictOfs;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                sym = sym2;
                break;
            }
            window[window_count] = (unsigned char)sym;
            bit_count -= len;
            bits >>= len;
            int next_count;
            if (window_count >= 0x7ffe)
            {
                window_count++;
                if (window_count == 0x8000)
                {
                    mDictOfs = 0x8000;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    flushDict();
                    window_count = mDictOfs;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                window[window_count++] = (unsigned char)sym2;
                if (window_count == 0x8000)
                {
                    mDictOfs = 0x8000;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    flushDict();
                    window_count = mDictOfs;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                next_count = window_count;
            }
            else
            {
                mDict[window_count + 1] = (unsigned char)sym2;
                next_count = window_count + 2;
            }
            window_count = next_count;
            if (bit_count < 0)
            {
                unsigned __int64 word;
                if ((bytes_left -= 4) < 0)
                {
                    bytes_left += 4;
                    mDictOfs = window_count;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    word = (unsigned int)get_byte();
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                    window_count = mDictOfs;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                else
                {
                    word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                    read_pointer += 4;
                }
                bit_count += 32;
                bits |= word << bit_count;
            }
        }
        bit_count -= len;
        bits >>= len;
        if (bit_count < 0)
        {
            unsigned __int64 word;
            if ((bytes_left -= 4) < 0)
            {
                bytes_left += 4;
                mDictOfs = window_count;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                word = (unsigned int)get_byte();
                word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                window_count = mDictOfs;
                read_pointer = mpInBuf;
                bytes_left = mInBufLeft;
            }
            else
            {
                word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                read_pointer += 4;
            }
            bit_count += 32;
            bits |= (unsigned __int64)word << bit_count;
        }
        if (sym == 0x100)
        {
            mDictOfs = window_count;
            mpInBuf = read_pointer;
            mInBufLeft = bytes_left;
            mBitBuf = bits;
            mBitBufLen = bit_count;
            return;
        }
        int length = g_inflate_length_base[sym - 0x101];
        if (sym >= 0x109)
        {
            int extra_bits = g_inflate_length_extra_bits[sym - 0x101];
            unsigned long low = (unsigned long)bits;
            bit_count -= extra_bits;
            unsigned long mask = g_inflate_bit_masks[extra_bits];
            int extra_length = (int)(mask & low);
            bits >>= extra_bits;
            if (bit_count < 0)
            {
                unsigned __int64 word;
                if ((bytes_left -= 4) < 0)
                {
                    bytes_left += 4;
                    mDictOfs = window_count;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    word = (unsigned int)get_byte();
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                    window_count = mDictOfs;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                else
                {
                    word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                    read_pointer += 4;
                }
                bit_count += 32;
                bits |= (unsigned __int64)word << bit_count;
            }
            length += extra_length;
        }
        int distance_node = mLookUp2[bits & 0xff];
        if (distance_node < 0)
        {
            unsigned long distance_rest = (unsigned long)(bits >> 8);
            do
            {
                distance_node = mTree2[(int)(distance_rest & 1) - distance_node - 1];
                distance_rest >>= 1;
            } while (distance_node < 0);
        }
        int distance_sym = distance_node & 0xffff;
        unsigned int distance_count = (unsigned int)(distance_node >> 16);
        bit_count -= distance_count;
        bits >>= distance_count;
        if (bit_count < 0)
        {
            unsigned __int64 word;
            if ((bytes_left -= 4) < 0)
            {
                bytes_left += 4;
                mDictOfs = window_count;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                word = (unsigned int)get_byte();
                word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                window_count = mDictOfs;
                read_pointer = mpInBuf;
                bytes_left = mInBufLeft;
            }
            else
            {
                word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                read_pointer += 4;
            }
            bit_count += 32;
            bits |= (unsigned __int64)word << bit_count;
        }
        int distance_extra = g_inflate_distance_extra_bits[distance_sym];
        bit_count -= distance_extra;
        unsigned long distance_mask = g_inflate_bit_masks[distance_extra];
        int distance_low = (int)(distance_mask & (unsigned long)bits);
        bits >>= distance_extra;
        if (bit_count < 0)
        {
            unsigned __int64 word;
            if ((bytes_left -= 4) < 0)
            {
                bytes_left += 4;
                mDictOfs = window_count;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                word = (unsigned int)get_byte();
                word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                window_count = mDictOfs;
                read_pointer = mpInBuf;
                bytes_left = mInBufLeft;
            }
            else
            {
                word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                read_pointer += 4;
            }
            bit_count += 32;
            bits |= (unsigned __int64)word << bit_count;
        }
        int dist = g_inflate_distance_base[distance_sym] + distance_low;
        if (dist > window_count || length + window_count >= 0x8000)
        {
            for (; length > 0; length--)
            {
                window[window_count] = mDict[(window_count - dist) & 0x7fff];
                window_count++;
                if (window_count == 0x8000)
                {
                    mDictOfs = 0x8000;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    flushDict();
                    window_count = mDictOfs;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
            }
            continue;
        }
        unsigned char *dest = window + window_count;
        window_count += length;
        unsigned char *src = dest - dist;
        if (length > dist)
        {
            if (dist == 1)
            {
                XMemSet(dest, *src, length);
                continue;
            }
            for (int i = length; i > 0; i--)
                *dest++ = *src++;
            continue;
        }
        XMemCpy(dest, src, length);
    }
}
static __forceinline int inflate_look_up_symbol(const int *lookup, const int *nodes, unsigned int bits)
{
    int node = lookup[bits & 0x3ff];
    bits >>= 10;
    while (node < 0)
    {
        node = nodes[(int)(bits & 1) - node - 1];
        bits >>= 1;
    }
    return node;
}

// @address 0x32b9a8 ?decompress_block_unbuffered@BInflate@@QAAXXZ
void BInflate::decompress_block_unbuffered()
{
    // This block's fiber keeps the expanded root across input refills and yields.
    int literal_lookup[1024];
    for (int prefix = 0; prefix < 1024; ++prefix)
    {
        int node = mLookUp1[prefix & 0xff];
        if (node < 0)
            node = mTree1[((prefix >> 8) & 1) - node - 1];
        if (node < 0)
            node = mTree1[((prefix >> 9) & 1) - node - 1];
        literal_lookup[prefix] = node;
    }

    const unsigned char *read_pointer = mpInBuf;
    unsigned __int64 bits = mBitBuf;
    int bit_count = mBitBufLen;
    unsigned char *output = mpOutBuf;
    int output_left = mOutBufLeft;
    int bytes_left = mInBufLeft;
    uintptr_t read_aligned = (uintptr_t)read_pointer & -128;
    __dcbt(0x180, (void *)read_aligned);
    uintptr_t read_end = read_aligned + 0x200;
    uintptr_t output_aligned = (uintptr_t)output & -128;
    __dcbt(0x180, (void *)output_aligned);
    uintptr_t output_end = output_aligned + 0x200;
    unsigned int extra = 7;
    for (;;)
    {
        read_end = inflate_prefetch((uintptr_t)read_pointer, read_end);
        output_end = inflate_prefetch((uintptr_t)output, output_end);
        int sym;
        unsigned int total_len;
        for (;;)
        {
            unsigned long next = (unsigned long)(bits >> extra);
            int node = inflate_look_up_symbol(literal_lookup, mTree1, (unsigned int)bits);
            sym = (unsigned short)node;
            unsigned int len = node >> 16;
            total_len = len;
            if (sym >= 0x100)
                break;
            if (len != extra)
                next = (unsigned long)(bits >> len);
            int node2 = inflate_look_up_symbol(literal_lookup, mTree1, next);
            int sym2 = (unsigned short)node2;
            extra = (unsigned int)(node2 >> 16);
            total_len = len + extra;
            if (sym2 >= 0x100)
            {
                if (--output_left < 0)
                {
                    output_left++;
                    mpOutBuf = output;
                    mOutBufLeft = output_left;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    error_inline(_inflate_status_output_full);
                }
                *output++ = (unsigned char)sym;
                sym = sym2;
                break;
            }
            bit_count -= total_len;
            bits >>= total_len;
            if ((output_left -= 2) < 0)
            {
                output_left += 2;
                mpOutBuf = output;
                mOutBufLeft = output_left;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                error_inline(_inflate_status_output_full);
            }
            output[0] = (unsigned char)sym;
            output[1] = (unsigned char)sym2;
            output += 2;
            if (bit_count < 0)
            {
                unsigned __int64 word;
                if ((bytes_left -= 4) < 0)
                {
                    bytes_left += 4;
                    mpOutBuf = output;
                    mOutBufLeft = output_left;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    word = (unsigned int)get_byte();
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                    output = mpOutBuf;
                    output_left = mOutBufLeft;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                else
                {
                    word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                    read_pointer += 4;
                }
                bit_count += 32;
                bits |= word << bit_count;
            }
        }
        bit_count -= total_len;
        bits >>= total_len;
        if (bit_count < 0)
        {
            unsigned __int64 word;
            if ((bytes_left -= 4) < 0)
            {
                bytes_left += 4;
                mpOutBuf = output;
                mOutBufLeft = output_left;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                word = (unsigned int)get_byte();
                word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                output = mpOutBuf;
                output_left = mOutBufLeft;
                read_pointer = mpInBuf;
                bytes_left = mInBufLeft;
            }
            else
            {
                word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                read_pointer += 4;
            }
            bit_count += 32;
            bits |= (unsigned __int64)word << bit_count;
        }
        if (sym == 0x100)
        {
            mpOutBuf = output;
            mOutBufLeft = output_left;
            mpInBuf = read_pointer;
            mInBufLeft = bytes_left;
            mBitBuf = bits;
            mBitBufLen = bit_count;
            return;
        }
        int length = g_inflate_length_base[sym - 0x101];
        if (sym >= 0x109)
        {
            int extra_bits = g_inflate_length_extra_bits[sym - 0x101];
            bit_count -= extra_bits;
            int extra_length = (int)(g_inflate_bit_masks[extra_bits] & (unsigned long)bits);
            bits >>= extra_bits;
            if (bit_count < 0)
            {
                unsigned __int64 word;
                if ((bytes_left -= 4) < 0)
                {
                    bytes_left += 4;
                    mpOutBuf = output;
                    mOutBufLeft = output_left;
                    mpInBuf = read_pointer;
                    mInBufLeft = bytes_left;
                    word = (unsigned int)get_byte();
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                    word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                    output = mpOutBuf;
                    output_left = mOutBufLeft;
                    read_pointer = mpInBuf;
                    bytes_left = mInBufLeft;
                }
                else
                {
                    word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                    read_pointer += 4;
                }
                bit_count += 32;
                bits |= (unsigned __int64)word << bit_count;
            }
            length += extra_length;
        }
        if (length > output_left)
        {
            mpOutBuf = output;
            mOutBufLeft = output_left;
            mpInBuf = read_pointer;
            mInBufLeft = bytes_left;
            error_inline(_inflate_status_output_full);
        }
        int distance_node = mLookUp2[bits & 0xff];
        if (distance_node < 0)
        {
            unsigned long distance_rest = (unsigned long)(bits >> 8);
            do
            {
                distance_node = mTree2[(int)(distance_rest & 1) - distance_node - 1];
                distance_rest >>= 1;
            } while (distance_node < 0);
        }
        int distance_sym = distance_node & 0xffff;
        unsigned int distance_count = (unsigned int)(distance_node >> 16);
        bit_count -= distance_count;
        bits >>= distance_count;
        if (bit_count < 0)
        {
            unsigned __int64 word;
            if ((bytes_left -= 4) < 0)
            {
                bytes_left += 4;
                mpOutBuf = output;
                mOutBufLeft = output_left;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                word = (unsigned int)get_byte();
                word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                output = mpOutBuf;
                output_left = mOutBufLeft;
                read_pointer = mpInBuf;
                bytes_left = mInBufLeft;
            }
            else
            {
                word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                read_pointer += 4;
            }
            bit_count += 32;
            bits |= (unsigned __int64)word << bit_count;
        }
        int distance_extra = g_inflate_distance_extra_bits[distance_sym];
        bit_count -= distance_extra;
        int distance_low = (int)(g_inflate_bit_masks[distance_extra] & (unsigned long)bits);
        bits >>= distance_extra;
        if (bit_count < 0)
        {
            unsigned __int64 word;
            if ((bytes_left -= 4) < 0)
            {
                bytes_left += 4;
                mpOutBuf = output;
                mOutBufLeft = output_left;
                mpInBuf = read_pointer;
                mInBufLeft = bytes_left;
                word = (unsigned int)get_byte();
                word |= (unsigned __int64)(unsigned int)(get_byte() << 8);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 16);
                word |= (unsigned __int64)(unsigned int)(get_byte() << 24);
                output = mpOutBuf;
                output_left = mOutBufLeft;
                read_pointer = mpInBuf;
                bytes_left = mInBufLeft;
            }
            else
            {
                word = __loadwordbytereverse(0, (unsigned int *)read_pointer);
                read_pointer += 4;
            }
            bit_count += 32;
            bits |= (unsigned __int64)word << bit_count;
        }
        int dist = g_inflate_distance_base[distance_sym] + distance_low;
        unsigned char *dest = output;
        unsigned char *src = output - dist;
        if (src < mpOutBufStart)
        {
            mpOutBuf = output;
            mOutBufLeft = output_left;
            mpInBuf = read_pointer;
            mInBufLeft = bytes_left;
            error_inline(-6);
        }
        if (length > dist)
        {
            if (dist == 1)
            {
                XMemSet(dest, *src, length);
            }
            else
            {
                for (int i = length; i > 0; i--)
                    *dest++ = *src++;
            }
        }
        else if (length > 8)
        {
            XMemCpy(dest, src, length);
        }
        else
        {
            for (int i = length; i > 0; i--)
                *dest++ = *src++;
        }
        output += length;
        output_left -= length;
    }
}
// @address 0x32cbf8 ?build_huffman_decoder_tables_32@BInflate@@QAAXPACPAH1@Z
static __forceinline void inflate_fill_distance_table(const signed char *lengths, const unsigned long *counts, long *table, long *nodes)
{
    long next_node = -1;
    for (unsigned long symbol = 0; symbol < 32; symbol++)
    {
        long length = lengths[symbol];
        if (length != 0)
        {
            unsigned long codeword = counts[symbol];
            unsigned long step = 0;
            unsigned long reversed = 0;
            unsigned long count = (unsigned long)length;
            do { reversed = (reversed << 1) | (codeword & 1); codeword >>= 1; } while (--count != 0);
            if (length <= 8)
            {
                step = 1 << length;
                if (reversed < 256)
                {
                    long *entry = &table[reversed];
                    long stride = (long)(step << 2);
                    do
                    {
                        reversed += step;
                        *entry = (lengths[symbol] << 16) | symbol;
                        entry = (long *)((char *)entry + stride);
                    } while (reversed < 256);
                }
            }
            else
            {
                long *root = &table[reversed & 0xff];
                long node = *root;
                if (node == 0)
                {
                    node = next_node;
                    *root = next_node;
                    next_node -= 2;
                }
                unsigned long tree_length = (unsigned long)lengths[symbol];
                unsigned long bits = reversed >> 7;
                for (unsigned long bit = 9; bit < tree_length; bit++)
                {
                    bits >>= 1;
                    // Child slots live below the node array: wrap the negative node bias
                    // into an unsigned 31-bit offset so c2 keeps the flat subf/slwi/subf form.
#ifdef HALO3_64BIT
                    long *child = &nodes[(long)(bits & 1) - node - 1];
#else
                    unsigned long child_offset = (node - (long)(bits & 1) + 1) & 0x7fffffff;
                    long *child = nodes - child_offset;
#endif
                    node = *child;
                    if (node == 0)
                    {
                        node = next_node;
                        *child = next_node;
                        next_node -= 2;
                    }
                }
                nodes[(long)((bits >> 1) & 1) - node - 1] = (lengths[symbol] << 16) | symbol;
            }
        }
    }
}
void BInflate::build_huffman_decoder_tables_32(signed char *lengths, int *root_table, int *sub_table)
{
    int counts[17];
    int next_code[17];
    int codes[32];
    int i;
    for (i = 0; i < 17; i++)
        counts[i] = 0;
    for (i = 0; i < 32; i++)
        counts[lengths[i]]++;
    next_code[1] = 0;
    int code = 0;
    next_code[0] = 0;
    for (unsigned k = 1; k <= 15; k++)
    {
        code = (counts[k] + code) << 1;
        next_code[k + 1] = code;
    }
    unsigned valid = 1;
    if ((unsigned)code != 0x10000)
    {
        unsigned length = 16;
        unsigned total = 0;
        for (; length != 0; length--)
        {
            total = (unsigned)counts[length] + total;
            if (total > 1)
            {
                valid = 0;
                break;
            }
        }
    }
    if (valid)
    {
        for (i = 0; i < 32; i++)
            codes[i] = next_code[lengths[i]]++;
        for (i = 0; i < 256; i++)
            root_table[i] = 0;
        for (i = 0; i < 64; i++)
            sub_table[i] = 0;
        inflate_fill_distance_table(lengths, (const unsigned long *)codes, (long *)root_table, (long *)sub_table);
        return;
    }
    error(_inflate_status_bad_code_lengths);
    // match: 0x32cbf8: drops the epilogue after abort(); without it the add r9 operands swap
    __assume(0);
}
// @address 0x32c1f0 ?decompress_block@BInflate@@QAAXXZ
void BInflate::decompress_block()
{
    build_huffman_decoder_tables_288(mCodeSize1, mLookUp1, mTree1);
    build_huffman_decoder_tables_32(mCodeSize2, mLookUp2, mTree2);
    if ((mFlags & _inflate_buffered) != 0)
        decompress_block_buffered();
    else
        decompress_block_unbuffered();
}

// @address 0x32c830 ?inflate_main_func@BInflate@@SAXPAX@Z
void __stdcall BInflate::inflate_main_func(void *inflate)
{
    static_cast<BInflate *>(inflate)->inflate_main();
}

static __forceinline void inflate_fill_literal_table(const signed char *lengths, const unsigned long *counts, long *table, long *nodes)
{
    long next_node = -1;
    for (unsigned long symbol = 0; symbol < 288; symbol++)
    {
        long length = lengths[symbol];
        if (length != 0)
        {
            unsigned long codeword = counts[symbol];
            unsigned long step = 0;
            unsigned long reversed = 0;
            unsigned long count = (unsigned long)length;
            do { reversed = (reversed << 1) | (codeword & 1); codeword >>= 1; } while (--count != 0);
            if (length <= 8)
            {
                step = 1 << length;
                if (reversed < 256)
                {
                    long *entry = &table[reversed];
                    long stride = (long)(step << 2);
                    do
                    {
                        reversed += step;
                        *entry = (lengths[symbol] << 16) | symbol;
                        entry = (long *)((char *)entry + stride);
                    } while (256 > reversed);
                }
            }
            else
            {
                long *root = &table[reversed & 0xff];
                long node = *root;
                if (node == 0)
                {
                    node = next_node;
                    *root = next_node;
                    next_node -= 2;
                }
                unsigned long tree_length = (unsigned long)lengths[symbol];
                unsigned long bits = reversed >> 7;
                for (unsigned long bit = 9; bit < tree_length; bit++)
                {
                    bits >>= 1;
#ifdef HALO3_64BIT
                    long *child = &nodes[(long)(bits & 1) - node - 1];
#else
                    unsigned long child_offset = (node - (long)(bits & 1) + 1) & 0x7fffffff;
                    long *child = nodes - child_offset;
#endif
                    node = *child;
                    if (node == 0)
                    {
                        node = next_node;
                        *child = next_node;
                        next_node -= 2;
                    }
                }
                nodes[(long)((bits >> 1) & 1) - node - 1] = (lengths[symbol] << 16) | symbol;
            }
        }
    }
}
// @address 0x32c838 ?build_huffman_decoder_tables_288@BInflate@@QAAXPACPAH1@Z
void BInflate::build_huffman_decoder_tables_288(signed char *lengths, int *root_table, int *sub_table)
{
    int counts[17];
    int next_code[17];
    int codes[288];
    int i;
    for (i = 0; i < 17; i++)
        counts[i] = 0;
    for (i = 0; i < 288; i++)
        counts[lengths[i]]++;
    next_code[1] = 0;
    int code = 0;
    next_code[0] = 0;
    for (unsigned k = 1; k <= 15; k++)
    {
        code = (counts[k] + code) << 1;
        next_code[k + 1] = code;
    }
    unsigned valid = 1;
    if ((unsigned)code != 0x10000)
    {
        unsigned length = 16;
        unsigned total = 0;
        for (; length != 0; length--)
        {
            total = (unsigned)counts[length] + total;
            if (total > 1)
            {
                valid = 0;
                break;
            }
        }
    }
    if (valid)
    {
        for (i = 0; i < 288; i++)
            codes[i] = next_code[lengths[i]]++;
        for (i = 0; i < 256; i++)
            root_table[i] = 0;
        for (i = 0; i < 576; i++)
            sub_table[i] = 0;
        inflate_fill_literal_table(lengths, (const unsigned long *)codes, (long *)root_table, (long *)sub_table);
        return;
    }
    error(_inflate_status_bad_code_lengths);
    // match: 0x32cbf8: drops the epilogue after abort(); without it the add r9 operands swap
    __assume(0);
}

static __forceinline void inflate_fill_code_length_table(const signed char *lengths, const unsigned long *counts, long *table, long *nodes)
{
    long next_node = -1;
    for (unsigned long symbol = 0; symbol < 19; symbol++)
    {
        long length = lengths[symbol];
        if (length != 0)
        {
            unsigned long codeword = counts[symbol];
            unsigned long step = 0;
            unsigned long reversed = 0;
            unsigned long count = length;
            do { reversed = (reversed << 1) | (codeword & 1); codeword >>= 1; } while (--count != 0);
            if (length <= 8)
            {
                step = 1 << length;
                for (; reversed < 256; reversed += step)
                    table[reversed] = (lengths[symbol] << 16) | symbol;
            }
            else
            {
                long *root = &table[reversed & 0xff];
                long node = *root;
                if (node == 0)
                {
                    node = next_node;
                    *root = next_node;
                    next_node -= 2;
                }
                unsigned long tree_length = lengths[symbol];
                unsigned long bits = reversed >> 7;
                for (unsigned long bit = 9; bit < tree_length; bit++)
                {
                    bits >>= 1;
                    // Child slots live below the node array: fold the negative node bias
                    // into an unsigned 31-bit offset before scaling it to a slot pointer.
#ifdef HALO3_64BIT
                    long *child = &nodes[(long)(bits & 1) - node - 1];
#else
                    unsigned long child_offset = (node - (long)(bits & 1) + 1) & 0x7fffffff;
                    long *child = nodes - child_offset;
#endif
                    node = *child;
                    if (node == 0)
                    {
                        node = next_node;
                        *child = next_node;
                        next_node -= 2;
                    }
                }
                nodes[(long)((bits >> 1) & 1) - node - 1] = (lengths[symbol] << 16) | symbol;
            }
        }
    }
}

// @address 0x32cf40 ?build_huffman_decoder_tables_19@BInflate@@QAAXPACPAH1@Z
void BInflate::build_huffman_decoder_tables_19(signed char *lengths, int *table, int *nodes)
{
    unsigned long counts[19];
    unsigned long next_code[18];
    for (unsigned long length = 0; length < 17; length++)
        counts[length] = 0;
    for (unsigned long symbol = 0; symbol < 19; symbol++)
        counts[lengths[symbol]]++;
    next_code[0] = next_code[1] = 0;
    unsigned long code = 0;
    for (unsigned long length = 1; length <= 15; length++)
    {
        code = (counts[length] + code) << 1;
        next_code[length + 1] = code;
    }
    unsigned long valid = 1;
    if (code != 0x10000)
    {
        unsigned long length = 16;
        unsigned long total = 0;
        for (; length != 0; length--)
        {
            total = counts[length] + total;
            if (total > 1) { valid = 0; break; }
        }
    }
    if (valid)
    {
    for (unsigned long symbol = 0; symbol < 19; symbol++)
        counts[symbol] = next_code[lengths[symbol]]++;
    for (unsigned long index = 0; index < 256; index++)
        table[index] = 0;
    for (unsigned long index = 0; index < 38; index++)
        nodes[index] = 0;
    inflate_fill_code_length_table(lengths, counts, (long *)table, (long *)nodes);
    return;
    }
    error(_inflate_status_bad_code_lengths);
    // match: 0x32cbf8: drops the epilogue after abort(); without it the add r9 operands swap
    __assume(0);
}

// @address 0x32ad20 ?raw_block_buffered@BInflate@@QAAXXZ
void BInflate::raw_block_buffered()
{
    long discard = mBitBufLen & 7;
    mBitBufLen -= discard;
    mBitBuf >>= discard;
    if (mBitBufLen < 0)
        refill_bits();
    unsigned long length = get_bits(16);
    unsigned long complement = get_bits(16);
    if ((unsigned short)~length != complement)
        error_inline(_inflate_status_bad_stored_block);
    long buffered_bits = mBitBufLen + 32;
    while (length != 0)
    {
        if (buffered_bits != 0)
        {
            mDict[mDictOfs++] = (unsigned char)mBitBuf;
            if (mDictOfs == 0x8000)
                flushDict();
            buffered_bits -= 8;
            length--;
            mBitBuf >>= 8;
        }
        else
        {
            while (mInBufLeft == 0)
            {
                if ((mFlags & _inflate_eof) != 0)
                    error_inline(_inflate_status_bad_stored_block);
                return_status(_inflate_status_more_input_or_room);
            }
            unsigned long space = 0x8000 - mDictOfs;
            unsigned long count = mInBufLeft;
            if (length < count)
                count = length;
            if (count < space)
                space = count;
            XMemCpy(mDict + mDictOfs, mpInBuf, space);
            mDictOfs += space;
            mpInBuf += space;
            mInBufLeft -= space;
            if (mDictOfs == 0x8000)
                flushDict();
            length -= space;
        }
    }
    while (buffered_bits < 32)
    {
        mBitBuf |= (unsigned int)(get_byte() << buffered_bits);
        buffered_bits += 8;
    }
    mBitBufLen = buffered_bits - 32;
}


static __forceinline long tag_resource_cache_paging_lruv_new_block(
    c_tag_resource_page_table::c_tag_resource_lruv_cache *lruv, long handle, c_basic_buffer<void> buffer)
{
    long page_index = (unsigned long)((char *)buffer.m_address - (char *)lruv->m_lruv_data.m_address) >> lruv->m_allocation_alignment;
    return lruv_block_new_at_index_and_page(lruv->m_lruv_cache, handle, page_index, buffer.m_size);
}

#if !defined(_XBOX) || defined(__clang__)
// A page tag_resource_page_table_restore_page takes over from the relocation window was not read just now. It is either
// one an earlier map's table made ready (in host order already: the lobby precaches the next map's pages, and maps
// share pages) or one the loader read straight into the window (as on disc). This puts it in disc order, the order
// tag_resource_page_table_mark_valid_page_internal converts from. A page the port converted is known by its bytes; any other is
// told by its hash, which covers the bytes as on disc. The hash alone is not enough: the 8 MB first page of 005_intro
// matches it in both orders.
// Reject an ambiguous failed conversion before it can enter host-order history.
enum e_relocated_page_result { _relocated_page_ready, _relocated_page_reload, _relocated_page_invalid };

static e_relocated_page_result tag_resource_page_relocated_to_disc_order(c_tag_resource_page_datum *page)
{
    const s_cache_file_header *header = &g_cache_file_globals.header;
    const void *tag_buffer = g_cache_file_globals.tag_cache_base_address;
    unsigned long size = page->m_resource_location_handler->get_location_memory_size(page->m_internal_resource_handle);
    const bool known_host = port_resource_page_is_host_order(page->m_resource_datum->buffer.m_address, size);
    s_cache_file_resource_checksum expected;
    if (!known_host && (!page->m_resource_location_handler->try_to_get_location_checksum(page->m_internal_resource_handle, &expected) ||
        cache_file_resource_checksum_validate_fast(page->m_resource_datum->buffer, size, expected)))
    {
        trace_resource_page("restore:disc", page);
        return _relocated_page_ready;
    }
    trace_resource_page(known_host ? "restore:history" : "restore:probe", page);
    unsigned failed;
    if (!cache_file_resource_page_to_big_endian(header, tag_buffer, page, &failed))
    {
        if (failed == PORT_PAGE_LAYOUT_MISMATCH)
            return _relocated_page_reload;
        trace_resource_page("animation:reject:to_disc", page, failed);
        return _relocated_page_invalid;
    }
    return (known_host || cache_file_resource_checksum_validate_fast(page->m_resource_datum->buffer, size, expected))
        ? _relocated_page_ready : _relocated_page_invalid;
}
#endif

// @address 0x2c05e0 tag_resource_page_table_restore_pages
extern "C" bool tag_resource_page_table_restore_pages(
    c_tag_resource_page_table *table, s_tag_resource_sync_reader *page_restorer, c_tag_resource_page_table_io_listener *page_io_listener)
{
    c_basic_buffer<void> window = page_restorer->get_buffer();
    long handle;
    c_basic_buffer<void> buffer(c_basic_buffer<void>::_uninitialized);
    bool verify;
    c_tag_resource_page_table::c_tag_resource_lruv_cache *lruv_cache = &table->m_resource_page_lruv_cache;
    bool result = lruv_cache->m_storage_allocator->try_to_grab_restore_range(window, &lruv_cache->m_lruv_data);
    if (result)
    {
        resource_lruv_resize_non_destructive(lruv_cache->m_lruv_cache, lruv_cache->m_lruv_data.m_size >> lruv_cache->m_allocation_alignment);
    }
    if (result)
    {
        buffer.m_address = 0;
        buffer.m_size = 0;
        result = page_restorer->next_page(&handle, &buffer, &verify);
        while (result)
        {
            tag_resource_page_table_restore_page(table, handle, buffer, verify, page_io_listener);
            result = page_restorer->next_page(&handle, &buffer, &verify);
        }
    }
    return result;
}

// @address 0x2c0700 tag_resource_page_table_restore_page
extern "C" void tag_resource_page_table_restore_page(c_tag_resource_page_table *table, long handle, c_basic_buffer<void> buffer, bool verify,
    c_tag_resource_page_table_io_listener *listener)
{
    c_basic_buffer<void> page_buffer = buffer;
    c_tag_resource_page_datum page = table->get_resource_page_from_handle(handle);
#if !defined(_XBOX) || defined(__clang__)
    trace_resource_page("restore:attempt", &page);
#endif
    if (tag_resource_cache_paging_lruv_new_block(&table->m_resource_page_lruv_cache, handle, page_buffer) == handle)
    {
        unsigned long size = tag_resource_cache_paging_lruv_block_size(&table->m_resource_page_lruv_cache, handle);
        page.m_resource_datum->buffer.m_address = page_buffer.m_address;
        page.m_resource_datum->buffer.m_size = size;
        page.set_flag(_tag_resource_page_allocated_bit, true);
        if (tag_resource_page_datum_is_always_locked(&page))
            tag_resource_cache_paging_lruv_block(table->m_resource_page_lruv_cache.m_lruv_cache, handle)->flags |= FLAG(_lruv_cache_block_always_locked_bit);
        table->set_page_state(handle, 2);
#if !defined(_XBOX) || defined(__clang__)
        const e_relocated_page_result result = tag_resource_page_relocated_to_disc_order(&page);
        if (result == _relocated_page_reload)
        {
            // A different map can legitimately use different meshes on this
            // page. Leave storage allocated for a fresh read without reporting
            // a failed disc hash or publishing the partially reversed bytes.
            trace_resource_page("restore:layout_changed", &page);
            table->set_page_state(handle, 1);
            return;
        }
        if (result == _relocated_page_invalid)
        {
            trace_resource_page("restore:failed", &page);
            reject_resource_page(table, &page);
            return;
        }
        verify = false;
#endif
        tag_resource_page_table_mark_valid_page_internal(table, handle, verify, listener);
    }
}

// @address 0x32c278 ?dynamic_block@BInflate@@QAAXXZ
void BInflate::dynamic_block()
{
    unsigned char length_buffer[320];
    XMemSet(mCodeSize1, 0, sizeof(mCodeSize1));
    XMemSet(mCodeSize2, 0, sizeof(mCodeSize2));
    XMemSet(mCodeSize3, 0, sizeof(mCodeSize3));
    long literal_count = get_bits(5) + 257;
    if (literal_count > 286)
        error_inline(_inflate_status_bad_tables);
    long distance_count = get_bits(5) + 1;
    if (distance_count > 30)
        error_inline(_inflate_status_bad_tables);
    long total = literal_count + distance_count;
    long index = 0;
    long count = get_bits(4) + 4;
    if (count > 0)
    {
        do
        {
            mCodeSize3[k_deflate_code_length_order[index]] = (signed char)get_bits(3);
            index++;
        } while (index < count);
    }
    build_huffman_decoder_tables_19(mCodeSize3, mLookUp3, mTree3);
    index = 0;
    if (total > 0)
    {
        do
        {
            long symbol = get_symbol(mLookUp3, mTree3);
            long extra = 0;
            unsigned char value;
            value = 0;
            if (symbol <= 15)
            {
                long next = index + 1;
                if (next > total)
                    error_inline(_inflate_status_bad_tables);
                length_buffer[index] = (unsigned char)symbol;
                index = next;
                continue;
            }
            switch (symbol)
            {
            case _deflate_repeat_previous_length:
                extra = get_bits(2) + 3;
                if (index != 0)
                    value = length_buffer[index - 1];
                else
                    value = 0;
                break;
            case _deflate_repeat_zero_short:
                extra = get_bits(3) + 3;
                value = 0;
                break;
            case _deflate_repeat_zero_long:
                extra = get_bits(7) + 11;
                value = 0;
                break;
            }
            long next = extra + index;
            if (next > total)
                error_inline(_inflate_status_bad_tables);
            if (extra != 0)
            {
                unsigned char *fill = &length_buffer[index];
                for (unsigned long i = 0; i < (unsigned long)extra; i++)
                    fill[i] = value;
                index = next;
            }
        } while (index < total);
    }
    XMemCpy(mCodeSize1, length_buffer, literal_count);
    XMemCpy(mCodeSize2, length_buffer + literal_count, distance_count);
    decompress_block();
}

// @address 0x32c590 ?inflate_block@BInflate@@QAAXXZ
void BInflate::inflate_block()
{
    switch (get_bits(2))
    {
    case 0:
        if ((mFlags & _inflate_buffered) != 0)
            raw_block_buffered();
        else
            raw_block_unbuffered();
        return;
    case 1:
        XMemSet(&mCodeSize1[0], 8, _deflate_fixed_8bit_literal_count);
        XMemSet(&mCodeSize1[144], 9, _deflate_fixed_9bit_literal_count);
        XMemSet(&mCodeSize1[256], 7, _deflate_fixed_7bit_literal_count);
        XMemSet(&mCodeSize1[280], 8, _deflate_fixed_trailer_literal_count);
        XMemSet(mCodeSize2, 5, sizeof(mCodeSize2));
        decompress_block();
        return;
    case 2:
        dynamic_block();
        return;
    case 3:
        error_inline(_inflate_status_bad_block_type);
        return;
    }
}

static __forceinline c_basic_buffer<void> tag_resource_cache_paging_lruv_page_buffer(
    c_tag_resource_page_table::c_tag_resource_lruv_cache *lruv, unsigned long page_index, unsigned long size)
{
    c_basic_buffer<void> buffer = lruv->m_lruv_data;
    return c_basic_buffer<void>(static_cast<char *>(buffer.m_address) + (page_index << lruv->m_lruv_cache->page_size_bits), size);
}
// @address 0x2c2480 ?lruv_move_tag_resource_page@c_tag_resource_page_table@@AAAXJKK@Z
void c_tag_resource_page_table::lruv_move_tag_resource_page(long page_lruv_block_index, unsigned long old_page_index, unsigned long new_page_index)
{
    c_tag_resource_page_datum page = get_resource_page_from_handle(page_lruv_block_index);
    unsigned long size = tag_resource_cache_paging_lruv_block_size(&m_resource_page_lruv_cache, page_lruv_block_index);
    c_basic_buffer<void> old_buffer = tag_resource_cache_paging_lruv_page_buffer(&m_resource_page_lruv_cache, old_page_index, size);
    c_basic_buffer<void> new_buffer = tag_resource_cache_paging_lruv_page_buffer(&m_resource_page_lruv_cache, new_page_index, size);
    if (page.get_state() >= 3)
        m_published_resource_interface->prepare_for_move(page_lruv_block_index);
    if (page.get_state() == _tag_resource_page_state_valid)
    {
        memmove(new_buffer.m_address, old_buffer.m_address, size);
        cache_file_resource_page_moved(new_buffer.m_address, size);
    }
    page.m_resource_datum->buffer = new_buffer;
}

// @address 0x32c6f8 ?inflate_main@BInflate@@QAAXXZ
void BInflate::inflate_main()
{
    mBitBuf = (unsigned __int64)(unsigned int)get_dword();
    mBitBuf |= (unsigned __int64)get_dword() << 32;
    mBitBufLen = 32;
    long bit;
    do
    {
        bit = get_bits(1);
        inflate_block();
    } while (bit == 0);
    if ((mFlags & _inflate_buffered) != 0)
        flushDict();
    long discard = mBitBufLen & 7;
    mBitBufLen -= discard;
    mBitBuf >>= discard;
    if (mBitBufLen < 0)
        refill_bits();
    unsigned long *&input_size = mPInBufBytes;
    int bit_count = mBitBufLen;
    int adjust = ((bit_count + 32) >> 3) - mNumEOFPadBytes;
    *mPInBufBytes -= mInBufLeft;
    *input_size -= adjust;
    *mPOutBufBytes -= mOutBufLeft;
    mSSD.switch_to_primary(_inflate_status_done);
    abort();
}
