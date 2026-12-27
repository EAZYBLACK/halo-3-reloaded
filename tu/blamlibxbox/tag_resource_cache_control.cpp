// blamlibxbox/tag_resource_cache_control.obj: from the records 0x857a8 0x85c20 0x85eb8 0x85fd8 0x86140 0x864a8 0x865a0 0x86780 0x86a60 0x878a0 0x87b90 0x87c20 0x87c80 0x1b2a58 0x1b2c28 0x2ad860 0x2ada78 0x2adb48 0x2adf60 0x2ae030 0x2ae110 0x2ae1f8 0x2ae338 0x2ae5b0 0x2ae650 0x2ae7b0 0x2ae850 0x2ae970 0x2aeb40 0x2aec30 0x2aecb8 0x2aed90
// @flags /TP /O2 /Oc
// @address 0x965a0 tag_resource_cache_controller_resource_get_pageable_data
// @address 0x97b90 ?set_state@c_tag_resource_control_datum@@QAAXW4e_tag_resource_control_datum_state@@@Z
// @address 0x97c20 ?deferred@c_tag_resource_control_datum@@QBA_NXZ
// @address 0x2c45a0 ?get_desired_page_reservation@c_tag_resource_control_datum@@QBAJXZ
// @address 0x111768 ?datum_new_at_index@@YAJPAUs_data_array@@J@Z
#include "tag_files/tag_resource_internals.h"
#include "cache/tag_resource_page_reservation_types.h"
#include "memory/data.h"
#include "tag_files/tag_resource_cache_control.h"
#include "memory/data_types.h"
#include "memory/contiguous_allocation.h"
#include "memory/data_types.h"
#include "tag_files/tag_resource_interop_location_types.h"
#include "tag_files/tag_resource_fixup_location_types.h"
struct s_tag_resource_update_iterator;
struct s_tag_resource_controller_update_view;
struct s_tag_resource_control_datum_update_view;
#include <ppcintrinsics.h>
#include "cseries/crt_xdk.h"
#include "cseries/pointer_utilities.h"
#include <stdlib.h>
#include <string.h>
#include <new>
#include "memory/wrapped_arrays.h"

#include "memory/basic_buffer.h"
#include "cache/tag_resource_page_datum.h"
#include "memory/wrapped_flags.h"
class c_tag_resource_page_table_control_interface;
class c_tag_resource_runtime_listener;
class c_tag_resource_cache_file_datum_handler;
class c_tag_resource_runtime_active_set;
#include "memory/lruv_cache_types.h"
#include "memory/lruv_block_types.h"
#include "tag_files/tag_resource_control_datum.h"
#include "cache/tag_resource_cache_file_datum_handler.h"
#include "cache/tag_resource_runtime_interfaces.h"
typedef char resource_control_datum_size[(sizeof(s_tag_resource_control_datum) == 8) ? 1 : -1];
typedef char resource_control_page_offset[(offsetof(s_tag_resource_control_datum, page_handle) == 4) ? 1 : -1];

class c_tag_resource_cache_controller;

#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_cache_new.h"
#include "cache/tag_resource_cache_address_cache.h"
#include "tag_files/tag_resource_internals_types.h"
#include "memory/datum_index_inlines.h"

struct s_tag_resource_thread_access_state {
    bool acquired_access_cache;
    s_tag_resource_control_datum *access_cache;
    __forceinline bool is_optional() const { return acquired_access_cache; }
};

// Word-wise bit-vector expressions: operands are built from flags by value and
// combined lazily, one 32-bit word at a time.
class c_bit_vector_operand
{
public:
    __forceinline c_bit_vector_operand(c_wrapped_flags flags) :
        m_bits(flags.m_bit_storage)
    {
    }
    __forceinline unsigned long get_word(long word_index) const { return m_bits[word_index]; }
private:
    const unsigned long *m_bits;
};
class c_bit_vector_constant
{
public:
    __forceinline c_bit_vector_constant(bool value) : m_word(value ? 0xffffffff : 0) { }
    __forceinline unsigned long get_word(long word_index) const { return m_word; }
private:
    unsigned long m_word;
};
template<typename t_operand>
class c_bit_vector_not
{
public:
    __forceinline c_bit_vector_not(const t_operand &operand) : m_operand(operand) { }
    __forceinline unsigned long get_word(long word_index) const { return ~m_operand.get_word(word_index); }
private:
    t_operand m_operand;
};
template<typename t_left, typename t_right>
class c_bit_vector_and
{
public:
    __forceinline c_bit_vector_and(const t_left &left, const t_right &right) : m_left(left), m_right(right) { }
    __forceinline unsigned long get_word(long word_index) const { return m_left.get_word(word_index) & m_right.get_word(word_index); }
private:
    t_left m_left;
    t_right m_right;
};
template<typename t_left, typename t_right>
class c_bit_vector_or
{
public:
    __forceinline c_bit_vector_or(const t_left &left, const t_right &right) : m_left(left), m_right(right) { }
    __forceinline unsigned long get_word(long word_index) const { return m_left.get_word(word_index) | m_right.get_word(word_index); }
private:
    t_left m_left;
    t_right m_right;
};
template<typename t_left, typename t_right>
class c_bit_vector_xor
{
public:
    __forceinline c_bit_vector_xor(const t_left &left, const t_right &right) : m_left(left), m_right(right) { }
    __forceinline unsigned long get_word(long word_index) const { return m_left.get_word(word_index) ^ m_right.get_word(word_index); }
private:
    t_left m_left;
    t_right m_right;
};

// Pops the set bits of an expression, lowest bit first.
class c_bit_vector_operator_iterator
{
public:
    __forceinline c_bit_vector_operator_iterator(unsigned long bit_count) :
        m_current_dword_index(-1), m_dword_count((bit_count + 31) >> 5), m_current_bits_copy(0)
    {
    }
    template<typename t_expression>
    __forceinline bool next(const t_expression &expression, long *bit_index)
    {
        while (m_current_bits_copy == 0)
        {
            if (++m_current_dword_index >= m_dword_count)
                break;
            m_current_bits_copy = expression.get_word(m_current_dword_index);
        }
        bool result = false;
        if (m_current_dword_index < m_dword_count)
        {
            unsigned long lowest_bit = m_current_bits_copy & -m_current_bits_copy;
            m_current_bits_copy = (m_current_bits_copy - 1) & m_current_bits_copy;
            result = true;
            *bit_index = (m_current_dword_index << 5) + 31 - _CountLeadingZeros(lowest_bit & -lowest_bit);
        }
        return result;
    }
private:
    long m_current_dword_index;
    long m_dword_count;
    unsigned long m_current_bits_copy;
};

typedef c_bit_vector_and<c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>, c_bit_vector_operand> c_tag_resource_needed_expression;
typedef c_bit_vector_and<c_bit_vector_and<c_bit_vector_operand, c_bit_vector_operand>, c_bit_vector_not<c_tag_resource_needed_expression> >
    c_tag_resource_published_unneeded_expression;
typedef c_bit_vector_and<c_bit_vector_and<c_bit_vector_and<c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>,
                                              c_bit_vector_not<c_bit_vector_operand> >,
                             c_bit_vector_operand>,
    c_bit_vector_operand>
    c_tag_resource_unpublished_needed_expression;
typedef c_bit_vector_and<c_bit_vector_and<c_bit_vector_operand, c_bit_vector_not<c_bit_vector_operand> >, c_bit_vector_operand>
    c_tag_resource_available_unrequested_expression;
typedef c_bit_vector_and<c_bit_vector_operand, c_bit_vector_xor<c_bit_vector_operand, c_tag_resource_needed_expression> >
    c_tag_resource_mispublished_expression;

