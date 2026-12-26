// blamlibxbox/tag_resource_cache_external_access.obj: from the records 0x85070 0x850d0 0x855f0 0x87dd8 0x87f58 0x88058 0x140aa8 0x140c38 0x140d00 0x1afc20 0x21c7f0 0x21c970 0x21cb40 0x21cbb8 0x21cc40 0x21cca0 0x21cd60 0x21cd70 0x21cd80 0x21ce40 0x21cf58 0x21d0c8 0x21d3f8 0x21d5e0 0x21d6c0 0x21d818 0x21d948 0x21d9b0 0x21da90 0x21db60 0x21dbd8 0x21dce0 0x21dd50 0x21ddc0 0x21deb0 0x21dfe0 0x21e0f0 0x21e1f8 0x21e378 0x21e498 0x21e510 0x21e608 0x21e648 0x21e910 0x21ea38 0x21eb10 0x21ebf0 0x21ed10 0x21f6e0 0x2aee30
// @flags /TP /O2 /Oc /noGL
#include "cache/tag_resource_cache_address_cache.h"
#include "memory/data_types.h"
#include "cache/tag_resource_external_access_hash_table.h"
#include "cache/tag_resource_external_access_state.h"
#include "tag_files/tag_resource_cache_controller_demand_collector.h"
#include "memory/basic_buffer.h"
#include "memory/allocation_description.h"
#include "memory/wrapped_array_allocation_description.h"
#include "cache/tag_resource_cache_file_datum_handler.h"
#include "memory/static_arrays.h"
#include "memory/data.h"
#include "cache/tag_resource_page_datum.h"
#include "multithreading/read_write_lock.h"
#include "memory/lruv_cache_types.h"
#include "cache/tag_resource_cache_loaded_query.h"
#include "saved_games/game_state_procs_types.h"
// @address 0x111768 ?datum_new_at_index@@YAJPAUs_data_array@@J@Z
// @address 0x95708 ?release_unlocked_access_cache@c_tag_resource_cache_thread_lock_lock_freeish@@QAAXPAVc_tag_resource_cache_file_access_cache@@@Z
// @address 0x2c0238 ?dequeue_access_cache@c_tag_resource_cache_thread_lock_lock_freeish@@SAPAVc_synchronized_access_cache@1@PAV?$t_event_queue@Us_access_cache_available_event@c_tag_resource_cache_thread_lock_lock_freeish@@$02@@_N@Z
// @address 0x955f0 ?release_unlocked_resources@c_tag_resource_cache_new@@AAAX_N@Z
// @address 0x22d688 ?revoke_active_access_cache@c_tag_resource_cache_new@@AAAXXZ
// @address 0x22d8a8 ?demand_resource@c_tag_resource_cache_controller_demand_collector@@UAAXPBUs_tag_resource@@@Z
// @address 0x22d8b8 ?demand_required_resource@c_tag_resource_cache_controller_demand_collector@@UAAXPBUs_tag_resource@@@Z
// @address 0x22e828 ?verify_all_required_resources_available@c_tag_resource_cache_new@@AAAXXZ
// @address 0x22df40 ?end_tracking_resource@c_tag_resource_cache_new@@QAAXJ@Z
class c_allocation_base;
class c_tag_resource_address_cache_control_interface;
#include <xtl.h>
#include "memory/lruv_block_types.h"
#include "memory/lruv_block_header_types.h"
#include "game/tag_resource_cache_external_access_page_slot_types.h"
#include "tag_files/tag_resource_types.h"
#include "tag_files/tag_resource_cache_external_access.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "main/main_time.h"
#include "memory/lruv_cache.h"
#include <ppcintrinsics.h>
#include "multithreading/synchronized_value.h"
#include "multithreading/compiler_barrier.h"
#include "cache/tag_resource_cache_thread_lock.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_lruv_cache_calls.h"

typedef char external_access_layout_check_1[(sizeof(void *) != 4 || ((sizeof(c_tag_resource_page_table) == 100))) ? 1 : -1];
typedef char external_access_layout_check_2[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_page_table, finished_pending_iteration) == 84))) ? 1 : -1];

#include "cache/tag_resource_cache_thread_lock_externs.h"
class c_tag_resource_address_cache_control_interface;
#include "cache/tag_resource_cache_new.h"
typedef char external_access_layout_check_3[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_cache_address_cache) == 208))) ? 1 : -1];
typedef char external_access_layout_check_4[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_cache_inverse_page_table) == 276))) ? 1 : -1];
typedef char external_access_layout_check_5[(sizeof(void *) != 4 || ((offsetof(c_tag_resource_cache_new, m_access_cache_thread_lock) == 320))) ? 1 : -1];

#include <stdlib.h>
#include "cseries/placement_new.h"

struct s_tag_resource_cache_external_access_bit_plane {
    long count;
    unsigned long *bits;
};

struct s_tag_resource_cache_external_access_bit_source {
    s_tag_resource_cache_external_access_bit_plane planes[6];
};

struct s_tag_resource_cache_external_access_bit_iterator {
    long current_dword_index;
    long dword_count;
    unsigned long current_bits_copy;
};

struct s_bit_vector {
    unsigned long *bits;
    long count;
};

#include "cache/tag_resource_external_access_calls.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"

#include "cache/tag_resource_cache_published_interface.h"

struct s_tag_resource_cache_external_access_verified_resource {
    long internal_resource_handle;
    long external_resource_handle;
    bool is_optional;
    bool optional_caching_enabled;
    void *datum_info;
    void *resource_datum;
    void *resource_datum_handler;
};

// @address 0x3eab8 ??_7c_tag_resource_cache_dynamic_predictor_atom_collector@@6B@
// Hands each resource a tag needs to the predictor that is learning.
class c_tag_resource_cache_dynamic_predictor_atom_collector : public c_tag_resource_prediction_atom_collector {
public:
    __forceinline c_tag_resource_cache_dynamic_predictor_atom_collector(
        c_tag_resource_cache_dynamic_predictor *resource_cache_predictor, long prediction_molecule)
        : m_resource_cache_predictor(resource_cache_predictor), m_prediction_molecule(prediction_molecule) {}

    virtual bool add_resource(long prediction_atom, long resource_handle);

private:
    c_tag_resource_cache_dynamic_predictor *m_resource_cache_predictor;
    long m_prediction_molecule;
};

struct s_tag_resource_cache_external_access_range {
    long *m_elements;
    long m_count;
    __forceinline long *begin() const { return m_elements; }
    __forceinline long *end() const { return m_elements + m_count; }
    static __forceinline long *find_value(long *first, long *last, const long &value)
    {
        for (; first != last; ++first)
            if (*first == value)
                break;
        return first;
    }
    static __forceinline long *remove_copy(long *first, long *last, long *dest, const long &value)
    {
        for (; first != last; ++first)
            if (!(*first == value))
                *dest++ = *first;
        return dest;
    }
    static __forceinline long *remove(long *first, long *last, const long &value)
    {
        first = find_value(first, last, value);
        if (first == last)
            return first;
        else {
            long *first1 = first;
            return remove_copy(++first1, last, first, value);
        }
    }
};

#include <string.h>

#pragma pack(push, 4)

union u_tag_resource_cache_external_access_page_address {
    __int64 value;
    struct { void *data; unsigned long size; };
};

#pragma pack(pop)

union u_resource_key64 {
    __int64 qword;
    struct { void *address; long low_word; };
};

struct s_tag_resource_cache_external_access_bit_set {
    long unused;
    long bits[1];
};


#include "cache/tag_resource_cache_internal_handle.h"

union u_bit_vector_argument {
    __int64 qword;
    s_bit_vector vector;
};

void c_tag_resource_cache_new::release_unlocked_resources(bool block) {
    c_tag_resource_cache_file_access_cache *cache = 0;
    while ((cache = m_access_cache_thread_lock.acquire_unlocked_access_cache(block)) != 0) {
        m_cache_address_cache.purge_access_cache(cache);
        m_access_cache_thread_lock.release_unlocked_access_cache(cache);
    }
}


// @address 0x98058 ?publish_necessary_resources@c_tag_resource_cache_new@@AAAX_N0@Z
void c_tag_resource_cache_new::publish_necessary_resources(bool do_not_publish_optional, bool must_succeed) {
    c_tag_resource_cache_file_access_cache *cache = m_access_cache_thread_lock.get_available_access_cache(false);
    if (cache) {
        m_cache_address_cache.populate_access_cache(cache, false);
        m_access_cache_thread_lock.publish_access_cache(cache);
    }
}

// 0x21dce0
struct s_data_array;

void c_tag_resource_cache_new::verify_all_required_resources_available() {
    c_tag_resource_cache_file_access_cache *cache = tag_resource_cache_thread_lock_lock_freeish_acquire_access_cache(&m_access_cache_thread_lock);
    c_data_iterator<s_tag_resource_page_datum> it;
    it.m_iterator.absolute_index = -1;
    it.m_iterator.index = -1;
    _ReadWriteBarrier();
    it.m_iterator.data = (s_data_array *)m_cache_page_table.m_resource_page_data;
    while (it.next()) {
    }
    m_access_cache_thread_lock.release_access_cache(cache);
}
// 0x87f58


// 0x140aa8
// @address 0x150b18 prediction_molecule_hash_table_find_entry
inline long prediction_molecule_hash_table_find_entry(c_prediction_molecule_hash_table *table, long first, long second, long third) {
    long result = -1;
    long bucket = abs(first * 3307 + third * 337 + second * 3) % 8192;
    long probe = bucket;
    long remaining = table->m_hash_entry_count[bucket];
    long iterations = 0;
    while (remaining > 0 && result == -1) {
        if (table->m_original_hash_entry[probe] == bucket) {
            remaining--;
            if (table->data[probe].key_a == first && table->data[probe].key_b == second && table->data[probe].key_c == third) {
                result = probe;
            }
        }
        probe = (probe + 1) % 8192;
        if (iterations++ > 8192) {
            break;
        }
    }
    return result;
}

