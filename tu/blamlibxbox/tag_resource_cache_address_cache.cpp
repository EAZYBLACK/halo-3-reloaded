// blamlibxbox/tag_resource_cache_address_cache.obj: from the records 0x880c0 0x2aeef0 0x2af1e8 0x2af2b8 0x2af2d0 0x2af388
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x980c0 ?populate_access_cache@c_tag_resource_address_cache@@QAAXPAVc_tag_resource_cache_file_access_cache@@_N@Z
// @address 0x2c4ac0 ?initialize_resource_address@c_tag_resource_address_cache@@QAAXJPAX@Z
// @address 0x2c4b90 ?get_unaligned_size@?$c_wrapped_array_allocation_description@Us_cached_resource_state@@@@UBAKXZ
// @address 0x2c4ba8 ?assign_storage@?$c_wrapped_array_allocation_description@Us_cached_resource_state@@@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
// @address 0x2c4c60 ?assign_storage@?$c_wrapped_array_allocation_description@Us_published_resources_state@c_tag_resource_address_cache@@@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "cache/tag_resource_cache_internal_handle.h"
#include "cache/tag_resource_cache_address_cache.h"
#include "memory/data.h"
#include "memory/raw_storage_buffer.h"
#include "memory/allocation_description.h"
#include "memory/basic_buffer.h"
#include "cache/tag_resource_cache_address_cache_allocation.h"
#include "memory/wrapped_flags.h"
#include <xutility>
#include <new>
#include "game/cached_resource_state_types.h"

#include "memory/wrapped_array_allocation_description.h"
template <>
unsigned long c_wrapped_array_allocation_description<s_cached_resource_state>::get_unaligned_size() const {
    return m_element_count * sizeof(s_cached_resource_state) + __alignof(s_cached_resource_state) - 1;
}
template <>
void c_wrapped_array_allocation_description<s_cached_resource_state>::assign_storage(c_raw_storage_buffer_iterator &iterator) const {
    iterator.set_wrapped_array<s_cached_resource_state>(*m_wrapped_array, m_element_count);
}
template <>
void c_wrapped_array_allocation_description<c_tag_resource_address_cache::s_published_resources_state>::assign_storage(
    c_raw_storage_buffer_iterator &iterator) const
{
    iterator.set_wrapped_array<c_tag_resource_address_cache::s_published_resources_state>(*m_wrapped_array, m_element_count);
}

static __forceinline bool tag_resource_cache_handle_is_optional(long cache_resource_handle)
{
    return c_tag_resource_cache_internal_handle(cache_resource_handle).m_is_optional;
}

static __forceinline long tag_resource_cache_handle_get_external_handle(long cache_resource_handle)
{
    return c_tag_resource_cache_internal_handle(cache_resource_handle).m_external_resource_handle;
}

typedef char tag_resource_cache_file_access_cache_size[(sizeof(void *) != 4 || sizeof(c_tag_resource_cache_file_access_cache) == 0x28) ? 1 : -1];

__forceinline void c_wrapped_flags::set_bits(c_basic_buffer<void> storage, unsigned long max_bit_count)
{
    set_bits(storage.get_buffer(), max_bit_count);
}

template <typename T>
static __forceinline void tag_resource_cache_address_cache_fill_array(c_wrapped_array<T> *array, const T &value)
{
    std::fill(array->begin(), array->end(), value);
}

extern "C" {
// @address 0x41c80 k_tag_resource_address_cache_name
// @rdata 0x82041c80..0x82041c9c
const char k_tag_resource_address_cache_name[28] = "tag resource address cache";
// @rdata-end
}

// @address 0x2b7c20 ?get_unaligned_size@c_buffer_allocation_description@@UBAKXZ
// @address 0x2b7c50 ?assign_storage@c_buffer_allocation_description@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
// @address 0x2b7c90 ?get_unaligned_size@c_wrapped_flags_allocation_description@@UBAKXZ
// @address 0x2b7ca8 ?assign_storage@c_wrapped_flags_allocation_description@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
// @address 0x2c4bf8 ?get_unaligned_size@?$c_wrapped_array_allocation_description@_J@@UBAKXZ
// @address 0x2c4c08 ?assign_storage@?$c_wrapped_array_allocation_description@_J@@UBAXAAVc_raw_storage_buffer_iterator@@@Z
// @address 0x2c4c50 ?get_unaligned_size@?$c_wrapped_array_allocation_description@Us_published_resources_state@c_tag_resource_address_cache@@@@UBAKXZ

void c_tag_resource_address_cache::initialize_resource_address(long resource_handle, void *address)
{
    long external_handle = tag_resource_cache_handle_get_external_handle(resource_handle);
    long index = (unsigned short)external_handle;
    if (tag_resource_cache_handle_is_optional(resource_handle))
        { s_cached_resource_state *s = m_cached_access_datums.begin() + index; s->optional_address = address; }
    else
        { s_cached_resource_state *s = m_cached_access_datums.begin() + index; s->required_address = address; }
    { s_cached_resource_state *s = m_cached_access_datums.begin() + index; s->external_handle = external_handle; }
}

