#ifndef CACHE_TAG_RESOURCE_PAGE_TABLE_H
#define CACHE_TAG_RESOURCE_PAGE_TABLE_H

#include "memory/data.h"
#include "memory/datum_index.h"
#include "memory/basic_buffer.h"
#include "memory/wrapped_flags.h"
#include "cache/tag_resource_page_datum.h"
#include "cache/tag_resource_page_reservation_types.h"

extern "C" void tag_resource_page_table_lruv_delete_tag_resource_page_thunk(void *context, long handle, bool release);
extern "C" void tag_resource_page_table_lruv_move_tag_resource_page_thunk(void *context, long handle, unsigned long old_page_index, unsigned long new_page_index);
class c_tag_resource_page_table;
class c_io_result;
class c_tag_resource_page_table_io_listener;
extern "C" bool tag_resource_page_table_load_required_pages_nonblocking_io(c_tag_resource_page_table *table,
    c_tag_resource_page_table_io_listener *async_io_listener, bool load_optional_too, bool load_pending_data,
    c_io_result *out_io_error);

class c_allocation_base;

class c_tag_resource_cache_file_location_handler;
class c_tag_resource_cache_published_location_interface;
class c_tag_resource_page_datum {
public:
 long m_internal_resource_handle;
 s_tag_resource_page_datum *m_resource_datum;
 c_tag_resource_cache_file_location_handler *m_resource_location_handler;
 c_tag_resource_cache_published_location_interface *m_published_resource_interface;
 __forceinline c_tag_resource_page_datum(long handle, s_tag_resource_page_datum *page, c_tag_resource_cache_file_location_handler *datum_handler,
     c_tag_resource_cache_published_location_interface *published_interface) :
  m_internal_resource_handle(handle), m_resource_datum(page), m_resource_location_handler(datum_handler), m_published_resource_interface(published_interface) {}
 __forceinline bool test_flag(long bit) const { return (m_resource_datum->m_flags & (1 << bit)) != 0; }
 __forceinline void set_flag(long bit, bool state) { if (state) m_resource_datum->m_flags |= (1 << bit); else m_resource_datum->m_flags &= ~(1 << bit); }
 __forceinline long get_reservation() const { return m_resource_datum->m_reservation; }
 __forceinline void set_reservation(long reservation) { short &value = m_resource_datum->m_reservation; value = (short)reservation; }
 __forceinline bool should_actually_prefetch() const { return get_reservation() == _tag_resource_page_unused && test_flag(_tag_resource_page_should_prefetch_bit); }
 __forceinline bool address_is_pinned() const { return m_resource_datum->m_pin_count > 0; }
 __forceinline bool address_is_locked() const;
 __forceinline unsigned long get_file_size() const;
 __forceinline bool is_usable() const { return get_state() >= 3; }
 __forceinline long get_state() const { return m_resource_datum->m_state; }
 __forceinline void set_state(long new_state) { m_resource_datum->m_state = (unsigned char)new_state; }
 __forceinline long get_absolute_internal_index() const { return m_internal_resource_handle & 0xffff; }
 __forceinline void pin() { ++m_resource_datum->m_pin_count; }
 __forceinline short &get_reference_count() const { return m_resource_datum->m_pin_count; }
 __forceinline void unpin() { --get_reference_count(); }
 __forceinline bool is_pinned() const { return get_reference_count() > 0; }
};
class c_tag_resource_page_table_io_listener;
#include "cache/indirect_cache_file_reader_types.h"
struct s_lruv_cache;
class c_tag_resource_page_range_allocator;
class c_tag_resource_cache_file_location_handler;
class c_tag_resource_page_table;
class c_io_result;