// 0x140d00
static __forceinline int tag_resource_cache_prediction_table_get_atom(c_tag_resource_cache_prediction_table *table, int index, int *count) {
    const s_tag_resource_prediction_atom *atom = &table->m_prediction_atoms.begin()[(unsigned short)index];
    *count = atom->predicted_resource_count;
    return atom->first_prediction_index;
}
// @address 0x150d70 tag_resource_cache_prediction_table_predict_from_atom
void tag_resource_cache_prediction_table_predict_from_atom(c_tag_resource_cache_prediction_table *table, int prediction_atom, s_bit_vector out_predicted_resources) {
    int count;
    int offset = tag_resource_cache_prediction_table_get_atom(table, prediction_atom, &count);
    if (count > 0) {
        unsigned long *bits = out_predicted_resources.bits;
        do {
            --count;
            int bit = (unsigned short)table->m_prediction_quanta.begin()[offset++];
            bits[bit >> 5] |= 1 << (bit & 31);
        } while ((unsigned)count != 0);
    }
}

 // 0x1afc20
// @address 0x1bfc00 cache_file_resource_optional_cache_backend_free_memory
#if !defined(_XBOX) || defined(__clang__)
void cache_file_resource_optional_cache_backend_free_memory(c_cache_file_resource_optional_cache_backend *slots, long index, void *)
{
    // The window grows downwards. Only its top and contiguous deferred
    // allocations below it can be returned in one advance.
    auto &requests = slots->m_cache_stoler.m_stolen_blocks;
    unsigned long &pending = slots->m_pending_free_users.get_writeable_bits_direct()[0];
    for (long next = index + 1; next < (long)(sizeof(requests) / sizeof(requests[0])); ++next)
    {
        if (requests[next].pointer)
        {
            pending |= 1u << index;
            return;
        }
    }

    long released = 0;
    for (long i = index; i >= 0; --i)
    {
        auto &request = requests[i];
        unsigned int bit = 1u << i;
        if (i != index && !(pending & bit))
        {
            if (request.pointer)
                break;
            continue;
        }
        released += request.size;
        request.pointer = NULL;
        request.pending = 0;
        request.size = 0;
        pending &= ~bit;
    }
    slots->m_memory_stoler->return_memory(0, released);
}
#else
static __forceinline void stolen_memory_user_clear(s_stolen_memory_user *user) {
    user->pointer = 0;
    user->pending = user->pending && user->pointer != 0;
    user->size = 0;
}
void cache_file_resource_optional_cache_backend_free_memory(c_cache_file_resource_optional_cache_backend *backend, long user, void *pointer) {
    bool is_top = true;
    for (long index = user + 1; index < NUMBEROF(backend->m_cache_stoler.m_stolen_blocks); index++) {
        if (backend->m_cache_stoler.m_stolen_blocks[index].pointer != 0) {
            is_top = false;
            break;
        }
    }
    if (is_top) {
        s_stolen_memory_user *block = &backend->m_cache_stoler.m_stolen_blocks[user];
        unsigned long block_size = block->size;
        stolen_memory_user_clear(block);
        unsigned long size = block_size;
        for (long index = user - 1; index >= 0; index--) {
            if (backend->m_pending_free_users.test(index)) {
                block = &backend->m_cache_stoler.m_stolen_blocks[index];
                block_size = block->size;
                stolen_memory_user_clear(block);
                size += block_size;
                backend->m_pending_free_users.set(index, false);
            }
        }
        backend->m_pending_free_users.set(user, false);
        backend->m_memory_stoler->return_memory(pointer, size);
    } else if (!backend->m_pending_free_users.test(user)) {
        backend->m_pending_free_users.set(user, true);
    }
}
#endif


void c_tag_resource_cache_new::revoke_active_access_cache() {
    m_access_cache_thread_lock.flush_all_access_caches();
}
static __forceinline void tag_resource_external_access_make_key_out(long value, long flag, long *key) {
    bool positive = (flag == 1);
    unsigned short high = (unsigned short)~(value >> 16);
    if (positive) {
        high |= 0x8000;
    } else {
        high &= 0x7fff;
    }
    long low = (value << 1) & 0x1fffe;
    if (!positive) {
        low += 1;
    }
    *key = (high << 16) | low;
}
static __forceinline long tag_resource_external_access_make_key(long value, long flag) {
    bool positive = (flag == 1);
    unsigned short high = (unsigned short)~(value >> 16);
    if (positive) {
        high |= 0x8000;
    } else {
        high &= 0x7fff;
    }
    long low = (value << 1) & 0x1fffe;
    if (!positive) {
        low += 1;
    }
    return (high << 16) | low;
}
static __forceinline bool tag_resource_external_access_test_bit(const unsigned long *bits, long bit) {
    return (bits[bit >> 5] & (1UL << (bit & 31))) != 0;
}
static __forceinline void tag_resource_external_access_set_bit(unsigned long *bits, long bit) {
    bits[bit >> 5] |= 1 << (bit & 31);
}
// @address 0x22d788 ?begin_resource_molecule@c_tag_resource_cache_controller_demand_collector@@UAAXJ@Z
void c_tag_resource_cache_controller_demand_collector::begin_resource_molecule(long prediction_molecule) {
    if (prediction_molecule == -1) {
        return;
    }
    m_active_predicted_resource_molecule = prediction_molecule;
    c_tag_resource_cache_dynamic_predictor *table = m_actual_predictor->m_dynamic_predictor;
    if (table == 0) {
        return;
    }
    s_tag_resource_prediction_molecule *slot = &table->m_prediction_molecules.elements[prediction_molecule];
    if ((unsigned short)slot->first_predicted_atom_index != 0xffff) {
        return;
    }
    unsigned short generation = (unsigned short)table->m_prediction_molecule_atoms.count;
    slot->predicted_atom_count = 0;
    slot->first_predicted_resource_index = -1;
    slot->predicted_resource_count = 0;
    slot->first_predicted_atom_index = generation;
}

// @address 0x22d988 ?predict_resource@c_tag_resource_cache_controller_demand_collector@@AAAXJJ@Z
void c_tag_resource_cache_controller_demand_collector::predict_resource(long external_resource_handle, long resource_lod) {
    if (external_resource_handle == -1) {
        return;
    }
    long active_index = m_active_predicted_resource_molecule;
    m_prediction_count++;
    if (active_index != -1) {
        c_tag_resource_cache_dynamic_predictor *table = m_actual_predictor->m_dynamic_predictor;
        if (table == 0) {
            return;
        }
        s_tag_resource_prediction_molecule *slot = &table->m_prediction_molecules.elements[active_index];
        if (slot->first_predicted_resource_index == -1) {
            slot->first_predicted_resource_index = (short)table->m_prediction_quanta.count;
        }
        tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_quantum(table, slot->first_predicted_resource_index, &slot->predicted_resource_count, external_resource_handle, resource_lod);
        return;
    }
    long key = tag_resource_external_access_make_key(external_resource_handle, resource_lod);
    if (!tag_resource_external_access_test_bit(m_demanded_resources, (unsigned short)key)) {
        m_unique_prediction_count++;
    }
    tag_resource_external_access_set_bit(m_demanded_resources, (unsigned short)key);
}

void c_tag_resource_cache_controller_demand_collector::demand_resource(const s_tag_resource *tag_resource) {
    predict_resource(tag_resource->resource_handle, _tag_resource_lod_optional);
}

void c_tag_resource_cache_controller_demand_collector::demand_required_resource(const s_tag_resource *tag_resource) {
    predict_resource(tag_resource->resource_handle, _tag_resource_lod_required);
}

// 0x21d0c8
struct s_data_array;

// @address 0x22dc10 ?begin_tracking_page@c_tag_resource_cache_new@@QAAXJJ@Z
void c_tag_resource_cache_new::begin_tracking_page(long page_handle, long resource_count)
{
    datum_new_at_index(m_cache_inverse_page_table.page_resource_references, page_handle);
    int page_index = page_handle & 0xffff;
    s_page_resource_reference_range *range =
        &((s_page_resource_reference_range *)m_cache_inverse_page_table.page_resource_references->data)[page_index];
    int flags = m_cache_inverse_page_table.m_flags;
    if (flags & 1) {
        range->first_resource_handle_index = page_handle;
    } else {
        range->first_resource_handle_index = m_cache_inverse_page_table.m_next_resource_handle_index;
        m_cache_inverse_page_table.m_next_resource_handle_index = m_cache_inverse_page_table.m_next_resource_handle_index + resource_count;
    }
    range->resource_handle_count = resource_count;
    range->used_resource_handle_count = 0;
    datum_new_at_index(m_cache_page_table.m_resource_page_data, page_handle);
    s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(m_cache_page_table.m_resource_page_data, page_handle);
    int old_state = page->m_state;
    page->m_state = _tag_resource_page_state_unready;
    if (old_state > 0) {
        if (old_state >= 4)
        { int word = page_index >> 5; unsigned long *bits = m_cache_page_table.m_pinned_pages_flags.m_bit_storage; bits[word] &= ~(1 << (page_index & 31)); }
        if (old_state >= 3)
        { int word = page_index >> 5; unsigned long *bits = m_cache_page_table.m_ready_pages_flags.m_bit_storage; bits[word] &= ~(1 << (page_index & 31)); }
    }
}

// 0x21d5e0
static __forceinline bool tag_resource_external_access_bit_test(const unsigned long *bits, long bit) { return (bits[bit >> 5] & (1UL << (bit & 31))) != 0; }
static __forceinline int tag_resource_external_access_count(c_tag_resource_cache_new *cache, long index)
{
    s_data_array *rows = cache->m_cache_inverse_page_table.page_resource_references;
    return datum_get<s_page_resource_reference_range>(rows, index)->used_resource_handle_count;
}
// @address 0x22e128 ?page_is_locked_externally@c_tag_resource_cache_new@@QAA_NJ@Z
bool c_tag_resource_cache_new::page_is_locked_externally(long p1)
{
    int tr4;
    tr4 = p1 << 3 & 524280;
    bool tr3;
    tr3 = 0;
    int tr6;
    tr6 = 0;
    int tr30;
    tr30 = tag_resource_external_access_count(this, p1);
    while (!tr3 && tr6 < tr30) {
        bool tr11;
        tr11 = 0;
        int tr7;
        tr7 = 0;
        int tr5;
        tr5 = this->m_cache_address_cache.m_published_resources_states.count();
        int tr8;
        tr8 = 0;
        int tr10;
        c_tag_resource_inverse_page_table *list = &m_cache_inverse_page_table;
        int first = datum_get<s_page_resource_reference_range>(list->page_resource_references, p1)->first_resource_handle_index;
        tr10 = this->m_cache_inverse_page_table.m_resource_handle_storage.begin()[first + tr6] & 65535;
        while (!tr11 && tr7 < tr5) {
            const c_tag_resource_address_cache::s_published_resources_state *element
                = &this->m_cache_address_cache.m_published_resources_states.begin()[tr7];
            tr11 = element->active != 0 && tag_resource_external_access_bit_test(element->locked_resources.m_bit_storage, tr10);
            tr7 = tr7 + 1;
            tr8 = tr8 + 32;
        }
        tr3 = tr11;
        tr6 = tr6 + 1;
    }
    return tr3;
}