c_basic_buffer<void> c_tag_resource_control_datum::try_to_get_optional_data()
{
    c_basic_buffer<void> optional_data = m_is_optional ? get_optional_data() : c_basic_buffer<void>();
    return optional_data;
}


static __forceinline void *tag_resource_cache_control_inl_address(
    unsigned int fixup, const c_basic_buffer<void> *control_pointer, const c_basic_buffer<void> *cache, const c_basic_buffer<void> *optional)
{
    const c_basic_buffer<void> &control = *control_pointer;
    unsigned int offset = fixup & 0x1fffffff;
    void *result;
    switch (fixup >> 29) {
    case _tag_resource_fixup_value: result = pointer_from_address(offset); break;
    case _tag_resource_fixup_control_offset: result = (char *)control.get_buffer() + offset; break;
    case _tag_resource_fixup_cache_offset: result = cache ? (char *)cache->get_buffer() + offset : 0; break;
    case _tag_resource_fixup_optional_offset: result = optional ? (char *)optional->get_buffer() + offset : 0; break;
    // match: 0x978a0: without it the fixup-type jump table gains a cmplwi 3 range check and branch
    default: __assume(0);
    }
    return result;
}
// @address 0x978a0 ?get_root_address@c_tag_resource_control_datum@@QAAPAXXZ
void *c_tag_resource_control_datum::get_root_address()
{
    c_tag_resource_fixup root = m_resource_datum_handler->get_root_address_fixup(m_external_resource_handle);
    bool optional = m_is_optional;
    int handle = m_external_resource_handle;
    void *result;
    if (optional) {
        c_basic_buffer<void> optional_data = m_resource_datum_handler->get_control_data(handle, optional);
        result = tag_resource_cache_control_inl_address(root.value, &optional_data, 0, 0);
    } else {
        c_basic_buffer<void> control_data = m_resource_datum_handler->get_control_data(handle, optional);
        result = tag_resource_cache_control_inl_address(root.value, &control_data, 0, 0);
    }
    return result;
}

bool c_tag_resource_control_datum::deferred() const
{
    return m_is_optional ? active() : (((m_resource_datum->m_flags >> _tag_resource_control_necessary_bit) & 1) == 0 && (m_resource_datum->m_flags & FLAG(_tag_resource_control_deferred_bit)) != 0);
}

// @address 0x1c2a38 ?try_to_grab_restore_range@c_cache_file_tag_resource_runtime_manager@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
bool c_cache_file_tag_resource_runtime_manager::try_to_grab_restore_range(c_basic_buffer<void> desired_range, c_basic_buffer<void> *out_range)
{
    char *base = static_cast<char *>(m_resource_storage_range.m_address);
    c_basic_buffer<void> result(base, static_cast<char *>(desired_range.m_address) + desired_range.m_size - base);
    m_desired_resource_storage_range = result;
    m_actual_resource_storage_range = result;
    *out_range = result;
    return true;
}

// @address 0x1c2c08 ?shrink_for_buyback@c_cache_file_tag_resource_runtime_manager@@UAAXPAV?$c_basic_buffer@X@@K@Z
void c_cache_file_tag_resource_runtime_manager::shrink_for_buyback(c_basic_buffer<void> *in_out_range, unsigned long new_size)
{
    c_basic_buffer<void> base = m_resource_storage_range;
    c_basic_buffer<void> result(base.m_address, new_size);
    m_actual_resource_storage_range = result;
    *in_out_range = result;
}

 __forceinline c_tag_resource_control_datum c_tag_resource_cache_controller::get_resource_control_from_handle(long resource_handle)
 {
     return c_tag_resource_control_datum(m_optional_caching_enabled, resource_handle, &m_control_datum_info,
         datum_get<s_tag_resource_control_datum>(m_resource_control_data, resource_handle),
         (c_tag_resource_cache_file_datum_handler *)m_resource_datum_handler);
 }
 __forceinline void c_tag_resource_cache_controller::set_bit(long index, bool value)
 {
     unsigned long *bits = m_usable_resources.m_bit_storage;
     if (value)
         bits[index >> 5] |= 1 << (index & 31);
     else
         bits[index >> 5] &= ~(1 << (index & 31));
 }
 __forceinline void c_tag_resource_cache_controller::record_new_resource_state(long resource_handle, long old_state, long new_state)
 {
     if (old_state < new_state)
     {
         if (new_state == _tag_resource_control_state_valid)
             set_bit(resource_handle & 65535, true);
     }
     else if (new_state < old_state)
     {
         if (old_state == _tag_resource_control_state_valid)
             set_bit(resource_handle & 65535, false);
     }
 }
static __forceinline void tag_cache_ctl_set_state(c_tag_resource_control_datum *resource, long new_state)
{
    long old_state = resource->m_resource_datum->m_state;
    resource->m_resource_datum->m_state = (unsigned char)new_state;
    resource->m_datum_info->m_cache_controller->record_new_resource_state(resource->m_internal_resource_handle, old_state, new_state);
}
void c_tag_resource_control_datum::set_state(e_tag_resource_control_datum_state new_state)
{
    long old_state = m_resource_datum->m_state;
    m_resource_datum->m_state = (unsigned char)new_state;
    m_datum_info->m_cache_controller->record_new_resource_state(m_internal_resource_handle, old_state, new_state);
}
// @address 0x2c3f38 ?begin_tracking_resource@c_tag_resource_cache_controller@@QAAXJ_N@Z
void c_tag_resource_cache_controller::begin_tracking_resource(long cache_resource_handle, bool tracked_externally) {
 long cache_handle=datum_new_at_index(this->m_resource_control_data,cache_resource_handle);
 c_tag_resource_control_datum resource=this->get_resource_control_from_handle(cache_handle);
 tag_cache_ctl_set_state(&resource, _tag_resource_control_state_unready);
 resource.set_flag(_tag_resource_control_tracked_externally_bit,false);
 bool available=resource.m_is_optional ? ((c_tag_resource_cache_file_datum_handler *)resource.m_resource_datum_handler)->any_optional_data(resource.m_external_resource_handle)
     : ((c_tag_resource_cache_file_datum_handler *)resource.m_resource_datum_handler)->any_pageable_data(resource.m_external_resource_handle);
 resource.set_flag(_tag_resource_control_should_have_page_data_bit,available);
 if (resource.test_flag(_tag_resource_control_should_have_page_data_bit))
     resource.m_resource_datum->page_handle = resource.m_is_optional
         ? ((c_tag_resource_cache_file_datum_handler *)this->m_resource_datum_handler)->get_optional_location_handle(resource.m_external_resource_handle)
         : ((c_tag_resource_cache_file_datum_handler *)this->m_resource_datum_handler)->get_pageable_location_handle(resource.m_external_resource_handle);
 if(resource.m_is_optional) { unsigned long *bits=this->m_optional_resources.m_bit_storage; long index=resource.m_internal_resource_handle&65535; bits[index>>5]|=1<<(index&31); }
}

// @address 0x2c4518 tag_resource_cache_controller_required_resource_get_pageable_data_snapshot
extern "C" int tag_resource_cache_controller_required_resource_get_pageable_data_snapshot(c_tag_resource_cache_controller *cache_controller, int target_resource_handle)
{
    s_tag_resource_control_datum *control_datum = (s_tag_resource_control_datum *)(cache_controller->m_resource_control_data->data
        + ((target_resource_handle << 3) & 0x7fff8));
    if (control_datum->test_flag(_tag_resource_control_should_have_page_data_bit)) {
        unsigned short definition_index = (unsigned short)control_datum->page_handle;
        c_tag_resource_page_table *reservation_table = cache_controller->m_resource_page_table->m_page_table;
        int result = -1;
        if (((s_tag_resource_page_datum *)reservation_table->m_resource_page_data->data)[definition_index].m_state >= _tag_resource_page_state_valid)
            result = ((s_lruv_cache_block *)((s_data_array *)reservation_table->m_resource_page_lruv_cache.m_lruv_cache->blocks.block_data)->data)[definition_index].first_page_index;
        return result;
    }
    return -1;
}