class c_tag_resource_page_table_control_interface {
public:
 c_tag_resource_page_table *m_page_table;
 void pin_page(long handle);
 void unpin_page(long handle);
 void set_page_reservation(long handle, e_tag_resource_page_reservation reservation);
};
class c_asynchronous_io_marker;
class c_synchronized_long;
// Source of page reads: update_io_state polls completed reads, spinning_for_blocking_io blocks until one completes.
class c_tag_resource_cache_file_reader
{
public:
 virtual void update_io_state() = 0;
 virtual void spinning_for_blocking_io() = 0;
 virtual bool request_data(c_indirect_cache_file_bulk_read_iterator *iterator) = 0;
 virtual bool request_data_async(const s_indirect_cache_file_read_request *request, c_synchronized_long *bytes_read, c_asynchronous_io_marker *marker) = 0;
};
class c_tag_resource_page_range_allocator
{
public:
    virtual bool try_to_grab_restore_range(c_basic_buffer<void> desired_range, c_basic_buffer<void> *out_range) { return false; }
    virtual bool try_to_resize_contiguous_range(c_basic_buffer<void> *buffer, unsigned long minimum_size, unsigned long requested_size, long flags) = 0;
    virtual void shrink_for_buyback(c_basic_buffer<void> *in_out_range, unsigned long new_size);
    virtual void reclaim_stolen_memory(c_basic_buffer<void> *in_out_range) {}
    virtual void release_allocation(c_basic_buffer<void> *out) = 0;
    virtual void make_range_writeable(c_basic_buffer<void> range) {}
    virtual void make_range_read_only() {}
};

class c_tag_resource_cache_file_prefetch_set
{
public:
    virtual bool should_prefetch_location(long handle) = 0;
};

class c_tag_resource_cache_file_datum_handler;
class c_tag_resource_page_table {
public:
 class c_page_io_interface
 {
 public:
     virtual bool request_data(long page_handle, const s_indirect_cache_file_read_request *request) = 0;
 };