// 0x21d948
void c_tag_resource_cache_new::prepare_resource_for_delete_internal(long resource_handle)
{
    c_tag_resource_cache_controller *object = &m_cache_controller;
    ::c_tag_resource_cache_controller::release_resource_page_references_for_cache(object, resource_handle, &m_cache_address_cache.m_controller_interface);
    int handle = (unsigned short)resource_handle;
    int byteindex = (handle >> 5) * 4;
    int *words = (int *)object->m_pages_ready_resources.m_bit_storage;
    int *word = (int *)((char *)words + byteindex);
    *word &= ~(1 << (handle & 31));
}

// 0x21c970
struct s_data_array;
static __forceinline void tag_resource_cache_external_access_dispose_lruv_cache(c_tag_resource_page_table::c_tag_resource_lruv_cache *lruv)
{
    lruv->resize(0, 0, 0, false, 0);
    s_lruv_cache *cache = lruv->m_lruv_cache;
    c_allocation_base *allocator = cache->allocation;
    data_dispose((s_data_array *)cache->blocks.block_data);
    allocator->deallocate(cache);
    lruv->m_lruv_data.m_address = 0;
    lruv->m_lruv_data.m_size = 0;
}
static __forceinline void tag_resource_cache_external_access_dispose_page_table(c_tag_resource_page_table *table)
{
    table->finished_pending_iteration = true;
    table->m_page_table_control_interface.m_page_table = 0;
    tag_resource_cache_external_access_data_make_invalid(table->m_pending_resource_requests);
    tag_resource_cache_external_access_data_make_invalid((s_data_array *)table->m_resource_page_data);
    table->m_tracking_data_allocator->deallocate(table->m_tracking_allocation_base);
    table->m_ready_pages_flags.m_bit_storage = 0;
    table->m_ready_pages_flags.m_bit_count = 0;
    table->m_pinned_pages_flags.m_bit_storage = 0;
    table->m_pinned_pages_flags.m_bit_count = 0;
    tag_resource_cache_external_access_dispose_lruv_cache(&table->m_resource_page_lruv_cache);
}
static __forceinline void tag_resource_cache_external_access_clear_flags(c_wrapped_flags *flags)
{
    flags->m_bit_storage = 0;
    flags->m_bit_count = 0;
}
static __forceinline void tag_resource_cache_external_access_dispose_address_cache(c_tag_resource_address_cache *cache)
{
    cache->m_controller_interface.m_address_cache = 0;
    cache->m_cached_access_datums.set_elements(0, 0);
    cache->m_published_resources_states.set_elements(0, 0);
    tag_resource_cache_external_access_clear_flags(&cache->m_ready_resource_addresses);
    tag_resource_cache_external_access_clear_flags(&cache->m_demanded_external_resources);
    cache->m_allocator->deallocate(cache->m_allocation_start);
    cache->m_allocation_start = 0;
}


// @address 0x41934 ??_7c_data_array_allocation_description@@6B@
static __forceinline bool tag_resource_cache_external_access_index_is_optional(long handle)
{
    return (((unsigned short)(handle >> 16) >> 15) & 1) != 0;
}
static __forceinline void tag_resource_cache_external_access_bit_plane_set_from_flags(
    s_tag_resource_cache_external_access_bit_plane *plane, c_tag_resource_cache_controller_flags value)
{
    plane->bits = value.m_bit_storage;
    plane->count = (value.m_bit_count + 31) >> 5;
}
static __forceinline void tag_resource_cache_external_access_bit_plane_set_from_flags(
    s_tag_resource_cache_external_access_bit_plane *plane, c_wrapped_flags value)
{
    plane->bits = value.m_bit_storage;
    plane->count = (value.m_bit_count + 31) >> 5;
}
static __forceinline bool tag_resource_cache_external_access_verify_resource(
    const s_tag_resource_cache_external_access_verified_resource *resource, long handle)
{
    return resource->is_optional == tag_resource_cache_external_access_index_is_optional(handle);
}
// @address 0x97dd8 tag_resource_cache_controller_verify_published_state
// match: 0x97dd8: noalias declaration preserves caller live registers
extern "C" __declspec(noalias) void tag_resource_cache_controller_verify_published_state(
    c_tag_resource_cache_controller *params, c_tag_resource_address_cache_control_interface *address_cache_control)
{
    c_data_iterator<s_tag_resource_control_datum> data_iterator;
    data_iterator.m_iterator.absolute_index = -1;
    data_iterator.m_iterator.index = -1;
    data_iterator.m_iterator.data = params->m_resource_control_data;
    bool different;
    {
        c_tag_resource_address_cache *owner = address_cache_control->m_address_cache;
        c_tag_resource_cache_controller_flags selected;
        if (params->m_can_load_all_desired_resources)
            selected = params->m_optional_resources;
        else
            selected = params->m_demanded_deferred_resources;
        s_tag_resource_cache_external_access_bit_source source;
        tag_resource_cache_external_access_bit_plane_set_from_flags(&source.planes[0], params->m_potentially_active_resources);
        tag_resource_cache_external_access_bit_plane_set_from_flags(&source.planes[1], params->m_optional_resources);
        tag_resource_cache_external_access_bit_plane_set_from_flags(&source.planes[2], owner->m_ready_resource_addresses);
        tag_resource_cache_external_access_bit_plane_set_from_flags(&source.planes[3], selected);
        tag_resource_cache_external_access_bit_plane_set_from_flags(&source.planes[4], params->m_usable_resources);
        tag_resource_cache_external_access_bit_plane_set_from_flags(&source.planes[5], params->m_last_published_deferred_resources);
        s_tag_resource_cache_external_access_bit_iterator bits;
        bits.dword_count = ((unsigned long)params->m_resource_control_data->count + 31) >> 5;
        bits.current_bits_copy = 0;
        bits.current_dword_index = -1;
        long bit_index;
        different = tag_resource_cache_find_next_mismatch(&bits, &source, &bit_index) != 0;
    }
    if (different) {
        data_iterator.m_datum = (s_tag_resource_control_datum *)data_iterator_next(&data_iterator.m_iterator);
        if (data_iterator.m_datum) {
            do {
                s_tag_resource_cache_external_access_verified_resource resource;
                resource.is_optional = tag_resource_cache_external_access_index_is_optional(data_iterator.m_iterator.index);
                bool (*verify)(const s_tag_resource_cache_external_access_verified_resource *, long) = tag_resource_cache_external_access_verify_resource;
                // match: 0x97dd8: value range assumption guides branch lowering
                __assume(verify(&resource, data_iterator.m_iterator.index));
                data_iterator.m_datum = (s_tag_resource_control_datum *)data_iterator_next(&data_iterator.m_iterator);
            } while (data_iterator.m_datum);
        }
    }
}
// @address 0x97f58 tag_resource_cache_find_next_mismatch
unsigned char tag_resource_cache_find_next_mismatch(
    s_tag_resource_cache_external_access_bit_iterator *iterator, s_tag_resource_cache_external_access_bit_source *source, long *bit_index)
{
    while (iterator->current_bits_copy == 0) {
        long index = ++iterator->current_dword_index;
        if (index >= iterator->dword_count) {
            break;
        }
        unsigned long other = source->planes[2].bits[index];
        unsigned long mask = source->planes[1].bits[index];
        unsigned long valid = source->planes[4].bits[index];
        unsigned long cleared = source->planes[0].bits[index] & ~mask;
        unsigned long selected = ((source->planes[3].bits[index] & mask) | cleared) & valid;
        unsigned long reference = source->planes[5].bits[index];
        iterator->current_bits_copy =
            ((selected & mask) ^ reference) |
            ((other & mask) ^ reference) |
            ~(valid | ~cleared) |
            ~(valid | ~other) |
            (selected ^ other);
    }
    long index = iterator->current_dword_index;
    bool result = false;
    if (index < iterator->dword_count) {
        unsigned long pending_bits = iterator->current_bits_copy;
        unsigned long lowest_bit = pending_bits & -pending_bits;
        iterator->current_bits_copy = (pending_bits - 1) & pending_bits;
        result = true;
        *bit_index = (index << 5) + 31 - _CountLeadingZeros(lowest_bit & -lowest_bit);
    }
    return result;
}
// @address 0x22d338 tag_resource_cache_new_initialize_for_new_map
extern "C" long tag_resource_cache_new_initialize_for_new_map(c_tag_resource_cache_new *cache, unsigned long maximum_tracked_resource_count, unsigned long maximum_resource_location_count, long,
    c_tag_resource_runtime_listener *resource_listener, c_tag_resource_cache_file_reader *cache_file_reader,
    c_tag_resource_cache_file_datum_handler *resource_datum_handler, c_tag_resource_cache_file_location_handler *resource_location_handler,
    c_tag_resource_cache_new_loaded_query *zone_set_resource_set, c_tag_resource_cache_file_prefetch_set *optional_zone_set_prefetch_set,
    c_allocation_base *tracking_data_allocator, c_tag_resource_page_range_allocator *storage_allocator)
{
    cache->m_tracking_data_allocator = tracking_data_allocator;
    cache->m_published_resource_interface = cache;
    cache->m_page_table_io_listener.m_resource_cache = cache;
    cache->m_cache_page_table.initialize_for_new_map(maximum_resource_location_count, cache_file_reader, resource_datum_handler, resource_location_handler,
        (c_tag_resource_cache_published_location_interface *)cache, tracking_data_allocator, storage_allocator);
    c_tag_resource_inverse_page_table *inverse_table = &cache->m_cache_inverse_page_table;
    inverse_table->m_tracking_data_allocator = tracking_data_allocator;
    s_allocation_description_holder descriptions[] = {
        { c_wrapped_array_allocation_description<long>(inverse_table->m_resource_handle_storage, maximum_tracked_resource_count * 2) },
        { c_data_array_allocation_description(inverse_table->page_resource_references, "page reference ranges", maximum_resource_location_count, 8, 1) }
    };
    c_wrapped_array_no_init<s_allocation_description_holder> list_storage;
    c_wrapped_array<s_allocation_description_holder> *list =
        new (&list_storage) c_wrapped_array<s_allocation_description_holder>(descriptions);
    allocate_list_contiguous(tracking_data_allocator, *list, "tag resource inverse page table", &inverse_table->m_allocation_base, 0);
    s_data_array *data = inverse_table->page_resource_references;
    inverse_table->m_next_resource_handle_index = 0;
    data->valid = 1;
    data_delete_all(data);
    (&cache->m_cache_controller)->initialize_for_new_map(maximum_tracked_resource_count, &cache->m_cache_page_table.m_page_table_control_interface, resource_listener, resource_datum_handler, tracking_data_allocator);
    cache->m_load_optional_resources_in_idle = false;
    cache->m_flush_optional_pages_on_load = false;
    cache->m_local_resource_state_changed = false;
    cache->m_thread_access_state_locked = false;
    cache->m_last_resize_result = true;
    cache->m_can_load_all_optional_resources = true;
    cache->m_resource_datum_handler = resource_datum_handler;
    cache->m_zone_set_resource_set = zone_set_resource_set;
    cache->m_zone_set_prefetch_set = optional_zone_set_prefetch_set;
    cache->m_access_cache_thread_lock.initialize_for_new_map(maximum_tracked_resource_count, tracking_data_allocator);
    (&cache->m_cache_address_cache)
        ->initialize_for_new_map(maximum_tracked_resource_count, maximum_resource_location_count, 3, tracking_data_allocator);
    return 1;
}
// @address 0x22d4b8 ?dispose_from_old_map@c_tag_resource_cache_new@@QAAXXZ
void c_tag_resource_cache_new::dispose_from_old_map(void)
{
    tag_resource_cache_external_access_dispose_address_cache(&m_cache_address_cache);
    for (long index = 0; index < 3; index++)
    {
        c_tag_resource_cache_file_access_cache *cache = &m_access_cache_thread_lock.m_access_cache_storage[index];
        cache->m_resource_access_flags.set_elements(0, 0);
        cache->m_cached_resource_handles.set_elements(0, 0);
        cache->m_cached_resources.set_elements(0, 0);
        cache->m_allocator->deallocate(cache->m_allocation_base);
    }
    m_cache_controller.dispose_from_old_map();
    m_cache_inverse_page_table.dispose_from_old_map();
    tag_resource_cache_external_access_dispose_page_table(&m_cache_page_table);
    m_page_table_io_listener.m_resource_cache = 0;
    m_published_resource_interface = 0;
    m_tracking_data_allocator = 0;
}