long c_tag_resource_control_datum::get_desired_page_reservation() const
{
    long reservation = 0;
    if (should_have_page_data()) {
        if (pending())
            reservation = 2;
        else if (deferred())
            reservation = 1;
        else if (active())
            reservation = 3;
    }
    return reservation;
}

bool c_tag_resource_control_datum::always_required() const
{
    return active() && !m_is_optional && !deferred() && !not_required();
}




c_basic_buffer<void> c_tag_resource_control_datum::get_optional_data()
{
    c_tag_resource_cache_controller *controller = m_datum_info->m_cache_controller;
    long page_handle = datum_get<s_tag_resource_control_datum>(controller->m_resource_control_data, m_internal_resource_handle)->page_handle;
    const s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(controller->m_resource_page_table->m_page_table->m_resource_page_data, page_handle);
    c_basic_buffer<void> cache_data = page->buffer;
    unsigned long optional_offset = m_is_optional ? m_resource_datum_handler->get_optional_location_offset(m_external_resource_handle) : 0;
    return m_is_optional && optional_offset ? cache_data.get_sub_buffer(optional_offset, cache_data.m_size - optional_offset) : cache_data;
}

class c_tag_resource_runtime_listener;
class c_tag_resource_cache_file_datum_handler;
class c_tag_resource_address_cache_control_interface;
class c_tag_resource_cache_controller;
class c_tag_resource_runtime_active_set;


// @address 0x2c3e98 ?resource_decommit@c_tag_resource_cache_controller@@AAAXJ@Z
void c_tag_resource_cache_controller::resource_decommit(long resource_handle)
{
    resource_prepare_for_unloading(resource_handle);
    resource_tear_down_references(resource_handle);
    c_tag_resource_control_datum resource = this->get_resource_control_from_handle(resource_handle);
    tag_cache_ctl_set_state(&resource, _tag_resource_control_state_unready);
}


// @address 0x2c4098 ?end_tracking_resource@c_tag_resource_cache_controller@@QAAXJ@Z
void c_tag_resource_cache_controller::end_tracking_resource(long cache_resource_handle)
{
    c_tag_resource_control_datum resource = this->get_resource_control_from_handle(cache_resource_handle);
    resource.set_flag(_tag_resource_control_necessary_bit, false);
    unsigned char *flags = &resource.m_resource_datum->m_flags;
    *flags &= ~FLAG(_tag_resource_control_deferred_bit);
    resource_decommit(cache_resource_handle);
    release_page_reservation(cache_resource_handle);
    if (resource.m_is_optional) {
        unsigned long *bits = m_optional_resources.m_bit_storage;
        long index = resource.m_internal_resource_handle & 0xffff;
        bits[index >> 5] &= ~(1 << (index & 31));
    }
    ::datum_delete(m_resource_control_data, cache_resource_handle);
}

// @address 0x41934 ??_7c_data_array_allocation_description@@6B@
// @address 0x41bfc ??_7c_wrapped_flags_allocation_description@@6B@
// @address 0x1fca48 ?data_delete_all@@YAXPAUs_data_array@@@Z

// @address 0x2c3148 ?initialize_for_new_map@c_tag_resource_cache_controller@@QAAXKPAVc_tag_resource_page_table_control_interface@@PAVc_tag_resource_runtime_listener@@PAVc_tag_resource_cache_file_datum_handler@@PAVc_allocation_base@@@Z
void c_tag_resource_cache_controller::initialize_for_new_map(unsigned long maximum_tracked_resource_count,
    c_tag_resource_page_table_control_interface *resource_page_table, c_tag_resource_runtime_listener *resource_listener,
    c_tag_resource_cache_file_datum_handler *resource_datum_handler, c_allocation_base *tracking_data_allocator)
{
    m_tracking_data_allocator = tracking_data_allocator;
    m_resource_page_table = resource_page_table;
    m_resource_listener = resource_listener;
    m_resource_datum_handler = resource_datum_handler;
    s_allocation_description_holder descriptions[] = {
        { c_data_array_allocation_description(m_resource_control_data.get_restricted_data_array_address(),
            "tag resource cache control state", maximum_tracked_resource_count * 2, 8, 2) },
        { c_wrapped_flags_allocation_description(m_last_published_deferred_resources, maximum_tracked_resource_count * 2) },
        { c_wrapped_flags_allocation_description(m_demanded_deferred_resources, maximum_tracked_resource_count * 2) },
        { c_wrapped_flags_allocation_description(m_optional_resources, maximum_tracked_resource_count * 2) },
        { c_wrapped_flags_allocation_description(m_usable_resources, maximum_tracked_resource_count * 2) },
        { c_wrapped_flags_allocation_description(m_potentially_active_resources, maximum_tracked_resource_count * 2) },
        { c_wrapped_flags_allocation_description(m_pages_ready_resources, maximum_tracked_resource_count * 2) },
        { c_wrapped_flags_allocation_description(m_pending_resources, maximum_tracked_resource_count * 2) }
    };
    c_wrapped_array_no_init<s_allocation_description_holder> list_storage;
    c_wrapped_array<s_allocation_description_holder> *list =
        new (&list_storage) c_wrapped_array<s_allocation_description_holder>(descriptions);
    allocate_list_contiguous(tracking_data_allocator, *list, "tag resource cache controller", &m_tracking_allocation_base, 0);
    s_data_array *control_data = m_resource_control_data;
    control_data->valid = 1;
    data_delete_all(control_data);
    m_last_published_deferred_resources.clear();
    m_demanded_deferred_resources.clear();
    m_optional_resources.clear();
    m_usable_resources.clear();
    m_potentially_active_resources.clear();
    m_pages_ready_resources.clear();
    m_pending_resources.clear();
    m_control_datum_info.initialize_for_new_map(this);
    m_usage_frame_index = 0;
    m_prediction_can_occur = 0;
    m_can_load_all_desired_resources = 0;
}

static __forceinline c_basic_buffer<void> tag_resource_cache_control_get_optional_page_data(
    c_tag_resource_cache_controller *controller, unsigned short definition)
{
    c_tag_resource_page_table_control_interface *table = controller->m_resource_page_table;
    s_data_array *arr = table->m_page_table->m_resource_page_data;
    s_tag_resource_page_datum *entry = &((s_tag_resource_page_datum *)arr->data)[definition];
    c_basic_buffer<void> cache_data(c_basic_buffer<void>::_uninitialized);
    memcpy(&cache_data, &entry->buffer, sizeof(cache_data));
    return cache_data;
}

extern "C" c_basic_buffer<void> tag_resource_cache_controller_resource_get_pageable_data(c_tag_resource_cache_controller *controller, long resource_handle)
{
    s_tag_resource_control_datum *datum = (s_tag_resource_control_datum *)controller->m_resource_control_data->data + (resource_handle & 0xffff);
    unsigned short definition = (unsigned short)datum->page_handle;
    c_basic_buffer<void> optional_data =
        ((datum->m_flags & FLAG(_tag_resource_control_should_have_page_data_bit)) != 0) ? tag_resource_cache_control_get_optional_page_data(controller, definition) : c_basic_buffer<void>();
    return optional_data;
}

