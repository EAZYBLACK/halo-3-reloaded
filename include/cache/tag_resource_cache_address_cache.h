#ifndef CACHE_TAG_RESOURCE_CACHE_ADDRESS_CACHE_H
#define CACHE_TAG_RESOURCE_CACHE_ADDRESS_CACHE_H
#include "cache/tag_resource_cache_thread_lock.h"
#include "memory/wrapped_flags.h"
#include "game/cached_resource_state_types.h"

enum e_tag_resource_access_state_bit
{
    _tag_resource_access_state_optional_data_available_bit = 0,
    _tag_resource_access_state_demanded_bit
};
class c_allocation_base;
class c_tag_resource_address_cache;

// Everything about a loaded resource's state in one number, so a reader can tell whether it changed.
struct s_tag_resource_state_snapshot
{
    union {
        struct {
            unsigned __int64 pageable_state : 17;
            unsigned __int64 optional_state : 17;
            unsigned __int64 resource_index : 15;
            unsigned __int64 truncated_resource_salt : 15;
        };
        __int64 encoded;
    };
};
typedef char tag_resource_state_snapshot_size[(sizeof(s_tag_resource_state_snapshot) == 8) ? 1 : -1];

// What the cache controller may do to the table of resource addresses.
class c_tag_resource_address_cache_control_interface
{
public:
    __forceinline bool resource_address_published(long resource_handle);
    __forceinline void publish_resource_address(long resource_handle, s_tag_resource_state_snapshot address);
    __forceinline void mark_unrequired_resource(long internal_resource_handle);
    __forceinline void mark_demanded_resource(long external_resource_handle);
    __forceinline void staleify_resource_address(long resource_handle);

    c_tag_resource_address_cache *m_address_cache;
};

class c_tag_resource_address_cache
{
public:
    struct s_published_resources_state
    {
        __forceinline void mark_required(const long &index)
        {
            unsigned long mask = (1UL << (index & 31));
            published_required_resources.set_bits(index, mask);
            locked_resources.set_bits(index, mask);
        }

        const c_tag_resource_cache_file_access_cache *access_cache;
        c_wrapped_flags locked_resources;
        c_wrapped_flags published_required_resources;
        c_wrapped_flags locked_pages;
        bool active;
    };
    __forceinline c_tag_resource_address_cache() {}
    void dispose_resource_address(long resource_handle, void *resource_address);
    __forceinline void purge_access_cache(c_tag_resource_cache_file_access_cache *access_cache) { find_cached_published_state(access_cache)->active = false; }
    void initialize_for_new_map(unsigned long maximum_tracked_resource_count, unsigned long maximum_tracked_page_count, unsigned long maximum_published_states_count, c_allocation_base *allocator);
    void initialize_resource_address(long resource_handle, void *address);
    void populate_access_cache(c_tag_resource_cache_file_access_cache *access_cache, bool do_not_publish_optional);
    __forceinline s_published_resources_state *find_cached_published_state(const c_tag_resource_cache_file_access_cache *access_cache)
    {
        s_published_resources_state *result = 0;
        for (long index = 0; index < m_published_resources_states.count(); index++)
        {
            s_published_resources_state *state = &m_published_resources_states.begin()[index];
            if (state->access_cache == access_cache)
            {
                result = state;
                break;
            }
        }
        return result;
    }
    __forceinline s_published_resources_state *find_or_add_cached_published_state(const c_tag_resource_cache_file_access_cache *access_cache)
    {
        s_published_resources_state *state = find_cached_published_state(access_cache);
        if (!state)
        {
            state = find_cached_published_state(0);
            state->access_cache = access_cache;
        }
        return state;
    }
    __forceinline bool is_resource_address_available(long internal_handle) const
    {
        return m_ready_resource_addresses.test((unsigned short)internal_handle);
    }
    __forceinline bool is_external_resource_demanded(long external_resource_handle) const
    {
        return m_demanded_external_resources.test((unsigned short)external_resource_handle);
    }

    c_tag_resource_address_cache_control_interface m_controller_interface;
    c_wrapped_array<s_cached_resource_state> m_cached_access_datums;
    c_wrapped_array<__int64> m_cached_resource_snapshots;
    c_wrapped_flags m_ready_resource_addresses;
    c_wrapped_flags m_required_resource_addresses;
    c_wrapped_flags m_demanded_external_resources;
    // Constructed but never allocated or tested: March has only three flag sets
    // and no shipped-code reference touches this one, so its Bungie name is lost.
    c_wrapped_flags m_demanded_pages;
    c_wrapped_array<s_published_resources_state> m_published_resources_states;
    void *m_allocation_start;
    c_allocation_base *m_allocator;
};

__forceinline bool c_tag_resource_address_cache_control_interface::resource_address_published(long resource_handle)
{
    return m_address_cache->m_ready_resource_addresses.test(resource_handle & 0xffff);
}
__forceinline void c_tag_resource_address_cache_control_interface::publish_resource_address(long resource_handle, s_tag_resource_state_snapshot address)
{
    c_tag_resource_address_cache *cache = m_address_cache;
    long index = resource_handle & 0xffff;
    cache->m_ready_resource_addresses.set(index, true);
    cache->m_cached_resource_snapshots[index] = address.encoded;
}
__forceinline void c_tag_resource_address_cache_control_interface::mark_unrequired_resource(long internal_resource_handle)
{
    unsigned long *bits = m_address_cache->m_required_resource_addresses.m_bit_storage;
    long word_index = internal_resource_handle >> 5;
    bits[word_index] &= ~(1 << (internal_resource_handle & 31));
}
__forceinline void c_tag_resource_address_cache_control_interface::mark_demanded_resource(long external_resource_handle)
{
    m_address_cache->m_demanded_external_resources.set((unsigned short)external_resource_handle, true);
}
__forceinline void c_tag_resource_address_cache_control_interface::staleify_resource_address(long resource_handle)
{
    c_tag_resource_address_cache *cache = m_address_cache;
    long index = resource_handle & 0xffff;
    cache->m_ready_resource_addresses.set(index, false);
    cache->m_cached_resource_snapshots[index] = -1;
}
#endif