// 0x21d1c8
static __forceinline bool tag_resource_cache_external_access_handle_is_optional(long handle)
{
    bool optional = (((unsigned short)(handle >> 16) & 0x8000) != 0);
    return optional;
}
// 0x21dfe0
typedef char tag_resource_external_access_prediction_table_offset[(sizeof(void *) != 4
    || offsetof(c_tag_resource_cache_dynamic_predictor, m_precomputed_prediction_table) == 0x28004) ? 1 : -1];
typedef char tag_resource_external_access_molecule_atoms_offset[(sizeof(void *) != 4
    || offsetof(c_tag_resource_cache_dynamic_predictor, m_prediction_molecule_atoms) == 0x8a038) ? 1 : -1];
typedef t_tag_resource_prediction_list<long, 0x9000> tag_resource_external_access_value_list;
typedef char tag_resource_external_access_array_count_offset[(sizeof(void *) != 4
    || offsetof(tag_resource_external_access_value_list, count) == 0x24000) ? 1 : -1];
// @address 0x22eb28 tag_resource_cache_dynamic_predictor_reset
extern "C" void tag_resource_cache_dynamic_predictor_reset(c_tag_resource_cache_dynamic_predictor *state) {
    c_tag_resource_cache_prediction_table *prediction_table = &state->m_precomputed_prediction_table;
    prediction_table->m_prediction_quanta.set_elements(0, 0);
    prediction_table->m_prediction_atoms.set_elements(0, 0);
    prediction_table->m_prediction_molecule_atoms.set_elements(0, 0);
    prediction_table->m_prediction_molecules.set_elements(0, 0);
    state->m_molecule_index_table.m_total_count = 0;
    memset(state->m_molecule_index_table.m_hash_entry_count, 0, sizeof(state->m_molecule_index_table.m_hash_entry_count));
    memset(state->m_molecule_index_table.m_original_hash_entry, 0xffff, sizeof(state->m_molecule_index_table.m_original_hash_entry));
    c_tag_index_hash_table *table = &state->m_tag_to_atom_table;
    table->m_total_count = 0;
    memset(table->m_hash_entry_count, 0, sizeof(table->m_hash_entry_count));
    memset(table->m_original_hash_entry, 0xffff, sizeof(table->m_original_hash_entry));
    state->m_prediction_atoms.count = 0;
    state->m_prediction_quanta.count = 0;
    state->m_prediction_molecule_atoms.count = 0;
    state->m_prediction_molecules.count = 0;
    state->m_ran_out_of_quanta = 0;
    state->m_ran_out_of_atoms = 0;
    state->m_ran_out_of_molecule_atoms = 0;
    state->m_ran_out_of_molecules = 0;
}

// 0x21e0f0
// @address 0x22f858 prediction_molecule_hash_table_add_entry
// @address 0x22ec38 tag_resource_cache_dynamic_predictor_find_or_create_prediction_molecule
static __forceinline long tag_resource_cache_external_access_find(c_prediction_molecule_hash_table *table, long first, long second, long third) {
    long result = -1;
    long index = prediction_molecule_hash_table_find_entry(table, first, second, third);
    if (index != -1) {
        result = table->data[index].entry;
    }
    return result;
}
long tag_resource_cache_dynamic_predictor_find_or_create_prediction_molecule(c_tag_resource_cache_dynamic_predictor *state, long index_a, long index_b, long index_c) {
    c_prediction_molecule_hash_table *table = &state->m_molecule_index_table;
    long result = tag_resource_cache_external_access_find(table, index_a, index_b, index_c);
    long index;
    if (result == -1) {
        if (state->m_prediction_molecules.count != 0x2000) {
            index = prediction_molecule_hash_table_add_entry(table, index_a, index_b, index_c);
            if (index != -1) {
                c_prediction_molecule_hash_table::s_data *entry = &table->data[index];
                if (entry) {
                    t_tag_resource_prediction_list<s_tag_resource_prediction_molecule, 0x2000> *slots = &state->m_prediction_molecules;
                    long slot_index = slots->count++;
                    s_tag_resource_prediction_molecule *slot = &state->m_prediction_molecules.elements[slot_index];
                    slot->first_predicted_atom_index = -1;
                    slot->first_predicted_resource_index = -1;
                    entry->entry = slot_index;
                    result = slot_index;
                }
            }
        } else {
            state->m_ran_out_of_molecules = 1;
            if (!state->m_ever_ran_out_of_molecules) {
                state->m_ever_ran_out_of_molecules = 1;
            }
        }
    }
    return result;
}

// @address 0x22d700 ?find_or_add_resource_molecule@c_tag_resource_cache_controller_demand_collector@@UAAJJJJ@Z
long c_tag_resource_cache_controller_demand_collector::find_or_add_resource_molecule(long first, long second, long third) {
    long result;
    c_fixed_or_dynamic_resource_predictor *lookup = m_actual_predictor;
    if (lookup != 0) {
        long found = -1;
        long index = prediction_molecule_hash_table_find_entry(&lookup->m_fixed_predictor->m_molecule_index_table, first, second, third);
        if (index != -1) {
            found = lookup->m_fixed_predictor->m_molecule_index_table.data[index].entry;
        }
        result = found;
        if (found == -1 && lookup->m_dynamic_predictor != 0) {
            return tag_resource_cache_dynamic_predictor_find_or_create_prediction_molecule(lookup->m_dynamic_predictor, first, second, third);
        }
    } else {
        result = -1;
    }
    return result;
}

// 0x21e510
// @address 0x22f058 tag_index_hash_table_find_tag_entry
bool tag_index_hash_table_find_tag_entry(c_tag_index_hash_table *table, int tag_index, int *out_user_data)
{
    int product = abs(tag_index * 3307);
    bool success = false;
    int found = -1;
    int iterations = 0;
    int original = product % 2048;
    int index = original;
    int count = table->m_hash_entry_count[original];
    while (count > 0 && found == -1) {
        if (table->m_original_hash_entry[index] == original) {
            c_tag_index_hash_table::s_data *entry = &table->data[index];
            --count;
            if (entry->key_a == tag_index && entry->key_b == 0 && entry->key_c == 0)
                found = index;
        }
        index = (index + 1) % 2048;
        if (iterations++ > 2048)
            break;
    }
    if (found != -1) {
        success = true;
        *out_user_data = table->data[found].entry;
    }
    return success;
}


// 0x21e910
static __forceinline long *tag_resource_external_access_list_end(t_tag_resource_prediction_list<long, 0x4000> *list) {
    return list->elements + list->count;
}
static __forceinline void tag_resource_external_access_list_add(t_tag_resource_prediction_list<long, 0x4000> *list, long key) {
    long slot = list->count++;
    list->elements[slot] = key;
}
// @address 0x22f458 tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_quantum
extern "C" void tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_quantum(c_tag_resource_cache_dynamic_predictor *table, long first_quantum_index, unsigned short *in_out_quantum_count, long external_resource_handle, long lod) {
    long key = tag_resource_external_access_make_key(external_resource_handle, lod);
    bool found = false;
    long *first = &table->m_prediction_quanta.elements[first_quantum_index];
    long count = tag_resource_external_access_list_end(&table->m_prediction_quanta) - first;
    long *it;
    for (it = first; it != first + count; it++) {
        if (key == *it) {
            break;
        }
    }
    if (it != first + count) {
        found = true;
    }
    if (found) {
        return;
    }
    if (table->m_prediction_quanta.count != 0x4000) {
        tag_resource_external_access_list_add(&table->m_prediction_quanta, key);
        (*in_out_quantum_count)++;
        return;
    }
    table->m_ran_out_of_quanta = true;
    if (!table->m_ever_ran_out_of_quanta) {
        table->m_ever_ran_out_of_quanta = true;
    }
}