static __forceinline bool tag_resource_cache_control_is_optional(long handle)
{
    unsigned short salt = (unsigned short)(handle >> 16);
    return (salt & 0x8000) != 0;
}
void c_tag_resource_cache_controller::orphan_unnecessary_unlocked_resources(c_tag_resource_address_cache_control_interface *address_cache_control)
{
    c_data_iterator<void> iterator;
    iterator.begin(m_resource_control_data);
    while (iterator.next()) {
        long resource_handle = iterator.get_index();
        c_tag_resource_control_datum resource = this->get_resource_control_from_handle(resource_handle);
        if (!resource.test_flag(_tag_resource_control_necessary_bit)) {
            bool required = !resource.m_is_optional && resource.test_flag(_tag_resource_control_pending_bit);
            if (!required) {
                release_resource_page_references(resource_handle, address_cache_control);
                resource_decommit(resource_handle);
            }
        }
    }
}
// @address 0x2c3918 ?adopt_necessary_resources@c_tag_resource_cache_controller@@QAAXXZ
void c_tag_resource_cache_controller::adopt_necessary_resources()
{
    c_data_iterator<void> iterator;
    iterator.begin(m_resource_control_data);
    while (iterator.next()) {
        long index = iterator.get_index();
        long optional = tag_resource_cache_control_is_optional(index);
        s_tag_resource_control_datum *datum = (s_tag_resource_control_datum *)(m_resource_control_data->data
            + (((unsigned long)index << 3) & 0x7fff8));
        if ((datum->m_flags & FLAG(_tag_resource_control_necessary_bit)) != 0) {
            if (datum->m_state == _tag_resource_control_state_unready)
                datum->m_state = _tag_resource_control_state_reserved;
        } else {
            bool should_adopt = ((unsigned char)optional == 0) && ((datum->m_flags & FLAG(_tag_resource_control_pending_bit)) != 0);
            if (should_adopt && datum->m_state == _tag_resource_control_state_unready)
                datum->m_state = _tag_resource_control_state_reserved;
        }
    }
}
// @address 0x2c4428 ?release_page_reservation@c_tag_resource_cache_controller@@AAAXJ@Z
void c_tag_resource_cache_controller::release_page_reservation(long resource_handle)
{
    long index = resource_handle & 0xffff;
    s_tag_resource_control_datum *datum = (s_tag_resource_control_datum *)(m_resource_control_data->data + (index << 3));
    int flags = datum->m_flags;
    if ((flags & FLAG(_tag_resource_control_acquired_page_reservation_bit)) != 0) {
        s_tag_resource_control_datum *res = (s_tag_resource_control_datum *)(m_resource_control_data->data + (index << 3));
        res->m_flags &= ~FLAG(_tag_resource_control_acquired_page_reservation_bit);
        unsigned short definition = (unsigned short)datum->page_handle;
        c_tag_resource_page_table *table = ((c_tag_resource_page_table_control_interface *)m_resource_page_table)->m_page_table;
        s_tag_resource_page_datum *pages = ((s_tag_resource_page_datum *)table->m_resource_page_data->data);
        s_tag_resource_page_datum *entry = (s_tag_resource_page_datum *)&pages[definition];
        short *reservation_slot = &entry->m_reservation;
        long old_reservation = (short)*reservation_slot;
        *reservation_slot = 0;
        if ((entry->m_flags & FLAG(_tag_resource_page_allocated_bit)) != 0 && old_reservation >= 2) {
            s_lruv_cache *cache = table->m_resource_page_lruv_cache.m_lruv_cache;
            s_lruv_cache_block *other_entry =
                &((s_lruv_cache_block *)((s_data_array *)cache->blocks.block_data)->data)[definition];
            other_entry->flags &= (unsigned short)~FLAG(_lruv_cache_block_always_locked_bit);
        }
    }
    long tailA = resource_handle & 0xffff;
    long tailB = resource_handle & 0xffff;
    unsigned long *bits2 = m_potentially_active_resources.m_bit_storage;
    bits2[tailA >> 5] = bits2[tailA >> 5] & ~(1 << (tailB & 31));
    unsigned long *bits4 = m_pending_resources.m_bit_storage;
    bits4[tailB >> 5] = bits4[tailB >> 5] & ~(1 << (tailA & 31));
}



// @address 0x964a8 tag_resource_control_datum_get_cache_data
extern "C" c_basic_buffer<void> *tag_resource_control_datum_get_cache_data(c_basic_buffer<void> *out, c_tag_resource_control_datum *datum)
{
    c_tag_resource_cache_controller *controller = datum->m_datum_info->m_cache_controller;
    long handle = datum->m_internal_resource_handle;
    c_basic_buffer<void> cache_storage(c_basic_buffer<void>::_uninitialized);
    c_basic_buffer<void> if_storage(c_basic_buffer<void>::_uninitialized);
    c_basic_buffer<void> *source;
    if (datum->m_is_optional) {
long salt = handle >> 16;
unsigned long index = (unsigned long)(handle ^ (salt << 16));
long external = ((((unsigned short)~salt) | 0x8000) << 16) | ((index >> 1) & 0x7fff);
        long control = ((~(external >> 16) & 0x7fff) << 16) | (((external << 1) & 0x1fffe) + 1);
        ((long (*)(c_basic_buffer<void> *, c_tag_resource_cache_controller *, long))tag_resource_cache_controller_resource_get_pageable_data)(
            &if_storage, controller, control);
        source = &if_storage;
    } else {
        source = ((c_basic_buffer<void> * (*)(c_basic_buffer<void> *, c_tag_resource_cache_controller *, long))
                tag_resource_cache_controller_resource_get_pageable_data)(&cache_storage, controller, handle);
    }
    cache_storage = *source;
    c_tag_resource_cache_file_datum_handler *handler = datum->m_resource_datum_handler;
    long external_handle = datum->m_external_resource_handle;
    unsigned long optional_offset = ((c_tag_resource_cache_file_datum_handler *)handler)->get_pageable_location_offset(external_handle);
    c_basic_buffer<void> sub(c_basic_buffer<void>::_uninitialized);
    c_basic_buffer<void> *selected;
    if (optional_offset != 0) {
        sub.m_address = (char *)cache_storage.m_address + optional_offset;
        sub.m_size = cache_storage.m_size - optional_offset;
        selected = &sub;
    } else {
        selected = &cache_storage;
    }
    *out = *selected;
    return out;
}
static __forceinline long tag_resource_cache_control_get_required_handle(const long &handle)
{
    int hi = handle >> 16;
    unsigned short salt = (unsigned short)~hi;
    long external = (0x80000000 | ((salt << 16) & 0x7fff0000)) | ((((unsigned long)handle >> 1)) & 0x7fff);
    return ((~(external >> 16) & 0x7fff) << 16) | (((external << 1) & 0x1fffe) + 1);
}

static __forceinline bool tag_resource_cache_control_page_loaded(c_tag_resource_cache_controller *controller, s_tag_resource_control_datum *datum)
{
    unsigned short definition = (unsigned short)datum->page_handle;
    c_tag_resource_page_table_control_interface *table = controller->m_resource_page_table;
    s_data_array *pages = table->m_page_table->m_resource_page_data;
    s_tag_resource_page_datum *entry = &((s_tag_resource_page_datum *)pages->data)[definition];
    return entry->m_state >= _tag_resource_page_state_valid;
}