// Callers always pass false for required_only.
void c_tag_resource_address_cache::populate_access_cache(c_tag_resource_cache_file_access_cache *access_cache, bool do_not_publish_optional)
{
    tag_resource_cache_address_cache_fill_array<void *>(&access_cache->m_cached_resources, 0);
    tag_resource_cache_address_cache_fill_array<long>(&access_cache->m_cached_resource_handles, -1);
    tag_resource_cache_address_cache_fill_array<__int64>(&access_cache->m_cached_resource_snapshots, -1);
    tag_resource_cache_address_cache_fill_array<unsigned long>(&access_cache->m_resource_access_flags, 0);

    s_published_resources_state *published_state = find_or_add_cached_published_state(access_cache);
    bool &published = published_state->active;
    published = true;
    published_state->locked_resources.clear();
    published_state->published_required_resources.clear();
    published_state->locked_pages.clear();

    for (s_cached_resource_state *state = m_cached_access_datums.begin(), *states_end = m_cached_access_datums.end(); state < states_end; state++)
    {
        // match: 0x980c0: the _rotl(x, 0) handle test keeps the or of the published flags as or r27,r10,r27
        bool resource_is_valid = (long)_rotl(state->external_handle, 0) != NONE;
        if (!resource_is_valid)
            continue;

        long handle = state->external_handle;
        long optional_handle = tag_resource_cache_make_internal_handle(state->external_handle, true);
        long required_handle = tag_resource_cache_make_internal_handle(state->external_handle, false);
        bool optional_available = is_resource_address_available(optional_handle);
        if (optional_available)
        {
            long required_index = (unsigned short)required_handle;
            long optional_index = (unsigned short)optional_handle;
            published_state->mark_required(required_index);
            published_state->locked_resources.set(optional_index, true);
            access_cache->set_resource(state->external_handle, state->optional_address, m_cached_resource_snapshots.begin()[optional_index]);
        }
        else if (is_resource_address_available(required_handle))
        {
            unsigned long required_index = (unsigned short)required_handle;
            published_state->mark_required(required_index);
            access_cache->set_resource(state->external_handle, state->required_address, m_cached_resource_snapshots.begin()[required_index]);
        }

        if (optional_available)
            access_cache->set_resource_flag(handle, _tag_resource_access_state_optional_data_available_bit);
        if (is_external_resource_demanded(handle))
            access_cache->set_resource_flag(handle, _tag_resource_access_state_demanded_bit);
    }
}


// @address 0x2c47c8
void c_tag_resource_address_cache::initialize_for_new_map(
    unsigned long maximum_tracked_resource_count, unsigned long maximum_tracked_page_count, unsigned long maximum_published_states_count, c_allocation_base *allocator)
{
    unsigned long internal_count = maximum_tracked_resource_count * 2;
    m_allocator = allocator;
    c_basic_buffer<void> published_bits;
    c_basic_buffer<void> published_pages;
    s_allocation_description_holder descriptions[] = {
        { c_wrapped_array_allocation_description<s_cached_resource_state>(m_cached_access_datums, maximum_tracked_resource_count) },
        { c_wrapped_array_allocation_description<__int64>(m_cached_resource_snapshots, internal_count) },
        { c_wrapped_array_allocation_description<c_tag_resource_address_cache::s_published_resources_state>(m_published_resources_states, maximum_published_states_count) },
        { c_buffer_allocation_description(published_bits, internal_count * maximum_published_states_count * 2, 2) },
        { c_buffer_allocation_description(published_pages, maximum_tracked_page_count * maximum_published_states_count, 2) },
        { c_wrapped_flags_allocation_description(m_ready_resource_addresses, internal_count) },
        { c_wrapped_flags_allocation_description(m_required_resource_addresses, internal_count) },
        { c_wrapped_flags_allocation_description(m_demanded_external_resources, maximum_tracked_resource_count) }
    };
    c_wrapped_array_no_init<s_allocation_description_holder> list_storage;
    c_wrapped_array<s_allocation_description_holder> *list = new (&list_storage) c_wrapped_array<s_allocation_description_holder>(descriptions);
    allocate_list_contiguous(allocator, *list, k_tag_resource_address_cache_name, &m_allocation_start, 0);

    unsigned long state_bytes = ((internal_count + 31) >> 5) * sizeof(unsigned long);
    unsigned long page_bytes = ((maximum_tracked_page_count + 31) >> 5) * sizeof(unsigned long);
    for (unsigned long index = 0; index < maximum_published_states_count; index++)
    {
        m_published_resources_states.begin()[index].access_cache = 0;
        m_published_resources_states.begin()[index].active = false;
        m_published_resources_states.begin()[index].locked_resources.set_bits(c_basic_buffer<void>(published_bits, index * 2 * state_bytes, state_bytes), internal_count);
        m_published_resources_states.begin()[index].published_required_resources.set_bits(
            c_basic_buffer<void>(published_bits, (index * 2 + 1) * state_bytes, state_bytes), internal_count);
        m_published_resources_states.begin()[index].locked_pages.set_bits(c_basic_buffer<void>(published_pages, index * page_bytes, page_bytes), maximum_tracked_page_count);
    }
    m_ready_resource_addresses.clear();
    m_required_resource_addresses.clear();
    m_demanded_external_resources.clear();
    s_cached_resource_state empty_state = { NONE, 0, 0 };
    tag_resource_cache_address_cache_fill_array(&m_cached_access_datums, empty_state);
    tag_resource_cache_address_cache_fill_array<__int64>(&m_cached_resource_snapshots, -1);
    m_controller_interface.m_address_cache = this;
}