// 0x21e498
// @address 0x22efe0 tag_resource_cache_dynamic_predictor_add_resource
extern "C" void tag_resource_cache_dynamic_predictor_add_resource(c_tag_resource_cache_dynamic_predictor *table, long prediction_molecule_handle, long prediction_atom, long external_resource_handle, long lod) {
    if (external_resource_handle == -1) {
        return;
    }
    if (prediction_atom != -1) {
        s_tag_resource_prediction_atom *pair =
            &table->m_prediction_atoms.elements[(unsigned short)prediction_atom];
        tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_quantum(table, pair->first_prediction_index, &pair->predicted_resource_count, external_resource_handle, lod);
        return;
    }
    if (prediction_molecule_handle == -1) {
        return;
    }
    s_tag_resource_prediction_molecule *slot = &table->m_prediction_molecules.elements[prediction_molecule_handle];
    if (slot->first_predicted_resource_index == -1) {
        slot->first_predicted_resource_index = (short)table->m_prediction_quanta.count;
    }
    tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_quantum(table, slot->first_predicted_resource_index, &slot->predicted_resource_count, external_resource_handle, lod);
}

// 0x21e608
// @address 0x22f150 ?add_resource@c_tag_resource_cache_dynamic_predictor_atom_collector@@UAA_NJJ@Z
bool c_tag_resource_cache_dynamic_predictor_atom_collector::add_resource(long prediction_atom, long resource_handle) {
    tag_resource_cache_dynamic_predictor_add_resource(m_resource_cache_predictor, m_prediction_molecule, prediction_atom, resource_handle, 1);
    return true;
}

// 0x21ebf0
// @address 0x22f738 tag_index_hash_table_add_entry
long tag_index_hash_table_add_entry(c_tag_index_hash_table *table, long key, long key1, long key2) {
    long result = -1;
    if (table->m_total_count < 2048) {
        long bucket = abs(key * 3307) % 2048;
        long probe = bucket;
        long remaining = table->m_hash_entry_count[bucket];
        while (remaining > 0) {
            if (table->m_original_hash_entry[probe++ % 2048] == bucket) {
                remaining--;
            }
        }
        bool found;
        do {
            found = table->m_original_hash_entry[probe % 2048] == -1;
            if (!found) {
                probe++;
            }
        } while (!found);
        result = probe % 2048;
        if (result != -1) {
            table->data[result].key_a = key;
            table->data[result].key_b = 0;
            table->data[result].key_c = 0;
            table->m_original_hash_entry[result] = (short)bucket;
            table->m_hash_entry_count[bucket]++;
        }
        table->m_total_count++;
    }
    return result;
}

// 0x21ed10
inline long prediction_molecule_hash_table_add_entry(c_prediction_molecule_hash_table *table, long first, long second, long third) {
    long result = -1;
    if (table->m_total_count < 8192) {
        long bucket = abs(first * 3307 + third * 337 + second * 3) % 8192;
        long probe = bucket;
        long remaining = table->m_hash_entry_count[bucket];
        while (remaining > 0) {
            if (table->m_original_hash_entry[probe++ % 8192] == bucket) {
                remaining--;
            }
        }
        bool found;
        do {
            found = table->m_original_hash_entry[probe % 8192] == -1;
            if (!found) {
                probe++;
            }
        } while (!found);
        result = probe % 8192;
        if (result != -1) {
            table->data[result].key_a = first;
            table->data[result].key_b = second;
            table->data[result].key_c = third;
            table->m_original_hash_entry[result] = (short)bucket;
            table->m_hash_entry_count[bucket]++;
        }
        table->m_total_count++;
    }
    return result;
}

// 0x21eb10
// @address 0x22f658 tag_resource_cache_precompiled_predictor_setup
void tag_resource_cache_precompiled_predictor_setup(c_tag_resource_cache_precompiled_predictor *predictor,
    c_wrapped_array<const s_tag_resource_prediction_molecule_key> molecule_keys_in_order, c_wrapped_array<const long> new_prediction_quanta,
    c_wrapped_array<const s_tag_resource_prediction_atom> new_prediction_atoms, c_wrapped_array<const long> new_prediction_molecule_atoms,
    c_wrapped_array<const s_tag_resource_prediction_molecule> new_prediction_molecules)
{
    c_prediction_molecule_hash_table *table = &predictor->m_molecule_index_table;
    table->m_total_count = 0;
    memset(table->m_hash_entry_count, 0, sizeof(table->m_hash_entry_count));
    memset(table->m_original_hash_entry, 0xffff, sizeof(table->m_original_hash_entry));
    c_tag_resource_cache_prediction_table *prediction_table = &predictor->m_precomputed_prediction_table;
    prediction_table->m_prediction_quanta = new_prediction_quanta;
    prediction_table->m_prediction_atoms = new_prediction_atoms;
    prediction_table->m_prediction_molecule_atoms = new_prediction_molecule_atoms;
    prediction_table->m_prediction_molecules = new_prediction_molecules;
    long index = 0;
    long count = molecule_keys_in_order.count();
    if (count > 0) {
        const s_tag_resource_prediction_molecule_key *keys = molecule_keys_in_order.begin();
        do {
            long *slot = 0;
            long index_c = keys[index].index_c;
            long found = prediction_molecule_hash_table_add_entry(table, keys[index].index_a, keys[index].index_b, index_c);
            if (found != -1) {
                slot = &table->data[found].entry;
            }
            *slot = index;
            index++;
        } while (index < count);
    }
}

// 0x2aee30
// @address 0x2c4718 tag_resource_inverse_page_table_remove_page_resource_reference
extern "C" void tag_resource_inverse_page_table_remove_page_resource_reference(c_tag_resource_inverse_page_table *slot_owner, long index, long value)
{
    s_page_resource_reference_range *slot = datum_get<s_page_resource_reference_range>(slot_owner->page_resource_references, index);
    c_wrapped_array<long> list = slot_owner->m_resource_handle_storage;
    s_tag_resource_cache_external_access_range range;
    range.m_elements = list.begin() + slot->first_resource_handle_index;
    range.m_count = slot->used_resource_handle_count;
    slot->used_resource_handle_count = (unsigned short)(
        s_tag_resource_cache_external_access_range::remove(range.begin(), range.end(), value) - range.begin());
}

// 0x21ea38
static __forceinline long *tag_resource_cache_external_access_find(long *first, long *last, long value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}
static __forceinline void tag_resource_cache_external_access_array_add(tag_resource_external_access_value_list *array, long value) {
    long *total_ptr = &array->count;
    long total = (*total_ptr)++;
    array->elements[total] = value;
}
// @address 0x22f580 tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_atom
long tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_atom(c_tag_resource_cache_dynamic_predictor *state, long first_atom_index, unsigned short *in_out_atom_count, long prediction_atom) {
    unsigned short n = *in_out_atom_count;
    long *begin = &state->m_prediction_molecule_atoms.elements[first_atom_index];
    long *end = begin + n;
    long result = 0;
    bool found = false;
    long *it = tag_resource_cache_external_access_find(begin, end, prediction_atom);
    if (it != begin + n)
        found = true;
    if (!found) {
        if (state->m_prediction_molecule_atoms.count != 0x9000) {
            tag_resource_cache_external_access_array_add(&state->m_prediction_molecule_atoms, prediction_atom);
            (*in_out_atom_count)++;
            result = 1;
        } else {
            state->m_ran_out_of_molecule_atoms = 1;
            if (!state->m_ever_ran_out_of_molecule_atoms)
                state->m_ever_ran_out_of_molecule_atoms = 1;
        }
    }
    return result;
}

// 0x21deb0

// 0x21d9b0
// @address 0x22e4f8 tag_resource_cache_new_copy_resource_data
extern "C" bool tag_resource_cache_new_copy_resource_data(c_tag_resource_cache_new *cache, long external_resource_handle, long lod, long offset, long used_size,
    c_basic_buffer<void> output_buffer)
{
    bool result = false;
    long page_index;
    long page_offset;
    if (lod == 1)
        page_index = cache->m_resource_datum_handler->get_optional_location_handle(external_resource_handle);
    else
        page_index = cache->m_resource_datum_handler->get_pageable_location_handle(external_resource_handle);
    if (lod == 1)
        page_offset = cache->m_resource_datum_handler->get_optional_location_offset(external_resource_handle);
    else
        page_offset = cache->m_resource_datum_handler->get_pageable_location_offset(external_resource_handle);
    s_tag_resource_page_datum *page = &((s_tag_resource_page_datum *)cache->m_cache_page_table.m_resource_page_data->data)[(unsigned short)page_index];
    if (page->m_state == _tag_resource_page_state_pinned)
    {
#ifdef HALO3_64BIT
        c_basic_buffer<void> page_buffer = page->buffer;
        memcpy(output_buffer.m_address, (char *)page_buffer.m_address + page_offset + offset, used_size);
#else
        u_tag_resource_cache_external_access_page_address page_address;
        page_address.value = page->address;
        memcpy(output_buffer.m_address, (char *)page_address.data + page_offset + offset, used_size);
#endif
        result = true;
    }
    return result;
}