static __forceinline bool tag_resource_cache_control_optional_bit(long handle)
{
    bool optional = (((unsigned short)(handle >> 16) & 0x8000) != 0);
    return optional;
}
static __forceinline s_tag_resource_thread_access_state tag_resource_cache_control_lookup_resource(c_tag_resource_cache_controller *controller, long handle)
{
    s_tag_resource_thread_access_state result;
    long salt = handle >> 16;
    result.acquired_access_cache = tag_resource_cache_control_optional_bit(handle);
    result.access_cache = &((s_tag_resource_control_datum *)controller->m_resource_control_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(handle)];
    return result;
}
// @address 0x95eb8 ?all_pages_loaded@c_tag_resource_cache_controller@@AAA_NJ@Z
bool c_tag_resource_cache_controller::all_pages_loaded(long resource_handle)
{
    s_tag_resource_thread_access_state resource = tag_resource_cache_control_lookup_resource(this, resource_handle);
    s_tag_resource_control_datum *datum = resource.access_cache;
    bool optional = resource.is_optional();
    bool result = true;
    if ((datum->m_flags & FLAG(_tag_resource_control_should_have_page_data_bit)) != 0) {
    if (optional != 0) {
        long required_handle = tag_resource_cache_control_get_required_handle(resource_handle);
        s_tag_resource_control_datum *required_datum = (s_tag_resource_control_datum *)(m_resource_control_data->data + ((required_handle << 3) & 0x7fff8));
        result = tag_resource_cache_control_page_loaded(this, required_datum) && tag_resource_cache_control_page_loaded(this, datum);
    } else {
        result = tag_resource_cache_control_page_loaded(this, datum);
    }
    }
    return result;
}

static __forceinline bool tag_resource_cache_control_reservation_sufficient(c_tag_resource_page_table_control_interface *pages, long handle, long reservation)
{
    return ((s_tag_resource_page_datum *)pages->m_page_table->m_resource_page_data->data)[(unsigned short)handle].m_reservation >= reservation;
}
static __forceinline void tag_resource_set_wrapped_flag(c_wrapped_flags *flags, const long &index, bool enabled)
{
    unsigned long *bits = flags->m_bit_storage;
    if (enabled)
        bits[index >> 5] |= 1 << (index & 31);
    else
        bits[index >> 5] &= ~(1 << (index & 31));
}
// @address 0x2c4258 tag_resource_cache_controller_acquire_page_reservation
extern "C" void tag_resource_cache_controller_acquire_page_reservation(c_tag_resource_cache_controller *controller, long resource_handle)
{
    c_tag_resource_control_datum resource(controller->m_optional_caching_enabled, resource_handle, &controller->m_control_datum_info,
        (s_tag_resource_control_datum *)controller->m_resource_control_data->data + (resource_handle & 0xffff),
        (c_tag_resource_cache_file_datum_handler *)controller->m_resource_datum_handler);
    if (resource.should_have_page_data())
    {
        long reservation = resource.get_desired_page_reservation();
        c_tag_resource_page_table_control_interface *pages = (c_tag_resource_page_table_control_interface *)controller->m_resource_page_table;
        long page_handle = resource.m_resource_datum->page_handle;
        if (!tag_resource_cache_control_reservation_sufficient(pages, page_handle, reservation))
            pages->set_page_reservation(page_handle, (e_tag_resource_page_reservation)reservation);
        resource.m_resource_datum->m_flags |= FLAG(_tag_resource_control_acquired_page_reservation_bit);
    }
    tag_resource_set_wrapped_flag(&controller->m_potentially_active_resources, resource.m_internal_resource_handle & 0xffff, !resource.pending());
    tag_resource_set_wrapped_flag(&controller->m_pending_resources, resource.m_internal_resource_handle & 0xffff, resource.pending());
}

static __forceinline long tag_resource_cache_controller_optional_resource_get_optional_data_snapshot(c_tag_resource_cache_controller *controller, long resource_handle)
{
    s_tag_resource_control_datum *datum = &((s_tag_resource_control_datum *)controller->m_resource_control_data->data)[(unsigned short)resource_handle];
    if ((datum->m_flags & FLAG(_tag_resource_control_should_have_page_data_bit)) != 0)
    {
        unsigned short definition = (unsigned short)datum->page_handle;
        c_tag_resource_page_table *table = controller->m_resource_page_table->m_page_table;
        long reservation = -1;
        if (((s_tag_resource_page_datum *)table->m_resource_page_data->data)[definition].m_state >= _tag_resource_page_state_valid)
            reservation = ((s_lruv_cache_block *)((s_data_array *)table->m_resource_page_lruv_cache.m_lruv_cache->blocks.block_data)->data)[definition].first_page_index;
        return reservation;
    }
    return -1;
}

static __forceinline long tag_resource_cache_control_required_handle(long external_handle)
{
    unsigned long salt = ~(external_handle >> 16) & 0x7fff;
    unsigned long absolute_index = ((external_handle & 0xffff) << 1) + 1;
    return (salt << 16) | absolute_index;
}

static __forceinline s_tag_resource_state_snapshot tag_resource_cache_control_reservation_set_required(
    s_tag_resource_state_snapshot original, long required)
{
    s_tag_resource_state_snapshot result = original;
    result.pageable_state = required;
    return result;
}
static __forceinline long tag_resource_cache_control_reservation_external_handle(long handle) { return c_tag_resource_cache_internal_handle(handle).m_external_resource_handle; }
// @address 0x97c80 tag_resource_control_datum_get_state_snapshot_slowish
extern "C" s_tag_resource_state_snapshot tag_resource_control_datum_get_state_snapshot_slowish(const c_tag_resource_control_datum *resource)
{
    s_tag_resource_state_snapshot reservations;
    reservations.truncated_resource_salt = (__int64)resource->m_external_resource_handle >> 16;
    reservations.resource_index = resource->m_external_resource_handle;
    if (resource->m_is_optional)
    {
        c_tag_resource_cache_controller *controller = resource->m_datum_info->m_cache_controller;
        reservations.optional_state = tag_resource_cache_controller_optional_resource_get_optional_data_snapshot(controller, resource->m_internal_resource_handle);
        long required_handle = tag_resource_cache_control_required_handle(tag_resource_cache_control_reservation_external_handle((resource->m_internal_resource_handle)));
        reservations = tag_resource_cache_control_reservation_set_required(
            reservations, tag_resource_cache_controller_required_resource_get_pageable_data_snapshot(controller, required_handle));
    }
    else
    {
        reservations.optional_state = -1;
        reservations.pageable_state =
            tag_resource_cache_controller_required_resource_get_pageable_data_snapshot(resource->m_datum_info->m_cache_controller, resource->m_internal_resource_handle);
    }
    return reservations;
}

// @address 0x2c4138 ?release_resource_page_references@c_tag_resource_cache_controller@@AAAXJPAVc_tag_resource_address_cache_control_interface@@@Z
void c_tag_resource_cache_controller::release_resource_page_references(
    long resource_handle, c_tag_resource_address_cache_control_interface *address_cache_control)
{
    c_tag_resource_control_datum resource(m_optional_caching_enabled, resource_handle, &m_control_datum_info,
        (s_tag_resource_control_datum *)m_resource_control_data->data + (resource_handle & 0xffff),
        (c_tag_resource_cache_file_datum_handler *)m_resource_datum_handler);
    if (resource.deferred())
    {
        if (m_last_published_deferred_resources.test(resource.get_absolute_internal_index()))
            m_last_published_deferred_resources.set(resource.get_absolute_internal_index(), false);
    }
    address_cache_control->staleify_resource_address(resource_handle);
    resource_prepare_for_unloading(resource_handle);
    resource_tear_down_references(resource_handle);
}

// @address 0x2c3360 ?prepare_for_disposal_from_old_map@c_tag_resource_cache_controller@@QAAXPAVc_tag_resource_address_cache_control_interface@@@Z
void c_tag_resource_cache_controller::prepare_for_disposal_from_old_map(c_tag_resource_address_cache_control_interface *address_cache)
{
    c_data_iterator<void> iterator;
    iterator.begin(m_resource_control_data);
    while (iterator.next()) {
        long index = iterator.get_index();
        long cache_index = index & 0xffff;
        s_tag_resource_control_datum *datum = (s_tag_resource_control_datum *)(m_resource_control_data->data + (cache_index << 3));
        unsigned char *flags = &datum->m_flags;
        datum->m_flags &= ~FLAG(_tag_resource_control_necessary_bit);
        *flags &= ~FLAG(_tag_resource_control_deferred_bit);
        datum->m_flags &= ~FLAG(_tag_resource_control_pending_bit);

        release_page_reservation(index);
        address_cache->mark_unrequired_resource(cache_index);
    }
    orphan_unnecessary_unlocked_resources(address_cache);
}