 class c_tag_resource_lruv_cache
 {
 public:
     __forceinline c_tag_resource_lruv_cache() : m_lruv_data() {}
     long m_allocation_alignment;
     c_tag_resource_page_range_allocator *m_storage_allocator;
     s_lruv_cache *m_lruv_cache;
     c_basic_buffer<void> m_lruv_data;
 public:
     bool resize(unsigned long required_storage_size, unsigned long optional_storage_size, long minimum_free_size, bool resource_prediction_enabled, bool *out_can_completely_load_optional_resources);
     __forceinline void initialize_for_new_map(long maximum_block_count, unsigned long allocation_alignment,
         c_tag_resource_page_range_allocator *storage_allocator, void *lruv_context, void (*delete_proc)(void *, long, bool),
         bool (*locked_proc)(void *, long), void (*move_proc)(void *, long, unsigned long, unsigned long), c_allocation_base *allocator);
 };
 s_data_array *m_resource_page_data;
 c_tag_resource_lruv_cache m_resource_page_lruv_cache;
 s_data_array *m_pending_resource_requests;
 c_wrapped_flags m_ready_pages_flags;
 c_wrapped_flags m_pinned_pages_flags;
 c_tag_resource_cache_file_reader *m_cache_file_reader;
 c_tag_resource_cache_file_location_handler *m_resource_location_handler;
 c_tag_resource_cache_published_location_interface *m_published_resource_interface;
 c_allocation_base *m_tracking_data_allocator;
 void *m_tracking_allocation_base;
 c_tag_resource_page_table_control_interface m_page_table_control_interface;
 c_data_iterator<s_tag_resource_page_datum> m_pending_state;
 bool finished_pending_iteration;
 unsigned long m_total_prefetch_bytes;
 unsigned long m_current_prefetch_bytes;
 bool m_prefetching_can_run;
public:
 void initialize_for_new_map(unsigned long maximum_tracked_page_count, c_tag_resource_cache_file_reader *cache_file_reader,
     c_tag_resource_cache_file_datum_handler *resource_datum_handler, c_tag_resource_cache_file_location_handler *resource_location_handler,
     c_tag_resource_cache_published_location_interface *published_resource_interface, c_allocation_base *tracking_data_allocator,
     c_tag_resource_page_range_allocator *storage_allocator);
 bool load_required_pages(c_tag_resource_page_table_io_listener *async_io_listener, bool load_optional_too, bool load_pending_data,
     c_io_result *out_io_result);
 void update_async_requests(c_tag_resource_page_table_io_listener *page_io_listener);
 void cancel_async_and_block_until_async_done(c_tag_resource_page_table_io_listener *page_io_listener);
 __forceinline void set_page_reservation(long handle, e_tag_resource_page_reservation reservation);
 void demand_page(long page_handle, c_tag_resource_page_table_io_listener *listener);
private:
 bool lruv_is_tag_resource_page_locked(long page_lruv_block_index);
 static bool lruv_is_tag_resource_page_locked_thunk(void *context, long block_index);
 static void lruv_delete_tag_resource_page_thunk(void *context, long block_index, bool deleting_during_block_alloc);
 friend void tag_resource_page_table_lruv_delete_tag_resource_page_thunk(void *context, long handle, bool release);
 void lruv_move_tag_resource_page(long page_lruv_block_index, unsigned long old_page_index, unsigned long new_page_index);
 friend void tag_resource_page_table_lruv_move_tag_resource_page_thunk(void *context, long handle, unsigned long old_page_index, unsigned long new_page_index);
 bool request_page_async(long page_handle, const s_indirect_cache_file_read_request *request);
 friend bool tag_resource_page_table_load_required_pages_nonblocking_io(c_tag_resource_page_table *table,
     c_tag_resource_page_table_io_listener *listener, bool include_reading, bool synchronous,
    c_io_result *flag_receiver);
public:
 __forceinline c_tag_resource_page_datum get_resource_page_from_handle(long handle) {
  s_tag_resource_page_datum *pages = (s_tag_resource_page_datum *)m_resource_page_data->data;
  return c_tag_resource_page_datum(handle, &pages[datum_index_to_absolute_index(handle)], m_resource_location_handler, m_published_resource_interface);
 }
 void *allocate_page_data(long handle, unsigned long *out_size);
 __forceinline void set_page_state(long handle, long state) {
  c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
  long old_state = page.get_state();
  page.set_state(state);
   if (old_state > state && old_state >= 4 && state < 4) m_pinned_pages_flags.set(page.get_absolute_internal_index(), false);
   if (old_state > state && old_state >= 3 && state < 3) m_ready_pages_flags.set(page.get_absolute_internal_index(), false);
   if (old_state < state && old_state < 4 && state >= 4) m_pinned_pages_flags.set(page.get_absolute_internal_index(), true);
   if (old_state < state && old_state < 3 && state >= 3) m_ready_pages_flags.set(page.get_absolute_internal_index(), true);
 }
 __forceinline void pin_page(long handle) {
  c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
  page.pin();
  set_page_state(handle, 4);
 }
 __forceinline void unpin_page(long handle) {
  c_tag_resource_page_datum page = get_resource_page_from_handle(handle);
  page.unpin();
  if (!page.is_pinned()) set_page_state(handle, 3);
 }
};

typedef char tag_resource_page_include_unreferenced_offset[
    (sizeof(void *) != 4 || ((offsetof(c_tag_resource_page_table, m_prefetching_can_run) == 0x60))) ? 1 : -1];
typedef char tag_resource_page_table_size[(sizeof(void *) != 4 || ((sizeof(c_tag_resource_page_table) == 0x64))) ? 1 : -1];

template<bool (c_tag_resource_page_table::*t_request_proc)(long, const s_indirect_cache_file_read_request *)>
class c_tag_resource_page_table_io_wrapper : public c_tag_resource_page_table::c_page_io_interface
{
public:
 __forceinline c_tag_resource_page_table_io_wrapper(c_tag_resource_page_table *page_table) : m_page_table(page_table) {}
 virtual bool request_data(long page_handle, const s_indirect_cache_file_read_request *request)
 {
  return (m_page_table->*t_request_proc)(page_handle, request);
 }

private:
 c_tag_resource_page_table *m_page_table;
};

#endif