// 0x21e1f8
// Lets the table everyone reads see what has been learnt.
template <typename t_type, long k_maximum_count>
static __forceinline void tag_resource_cache_dynamic_predictor_publish_list(
    c_wrapped_array<const t_type> *published, t_tag_resource_prediction_list<t_type, k_maximum_count> *list)
{
    published->set_elements(list->elements, list->count);
}
// @address 0x22ed40 tag_resource_cache_dynamic_predictor_end_prediction_molecule
void tag_resource_cache_dynamic_predictor_end_prediction_molecule(c_tag_resource_cache_dynamic_predictor *state, long prediction_molecule_handle) {
    s_tag_resource_prediction_molecule *slot_p1 = &state->m_prediction_molecules.elements[prediction_molecule_handle];
    for (long found_index = 0; found_index < state->m_prediction_molecules.count - 1; found_index++) {
        s_tag_resource_prediction_molecule *slot = &state->m_prediction_molecules.elements[found_index];
        unsigned short need = slot_p1->predicted_atom_count;
        if (slot->predicted_atom_count == need) {
            bool all_found = true;
            long vi = 0;
            do {
                if (vi >= need)
                    break;
                all_found = false;
                long *list = &state->m_prediction_molecule_atoms.elements[slot->first_predicted_atom_index];
                long elem = state->m_prediction_molecule_atoms.elements[slot_p1->first_predicted_atom_index + vi];
                long count = need;
                long *limit = list + count;
                long *base;
                for (base = list; base != limit; base++) {
                    if (*base == elem)
                        break;
                }
                if (base != list + count)
                    all_found = true;
                vi++;
            } while (all_found);
            if (all_found) {
                state->m_prediction_molecule_atoms.count = slot_p1->first_predicted_atom_index;
                slot_p1->first_predicted_atom_index = slot->first_predicted_atom_index;
                break;
            }
        }
    }
    c_tag_resource_cache_prediction_table *prediction_table = &state->m_precomputed_prediction_table;
    tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_quanta, &state->m_prediction_quanta);
    tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_molecules, &state->m_prediction_molecules);
    tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_molecule_atoms, &state->m_prediction_molecule_atoms);
}

// @address 0x22eec0 tag_resource_cache_dynamic_predictor_find_identical_atomic_prediction_group
long tag_resource_cache_dynamic_predictor_find_identical_atomic_prediction_group(c_tag_resource_cache_dynamic_predictor *state, long prediction_atom_handle)
{
    long result = prediction_atom_handle;
    s_tag_resource_prediction_atom *target = &state->m_prediction_atoms.elements[(unsigned short)prediction_atom_handle];
    unsigned short need = target->predicted_resource_count;
    if (need == 0) {
        result = -1;
    } else {
        long total = state->m_prediction_atoms.count;
        long slot = 0;
        if (total > 0) {
            do {
                s_tag_resource_prediction_atom *group = &state->m_prediction_atoms.elements[slot];
                if (group->predicted_resource_count == need && group->first_prediction_index != target->first_prediction_index) {
                    bool all_found = true;
                    long vi = 0;
                    do {
                        if (vi >= need)
                            break;
                        bool found = false;
                        long *list = &state->m_prediction_quanta.elements[group->first_prediction_index];
                        long elem = state->m_prediction_quanta.elements[target->first_prediction_index + vi];
                        long *limit = list + group->predicted_resource_count;
                        long *base;
                        for (base = list; base != limit; base++) {
                            if (elem == *base)
                                break;
                        }
                        if (base != list + group->predicted_resource_count)
                            found = true;
                        all_found = found;
                        vi++;
                    } while (all_found);
                    if (all_found) {
                        result = ((long)group->identifier << 16) | slot;
                        break;
                    }
                }
                slot++;
            } while (slot < total);
        }
    }
    return result;
}


// 0x21f6e0
static __forceinline void tag_resource_cache_external_access_bit_set(long *bits, long bit) {
    bits[bit >> 5] |= 1 << (bit & 31);
}
// @address 0x230228 tag_resource_cache_set_bit
extern "C" void tag_resource_cache_set_bit(s_tag_resource_cache_external_access_bit_set *set, short index) {
    if (index != -1) {
        tag_resource_cache_external_access_bit_set(set->bits, index);
    }
}

// 0x21d3f8
static __forceinline void *tag_resource_cache_get_permanent_resource_root_address(c_tag_resource_cache_controller *controller, long resource_handle)
{
    long internal_datum_header = resource_handle >> 16;
    bool optional = (unsigned char)(((unsigned short)internal_datum_header >> 15) & 1) != 0;
    unsigned long datum_header = (unsigned short)~internal_datum_header;
    datum_header |= 0x8000;
    unsigned long index = (unsigned short)resource_handle;
    index /= 2;
    long external_handle = (datum_header << 16) | index;
    return controller->m_resource_datum_handler->get_permanent_resource_root_address(external_handle, optional);
}
void c_tag_resource_cache_new::end_tracking_resource(long resource_handle)
{
    if (m_resource_datum_handler->any_optional_data(resource_handle)) {
        long handle = tag_resource_cache_make_internal_handle(resource_handle, true);
        void *address = tag_resource_cache_get_permanent_resource_root_address(&m_cache_controller, handle);
        m_cache_address_cache.dispose_resource_address(handle, address);
        long page_index = m_resource_datum_handler->get_optional_location_handle(resource_handle);
        long page_absolute_index = (unsigned short)page_index;
        ((s_tag_resource_page_datum *)m_cache_page_table.m_resource_page_data->data)[page_absolute_index].m_control_reference_count--;
        tag_resource_inverse_page_table_remove_page_resource_reference(&m_cache_inverse_page_table, page_index, handle);
        m_cache_controller.end_tracking_resource(handle);
    }
    long handle = tag_resource_cache_make_internal_handle(resource_handle, false);
    void *address = tag_resource_cache_get_permanent_resource_root_address(&m_cache_controller, handle);
    m_cache_address_cache.dispose_resource_address(handle, address);
    if (m_resource_datum_handler->any_pageable_data(resource_handle)) {
        long page_index = m_resource_datum_handler->get_pageable_location_handle(resource_handle);
        ((s_tag_resource_page_datum *)m_cache_page_table.m_resource_page_data->data)[(unsigned short)page_index].m_control_reference_count--;
        tag_resource_inverse_page_table_remove_page_resource_reference(&m_cache_inverse_page_table, page_index, handle);
    }
    m_cache_controller.end_tracking_resource(handle);
}


// @address 0x22d8c8 ?demand_tag@c_tag_resource_cache_controller_demand_collector@@UAAXH@Z
void c_tag_resource_cache_controller_demand_collector::demand_tag(int tag_index)
{
    c_fixed_or_dynamic_resource_predictor *tables = m_actual_predictor;
    if (tables != 0 && tag_index != -1) {
        s_bit_vector storage;
        storage.bits = m_demanded_resources;
        storage.count = 0xffff;
        if (tables->m_dynamic_predictor != 0) {
            tag_resource_cache_dynamic_predictor_add_tag(tables->m_dynamic_predictor, m_active_predicted_resource_molecule, tag_index);
            c_tag_resource_cache_dynamic_predictor *table = tables->m_dynamic_predictor;
            int found_index[2];
            found_index[0] = -1;
            if (tag_index_hash_table_find_tag_entry(&table->m_tag_to_atom_table, tag_index, found_index)) {
                int index = found_index[0];
                if (index != -1)
                    tag_resource_cache_prediction_table_predict_from_atom(&table->m_precomputed_prediction_table, index, storage);
            }
        }
    }
}

// @address 0x22d7e8 ?end_resource_molecule@c_tag_resource_cache_controller_demand_collector@@UAAXXZ
void c_tag_resource_cache_controller_demand_collector::end_resource_molecule()
{
    long active_index = m_active_predicted_resource_molecule;
    if (active_index != -1)
    {
        tag_resource_cache_dynamic_predictor_end_prediction_molecule(m_actual_predictor->m_dynamic_predictor, active_index);
        active_index = m_active_predicted_resource_molecule;
#ifdef HALO3_64BIT
        s_bit_vector key16;
        s_bit_vector key2010;
        key16.bits = m_demanded_resources;
        key16.count = 0xffff;
        key2010.bits = m_prediction_atoms;
        key2010.count = 0xffff;
        if (active_index != -1)
            tag_resource_cache_prediction_table_predict_from_molecule(&m_actual_predictor->m_fixed_predictor->m_precomputed_prediction_table, active_index, key2010, key16);
#else
        u_resource_key64 key16;
        u_resource_key64 key2010;
        key16.address = m_demanded_resources;
        key16.low_word = 0xffff;
        key2010.address = m_prediction_atoms;
        key2010.low_word = 0xffff;
        if (active_index != -1)
            tag_resource_cache_prediction_table_predict_from_molecule(&m_actual_predictor->m_fixed_predictor->m_precomputed_prediction_table, active_index, key2010.qword, key16.qword);
#endif
        unsigned long *active_bits = m_prediction_molecules;
        long bit_index = (unsigned short)m_active_predicted_resource_molecule;
        active_bits[bit_index >> 5] |= 1 << (bit_index & 31);
        m_active_predicted_resource_molecule = -1;
    }
}

static __forceinline long tag_resource_cache_external_access_get_external_handle(long handle)
{
    unsigned short salt = (unsigned short)(handle >> 16);
    unsigned short external_salt = (unsigned short)~salt;
    external_salt |= 0x8000;
    unsigned long absolute_index = handle & 0xffff;
    absolute_index /= 2;
    return (external_salt << 16) | absolute_index;
}
static __forceinline long tag_resource_cache_external_access_get_internal_handle(long handle)
{
    unsigned short salt = (unsigned short)(handle >> 16);
    unsigned short internal_salt = (unsigned short)~salt;
    internal_salt |= 0x8000;
    unsigned long absolute_index = handle & 0xffff;
    absolute_index *= 2;
    return (internal_salt << 16) | absolute_index;
}
static __forceinline bool tag_resource_cache_external_access_controller_resource_valid(c_tag_resource_cache_controller *controller, long handle)
{
    s_data_array *data = controller->m_resource_control_data;
    bool valid = false;
    if (handle != -1) {
        long absolute_index = (unsigned short)handle;
        if (absolute_index < data->count) {
            short identifier = *(short *)(data->data + data->size * absolute_index);
            if (identifier != 0 && identifier == handle >> 16)
                valid = true;
        }
    }
    return valid;
}
static __forceinline void tag_resource_cache_external_access_release_resource(c_tag_resource_cache_new *cache, long handle)
{
    c_tag_resource_cache_controller *controller = &cache->m_cache_controller;
    ::c_tag_resource_cache_controller::release_resource_page_references_for_cache(controller, handle,
        &cache->m_cache_address_cache.m_controller_interface);
    long absolute_index = (unsigned short)handle;
    controller->m_pages_ready_resources.m_bit_storage[absolute_index >> 5] &= ~(1 << (absolute_index & 31));
}