// @address 0x2c39f8 ?update_required_resources@c_tag_resource_cache_controller@@QAAXPAVc_tag_resource_address_cache_control_interface@@@Z
void c_tag_resource_cache_controller::update_required_resources(class c_tag_resource_address_cache_control_interface *address_cache_control)
{
    c_data_iterator<void> iterator;
    iterator.begin(m_resource_control_data);
    bool fixed_up = false;
    while (iterator.next()) {
        long resource_handle = iterator.get_index();
        c_tag_resource_control_datum resource(m_optional_caching_enabled, resource_handle, &m_control_datum_info,
            (s_tag_resource_control_datum *)m_resource_control_data->data + (resource_handle & 0xffff),
            (c_tag_resource_cache_file_datum_handler *)m_resource_datum_handler);
        if (resource.always_required())
            tag_resource_cache_controller_fixup_resource(this, true, resource_handle, &fixed_up, address_cache_control);
    }
}

// @address 0x2c3ae0 ?resource_prepare_for_unloading@c_tag_resource_cache_controller@@AAAXJ@Z
void c_tag_resource_cache_controller::resource_prepare_for_unloading(long resource_handle)
{
    c_tag_resource_control_datum resource = this->get_resource_control_from_handle(resource_handle);
    if (resource.m_resource_datum->m_state == _tag_resource_control_state_valid) {
        void *root = ((c_tag_resource_control_datum *)&resource)->get_root_address();
        if (!resource.test_flag(_tag_resource_control_tracked_externally_bit)) {
            c_tag_resource_cache_file_datum_handler *resource_handler = (c_tag_resource_cache_file_datum_handler *)resource.m_resource_datum_handler;
            long resource_type = resource_handler->get_resource_definition(resource.m_external_resource_handle);
            long owner = resource_handler->get_resource_owner(resource.m_external_resource_handle);
            m_resource_listener->unregister_resource(owner, resource_type, root);
        }
        tag_cache_ctl_set_state(&resource, _tag_resource_control_state_fixupped);
    }
}


static __forceinline void tag_resource_tear_down_cache_data_references(s_tag_resource_fixup_setup *fixup_setup)
{
    if (fixup_setup->control_data.m_size != 0) {
        c_basic_buffer<void> data_to_fixup = fixup_setup->control_data;
        long fixup_count = fixup_setup->control_data_fixups.count();
        if (fixup_count > 0) {
            const s_tag_resource_fixup_location *fixup = fixup_setup->control_data_fixups.begin();
            unsigned long remaining = (unsigned long)fixup_count;
            do {
                *data_to_fixup.get_as_type_from_offset<unsigned long>(fixup->address_offset) = 0;
                fixup++;
                remaining--;
            } while (remaining != 0);
        }
    }
}

static __forceinline c_basic_buffer<void> tag_resource_cache_fetch_data(c_tag_resource_control_datum *resource)
{
    c_basic_buffer<void> data(c_basic_buffer<void>::_uninitialized);
    tag_resource_control_datum_get_cache_data(&data, resource);
    return data;
}
static __forceinline c_tag_resource_control_datum tag_resource_cache_control_get_resource(
    c_tag_resource_cache_controller *const &controller, const long &handle)
{
    s_tag_resource_control_datum *datum = &((s_tag_resource_control_datum *)controller->m_resource_control_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(handle)];
    return c_tag_resource_control_datum(controller->m_optional_caching_enabled, handle, &controller->m_control_datum_info,
        datum, (c_tag_resource_cache_file_datum_handler *)controller->m_resource_datum_handler);
}
static __forceinline void tag_resource_cache_control_unpin_resource_pages(c_tag_resource_cache_controller *controller, long resource_handle)
{
    c_tag_resource_control_datum resource = tag_resource_cache_control_get_resource(controller, resource_handle);
    const unsigned long &flags = resource.m_resource_datum->m_flags;
    if ((flags & FLAG(_tag_resource_control_should_have_page_data_bit)) != 0) {
        c_tag_resource_page_table_control_interface *pages = (c_tag_resource_page_table_control_interface *)controller->m_resource_page_table;
        if (resource.m_is_optional) {
            long required_index = (resource.m_external_resource_handle << 1) + 1;
            s_tag_resource_control_datum *required_datum =
                (s_tag_resource_control_datum *)(controller->m_resource_control_data->data + ((required_index << 3) & 0x7fff8));
            pages->unpin_page(required_datum->page_handle);
            ((c_tag_resource_page_table_control_interface *)controller->m_resource_page_table)->unpin_page(resource.m_resource_datum->page_handle);
        }
        else
            ((c_tag_resource_page_table_control_interface *)controller->m_resource_page_table)->unpin_page(resource.m_resource_datum->page_handle);
    }
}
// @address 0x2c3c20 ?resource_tear_down_references@c_tag_resource_cache_controller@@AAAXJ@Z
void c_tag_resource_cache_controller::resource_tear_down_references(long resource_handle)
{
    long resource_handle_loc = resource_handle;
    if (resource_handle_loc != -1) {
        c_tag_resource_control_datum resource = tag_resource_cache_control_get_resource(this, resource_handle_loc);
        c_tag_resource_cache_file_datum_handler *handler = (c_tag_resource_cache_file_datum_handler *)resource.m_resource_datum_handler;
        long external_handle = resource.m_external_resource_handle;
        bool optional = resource.m_is_optional;
        if (resource.m_resource_datum->m_state == _tag_resource_control_state_fixupped) {
            if ((resource.m_resource_datum->m_flags & FLAG(_tag_resource_control_tracked_externally_bit)) == 0) {
                s_tag_resource_interop_fixup_setup interop_setup = {
                    handler->get_control_data(external_handle, optional),
                    tag_resource_cache_fetch_data(&resource),
                    resource.try_to_get_optional_data(),
                    handler->get_interop_buffer(external_handle, optional),
                    handler->get_interop_locations(external_handle) };
                tag_resource_teardown_interops(&interop_setup);
                s_tag_resource_fixup_setup fixup_setup = {
                    handler->get_control_data(external_handle, optional),
                    tag_resource_cache_fetch_data(&resource),
                    handler->get_control_fixups(external_handle) };
                tag_resource_tear_down_cache_data_references(&fixup_setup);
            }
            {
                long old_state = resource.m_resource_datum->m_state;
                resource.m_resource_datum->m_state = _tag_resource_control_state_ready_to_fixup;
                resource.m_datum_info->m_cache_controller->record_new_resource_state(resource.m_internal_resource_handle, old_state, _tag_resource_control_state_ready_to_fixup);
            }
            tag_resource_cache_control_unpin_resource_pages(this, resource_handle_loc);
            {
                short old_state = resource.m_resource_datum->m_state;
                resource.m_resource_datum->m_state = _tag_resource_control_state_reserved;
                resource.m_datum_info->m_cache_controller->record_new_resource_state(resource.m_internal_resource_handle, old_state, _tag_resource_control_state_reserved);
            }
        }
    }
}