// @address 0x22e208 tag_resource_cache_new_prepare_page_for_delete
extern "C" void tag_resource_cache_new_prepare_page_for_delete(c_tag_resource_cache_new *cache, long page_handle)
{
    long count = datum_get<s_page_resource_reference_range>(cache->m_cache_inverse_page_table.page_resource_references, page_handle)->used_resource_handle_count;
    for (long index = 0; index < count; ++index) {
        c_tag_resource_inverse_page_table *inverse_table = &cache->m_cache_inverse_page_table;
        long handle = inverse_table->m_resource_handle_storage.begin()[datum_get<s_page_resource_reference_range>(inverse_table->page_resource_references, page_handle)->first_resource_handle_index
            + index];
        if (!tag_resource_cache_external_access_handle_is_optional(handle)) {
            long internal_handle = tag_resource_cache_external_access_get_internal_handle(tag_resource_cache_external_access_get_external_handle(handle));
            if (tag_resource_cache_external_access_controller_resource_valid(&cache->m_cache_controller, internal_handle))
                cache->prepare_resource_for_delete_internal(internal_handle);
        }
        tag_resource_cache_external_access_release_resource(cache, handle);
    }
}

// @address 0x22e360 tag_resource_cache_new_prepare_page_for_move
extern "C" void tag_resource_cache_new_prepare_page_for_move(c_tag_resource_cache_new *cache, long page_handle)
{
    long count = datum_get<s_page_resource_reference_range>(cache->m_cache_inverse_page_table.page_resource_references, page_handle)->used_resource_handle_count;
    for (long index = 0; index < count; ++index) {
        c_tag_resource_inverse_page_table *inverse_table = &cache->m_cache_inverse_page_table;
        long handle = inverse_table->m_resource_handle_storage.begin()[datum_get<s_page_resource_reference_range>(inverse_table->page_resource_references, page_handle)->first_resource_handle_index
            + index];
        if (!tag_resource_cache_external_access_handle_is_optional(handle)) {
            long internal_handle = tag_resource_cache_external_access_get_internal_handle(tag_resource_cache_external_access_get_external_handle(handle));
            if (tag_resource_cache_external_access_controller_resource_valid(&cache->m_cache_controller, internal_handle))
                ::c_tag_resource_cache_controller::release_resource_page_references_for_cache((c_tag_resource_cache_controller *)&cache->m_cache_controller,
                    internal_handle, &cache->m_cache_address_cache.m_controller_interface);
        }
        ::c_tag_resource_cache_controller::release_resource_page_references_for_cache((c_tag_resource_cache_controller *)&cache->m_cache_controller, handle,
            &cache->m_cache_address_cache.m_controller_interface);
    }
}
extern "C" {
// match: noalias declaration preserves caller live registers
// match: noalias declaration preserves caller live registers
}
// @address 0x22e5d8 tag_resource_cache_new_gobble_up_memory
extern "C" void tag_resource_cache_new_gobble_up_memory(c_tag_resource_cache_new *cache)
{
    if (!cache->m_zone_set_resource_set->is_loaded())
        return;
    c_tag_resource_page_table_io_listener *listener = (c_tag_resource_page_table_io_listener *)&cache->m_page_table_io_listener;
    cache->m_cache_page_table.cancel_async_and_block_until_async_done(listener);
    cache->m_access_cache_thread_lock.lock_for_blocking_update();
    cache->m_thread_access_state_locked = true;
    cache->revoke_active_access_cache();
    cache->release_unlocked_resources(true);
    tag_resource_cache_new_allocate_necessary_space(cache, true);
    cache->m_cache_controller.update_required_resources(&cache->m_cache_address_cache.m_controller_interface);
    cache->publish_necessary_resources(false, true);
    cache->m_access_cache_thread_lock.unlock_for_blocking_update();
    cache->m_thread_access_state_locked = false;
    cache->verify_all_required_resources_available();
}
// @address 0x22e6a8 tag_resource_cache_new_allocate_necessary_space
extern "C" void tag_resource_cache_new_allocate_necessary_space(c_tag_resource_cache_new *cache, bool try_to_load_optional_data)
{
    cache->m_cache_controller.adopt_necessary_resources();
    cache->m_cache_controller.orphan_unnecessary_unlocked_resources(&cache->m_cache_address_cache.m_controller_interface);
    if (cache->m_flush_optional_pages_on_load && (!try_to_load_optional_data || cache->m_enable_incremental_publish))
        tag_resource_page_table_flush_optional_pages(&cache->m_cache_page_table);
    tag_resource_page_table_defragment_pages(&cache->m_cache_page_table);
    cache->attempt_to_resize(try_to_load_optional_data);
}
// @address 0x22e720 tag_resource_cache_new_load_required_data_blocking_internal
extern "C" void tag_resource_cache_new_load_required_data_blocking_internal(c_tag_resource_cache_new *cache, long try_to_load_optional_data, bool load_pending_data,
    c_io_result *out_io_result)
{
    if (!cache->m_zone_set_resource_set->is_loaded())
        return;
    c_tag_resource_page_table_io_listener *listener = (c_tag_resource_page_table_io_listener *)&cache->m_page_table_io_listener;
    cache->m_cache_page_table.cancel_async_and_block_until_async_done(listener);
    cache->m_access_cache_thread_lock.lock_for_blocking_update();
    cache->m_thread_access_state_locked = true;
    cache->revoke_active_access_cache();
    cache->release_unlocked_resources(true);
    tag_resource_cache_new_allocate_necessary_space(cache, 0);
    bool success;
    if (!load_pending_data)
        success = tag_resource_page_table_load_required_pages_nonblocking_io(&cache->m_cache_page_table, listener, false, load_pending_data, out_io_result);
    else
        success = cache->m_cache_page_table.load_required_pages(listener, false, load_pending_data, out_io_result);
    if (success)
    {
        cache->m_cache_controller.update_required_resources(&cache->m_cache_address_cache.m_controller_interface);
        cache->publish_necessary_resources(false, true);
    }
    cache->m_access_cache_thread_lock.unlock_for_blocking_update();
    cache->m_thread_access_state_locked = false;
    if (success)
        cache->verify_all_required_resources_available();
}

// match: noalias declaration preserves caller live registers
// @address 0x22daa0 ?attempt_to_resize@c_tag_resource_cache_new@@AAAX_N@Z
void c_tag_resource_cache_new::attempt_to_resize(bool try_to_load_optional)
{
    unsigned long necessary_size = 0;
    unsigned long reading_size = 0;
    tag_resource_page_table_get_necessary_resource_space(&m_cache_page_table, &necessary_size, &reading_size);
    unsigned long full_size;
    if (m_can_eat_up_memory) {
        if (!m_enable_optional_resources || (!m_cache_controller.m_optional_caching_enabled && !try_to_load_optional && !m_enable_incremental_publish))
            full_size = false;
        else
            full_size = true;
    } else {
        full_size = try_to_load_optional;
    }
    unsigned long extra_size = reading_size;
    if (!(unsigned char)full_size)
        extra_size = 0;
    bool result = m_cache_page_table.m_resource_page_lruv_cache.resize(necessary_size, extra_size, m_do_not_allocate_beyond_size,
        m_cache_controller.m_optional_caching_enabled, &m_can_load_all_optional_resources);
    m_last_resize_result = result;
    if (!result && m_enable_optional_resources) {
        m_can_load_all_optional_resources = false;
        m_cache_page_table.cancel_async_and_block_until_async_done((c_tag_resource_page_table_io_listener *)&m_page_table_io_listener);
        tag_resource_page_table_flush_optional_pages(&m_cache_page_table);
        tag_resource_page_table_defragment_pages(&m_cache_page_table);
        m_cache_page_table.m_resource_page_lruv_cache.resize(necessary_size, 0, 0, m_cache_controller.m_optional_caching_enabled, 0);
    }
    bool allow_full;
    if (!try_to_load_optional && (m_cache_controller.m_optional_caching_enabled || !m_enable_incremental_publish))
        allow_full = false;
    else
        allow_full = true;
    bool full = m_can_load_all_optional_resources && allow_full;
    m_cache_controller.m_can_load_all_desired_resources = full;
}

// match: noalias declaration preserves caller live registers
static __forceinline void tag_resource_cache_external_access_controller_update_active_resources(
    c_tag_resource_cache_controller *controller, bool *out_state_change, c_tag_resource_address_cache_control_interface *address_cache_control)
{
    *out_state_change = false;
    tag_resource_cache_controller_fixup_available_and_necessary_resources(controller, out_state_change, address_cache_control);
    if (controller->m_any_deferred_demands_pending)
        controller->m_any_deferred_demands_pending = false;
    ++controller->m_update_since_demand_frame_counter;
    if (*out_state_change)
        tag_resource_cache_controller_verify_published_state(controller, address_cache_control);
}

// @address 0x22e898 ?update_active_resources@c_tag_resource_cache_new@@AAA_NXZ
bool c_tag_resource_cache_new::update_active_resources()
{
    bool result;
    tag_resource_cache_external_access_controller_update_active_resources(&m_cache_controller, &result, &m_cache_address_cache.m_controller_interface);
    return result;
}


static __forceinline unsigned long tag_resource_cache_external_access_lruv_get_used_size(s_lruv_cache *cache)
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


// @address 0x22e908 tag_resource_cache_new_try_to_buyback_memory_blocking
extern "C" void tag_resource_cache_new_try_to_buyback_memory_blocking(c_tag_resource_cache_new *cache, unsigned long buyback)
{
    c_tag_resource_page_table *table = &cache->m_cache_page_table;
    c_tag_resource_page_table_io_listener *listener = (c_tag_resource_page_table_io_listener *)&cache->m_page_table_io_listener;
    table->cancel_async_and_block_until_async_done(listener);
    cache->m_access_cache_thread_lock.lock_for_blocking_update();
    cache->m_thread_access_state_locked = true;
    cache->revoke_active_access_cache();
    cache->release_unlocked_resources(true);
    tag_resource_page_table_try_to_buyback_memory_from_optional_pages(table, buyback);
    tag_resource_page_table_defragment_pages(table);
    tag_resource_lruv_cache_shrink(&table->m_resource_page_lruv_cache, tag_resource_cache_external_access_lruv_get_used_size(table->m_resource_page_lruv_cache.m_lruv_cache));
    cache->m_cache_controller.update_required_resources(&cache->m_cache_address_cache.m_controller_interface);
    cache->publish_necessary_resources(false, true);
    cache->m_access_cache_thread_lock.unlock_for_blocking_update();
    cache->m_thread_access_state_locked = false;
}

// @address 0x3c4bc ??_7c_io_result@@6B@
// @address 0x950d0 tag_resource_cache_new_idle
extern "C" void tag_resource_cache_new_idle(c_tag_resource_cache_new *cache)
{
    c_tag_resource_page_table_io_listener *listener = (c_tag_resource_page_table_io_listener *)&cache->m_page_table_io_listener;
    cache->m_cache_page_table.update_async_requests(listener);
    cache->m_thread_access_state_locked = true;
    cache->release_unlocked_resources(false);
    cache->m_thread_access_state_locked = false;
    tag_resource_page_table_try_to_load_more_pending_pages(&cache->m_cache_page_table, listener);
    if (cache->m_load_optional_resources_in_idle) {
        if ((!cache->m_can_eat_up_memory || !cache->m_enable_incremental_publish)
            && cache->m_zone_set_resource_set->is_loaded()) {
            if (!cache->m_enable_incremental_publish) {
                cache->m_access_cache_thread_lock.lock_for_blocking_update();
                cache->m_thread_access_state_locked = true;
                cache->revoke_active_access_cache();
                cache->release_unlocked_resources(true);
                cache->attempt_to_resize(true);
                tag_resource_page_table_defragment_pages(&cache->m_cache_page_table);
                c_io_result receiver;
                tag_resource_page_table_load_required_pages_nonblocking_io(&cache->m_cache_page_table, listener, cache->m_can_load_all_optional_resources, false, &receiver);
                cache->m_cache_controller.update_required_resources(&cache->m_cache_address_cache.m_controller_interface);
                cache->update_active_resources();
                cache->publish_necessary_resources(false, true);
                cache->m_access_cache_thread_lock.unlock_for_blocking_update();
                receiver.finished = true;
                cache->m_thread_access_state_locked = false;
                main_time_reset();
            } else {
                cache->attempt_to_resize(true);
            }
        }
        cache->m_load_optional_resources_in_idle = false;
    } else if (cache->m_enable_incremental_publish && cache->update_active_resources()) {
        cache->m_thread_access_state_locked = true;
        cache->release_unlocked_resources(false);
        cache->publish_necessary_resources(false, false);
        cache->m_thread_access_state_locked = false;
        cache->m_local_resource_state_changed = false;
    }
    lruv_idle(cache->m_cache_page_table.m_resource_page_lruv_cache.m_lruv_cache);
}

static __forceinline long tag_resource_cache_external_access_group_new(c_tag_resource_cache_dynamic_predictor *state)
{
    long handle = -1;
    if (state->m_prediction_atoms.count != 0x9000) {
        long index = state->m_prediction_atoms.count++;
        s_tag_resource_prediction_atom *group = &state->m_prediction_atoms.elements[index];
        if (state->m_prediction_atom_salt_generator == 0xffff)
            state->m_prediction_atom_salt_generator = 0x8000;
        unsigned short salt = state->m_prediction_atom_salt_generator;
        long identifier = (short)salt;
        handle = (identifier << 16) | index;
        state->m_prediction_atom_salt_generator = (unsigned short)(identifier + 1);
        group->identifier = salt;
        group->predicted_resource_count = 0;
        group->first_prediction_index = -1;
    } else {
        state->m_ran_out_of_atoms = 1;
        if (!state->m_ever_ran_out_of_atoms)
            state->m_ever_ran_out_of_atoms = 1;
    }
    return handle;
}
// @address 0x22f190 tag_resource_cache_dynamic_predictor_add_tag
void tag_resource_cache_dynamic_predictor_add_tag(c_tag_resource_cache_dynamic_predictor *state, long prediction_molecule, long tag_index)
{
    c_tag_index_hash_table *table = &state->m_tag_to_atom_table;
    long result = -1;
    if (!tag_index_hash_table_find_tag_entry(table, tag_index, (int *)&result) && state->m_tag_atom_generator) {
        long handle = tag_resource_cache_external_access_group_new(state);
        if (handle != -1) {
            s_tag_resource_prediction_atom *group = &state->m_prediction_atoms.elements[(unsigned short)handle];
            group->first_prediction_index = state->m_prediction_quanta.count;
            group->predicted_resource_count = 0;
            c_tag_resource_cache_dynamic_predictor_atom_collector collector(state, prediction_molecule);
            bool success = state->m_tag_atom_generator->collect_tag_resources(tag_index, handle, &collector);
            c_tag_resource_cache_prediction_table *prediction_table = &state->m_precomputed_prediction_table;
            tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_quanta, &state->m_prediction_quanta);
            tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_atoms, &state->m_prediction_atoms);
            if (success) {
                long existing = tag_resource_cache_dynamic_predictor_find_identical_atomic_prediction_group(state, handle);
                if (existing != handle) {
                    state->m_prediction_quanta.count = state->m_prediction_atoms.elements[(unsigned short)handle].first_prediction_index;
                    state->m_prediction_atoms.count = (unsigned short)handle;
                    tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_quanta, &state->m_prediction_quanta);
                    tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_molecules, &state->m_prediction_molecules);
                    tag_resource_cache_dynamic_predictor_publish_list(&prediction_table->m_prediction_molecule_atoms, &state->m_prediction_molecule_atoms);
                    handle = existing;
                }
            }
            if (success) {
                long entry = tag_index_hash_table_add_entry(table, tag_index, 0, 0);
                if (entry != -1) {
                    table->data[entry].entry = handle;
                    result = handle;
                }
            }
        }
    }
    if (result != -1 && prediction_molecule != -1) {
        s_tag_resource_prediction_molecule *slot = &state->m_prediction_molecules.elements[prediction_molecule];
        tag_resource_cache_dynamic_predictor_try_to_add_unique_prediction_atom(state, slot->first_predicted_atom_index, &slot->predicted_atom_count, result);
    }
}

static __forceinline bool tag_resource_external_access_test_bit_short(const unsigned long *bits, int bit) {
    return ((1 << (bit & 31)) & bits[bit >> 5]) != 0;
}
// @address 0x150ca8 ?predict_molecule@c_tag_resource_cache_controller_demand_collector@@UAAEJ@Z
unsigned char c_tag_resource_cache_controller_demand_collector::predict_molecule(long prediction_molecule)
{
    unsigned short bit = (unsigned short)prediction_molecule;
    unsigned char result = tag_resource_external_access_test_bit(m_prediction_molecules, bit);
    if (result == 0) {
        c_tag_resource_cache_precompiled_predictor *table = m_actual_predictor->m_fixed_predictor;
#ifdef HALO3_64BIT
        s_bit_vector key16;
        s_bit_vector key2010;
        key16.bits = m_demanded_resources;
        key16.count = 0xffff;
        key2010.bits = m_prediction_atoms;
        key2010.count = 0xffff;
        result = 0;
        if (prediction_molecule != -1) {
            result = tag_resource_cache_prediction_table_predict_from_molecule(&table->m_precomputed_prediction_table, prediction_molecule, key2010, key16);
        }
#else
        u_resource_key64 key16;
        u_resource_key64 key2010;
        key16.address = m_demanded_resources;
        key16.low_word = 0xffff;
        key2010.address = m_prediction_atoms;
        key2010.low_word = 0xffff;
        result = 0;
        if (prediction_molecule != -1) {
            result = tag_resource_cache_prediction_table_predict_from_molecule(&table->m_precomputed_prediction_table, prediction_molecule, key2010.qword, key16.qword);
        }
#endif
        if (result != 0) {
            tag_resource_external_access_set_bit(m_prediction_molecules, bit);
        }
    }
    return result;
}

// @address 0x22e9f8 tag_resource_cache_prediction_table_predict_from_molecule
#ifdef HALO3_64BIT
extern "C" unsigned char tag_resource_cache_prediction_table_predict_from_molecule(c_tag_resource_cache_prediction_table *table, long prediction_molecule_handle, s_bit_vector out_predicted_atoms, s_bit_vector out_predicted_resources)
{
    struct { s_bit_vector vector; } first_bits = { out_predicted_atoms };
    struct { s_bit_vector vector; } second_bits = { out_predicted_resources };
#else
extern "C" unsigned char tag_resource_cache_prediction_table_predict_from_molecule(c_tag_resource_cache_prediction_table *table, long prediction_molecule_handle, __int64 out_predicted_atoms, __int64 out_predicted_resources)
{
    u_bit_vector_argument first_bits;
    u_bit_vector_argument second_bits;
    first_bits.qword = out_predicted_atoms;
    second_bits.qword = out_predicted_resources;
#endif
    unsigned char result = false;
    if ((unsigned long)prediction_molecule_handle < (unsigned long)table->m_prediction_molecules.count()) {
        const s_tag_resource_prediction_molecule *molecule = &table->m_prediction_molecules.begin()[prediction_molecule_handle & 0x1fffffff];
        long first_atom = molecule->first_predicted_atom_index;
        if (first_atom != -1) {
            long atom_count = molecule->predicted_atom_count;
            for (long i = 0; i < atom_count; i++) {
                int atom = table->m_prediction_molecule_atoms.begin()[first_atom + i];
                long bit = (unsigned short)atom;
                if (!tag_resource_external_access_test_bit_short(first_bits.vector.bits, (unsigned short)atom)) {
                    tag_resource_cache_prediction_table_predict_from_atom(table, atom, second_bits.vector);
                    tag_resource_external_access_set_bit(first_bits.vector.bits, bit);
                }
            }
            long resource_count = molecule->predicted_resource_count;
            long first_resource = molecule->first_predicted_resource_index;
            for (long i = 0; i < resource_count; i++) {
                long bit = (unsigned short)table->m_prediction_quanta.begin()[first_resource + i];
                tag_resource_external_access_set_bit(second_bits.vector.bits, bit);
            }
            result = true;
        }
    }
    return result;
}