static __forceinline long tag_resource_cache_control_internal_handle_from_external(long external)
{
    return ((~(external >> 16) & 0x7fff) << 16) | (((external << 1) & 0x1fffe) + 1);
}
static __forceinline void tag_resource_cache_control_pin_resource_pages(
    c_tag_resource_cache_controller *controller, long handle, s_tag_resource_control_datum *datum_data)
{
    c_tag_resource_control_datum resource = tag_resource_cache_control_get_resource(controller, handle);
    if (resource.m_is_optional) {
        long required_handle = tag_resource_cache_control_internal_handle_from_external(resource.m_external_resource_handle);
        s_tag_resource_control_datum *required_datum = (s_tag_resource_control_datum *)controller->m_resource_control_data->data + (required_handle & 0xffff);
        ((c_tag_resource_page_table_control_interface *)controller->m_resource_page_table)->pin_page(required_datum->page_handle);
        ((c_tag_resource_page_table_control_interface *)controller->m_resource_page_table)->pin_page(datum_data->page_handle);
    } else {
        ((c_tag_resource_page_table_control_interface *)controller->m_resource_page_table)->pin_page(datum_data->page_handle);
    }
}
static __forceinline void tag_resource_cache_control_rebuild_set_state(c_tag_resource_control_datum *resource, s_tag_resource_control_datum *datum_data)
{
    long old_state = datum_data->m_state;
    datum_data->m_state = _tag_resource_control_state_fixupped;
    if (old_state < 3)
        return;
    if (old_state > _tag_resource_control_state_fixupped)
    {
        if (old_state == _tag_resource_control_state_valid)
        {
            long index = resource->m_internal_resource_handle & 0xffff;
            long word = index >> 5;
            long shift = index & 31;
            long mask = 1 << shift;
            c_tag_resource_cache_controller *controller = resource->m_datum_info->m_cache_controller;
            unsigned long *bits = controller->m_usable_resources.m_bit_storage;
            bits[word] &= ~mask;
        }
    }
}
// @address 0x96140 ?resource_rebuild_references@c_tag_resource_cache_controller@@AAA_NJ@Z
bool c_tag_resource_cache_controller::resource_rebuild_references(long resource_handle)
{
    if (resource_handle != -1) {
        bool cache_enabled = m_optional_caching_enabled;
        s_tag_resource_control_datum *datum_data = (s_tag_resource_control_datum *)m_resource_control_data->data + (resource_handle & 0xffff);
        c_tag_resource_control_datum resource(cache_enabled, resource_handle, &m_control_datum_info, datum_data,
            (c_tag_resource_cache_file_datum_handler *)m_resource_datum_handler);
        if (datum_data->m_state == _tag_resource_control_state_ready_to_fixup) {
            if (datum_data->m_flags & FLAG(_tag_resource_control_should_have_page_data_bit))
                tag_resource_cache_control_pin_resource_pages(this, resource_handle, datum_data);
            if (!(datum_data->m_flags & FLAG(_tag_resource_control_tracked_externally_bit))) {
                c_tag_resource_cache_file_datum_handler *handler = (c_tag_resource_cache_file_datum_handler *)resource.m_resource_datum_handler;
                s_tag_resource_fixup_setup fixup_setup = {
                    handler->get_control_data(resource.m_external_resource_handle, resource.m_is_optional),
                    tag_resource_cache_fetch_data(&resource),
                    handler->get_control_fixups(resource.m_external_resource_handle) };
                if (resource.m_is_optional) {
                    c_basic_buffer<void> optional_data = resource.get_optional_data();
                    tag_resource_fixup_cache_data_references(&fixup_setup, &optional_data);
                } else {
                    tag_resource_fixup_cache_data_references(&fixup_setup, 0);
                }
                s_tag_resource_interop_fixup_setup interop_setup = {
                    handler->get_control_data(resource.m_external_resource_handle, resource.m_is_optional),
                    tag_resource_cache_fetch_data(&resource),
                    resource.try_to_get_optional_data(),
                    handler->get_interop_buffer(resource.m_external_resource_handle, resource.m_is_optional),
                    handler->get_interop_locations(resource.m_external_resource_handle) };
                tag_resource_fixup_interops(&interop_setup);
            }
            tag_resource_cache_control_rebuild_set_state(&resource, datum_data);
        }
    }
    return false;
}



static __forceinline bool tag_resource_cache_register_resource(
    c_tag_resource_cache_controller *controller, const c_tag_resource_control_datum &resource, void *root)
{
    c_tag_resource_cache_file_datum_handler *file_handler = (c_tag_resource_cache_file_datum_handler *)resource.m_resource_datum_handler;
    long resource_type = file_handler->get_resource_definition(resource.m_external_resource_handle);
    long owner = file_handler->get_resource_owner(resource.m_external_resource_handle);
    return controller->m_resource_listener->register_resource(owner, resource_type, root);
}

// @address 0x95fd8 ?resource_update_state_to_valid@c_tag_resource_cache_controller@@AAAXJ@Z
void c_tag_resource_cache_controller::resource_update_state_to_valid(long resource_handle)
{
    c_tag_resource_control_datum resource(m_optional_caching_enabled, resource_handle, &m_control_datum_info,
        (s_tag_resource_control_datum *)m_resource_control_data->data + (resource_handle & 0xffff),
        (c_tag_resource_cache_file_datum_handler *)m_resource_datum_handler);
    if ((resource.m_resource_datum->m_flags & FLAG(_tag_resource_control_failed_in_registration_bit)) != 0)
        return;
    if (resource.m_resource_datum->m_state == _tag_resource_control_state_ready_to_fixup)
        resource_rebuild_references(resource_handle);
    if (resource.m_resource_datum->m_state != _tag_resource_control_state_fixupped)
        return;
    void *root = resource.get_root_address();
    bool valid = (resource.m_resource_datum->m_flags & FLAG(_tag_resource_control_tracked_externally_bit)) != 0 || tag_resource_cache_register_resource(this, resource, root);
    if (valid) {
        resource.set_state(_tag_resource_control_state_valid);
        return;
    }
    resource_decommit(resource_handle);
    resource.m_resource_datum->m_flags |= FLAG(_tag_resource_control_failed_in_registration_bit);
}

static __forceinline bool tag_resource_cache_control_valid_state(const c_tag_resource_control_datum *resource)
{
    return resource->m_resource_datum->m_state >= _tag_resource_control_state_valid;
}

// @address 0x95c20 tag_resource_cache_controller_fixup_resource
extern "C" void tag_resource_cache_controller_fixup_resource(c_tag_resource_cache_controller *controller, bool is_demanded, long resource_handle,
    bool *out_state_change, c_tag_resource_address_cache_control_interface *address_cache_control)
{
    c_tag_resource_control_datum resource(controller->m_optional_caching_enabled, resource_handle, &controller->m_control_datum_info,
        (s_tag_resource_control_datum *)controller->m_resource_control_data->data + (resource_handle & 0xffff),
        (c_tag_resource_cache_file_datum_handler *)controller->m_resource_datum_handler);
    if (is_demanded)
    {
        if (resource.m_resource_datum->m_state == _tag_resource_control_state_reserved && c_tag_resource_cache_controller::_symfix_all_pages_loaded(controller, resource_handle))
            resource.m_resource_datum->m_state = _tag_resource_control_state_ready_to_fixup;
        if (resource.m_resource_datum->m_state == _tag_resource_control_state_ready_to_fixup || resource.m_resource_datum->m_state == _tag_resource_control_state_fixupped)
            c_tag_resource_cache_controller::_symfix_resource_update_state_to_valid(controller, resource_handle);
        if (tag_resource_cache_control_valid_state(&resource) && !resource.pending())
        {
            bool was_published = address_cache_control->resource_address_published(resource_handle);
            if (resource.deferred())
                controller->m_last_published_deferred_resources.set(resource.get_absolute_internal_index(), true);
            resource.get_root_address();
            s_tag_resource_state_snapshot address = tag_resource_control_datum_get_state_snapshot_slowish((const c_tag_resource_control_datum *)&resource);
            address_cache_control->publish_resource_address(resource_handle, address);
            if (!was_published)
                *out_state_change = true;
        }
    }
    else if (resource.deferred())
    {
        bool was_published = address_cache_control->resource_address_published(resource_handle);
        controller->m_last_published_deferred_resources.set(resource.get_absolute_internal_index(), false);
        address_cache_control->staleify_resource_address(resource_handle);
        if (was_published)
            *out_state_change = true;
    }
}

// fixup_available_and_necessary_resources: unfix tracked resources that are published but no
// longer needed, publish the needed ones that are not, fix up pending resources that became
// available, then scan for any remaining published/needed mismatch (its ASSERT is stripped in
// release, leaving only the scan).
// @address 0x957a8 tag_resource_cache_controller_fixup_available_and_necessary_resources
extern "C" void tag_resource_cache_controller_fixup_available_and_necessary_resources(
    c_tag_resource_cache_controller *controller, bool *out_state_change, c_tag_resource_address_cache_control_interface *address_cache_control)
{
    const c_wrapped_flags &published_flags = address_cache_control->m_address_cache->m_ready_resource_addresses;
    const c_wrapped_flags &available_flags = controller->m_pages_ready_resources;
    const c_wrapped_flags &desired_flags = controller->m_demanded_deferred_resources;
    const c_wrapped_flags &optional_flags = controller->m_optional_resources;
    {
        c_bit_vector_operand tracked(optional_flags);
        c_bit_vector_operand published(published_flags);
        c_bit_vector_operand desired(desired_flags);
        c_bit_vector_operand available(available_flags);
        c_tag_resource_published_unneeded_expression expression(
            c_bit_vector_and<c_bit_vector_operand, c_bit_vector_operand>(tracked, published),
            c_tag_resource_needed_expression(c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>(desired,
                controller->m_can_load_all_desired_resources), available));
        c_bit_vector_operator_iterator iterator(controller->m_resource_control_data->count);
        long absolute_index;
        while (iterator.next(expression, &absolute_index))
        {
            bool fixed_up = false;
            tag_resource_cache_controller_fixup_resource(controller, false,
                datum_absolute_index_to_index(controller->m_resource_control_data, absolute_index), &fixed_up,
                address_cache_control);
            *out_state_change = *out_state_change || fixed_up;
        }
    }
    {
        c_bit_vector_operand tracked(optional_flags);
        c_bit_vector_operand published(published_flags);
        c_bit_vector_operand desired(desired_flags);
        c_bit_vector_operand available(available_flags);
        c_tag_resource_unpublished_needed_expression expression(
            c_bit_vector_and<c_bit_vector_and<c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>, c_bit_vector_not<c_bit_vector_operand> >,
                c_bit_vector_operand>(
                c_bit_vector_and<c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>, c_bit_vector_not<c_bit_vector_operand> >(
                    c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>(desired, controller->m_can_load_all_desired_resources), published),
                available),
            tracked);
        c_bit_vector_operator_iterator iterator(controller->m_resource_control_data->count);
        long absolute_index;
        while (iterator.next(expression, &absolute_index))
        {
            bool fixed_up = false;
            tag_resource_cache_controller_fixup_resource(controller, true,
                datum_absolute_index_to_index(controller->m_resource_control_data, absolute_index), &fixed_up,
                address_cache_control);
            *out_state_change = *out_state_change || fixed_up;
        }
    }
    {
        c_bit_vector_operand requested(controller->m_usable_resources);
        c_bit_vector_operand pending(controller->m_pending_resources);
        c_bit_vector_operand available(available_flags);
        c_tag_resource_available_unrequested_expression expression(
            c_bit_vector_and<c_bit_vector_operand, c_bit_vector_not<c_bit_vector_operand> >(pending, requested),
            available);
        c_bit_vector_operator_iterator iterator(controller->m_resource_control_data->count);
        long absolute_index;
        while (iterator.next(expression, &absolute_index))
        {
            bool fixed_up = false;
            tag_resource_cache_controller_fixup_resource(controller, true,
                datum_absolute_index_to_index(controller->m_resource_control_data, absolute_index), &fixed_up,
                address_cache_control);
        }
    }
    {
        c_bit_vector_operand available(available_flags);
        c_bit_vector_operand tracked(optional_flags);
        c_bit_vector_operand published(published_flags);
        c_bit_vector_operand desired(desired_flags);
        c_tag_resource_mispublished_expression expression(tracked,
            c_bit_vector_xor<c_bit_vector_operand, c_tag_resource_needed_expression>(published,
                c_tag_resource_needed_expression(c_bit_vector_or<c_bit_vector_operand, c_bit_vector_constant>(desired,
                    controller->m_can_load_all_desired_resources), available)));
        c_bit_vector_operator_iterator iterator(controller->m_resource_control_data->count);
        long absolute_index;
        iterator.next(expression, &absolute_index);
    }
}


// @address 0x2c3430 tag_resource_cache_controller_mark_necessary_resources
extern "C" void tag_resource_cache_controller_mark_necessary_resources(c_tag_resource_cache_controller *controller,
    c_tag_resource_runtime_active_set *zone_set_resource_set, c_tag_resource_address_cache_control_interface *address_cache_control, bool *out_memory_state_change)
{
    c_data_iterator<void> iterator;
    iterator.begin(controller->m_resource_control_data);
    bool new_resources = false;
    while (iterator.next())
    {
        long resource_handle = iterator.get_index();
        c_tag_resource_control_datum resource = tag_resource_cache_control_get_resource(controller, resource_handle);
        bool was_necessary = resource.test_flag(_tag_resource_control_necessary_bit);
        bool was_unneeded = resource.test_flag(_tag_resource_control_pending_bit);
        unsigned char *flags = &resource.m_resource_datum->m_flags;
        *flags &= ~FLAG(_tag_resource_control_necessary_bit);
        resource.set_flag(_tag_resource_control_deferred_bit, false);
        resource.set_flag(_tag_resource_control_pending_bit, false);
        long external_handle = resource.m_external_resource_handle;
        long owner = resource.m_resource_datum_handler->get_resource_owner(external_handle);
        bool necessary = zone_set_resource_set->is_resource_required(owner, external_handle);
        bool deferred = zone_set_resource_set->is_resource_deferred(owner, external_handle);
        bool unneeded = zone_set_resource_set->is_resource_pending(owner, external_handle);
        resource.set_flag(_tag_resource_control_necessary_bit, necessary);
        resource.set_flag(_tag_resource_control_deferred_bit, deferred);
        resource.set_flag(_tag_resource_control_pending_bit, resource.should_have_page_data() && unneeded);
        if (resource.should_have_page_data() && !was_necessary && !was_unneeded && (necessary || unneeded))
            new_resources = true;
        if (resource.pending())
        {
            address_cache_control->staleify_resource_address(resource_handle);
            tag_resource_cache_controller_acquire_page_reservation(controller, resource_handle);
        }
        else if (resource.deferred())
        {
            tag_resource_cache_controller_acquire_page_reservation(controller, resource_handle);
        }
        else if (resource.active())
        {
            tag_resource_cache_controller_acquire_page_reservation(controller, resource_handle);
        }
        else
        {
            address_cache_control->staleify_resource_address(resource_handle);
            c_wrapped_flags tracking_bits;
            tracking_bits.m_bit_storage = controller->m_last_published_deferred_resources.m_bit_storage;
            tracking_bits.m_bit_count = controller->m_last_published_deferred_resources.m_bit_count;
            if (tracking_bits.test(resource.get_absolute_internal_index()))
                tracking_bits.set(resource.get_absolute_internal_index(), false);
            c_tag_resource_cache_controller::_symfix_release_page_reservation(controller, resource_handle);
        }
        if (resource.always_required())
            address_cache_control->m_address_cache->m_required_resource_addresses.set(resource.get_absolute_internal_index(), true);
        else
            address_cache_control->mark_unrequired_resource(resource.get_absolute_internal_index());
    }
    *out_memory_state_change = new_resources;
}
