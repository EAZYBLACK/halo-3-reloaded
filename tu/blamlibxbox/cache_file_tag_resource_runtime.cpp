// blamlibxbox/cache_file_tag_resource_runtime.obj: from the records 0x86410 0x86628 0x866c8 0x86740 0x86878 0x86918 0x86ac8 0x86b08 0x879a0 0x879d8 0x87a10 0x87a40 0x88570 0x88b10 0x88bd8 0x88d50 0x101958 0x1019e0 0x141860 0x141b80 0x15fe58 0x19a168 0x1acb38 0x1aefc8 0x1aefe0 0x1af008 0x1af018 0x1af0a0 0x1af0e0 0x1af1d0 0x1af210 0x1af2b8 0x1af2c8 0x1af3b0 0x1af400 0x1af5e0 0x1af798 0x1af880 0x1afa20 0x1afa30 0x1afa40 0x1afa48 0x1afa68 0x1afb50 0x1afda8 0x1afe48 0x1aff08 0x1b0230 0x1b03a0 0x1b0400 0x1b05d8 0x1b12e0 0x1b13d8 0x1b13f8 0x1b1658 0x1b1ac8 0x1b1b68 0x1b1bf8 0x1b1c80 0x1b1e38 0x1b1f80 0x1b21e0 0x1b2290 0x1b22f8 0x1b23d0 0x1b24b0 0x1b26e8 0x1b2790 0x1b27c8 0x1b2838 0x1b2ab0 0x1b2c60 0x1b2cc8 0x1b2ce8 0x1b2d00 0x1b2d40 0x1b2e68 0x1b2f18 0x1b2f40 0x1b2f50 0x1b2fc8 0x1b30c8 0x1b3270 0x1b3368 0x1b33c0 0x1b3428 0x1b3460 0x1b3498 0x1b3508 0x1b3828 0x1b3a50 0x1b3b40 0x1b3c18 0x1b3d08 0x1b3e10 0x1b3f00 0x1b3fd8 0x1b4130 0x1b4220 0x1b4298 0x1b4308 0x1b4360 0x1b43c8 0x1b44a0 0x1b4520 0x1b4750 0x1b48f0 0x1b4e00 0x1b5468 0x1b5670 0x1b5750 0x1b58c8 0x1b5a78 0x1b5c60 0x1b5d80 0x1b5ef8 0x1b6ef0 0x21a688 0x21abb8 0x21ae60 0x21ba88 0x21bb78 0x21bc58 0x21bcd0 0x21bfd8 0x21c168 0x21c278 0x21c388 0x21c490 0x21c4f8 0x21c6e8 0x21fe50 0x21ff58 0x21ffc8 0x220028 0x220088 0x220168 0x220218
// @flags /TP /O2 /Oc
#include "saved_games/game_state_xenon_externs.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cache/native_streaming.h"
#endif
#include "shell/utility_drive.h"
#include "memory/runtime_state_allocation.h"
#include "memory/physical_memory_map_types.h"
#include "cache/cache_file_tag_resource_sort.h"
#include "memory/tls_data_arrays.h"
#include <xtl.h>
#include "cseries/crt_xdk.h"
#include "cseries/pointer_utilities.h"
#include "memory/data_types.h"
#include "memory/data.h"
#include "memory/physical_memory_allocation.h"
#include "tag_files/tag_groups.h"
#include "multithreading/synchronization.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "cache/cache_file_tag_resource_runtime_io.h"
#include "cache/tag_resource_runtime_access.h"
#include "cache/tag_resource_external_access_state.h"

#include "cache/cache_file_runtime_globals.h"


#include "cache/cache_file_globals.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cache/cache_file_mods.h"
#include "cache/cache_file_lifecycle.h"
extern "C" int __cdecl port_mod_map_is_overlay(const char *xbox_path);
static bool g_local_mod_resources;
#endif
#include "tag_files/files.h"
#include "tag_files/files_windows.h"
#include "text/font_cache.h"
#include "main/levels.h"
#if !defined(_XBOX) || defined(__clang__)
#include "main/main.h"
#endif
#include "saved_games/game_state_procs.h"
#include "saved_games/game_state_procs_externs.h"
#include "saved_games/game_state_xenon.h"
#include "cache/cache_file_bulk_reader.h"
#include "cache/cache_file_tag_resource_bulk_reader.h"
#include "tag_files/tag_resource_cache_external_access.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "scenario/scenario.h"
#include "cseries/async_helpers.h"
#include "cache/tag_resource_cache_thread_lock.h"
#include "memory/lruv_block_types.h"
#include "cache/cache_file_bulk_reader_slot_bits_types.h"
#include "memory/lruv_block_header_types.h"
#include "interface/gui_custom_bitmap_storage_hash_types.h"
#include "cache/cache_file_ancestor_list_types.h"
#include "cache/tag_resource_shortcut_cache_types.h"
#include "cache/async_io_file_types.h"
#include "tag_files/tag_resource_types.h"
#include "geometry/geometry_block_types.h"
#include "cache/synchronization_semaphore_types.h"
#include "cache/async_io_last_read_types.h"
#include "cache/cache_file_bulk_reader_set_bits_types.h"
#include "cache/critical_sections_types.h"
#include "multithreading/read_write_lock.h"
#include "memory/lruv_cache_types.h"
#include "cache/geometry_storage.h"
#include "physics/collision_bsp_cache_types.h"

// @address 0x76b8d0 g_geometry_globals
extern "C" {
s_geometry_globals g_geometry_globals = { 0, 0, 0, (c_cache_file_tag_resource_allocator *)&g_runtime_state_allocation };
}

#include "memory/physical_memory_map.h"
#include "cache/cache_file_resource_gestalt.h"
// @address 0x8c3f05 g_utility_drive_mounted
// @address 0x1bf0c0 ?write@s_cache_file_tag_resource_cursor@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
// @address 0x1c0210 ??0c_tag_resource_cache_new@@QAA@XZ
// @address 0x1c4de0 ??$_Unguarded_partition@PAUs_cache_file_tag_resource_relocation@@Us_cache_file_tag_resource_sort_key_predicate@@@std@@YA?AU?$pair@PAUs_cache_file_tag_resource_relocation@@PAU1@@0@PAUs_cache_file_tag_resource_relocation@@0Us_cache_file_tag_resource_sort_key_predicate@@@Z
// @address 0x1c5a58 ??$_Med3@PAUs_cache_file_tag_resource_relocation@@Us_cache_file_tag_resource_sort_key_predicate@@@std@@YAXPAUs_cache_file_tag_resource_relocation@@00Us_cache_file_tag_resource_sort_key_predicate@@@Z
// @address 0x1c48d0 ??$_Unguarded_partition@PAUs_cache_file_tag_resource_relocation@@Us_cache_file_tag_resource_sort_predicate@@@std@@YA?AU?$pair@PAUs_cache_file_tag_resource_relocation@@PAU1@@0@PAUs_cache_file_tag_resource_relocation@@0Us_cache_file_tag_resource_sort_predicate@@@Z
// @address 0x1c5730 ??$_Med3@PAUs_cache_file_tag_resource_relocation@@Us_cache_file_tag_resource_sort_predicate@@@std@@YAXPAUs_cache_file_tag_resource_relocation@@00Us_cache_file_tag_resource_sort_predicate@@@Z
// @address 0x22c6c0 ?find_with_offset@c_cache_file_resource_file_location_table@@QAAEJKJPAEPAK@Z
// @address 0x1c2770 ?is_resource_required@c_cache_file_tag_resource_runtime_manager_storage@@UBA_NJJ@Z
// @address 0x96410 ?get_control_data@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA?AV?$c_basic_buffer@X@@J_N@Z
// @address 0x16fec8 ?tag_resource_available@@YAPAXPBUs_tag_resource@@@Z
// @address 0x96ac8 ?get_interop_buffer@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA?AV?$c_basic_buffer@X@@J_N@Z
// @address 0x1bcb18 ?allocate@c_physical_memory_allocation@@UAAPAXIPBD@Z
// @address 0x1c4278 ?tag_resources_unlock_render_access@@YAPAUs_resource_access_cookie@@XZ
// @address 0x1c42e8 ?scenario_active_zone_is_tag_available@@YA_NJ@Z
// @address 0x96740 ?get_control_fixups@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA?AV?$c_wrapped_array@$$CBUs_tag_resource_fixup_location@@@@J@Z
// @address 0x96b08 ?get_interop_locations@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA?AV?$c_wrapped_array@$$CBUs_tag_resource_interop_location@@@@J@Z
// @address 0x979a0 ?get_root_address_fixup@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA?AVc_tag_resource_fixup@@J@Z
// @address 0x979d8 ?get_resource_definition@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAJJ@Z
// @address 0x97a10 ?get_resource_owner@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAJJ@Z
// @address 0x97a40 ?register_resource@c_cache_file_tag_resource_runtime_manager_storage@@UAA_NJJPAX@Z
// @address 0x1c26c8 ?unregister_resource@c_cache_file_tag_resource_runtime_manager_storage@@UAAXJJPAX@Z
// @address 0x22c5d0 ?find_direct@c_cache_file_resource_file_location_table@@QAAEJKJPAEPAK@Z
// @address 0x22c7a0 ?find_span@c_cache_file_resource_file_location_table@@QAA_NJKJPAK@Z
// @address 0x1aa0d8 ?scenario_handle_tag_resource_lock@@YAXJ@Z
// @address 0x22cfd8 cache_file_resource_get_first_handle_datum
// @address 0x22d040 tag_resource_fixed_array_get_second_handle
// @address 0x1c3408 ?get_required_page_index@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAJJ@Z
// @address 0x1c3440 ?get_optional_page_index@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAJJ@Z
// @address 0x1c4480 cache_file_tag_resource_cursor_new
// @address 0x1c4730 cache_file_tag_resource_sort_by_key
// @address 0x966c8 ?any_pageable_data@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
// @address 0x96918 ?any_optional_data@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
// @address 0x1befc0 ?allocate@c_cache_file_tag_resource_runtime_listener_storage@@UAAPAXIPBD@Z
// @address 0x233de8 ?deallocate@c_cache_file_tag_resource_runtime_listener_storage@@UAAXPAX@Z
// @address 0x1bf298 ?create@c_cache_file_tag_resource_codec_service@@UAAPAUs_cache_file_tag_resource_reader@@_KJV?$c_basic_buffer@X@@@Z
// @address 0x1bf2a8 cache_file_tag_resource_open_reader
// @address 0x1c5448 cache_file_tag_resource_sort_insertion_by_key
// @address 0x1c4500 cache_file_tag_resource_sort_by_offset
// @address 0x1c5650 cache_file_tag_resource_sort_heap_by_key
// @address 0x22cb20 cache_file_resource_get_datum_index
// @address 0x22ccb0 cache_file_resource_get_page_offset
// @address 0x22cdc0 cache_file_resource_get_element_by_index
// @address 0x22ced0 cache_file_resource_get_element_by_datum
// @address 0x1c3bf8 cache_file_tag_resource_runtime_manager_release_header_shared_file
#include "cseries/cseries.h"
#include <ppcintrinsics.h>
#include <string.h>
#include <stdlib.h>
#include <xutility>

struct s_data_array;

#include "cache/cache_file_tag_resource_vtable_list.h"

#include "memory/basic_buffer.h"
struct s_cache_file_resource_runtime_data_new
{
    c_basic_buffer<void> m_interop_buffer;
    c_basic_buffer<void> m_optional_control_buffer;
    c_basic_buffer<void> m_optional_interop_buffer;
};
struct s_resource_access_cookie;
#include "cache/cache_file_tag_resource_runtime_types.h"
#include "multithreading/synchronized_value.h"
struct s_tag_resource_definition;
class c_tag_resource_page_table;
class c_tag_resource_cache_file_prefetch_set;
 class c_tag_resource_page_table_io_listener;
class c_tag_resource_address_cache_control_interface;
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_lruv_cache_calls.h"
#include "cache/tag_resource_cache_new.h"
#include "cache/cache_file_tag_resource_runtime_manager_storage.h"

#include "multithreading/thread_tls.h"
#include "memory/bit_vectors.h"
#include "cache/cache_file_tag_resource_memory_stream.h"
struct s_cache_file_tag_resource_cursor_entry
{
    int start;
    int length;
    __forceinline int end() const { int result = length; result += start; return result; }
};
struct s_cache_file_tag_resource_cursor_source
{
    int unknown;
    int count;
    TAG_POINTER(s_cache_file_tag_resource_cursor_entry) entries;
};
struct s_cache_file_tag_resource_reader
{
    virtual bool set_buffer(c_basic_buffer<void> buffer) = 0;
};
struct s_cache_file_tag_resource_cursor : public s_cache_file_tag_resource_reader
{
    virtual bool set_buffer(c_basic_buffer<void> buffer) { m_buffer = buffer; return true; }
    virtual bool write(c_basic_buffer<void> data, c_basic_buffer<void> *out);
    virtual int is_at_end(c_basic_buffer<void> *out);
    const s_cache_file_tag_resource_cursor_source *source;
    c_basic_buffer<void> m_buffer;
    long m_position;
    long m_total_size;
    __forceinline s_cache_file_tag_resource_cursor(const s_cache_file_tag_resource_cursor_source *owner) : m_buffer(c_basic_buffer<void>::_uninitialized)
    {
        source = owner;
        memset(&m_buffer, 0, sizeof(m_buffer));
        m_position = 0;
        if (source->count == 0) {
            m_total_size = 0;
        } else {
            s_cache_file_tag_resource_cursor_entry *end = source->entries + source->count;
            m_total_size = end[-1].end();
        }
    }
};
#include "tag_files/tag_resource_internals_types.h"
#include "tag_files/tag_vertex_buffers.h"
struct s_cache_file_tag_interop_bulk_sizer
{
    __forceinline unsigned long get_next_offset_manual(unsigned long type_alignment_bits) const
    {
        return (total_size + (1 << type_alignment_bits) - 1) & (-1 << type_alignment_bits);
    }
    __forceinline void add_type_manually(unsigned long type_alignment_bits, unsigned long type_size)
    {
        if (alignment_bits <= type_alignment_bits)
            alignment_bits = type_alignment_bits;
        total_size = ((total_size + (1 << alignment_bits) - 1) & (-1 << alignment_bits)) + type_size;
    }
    __forceinline unsigned long get_size() const { return total_size; }
    __forceinline unsigned long get_unaligned_total_allocation_size() const
    {
        return total_size ? total_size + (1 << alignment_bits) - 1 : 0;
    }

    unsigned long alignment_bits;
    unsigned long total_size;
};
struct s_cache_file_tag_resource_page_reader
{
    virtual c_basic_buffer<void> get_buffer() const;
    virtual bool next_page(long *out_handle, c_basic_buffer<void> *buffer, bool *out_pending);
    c_cache_file_tag_resource_runtime_manager_storage *m_manager;
    long m_index;
};
struct s_cache_file_tag_resource_file_header;
struct s_cache_file_runtime_definition
{
    short salt;
    unsigned short flags;
    void *file_handle;
    void *overlapped_handle;
    long io_file_index;
    s_cache_file_tag_resource_file_header *tag_data;
    long file_offset;
    long file_index;
};
struct tag_resource_external_access_entry8;
struct tag_resource_external_access_entry20;
#include "saved_games/game_state_xenon_types.h"
struct s_data_array;
struct s_cache_file_runtime_definition_iterator
{
    void *m_datum;
    s_data_iterator m_iterator;
    __forceinline bool next()
    {
        m_datum = data_iterator_next(&m_iterator);
        return m_datum != 0;
    }
};
struct s_cache_file_bit_vector_target
{
    long actual_resource_count;
    unsigned long *active_resources;
    long actual_resource_owner_count;
    unsigned long *active_resource_owners;
    unsigned char cache_streaming_data;
};
#include <new>
struct s_cache_file_resource_streaming_sublocation_table
{
    s_cache_file_tag_resource_cursor_source source;
    long unknownc;
};
struct s_cache_file_tag_resource_sort_key_predicate
{
    char m_unused;
    bool operator()(const s_cache_file_tag_resource_relocation &a, const s_cache_file_tag_resource_relocation &b) const
    {
        return memcmp(&a.rollover_location, &b.rollover_location, sizeof(a.rollover_location)) < 0;
    }
};
#include "cache/cache_file_tag_resource_element_types.h"
#include "cache/cache_file_resource_elements.h"
#include "cache/cache_file_tag_resource_runtime_window_allocator_storage.h"
// 0x19a168 (scenario_handle_tag_resource_lock)
struct scenario;
#include "scenario/scenario_tag.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "structures/structure_runtime_resources.h"
#include "structures/structure_bsp_tag.h"
#include "cseries/xdk_memory.h"
// 0x1b0400
struct s_data_array;
class c_allocation_base;
#include "saved_games/game_state_procs_types.h"
class c_allocation_base;
struct s_cache_file_local_resource_location
{
    unsigned long flags;                            // bit 0: keyed, bit 1: shared, size << 2
    unsigned long memory_size;
    s_network_http_request_hash entire_checksum;
};
struct s_cache_file_insertion_point_resource_usage
{
    signed char initial_zone_set_index;
    unsigned long shared_required_locations[32];
    unsigned long local_required_locations[10];
};
// The page table occupies 0x28..0x2328; availability reads the same file.
struct s_cache_file_tag_resource_file_header
{
    // cache_file_try_to_get_shared_resource_usage returns &s_cache_file_header::trailing_fields.
    long trailing_fields[4];
    unsigned short resource_count;
    unsigned short page_count;
    unsigned long offset;
    s_tag_persistent_identifier key;
    s_cache_file_local_resource_location pages[320];
    unsigned char zone_count;
    s_cache_file_insertion_point_resource_usage insertion_point_usages[1];
};
// 0x1b1ac8: add a relocation for a datum index's element when its slot handle is present
struct s_cache_file_tag_resource_page_visitor_interface
{
    virtual void add_element_relocation(long datum_index, c_basic_buffer<void> buffer) = 0;
};
struct s_cache_file_tag_resource_page_visitor : public s_cache_file_tag_resource_page_visitor_interface
{
    virtual void add_element_relocation(long datum_index, c_basic_buffer<void> buffer);
    c_cache_file_tag_resource_runtime_manager_storage *m_manager;
};
// 0x1019e0: the definition and element words of a datum index (the owner is a view 20 bytes into the handle set)
// 0x1b1c80: load a play-list entry's map file: bind its page table, mark its element range and allocate its slot handle
struct s_cache_file_tag_resource_external_access_flush_view
{
    c_tag_resource_cache_dynamic_predictor state;
    unsigned long last_flush_time;
};
// 0x1b2fc8: when the active handle is set and the flag is clear, ask the slot's source (or the
// default/fallback emptiness value) whether the resource still needs loading; if so, resolve the
// datum's element and definition and hand them to the 0x1af400 worker
class c_sound_cache_hash_source;
#include "multithreading/synchronized_value.h"
#include "cache/asynchronous_io_marker_types.h"
#include "cache/cache_file_bulk_reader_types.h"
#include "tag_files/file_reference.h"
#include "main/main_halt.h"
// 0x1b2f50: run one bulk read through the async io arena while the busy flag is held
class c_indirect_cache_file_location_atlas;
class c_indirect_cache_file_bulk_read_iterator;
class c_sound_cache_hash_source;
class c_sound_cache_bulk_reader;
#include "cache/indirect_cache_file_bulk_read_iterator.h"
#include "cache/cache_file_bulk_reader_state_types.h"
// 0x1b3270: mark a tag and everything it depends on in the visitor's bit vector
struct c_resource_owner_traversal
{
    long root_tag_index;
    const s_cache_file_resource_gestalt *resource_gestalt;
    unsigned long *valid_resource_owners;
    long indent;
};
// 0x1b30c8: hand every resource of a tag (and of the tags it depends on) to a visitor. The override lives on a
// secondary base at +0x1c, so `this` arrives adjusted and get_gestalt() reads the manager through a copied this.
struct s_cache_file_tag_resource_graph_visitor
{
    virtual bool visit(void *context, long resource_handle) = 0;
};
#include "cache/tag_resource_page_datum.h"
// 0x1b05d8: c_cache_file_tag_resource_runtime_manager::initialize_for_new_map
class c_memcmp_equals
{
public:
    template <typename t_type>
    __forceinline bool operator()(const t_type &a, const t_type &b) const { return memcmp(&a, &b, sizeof(t_type)) == 0; }
};
template <typename t_element, typename t_value, typename t_compare>
class member_compare_val_t
{
public:
    __forceinline member_compare_val_t(t_value t_element::*member, const t_value &value) : m_value(value), m_member(member) {}
    __forceinline bool operator()(const t_element *element) const { return t_compare()(m_value, element->*m_member); }

    t_value m_value;
    t_value t_element::*m_member;
};

// the parts of <algorithm> std::sort uses here, as the XDK header spells them (<algorithm> includes <memory>, whose
// <exception> defines _bad_alloc_Message: its "bad allocation" literal stays in this object
// only from other objects at 0x82021290)
namespace std {
template<class _RanIt,
    class _Pr> inline
    void _Med3(_RanIt _First, _RanIt _Mid, _RanIt _Last, _Pr _Pred)
    {	// sort median of three elements to middle
    if (_DEBUG_LT_PRED(_Pred, *_Mid, *_First))
        std::swap(*_Mid, *_First);
    if (_DEBUG_LT_PRED(_Pred, *_Last, *_Mid))
        std::swap(*_Last, *_Mid);
    if (_DEBUG_LT_PRED(_Pred, *_Mid, *_First))
        std::swap(*_Mid, *_First);
    }

template<class _RanIt,
    class _Pr> inline
    void _Median(_RanIt _First, _RanIt _Mid, _RanIt _Last, _Pr _Pred)
    {	// sort median element to middle
    if (40 < _Last - _First)
        {	// median of nine
        size_t _Step = (_Last - _First + 1) / 8;
        _Med3(_First, _First + _Step, _First + 2 * _Step, _Pred);
        _Med3(_Mid - _Step, _Mid, _Mid + _Step, _Pred);
        _Med3(_Last - 2 * _Step, _Last - _Step, _Last, _Pred);
        _Med3(_First + _Step, _Mid, _Last - _Step, _Pred);
        }
    else
        _Med3(_First, _Mid, _Last, _Pred);
    }

template<class _RanIt,
    class _Pr> inline
    pair<_RanIt, _RanIt> _Unguarded_partition(_RanIt _First, _RanIt _Last,
        _Pr _Pred)
    {	// partition [_First, _Last), using _Pred
    _RanIt _Mid = _First + (_Last - _First) / 2;
    _Median(_First, _Mid, _Last - 1, _Pred);
    _RanIt _Pfirst = _Mid;
    _RanIt _Plast = _Pfirst + 1;

    while (_First < _Pfirst
        && !_DEBUG_LT_PRED(_Pred, *(_Pfirst - 1), *_Pfirst)
        && !_Pred(*_Pfirst, *(_Pfirst - 1)))
        --_Pfirst;
    while (_Plast < _Last
        && !_DEBUG_LT_PRED(_Pred, *_Plast, *_Pfirst)
        && !_Pred(*_Pfirst, *_Plast))
        ++_Plast;

    _RanIt _Gfirst = _Plast;
    _RanIt _Glast = _Pfirst;

    for (; ; )
        {	// partition
        for (; _Gfirst < _Last; ++_Gfirst)
            {
            if (_DEBUG_LT_PRED(_Pred, *_Pfirst, *_Gfirst))
                continue;
            if (_Pred(*_Gfirst, *_Pfirst))
                break;
            std::swap(*_Plast++, *_Gfirst);
            }
        for (; _First < _Glast; --_Glast)
            {
            if (_DEBUG_LT_PRED(_Pred, *(_Glast - 1), *_Pfirst))
                continue;
            if (_Pred(*_Pfirst, *(_Glast - 1)))
                break;
            std::swap(*--_Pfirst, *(_Glast - 1));
            }
        if (_Glast == _First && _Gfirst == _Last)
            return (pair<_RanIt, _RanIt>(_Pfirst, _Plast));

        if (_Glast == _First)
            {	// no room at bottom, rotate pivot upward
            if (_Plast != _Gfirst)
                std::swap(*_Pfirst, *_Plast);
            ++_Plast;
            std::swap(*_Pfirst++, *_Gfirst++);
            }
        else if (_Gfirst == _Last)
            {	// no room at top, rotate pivot downward
            if (--_Glast != --_Pfirst)
                std::swap(*_Glast, *_Pfirst);
            std::swap(*_Pfirst, *--_Plast);
            }
        else
            std::swap(*_Gfirst++, *--_Glast);
        }
    }

        // TEMPLATE FUNCTION find_if
template<class _InIt,
    class _Pr> inline
    _InIt _Find_if(_InIt _First, _InIt _Last, _Pr _Pred)
    {	// find first satisfying _Pred
    _DEBUG_RANGE(_First, _Last);
    _DEBUG_POINTER(_Pred);
    for (; _First != _Last; ++_First)
        if (_Pred(*_First))
            break;
    return (_First);
    }

template<class _InIt,
    class _Pr> inline
    _InIt find_if(_InIt _First, _InIt _Last, _Pr _Pred)
    {	// find first satisfying _Pred
    _ASSIGN_FROM_BASE(_First,
        _Find_if(_CHECKED_BASE(_First), _CHECKED_BASE(_Last), _Pred));
    return (_First);
    }

}


STATIC_ASSERT_ABI32(offsetof(c_tag_resource_cache_new, m_cache_address_cache) == 0xd0, runtime_cache_address_offset);
STATIC_ASSERT_ABI32(offsetof(c_tag_resource_cache_new, m_do_not_allocate_beyond_size) == 0x310, runtime_cache_flags_offset);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_cache_new) == 0x320, runtime_cache_size);
__forceinline const s_cache_file_tag_resource_data *
c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_entry(long resource_handle) const
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
    return &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
}

__forceinline void c_cache_file_tag_resource_runtime_manager_storage::bind_file_slots()
{
    c_cache_file_resource_stoler *allocator = this;
    m_optional_cache_backend.m_memory_stoler = allocator;
}

inline c_tag_resource_cache_new::c_tag_resource_cache_new()
{
}
static __forceinline void page_storage_first_allocation_reset(s_cache_file_tag_resource_cursor_storage *storage)
{
    if (storage->object != 0)
        storage->object = 0;
}
static __forceinline void page_storage_second_allocation_reset(s_cache_file_tag_resource_stream_storage *storage)
{
    if (storage->object != 0)
        storage->object = 0;
}
static __forceinline void page_storage_view_reset(c_cache_file_tag_resource_codec_service *page_storage)
{
    page_storage_second_allocation_reset(&page_storage->m_uncompressed_decompressor);
    page_storage_first_allocation_reset(&page_storage->m_streaming_sublocation_decompressor);
}

namespace {
static __forceinline void scenario_handle_tag_resource_unlock(long thread_index)
{
    memset(&g_collision_bsp_cache.thread_users[thread_index], 0, sizeof(s_collision_bsp_cache_user));
}
static __forceinline void tag_resource_shortcuts_handle_unlock()
{
    long thread_index = get_current_thread_index();
    scenario_handle_tag_resource_unlock(thread_index);
}
}
__forceinline s_resource_access_cookie *c_cache_file_tag_resource_runtime_manager::unlock_for_render_access()
{
    s_resource_access_cookie *result = 0;
    if (m_cache_file_resource_gestalt_index != -1)
        result = m_threaded_tag_resource_cache.m_render_access.unlock_access_for_current_thread_internal(true);
    return result;
}

c_basic_buffer<void> c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_control_data(long resource_handle, bool page)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    const c_basic_buffer<void> *buffer;
    // match: 0x96410: only the selected buffer path is initialized.
    c_basic_buffer<void> data(c_basic_buffer<void>::_uninitialized);
    if (page)
    {
        buffer = &m_resource_runtime_data[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)].m_optional_control_buffer;
    }
    else
    {
        const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
        data.m_address = (char *)gestalt->naive_control_data.address + entry->control_offset_offset;
        data.m_size = entry->control_size;
        buffer = &data;
    }
    return *buffer;
}

// @address 0x96628 ?get_pageable_offset@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAKJ@Z
unsigned long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_pageable_offset(long resource_handle)
{
    if (any_pageable_data(resource_handle))
    {
        const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
        const s_cache_file_tag_resource_data *entry =
            &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
        return m_file_location_table->m_file_location_table->handles[entry->location_index].pageable_location_offset;
    }
    return 0;
}

c_wrapped_array<const s_tag_resource_fixup_location>
c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_control_fixups(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    return c_wrapped_array<const s_tag_resource_fixup_location>(
        static_cast<const s_tag_resource_fixup_location *>(entry->fixups.elements), entry->fixups.count);
}

// @address 0x96878 ?get_optional_offset@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAKJ@Z
unsigned long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_optional_offset(long resource_handle)
{
    if (any_optional_data(resource_handle))
    {
        const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
        const s_cache_file_tag_resource_data *entry =
            &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
        return m_file_location_table->m_file_location_table->handles[entry->location_index].optional_location_offset;
    }
    return 0;
}

c_basic_buffer<void> c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_interop_buffer(long resource_handle, bool optional)
{
    c_basic_buffer<void> *buffer;
    if (optional)
        buffer = &m_resource_runtime_data[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)].m_optional_interop_buffer;
    else
        buffer = &m_resource_runtime_data[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)].m_interop_buffer;
    return *buffer;
}

c_wrapped_array<const s_tag_resource_interop_location>
c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_interop_locations(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    return c_wrapped_array<const s_tag_resource_interop_location>(entry->interop_locations.elements, entry->interop_locations.count);
}

c_tag_resource_fixup c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_root_address_fixup(long resource_handle)
{
    c_tag_resource_fixup fixup;
    fixup.value = get_entry(resource_handle)->memory_layout.root_address_fixup;
    return fixup;
}

long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_resource_definition(long resource_handle)
{
    return get_entry(resource_handle)->cache_file_build_time_type_index;
}

long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_resource_owner(long resource_handle)
{
    return get_entry(resource_handle)->owner_tag.index;
}

bool c_cache_file_tag_resource_runtime_manager_storage::register_resource(long tag_index, long resource_type, void *resource)
{
    bool result = false;
    if (tag_try_and_get_unsafe(tag_get_group_tag(tag_index), tag_index)) {
        if (m_resource_vtables[resource_type] && m_resource_vtables[resource_type]->on_load_from_cache_file)
            result = m_resource_vtables[resource_type]->on_load_from_cache_file(tag_index, resource);
        else
            result = true;
    }
    return result;
}

void *c_physical_memory_allocation::allocate(unsigned int size, const char *name)
{
    return ::_physical_memory_malloc((memory_stage)m_memory_stage, (char const *)(NULL), size, 1, (char const *)(NULL), -1);
}

void c_cache_file_tag_resource_runtime_manager_storage::unregister_resource(long tag_index, long resource_type, void *resource)
{
    if (m_resource_vtables[resource_type] && m_resource_vtables[resource_type]->on_dispose_from_cache &&
        tag_try_and_get_unsafe(tag_get_group_tag(tag_index), tag_index))
        m_resource_vtables[resource_type]->on_dispose_from_cache(tag_index, resource);
}

bool c_cache_file_tag_resource_runtime_manager_storage::is_resource_required(long tag_index, long resource_handle) const
{
    return bit_vector_test(m_required_resource_flags, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle));
}

bool c_cache_file_tag_resource_runtime_manager_storage::is_resource_unneeded(long tag_index, long resource_handle) const
{
    return !bit_vector_test(m_required_resource_flags, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle))
        && bit_vector_test(m_active_resource_flags, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle));
}

// @address 0x1befa8 ?allocate@c_tag_resource_page_range_allocator@@UAAXPAV?$c_basic_buffer@X@@K@Z
void c_tag_resource_page_range_allocator::allocate(c_basic_buffer<void> *buffer, unsigned long size)
{
    resize(buffer, size, size, 0);
}

// >>> 0x1aefe0
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_listener_storage, m_first) == 4, runtime_listener_first_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_listener_storage, m_second) == 0xc, runtime_listener_second_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_runtime_listener_storage) == 0x14, runtime_listener_size);
void *c_cache_file_tag_resource_runtime_listener_storage::allocate(unsigned int size, const char *name)
{
    unsigned long aligned_size = (size + 3) & ~3;
    void *const &top = m_second.m_address;
    m_second.m_address = (char *)m_second.m_address - aligned_size;
    m_second.m_size += aligned_size;
    return top;
}
// <<< 0x1aefe0

// @address 0x1bf0b0 ?set_buffer@s_cache_file_tag_resource_memory_stream@@UAA_NV?$c_basic_buffer@X@@@Z
bool s_cache_file_tag_resource_memory_stream::set_buffer(c_basic_buffer<void> buffer)
{
    m_buffer = buffer;
    return true;
}

// @address 0x1befe8 ?write@s_cache_file_tag_resource_memory_stream@@UAAHV?$c_basic_buffer@X@@PAV2@@Z
int s_cache_file_tag_resource_memory_stream::write(c_basic_buffer<void> data, c_basic_buffer<void> *written)
{
    // match: 0x1befe8: reading the size through a reference schedules its lwz from the homed argument before mr r28,r5
    const c_basic_buffer<void> &source = data;
    unsigned long size = source.m_size;
    int result = false;
    // match: 0x1befe8: a named stream pointer orders the final position add as add r11,size,position
    s_cache_file_tag_resource_memory_stream *stream = this;
    int &position = stream->m_position;
    if (position + size <= m_buffer.m_size) {
        c_basic_buffer<void> buffer = m_buffer;
        void *destination = buffer.get_range(position, size);
        memcpy(destination, source.m_address, size);
        if (written)
            *written = c_basic_buffer<void>(destination, size);
        result = true;
        position += size;
    }
    return result;
}

// @address 0x1bf070 ?is_at_end@s_cache_file_tag_resource_memory_stream@@UAAHPAV?$c_basic_buffer@X@@@Z
int s_cache_file_tag_resource_memory_stream::is_at_end(c_basic_buffer<void> *out)
{
    if (out && (unsigned long)m_position == m_buffer.m_size)
    {
        out->m_address = NULL;
        out->m_size = 0;
    }
    return m_position == m_buffer.m_size;
}

STATIC_ASSERT_ABI32(sizeof(s_cache_file_tag_resource_cursor) == 0x18, runtime_cursor_size);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_tag_resource_cursor, m_buffer) == 8, runtime_cursor_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_tag_resource_cursor, m_position) == 0x10, runtime_cursor_position_offset);

// @address 0x1bf1b0 ?is_at_end@s_cache_file_tag_resource_cursor@@UAAHPAV?$c_basic_buffer@X@@@Z
int s_cache_file_tag_resource_cursor::is_at_end(c_basic_buffer<void> *out)
{

    if (out != NULL && (unsigned long)m_position >= (unsigned long)m_total_size)
    {
        out->m_address = NULL;
        out->m_size = 0;
    }
    return (unsigned long)m_position >= (unsigned long)m_total_size;
}


// @address 0x1bf1f0 ?initialize@c_cache_file_tag_resource_codec_service@@QAAXPAVc_allocation_base@@V?$c_wrapped_array@$$CBUs_tag_persistent_identifier@@@@PAUc_cache_file_decompressor_registry@@V?$c_wrapped_array@$$CBUs_cache_file_resource_streaming_sublocation_table@@@@@Z
void c_cache_file_tag_resource_codec_service::initialize(c_allocation_base *allocator,
    c_wrapped_array<const s_tag_persistent_identifier> block, c_cache_file_decompressor_registry *resolver,
    c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> source)
{
    m_sublocation_tables = source;
    source_count = block.count();
    for (int index = 0; index < block.count(); ++index) {
        sources[index] = static_cast<s_cache_file_tag_resource_slot_source *>(resolver->resolve(&block[index]));
    }
    c_basic_buffer<void> buffer(c_basic_buffer<void>::_uninitialized);
    buffer.m_address = allocator->allocate(0x20000, "decompression buffer");
    buffer.m_size = 0x20000;
    this->m_decompression_scratch_buffer = buffer;
}

// @address 0x1bf390 ?release@c_cache_file_tag_resource_codec_service@@UAAX_KJPAVc_sound_cache_hash_source@@@Z
void c_cache_file_tag_resource_codec_service::release(unsigned long long position, long index, c_sound_cache_hash_source *source)
{
    if (index == -1)
    {
        m_uncompressed_decompressor.object = 0;
        return;
    }
    if ((index & (long)0x80000000) == 0)
    {
        sources[index]->handle(source);
        return;
    }
    m_streaming_sublocation_decompressor.object = 0;
}

// @address 0x1bfa00 ?initialize@c_cache_file_resource_optional_cache_backend@@UAAXW4e_map_memory_configuration@@PAUs_optional_cache_user_memory_configuration@@@Z
void c_cache_file_resource_optional_cache_backend::initialize(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *user_memory_configurations)
{
    m_active = true;
}

// @address 0x1bfa10 ?dispose@c_cache_file_resource_optional_cache_backend@@UAAXXZ
void c_cache_file_resource_optional_cache_backend::dispose()
{
    m_active = false;
}

// @address 0x1bfa20 ?try_to_allocate@c_cache_file_resource_optional_cache_backend@@UAAPAXJJJPAVc_optional_cache_user_callback@@@Z
void *c_cache_file_resource_optional_cache_backend::try_to_allocate(long slot_index, long load_mode, long token, c_optional_cache_user_callback *listener)
{
    return try_to_steal_memory(slot_index, load_mode, token, listener);
}

// @address 0x1bfa28 ?deallocate@c_cache_file_resource_optional_cache_backend@@UAAXJPAX@Z
void c_cache_file_resource_optional_cache_backend::deallocate(long slot_index, void *resource)
{
    m_cache_stoler.m_stolen_blocks[slot_index].callback = NULL;
    m_cache_stoler.m_stolen_blocks[slot_index].pinned = false;
    cache_file_resource_optional_cache_backend_free_memory(this, slot_index, resource);
}

static __forceinline void tag_resource_cache_stoler_hint_pending_steal(c_tag_resource_cache_stoler *data, int slot_index, int token)
{
    s_stolen_memory_user *request = &data->m_stolen_blocks[slot_index];
    if (request->pinned == 0 || request->pointer == NULL)
    {
        if (request->pending == 0)
            request->pending = 1;
        request->hint_age = data->m_current_age;
        request->size = token;
    }
}
static __forceinline void cache_file_tag_resource_runtime_bit_vector_clear(unsigned int *vector, int bit)
{
    vector[bit >> 5] &= ~(1 << (bit & 31));
}
// @address 0x1bfa48 ?try_to_steal_memory@c_cache_file_resource_optional_cache_backend@@QAAPAXHHHPAVc_optional_cache_user_callback@@@Z
void *c_cache_file_resource_optional_cache_backend::try_to_steal_memory(int slot_index, int load_mode, int token, c_optional_cache_user_callback *listener)
{
    void *result = NULL;
#if !defined(_XBOX) || defined(__clang__)
    // A released slot may still own storage below another live allocation.
    // Keep its physical size for the eventual window advance. A larger request
    // must retry after the slots above it have been released.
    const s_stolen_memory_user &held = m_cache_stoler.m_stolen_blocks[slot_index];
    if (held.pointer != NULL)
    {
        if (token > held.size)
            return NULL;
        token = held.size;
    }
#endif
    tag_resource_cache_stoler_hint_pending_steal(&m_cache_stoler, slot_index, token);
    if (m_cache_stoler.m_stolen_blocks[(__int64)slot_index].pointer == NULL)
    {
        if (load_mode == 2)
            try_to_steal_memory_blocking(slot_index);
        else
            cache_file_resource_optional_cache_backend_try_to_steal_memory_internal(this, slot_index);
    }
    if (m_cache_stoler.m_stolen_blocks[(__int64)slot_index].pointer != NULL)
    {
        cache_file_tag_resource_runtime_bit_vector_clear(m_pending_free_users, slot_index);
        m_cache_stoler.m_stolen_blocks[slot_index].callback = listener;
        m_cache_stoler.m_stolen_blocks[slot_index].pinned = 1;
        m_cache_stoler.m_stolen_blocks[slot_index].pending = 0;
        result = m_cache_stoler.m_stolen_blocks[(__int64)slot_index].pointer;
    }
    return result;
}

// @address 0x1bfb30 ?try_to_steal_memory_blocking@c_cache_file_resource_optional_cache_backend@@QAAXH@Z
void c_cache_file_resource_optional_cache_backend::try_to_steal_memory_blocking(int slot_index)
{
    if (m_cache_stoler.m_stolen_blocks[slot_index].pointer == NULL && m_cache_stoler.m_stolen_blocks[slot_index].pending != 0)
    {
        int token = m_cache_stoler.m_stolen_blocks[slot_index].size;
        bool all_empty = true;
        for (int next = slot_index + 1; next < 6; next++)
        {
            if (m_cache_stoler.m_stolen_blocks[next].pointer != NULL || (unsigned char)m_cache_stoler.m_stolen_blocks[next].pending != 0)
            {
                all_empty = false;
                break;
            }
        }
        if (all_empty)
        {
            void *resource = m_memory_stoler->allocate(token);
            if (resource != NULL)
                m_cache_stoler.m_stolen_blocks[slot_index].pointer = resource;
        }
    }
}

// @address 0x1bfd88 ?next_tracked_resource_handle@c_cache_file_tag_resource_setup_iterator@@UAA_NPAJ@Z
bool c_cache_file_tag_resource_setup_iterator::next_tracked_resource_handle(long *out)
{
    bool found = false;
    do
    {
        if (m_next_index >= (unsigned long)m_resource_gestalt->resources.count)
            return found;
        const s_cache_file_tag_resource_data *entry = &((const s_cache_file_tag_resource_data *)m_resource_gestalt->resources.address)[m_next_index];
        if (entry->resource_handle_salt != -1 && entry->cache_file_build_time_type_index != -1
            && (m_cache_streaming_data != 0 || (((const s_cache_file_tag_resource_definition *)m_resource_gestalt->resource_definitions.address)[entry->cache_file_build_time_type_index].flags & 2) == 0))
        {
            found = true;
            *out = (entry->resource_handle_salt << 16) | m_next_index;
        }
        m_next_index = m_next_index + 1;
    } while (!found);
    return found;
}

// @address 0x339ac g_d3d_texture_interop_vtable
// @rdata 0x820339ac..0x820339dc
static const s_tag_resource_interop_type g_d3d_texture_interop_vtable = {
    { 0x64017671, 0x437a46f0, 0x9a33c422, 0x517096e3 },
    { 0x9568e346, 0xb6c04fbc, 0xbffd7092, 0xfa348987 },
    0x34, 2, tag_d3d_texture_fixup, tag_d3d_texture_teardown
};
// @rdata-end

// @address 0x339dc g_d3d_texture_interleaved_interop_vtable
// @rdata 0x820339dc..0x82033a0c
static const s_tag_resource_interop_type g_d3d_texture_interleaved_interop_vtable = {
    { 0x90486d0a, 0x944a4941, 0x9fe79af0, 0x39e2e611 },
    { 0x90486d0a, 0x944a4941, 0x9fe79af0, 0x39e2e611 },
    0x68, 2, tag_d3d_texture_interleaved_fixup, tag_d3d_texture_interleaved_teardown
};
// @rdata-end

// @address 0x33a0c g_d3d_vertex_buffer_interop_vtable
// @rdata 0x82033a0c..0x82033a3c
static const s_tag_resource_interop_type g_d3d_vertex_buffer_interop_vtable = {
    { 0x12721193, 0x798f4648, 0xb08e254d, 0xfb5907df },
    { 0x12721193, 0x798f4648, 0xb08e254d, 0xfb5907df },
    0x28, 2, tag_d3d_vertex_buffer_fixup, tag_d3d_vertex_buffer_teardown
};
// @rdata-end

// @address 0x33a3c g_d3d_index_buffer_interop_vtable
// @rdata 0x82033a3c..0x82033a6c
static const s_tag_resource_interop_type g_d3d_index_buffer_interop_vtable = {
    { 0x08380d7d, 0xf14d4112, 0x82ce3471, 0x1e43a770 },
    { 0x08380d7d, 0xf14d4112, 0x82ce3471, 0x1e43a770 },
    0x28, 2, tag_d3d_index_buffer_fixup, tag_d3d_index_buffer_teardown
};
// @rdata-end

// @address 0x766068 k_tag_resource_interop_types
extern "C" {
const s_tag_resource_interop_type *k_tag_resource_interop_types[4] = {
    &g_d3d_vertex_buffer_interop_vtable,
    &g_d3d_index_buffer_interop_vtable,
    &g_d3d_texture_interop_vtable,
    &g_d3d_texture_interleaved_interop_vtable
};
}

// @address 0x1c12c0 cache_file_tag_resource_accumulate_interop_types
extern "C" bool cache_file_tag_resource_accumulate_interop_types(const s_cache_file_tag_resource_data *resource_data,
    s_cache_file_tag_interop_bulk_sizer *sizer,
    unsigned long *offset, unsigned long *size)
{
    bool result = false;
    if (resource_data->interop_locations.count > 0)
    {
        unsigned long first_alignment_bits = k_tag_resource_interop_types[resource_data->interop_locations.elements[0].interop_type_index]->alignment_bits;
        unsigned long start = (sizer->total_size + (1 << first_alignment_bits) - 1) & (-1 << first_alignment_bits);
        for (long interop_index = 0; interop_index < resource_data->interop_locations.count; interop_index++)
        {
            const s_tag_resource_interop_type *type = k_tag_resource_interop_types[resource_data->interop_locations.elements[interop_index].interop_type_index];
            unsigned long type_alignment_bits = type->alignment_bits;
            unsigned long type_size = type->size;
            unsigned long alignment_bits = sizer->alignment_bits > type_alignment_bits ? sizer->alignment_bits : type_alignment_bits;
            sizer->alignment_bits = alignment_bits;
            sizer->total_size = ((sizer->total_size + (1 << alignment_bits) - 1) & (-1 << alignment_bits)) + type_size;
        }
        unsigned long total_size = sizer->total_size - start;
        if (offset)
            *offset = start;
        if (size)
            *size = total_size;
        result = true;
    }
    return result;
}

static __forceinline long cache_file_tag_resource_find_tag(const tag_header *definition, unsigned long tag)
{
    long result = -1;
    for (long i = 0; i < definition->count; i++) {
        if (definition->tags[i].group_tag == tag)
            result = definition->tags[i].tag_index;
    }
    return result;
}

// @address 0x1c1b48 cache_file_tag_resource_get_play_list_strings
extern "C" c_typed_tag_block<s_cache_file_resource_shared_file> *cache_file_tag_resource_get_play_list_strings(
    c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    s_cache_file_resource_gestalt *default_block =
        (s_cache_file_resource_gestalt *)manager->m_header->instances[(short)manager->m_cache_file_resource_gestalt_index].definition;
    long found = cache_file_tag_resource_find_tag(manager->m_header, 'play');
    if (found != -1) {
        s_cache_file_resource_layout_table_definition *block
            = (s_cache_file_resource_layout_table_definition *)manager->m_header->instances[(short)found].definition;
        if (block != 0)
            return &block->layout_table.shared_files;
    }
    return &default_block->layout_table.shared_files;
}

// @address 0x1c1bd8 cache_file_tag_resource_get_play_list_keys
extern "C" c_typed_tag_block<s_tag_persistent_identifier> *cache_file_tag_resource_get_play_list_keys(
    c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    s_cache_file_resource_gestalt *default_block =
        (s_cache_file_resource_gestalt *)manager->m_header->instances[(short)manager->m_cache_file_resource_gestalt_index].definition;
    long found = cache_file_tag_resource_find_tag(manager->m_header, 'play');
    if (found != -1) {
        s_cache_file_resource_layout_table_definition *block
            = (s_cache_file_resource_layout_table_definition *)manager->m_header->instances[(short)found].definition;
        if (block != 0)
            return &block->layout_table.codec_definitions;
    }
    return &default_block->layout_table.codec_definitions;
}

#pragma pack(push, 4)
struct s_cache_file_runtime_handle_set;
static __forceinline s_cache_file_runtime_handle_stack &cache_file_tag_resource_handles(
    c_cache_file_tag_resource_runtime_manager_storage *manager);
static __forceinline s_data_array *&cache_file_tag_resource_definitions(c_cache_file_tag_resource_runtime_manager_storage *manager);
static __forceinline long &cache_file_tag_resource_active_handle(c_cache_file_tag_resource_runtime_manager_storage *manager);
static __forceinline bool &cache_file_tag_resource_pending_map(c_cache_file_tag_resource_runtime_manager_storage *manager);
static __forceinline c_tag_resource_cache_new &cache_file_tag_resource_cache(c_cache_file_tag_resource_runtime_manager_storage *manager);

#pragma pack(pop)

static __forceinline int cache_file_tag_resource_runtime_slot(int index)
{
    int slot;
    if (index == -1)
        slot = 0;
    else if (index == -2)
        slot = 4;
    else
        slot = index + 1;
    return slot;
}
static __forceinline int cache_file_tag_resource_runtime_handle(c_cache_file_tag_resource_runtime_manager_storage *manager, int index)
{
    int slot = cache_file_tag_resource_runtime_slot(index);
    if (slot == 4)
        return manager->m_zone_names.m_zone_set_index;
    return cache_file_tag_resource_handles(manager)[slot];
}

static __forceinline void cache_file_tag_resource_definition_set_pending(long *file_index, unsigned short *flags, long value)
{
    *file_index = value;
    *flags |= 1;
}

// @address 0x1c1e18 cache_file_tag_resource_runtime_manager_open_cache_file
void cache_file_tag_resource_runtime_manager_open_cache_file(
    s_cache_file_runtime_handle_set *set, long index, const char *path, const s_cache_file_resource_shared_file *shared_file, bool pending)
{
    // The handle set is the manager's storage; the handle-set spelling stays because
    // include/cache/cache_file_tag_resource_runtime.h owns this declaration.
    c_cache_file_tag_resource_runtime_manager_storage *manager = (c_cache_file_tag_resource_runtime_manager_storage *)set;
    s_cache_file_runtime_definition *definition
        = datum_get<s_cache_file_runtime_definition>(cache_file_tag_resource_definitions(manager), index);
    if (pending)
    {
        long file_index = cached_map_files_find_map(path);
        xenon_game_state_globals.pending_file_index = file_index;
        cache_file_tag_resource_definition_set_pending(&definition->file_index, &definition->flags, file_index);
    }
    {
        long file_index = cached_map_files_find_map(path);
        if (game_state_xenon_is_file_valid(file_index))
            definition->io_file_index = xenon_game_state_globals.files[file_index].bulk_read_handle;
    }
    {
        long file_index = cached_map_files_find_map(path);
        if (game_state_xenon_is_file_valid(file_index))
            definition->file_handle = xenon_game_state_globals.files[file_index].handle;
    }
    {
        long file_index = cached_map_files_find_map(path);
        if (game_state_xenon_is_file_valid(file_index))
            definition->overlapped_handle = xenon_game_state_globals.files[file_index].overlapped_handle;
    }
    if (shared_file != NULL && (shared_file->flags & 1) == 0)
        definition->file_offset = shared_file->io_offset;
    else
    {
        long file_index = cached_map_files_find_map(path);
        if (game_state_xenon_is_file_valid(file_index))
            definition->file_offset = xenon_game_state_globals.files[file_index].header.map_file_offsets[1];
    }
    definition->tag_data = (s_cache_file_tag_resource_file_header *)cache_file_try_to_get_shared_resource_usage(path);
}

// @address 0x1c2270 cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index
extern "C" int cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    int result = -1;
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_get_play_list_strings(manager);
    int index = 0;
    if (block->count() > 0) {
        do {
            unsigned char flag = ((*block)[index].flags >> 2) & 1;
            if (flag)
                result = index;
            index++;
        } while (index < block->count());
    }
    return result;
}

// @address 0x1c22d8 cache_file_tag_resource_runtime_manager_find_existing_shared_file_datum_index
extern "C" int cache_file_tag_resource_runtime_manager_find_existing_shared_file_datum_index(c_cache_file_tag_resource_runtime_manager_storage *manager, const char *path)
{
    int result = -1;
    char name[264];
    name[0] = 0;
    canonicalize_map_path(path, name);
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_get_play_list_strings(manager);
    int index = 0;
    if (block->count() > 0) {
        int offset = 0;
        do {
            char entry_name[256];
            entry_name[0] = 0;
            canonicalize_map_path((*block)[index].file_name, entry_name);
            if (::csstricmp((char const *)(name), (char const *)(entry_name)) == 0) {
                result = cache_file_tag_resource_runtime_handle(manager, index);
                break;
            }
            ++index;
            offset += 264;
        } while (index < block->count());
    }
    return result;
}

// @address 0x1c27a8 ?is_resource_unneeded@c_cache_file_tag_resource_runtime_manager_storage@@UBA_NJJ@Z

static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_get_range(c_basic_buffer<void> buffer, unsigned long offset, unsigned long size)
{
    return c_basic_buffer<void>(buffer, offset, size);
}

static __forceinline void tag_resource_cache_stoler_terminate_block(c_cache_file_resource_optional_cache_backend *slots, long slot_index)
{
    s_stolen_memory_user *slot = &slots->m_cache_stoler.m_stolen_blocks[slot_index];
    if (slot->pinned)
        slot->callback->terminate(slot->pointer);
    else
        cache_file_resource_optional_cache_backend_free_memory(slots, slot_index, slot->pointer);
}

static __forceinline void cache_file_tag_resource_slots_release_last(c_cache_file_resource_optional_cache_backend *slots)
{
    for (long slot_index = 5; slot_index >= 0; slot_index--)
    {
        if (slots->m_cache_stoler.m_stolen_blocks[slot_index].pointer)
        {
            tag_resource_cache_stoler_terminate_block(slots, slot_index);
            break;
        }
    }
}

// @address 0x1c2e48 ?allocate@c_cache_file_tag_resource_runtime_manager_storage@@UAAPAXK@Z
void * c_cache_file_tag_resource_runtime_manager_storage::allocate(unsigned long size)
{
    void *result = try_to_steal_memory(size);
    if (!result) {
        unsigned long available = m_result_window.available(m_window);
        if (available < size) {
            unsigned long needed = size - available;
            tag_resource_cache_new_try_to_buyback_memory_blocking(&m_resource_cache.m_cache, needed > size ? size : needed);
        }
        result = try_to_steal_memory(size);
    }
    return result;
}

// @address 0x1c2ef8 ?reclaim_stolen_memory@c_cache_file_tag_resource_runtime_manager_storage@@UAAXHJ@Z
void c_cache_file_tag_resource_runtime_manager_storage::reclaim_stolen_memory(int unused, long size)
{
    c_basic_buffer<void> &window = m_window;
    window.m_address = static_cast<char *>(window.m_address) + size;
    window.m_size -= size;
}

// @address 0x1c3340 cache_file_tag_resource_get_slot_definition
extern "C" s_cache_file_runtime_definition *cache_file_tag_resource_get_slot_definition(
    c_cache_file_tag_resource_runtime_manager_storage *manager, long slot)
{
    unsigned long handle;
    if (slot == -1) {
        slot = 0;
    } else if (slot == -2 || (slot = slot + 1) == 4) {
        slot = 4;
    }
    if (slot == 4)
        handle = manager->m_zone_names.m_zone_set_index;
    else
        handle = cache_file_tag_resource_handles(manager)[slot];
    return datum_get<s_cache_file_runtime_definition>(cache_file_tag_resource_definitions(manager), handle);
}

// @address 0x1c23b0 cache_file_tag_resource_runtime_manager_dispose_files
extern "C" void cache_file_tag_resource_runtime_manager_dispose_files(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    s_data_array **definitions = &cache_file_tag_resource_definitions(manager);
    s_cache_file_runtime_definition_iterator iterator;
    iterator.m_iterator.absolute_index = -1;
    iterator.m_iterator.index = -1;
    iterator.m_iterator.data = (s_data_array *)*definitions;
    while (iterator.next()) {
        if (datum_get<s_cache_file_runtime_definition>(*definitions, iterator.m_iterator.index)->flags & 1)
            xenon_game_state_globals.pending_file_index = -1;
        ::datum_delete(*definitions, iterator.m_iterator.index);
    }
    s_data_array *array = *definitions;
    cache_file_tag_resource_handles(manager).m_count = 0;
    array->valid = false;
    cache_file_tag_resource_active_handle(manager) = -1;
    cache_file_tag_resource_pending_map(manager) = false;
    manager->m_zone_names.reset();
}

// @address 0x1c3398 ?is_streamed@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
bool c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::is_streamed(long resource_handle)
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
    const s_cache_file_tag_resource_data *entry
        = &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
    return (bool)(_rotl(((const s_cache_file_tag_resource_definition *)gestalt->resource_definitions.address)[entry->cache_file_build_time_type_index].flags, 31) & 1)
        && !m_cache_streaming_data;
}

// @address 0x1c4200 tag_resources_lock_render
extern "C" void tag_resources_lock_render(void)
{
    c_cache_file_tag_resource_runtime_manager *storage = g_geometry_globals.manager;
    if (storage->m_cache_file_resource_gestalt_index != -1) {
        c_tag_resource_thread_access *sub = &storage->m_threaded_tag_resource_cache.m_render_access;
        sub->m_resource_access_state_read_write_lock.read_lock();
        c_tag_resource_cache_file_access_cache **values = sub->m_per_thread_access_cache;
        int slot = get_current_thread_index();
        c_tag_resource_cache_file_access_cache *access_cache = tag_resource_cache_thread_lock_lock_freeish_acquire_access_cache(sub->m_resource_thread_access_lock);
        values[slot] = access_cache;
        sub->m_per_thread_acquired_access_cache[slot] = 1;
    }
    scenario_handle_tag_resource_lock(get_current_thread_index());
}

s_resource_access_cookie *tag_resources_unlock_render_access()
{
    tag_resource_shortcuts_handle_unlock();
    return g_geometry_globals.manager->unlock_for_render_access();
}

bool scenario_active_zone_is_tag_available(long index)
{
    return index != NONE
        && bit_vector_test(g_geometry_globals.manager->m_active_tag_flags, DATUM_INDEX_TO_ABSOLUTE_INDEX(index));
}

// @address 0x1c4340 ?dispose@s_cache_file_tag_resource_buffer@@QAAXXZ
void s_cache_file_tag_resource_buffer::dispose()
{
    if (m_allocated) {
        m_allocated = 0;
        m_allocator->deallocate(m_address);
        m_address = 0;
        m_size = 0;
    }
}

// @address 0x1c43a8 cache_file_tag_resource_runtime_dispose
// shell_dispose passes &g_geometry_globals; the body works on the global itself.
extern "C" int cache_file_tag_resource_runtime_dispose(s_geometry_globals *globals)
{
    c_cache_file_tag_resource_runtime_manager *storage = g_geometry_globals.manager;
    page_storage_view_reset(&storage->m_codec_service);
    s_geometry_storage_member *member = &storage->m_threaded_tag_resource_cache.m_geometry_storage;
    s_geometry_second_base *second = member;
    second->m_access_lock.~c_read_write_lock();
    member->m_access_cache_thread_lock.m_access_cache_lock.~c_read_write_lock();
    storage->m_dynamic_resource_predictor.dispose();
    g_geometry_globals.storage = NULL;
    int result = g_geometry_globals.allocator->deallocate(g_geometry_globals.allocation.address);
    g_geometry_globals.allocation.address = NULL;
    g_geometry_globals.allocation.size = 0;
    return result;
}

// @address 0x3c1d4 ??_7s_cache_file_tag_resource_cursor@@6B@
// @address 0x1bf0b0 ?set_buffer@s_cache_file_tag_resource_cursor@@UAA_NV?$c_basic_buffer@X@@@Z

extern "C" inline s_cache_file_tag_resource_cursor *cache_file_tag_resource_cursor_new(
    s_cache_file_tag_resource_cursor_storage *storage, const s_cache_file_tag_resource_cursor_source *source)
{
    s_cache_file_tag_resource_cursor *object = new (align_pointer(storage->memory, 2)) s_cache_file_tag_resource_cursor(source);
    storage->object = object;
    return object;
}

static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_range(const c_basic_buffer<void> &buffer, unsigned long offset, unsigned long size)
{
    c_basic_buffer<void> result(c_basic_buffer<void>::_uninitialized);
    result.m_address = buffer.get_range(offset, size);
    result.m_size = size;
    // match: 0x1bf0c0: the explicit return copy keeps the pre-RA moves and register priorities.
    return c_basic_buffer<void>(result);
}

// >>> 0x1af0e0
// 0x1af0e0: the cursor's write: copies the part of a buffer that each entry covers to the entry's place in the
// destination, and advances the cursor's position by the buffer's size
bool s_cache_file_tag_resource_cursor::write(c_basic_buffer<void> data, c_basic_buffer<void> *out)
{
    unsigned long size = data.m_size;
    unsigned long offset = 0;
    for (long index = 0; index < source->count; index++)
    {
        s_cache_file_tag_resource_cursor_entry *entry = &source->entries[index];
        unsigned long position = m_position;
        unsigned long start = MAX(entry->start, position);
        unsigned long entry_end = entry->length + entry->start;
        unsigned long limit = position + size;
        unsigned long end = entry_end > limit ? limit : entry_end;
        if (start < end)
        {
            c_basic_buffer<void> destination = m_buffer;
            c_basic_buffer<void> entry_buffer = cache_file_tag_resource_buffer_range(destination, offset, entry->length);
            c_basic_buffer<void> source = cache_file_tag_resource_buffer_range(data, start - position, end - start);
            c_basic_buffer<void> target = cache_file_tag_resource_buffer_range(entry_buffer, start - entry->start, end - start);
            memcpy(target.m_address, source.m_address, source.m_size);
        }
        offset += entry->length;
    }
    if (out)
        *out = data;
    m_position += size;
    return true;
}
// <<< 0x1af0e0

// >>> 0x1af2c8
// 0x1af2c8: opens a reader over a buffer: slot -1 is a plain buffer stream, a set sign bit one of the cursors, any
// other slot asks that slot's source
// (the cursor is built by its out-of-line constructor)

// @address 0x3c1c8 ??_7s_cache_file_tag_resource_memory_stream@@6B@

extern "C" s_cache_file_tag_resource_reader *cache_file_tag_resource_open_reader(
    c_cache_file_tag_resource_codec_service *state, long slot, c_basic_buffer<void> buffer)
{
    s_cache_file_tag_resource_reader *reader;
    if (slot == -1)
    {
        s_cache_file_tag_resource_stream_storage *storage = &state->m_uncompressed_decompressor;
        s_cache_file_tag_resource_memory_stream *stream = new (align_pointer(storage->memory, 2)) s_cache_file_tag_resource_memory_stream();
        storage->object = stream;
        reader = (s_cache_file_tag_resource_reader *)stream;
        reader->set_buffer(buffer);
    }
    else if ((slot & (long)0x80000000) == 0)
    {
        reader = state->sources[slot]->open(buffer);
    }
    else
    {
        const s_cache_file_resource_streaming_sublocation_table *cursor_sources = state->m_sublocation_tables.begin();
        reader = (s_cache_file_tag_resource_reader *)cache_file_tag_resource_cursor_new(&state->m_streaming_sublocation_decompressor, &cursor_sources[slot & 0x7fffffff].source);
        reader->set_buffer(buffer);
    }
    return reader;
}
// <<< 0x1af2c8

// >>> 0x1af2b8
s_cache_file_tag_resource_reader *c_cache_file_tag_resource_codec_service::create(unsigned long long position, long index,
    c_basic_buffer<void> buffer)
{
    return cache_file_tag_resource_open_reader(this, index, buffer);
}
// <<< 0x1af2b8

static __forceinline void cache_file_tag_resource_sort_swap(s_cache_file_tag_resource_relocation *a, s_cache_file_tag_resource_relocation *b)
{
    s_cache_file_tag_resource_relocation temp = *b;
    *b = *a;
    *a = temp;
}

template std::pair<s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_relocation *>
std::_Unguarded_partition<s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_sort_predicate>(
    s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_sort_predicate);

template std::pair<s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_relocation *>
std::_Unguarded_partition<s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_sort_key_predicate>(
    s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_sort_key_predicate);

static __forceinline void cache_file_tag_resource_push_heap(s_cache_file_tag_resource_relocation *first, long hole, long top,
    const s_cache_file_tag_resource_relocation &value, s_cache_file_tag_resource_sort_predicate predicate)
{
    long parent = (hole - 1) / 2;
    while (top < hole && predicate(first[parent], value)) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}
// @address 0x1c58a8 cache_file_tag_resource_sort_adjust_heap
// match: 0x1c4500: inline lets cl expand this into the make_heap loop of cache_file_tag_resource_sort_by_offset; plain, its frame drops to __savegprlr_29
#if defined(_XBOX) && !defined(__clang__)
extern "C" inline
#else
extern "C"
#endif
void cache_file_tag_resource_sort_adjust_heap(s_cache_file_tag_resource_relocation *first, long hole, long bottom,
    s_cache_file_tag_resource_relocation value, s_cache_file_tag_resource_sort_predicate predicate)
{
    long top = hole;
    long child = (hole + 1) * 2;
    while (child < bottom) {
        if (predicate(first[child], first[child - 1]))
            child--;
        first[hole] = first[child];
        hole = child;
        child = (hole + 1) * 2;
    }
    if (child == bottom) {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    cache_file_tag_resource_push_heap(first, hole, top, value, predicate);
}

// @address 0x1c5c40 cache_file_tag_resource_sort_adjust_heap_by_key
// match: 0x1c5650: inline lets cl expand this into cache_file_tag_resource_sort_heap_by_key; plain, the call stays and its frame and registers move
#if defined(_XBOX) && !defined(__clang__)
extern "C" inline
#else
extern "C"
#endif
void cache_file_tag_resource_sort_adjust_heap_by_key(s_cache_file_tag_resource_relocation *first, long hole, long bottom,
    s_cache_file_tag_resource_relocation value, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    long top = hole;
    long child = (hole + 1) * 2;
    for (; child < bottom; child = (child + 1) * 2) {
        if (memcmp(&first[child].rollover_location, &first[child - 1].rollover_location, sizeof(first[child].rollover_location)) < 0)
            --child;
        first[hole] = first[child];
        hole = child;
    }
    if (child == bottom) {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    cache_file_tag_resource_sort_push_heap_by_key(first, hole, top, value, predicate);
}

// @address 0x1c5d60 cache_file_tag_resource_sort_rotate
extern "C" inline void cache_file_tag_resource_sort_rotate(s_cache_file_tag_resource_relocation *first, s_cache_file_tag_resource_relocation *mid,
    s_cache_file_tag_resource_relocation *last, long *distance_type, s_cache_file_tag_resource_relocation *value_type)
{
    long shift = mid - first;
    long factor = last - first;
    for (long temp = shift; temp != 0; )
    {
        long remainder = factor % temp;
        factor = temp;
        temp = remainder;
    }
    if (factor < last - first)
    {
        for (; 0 < factor; --factor)
        {
            s_cache_file_tag_resource_relocation *start = first + factor;
            s_cache_file_tag_resource_relocation *hole = start;
            s_cache_file_tag_resource_relocation value = *hole;
            s_cache_file_tag_resource_relocation *next = hole + shift;
            if (next == last)
                next = first;
            while (next != start)
            {
                *hole = *next;
                hole = next;
                if (shift < last - next)
                    next += shift;
                else
                    next = first + (shift - (last - next));
            }
            *hole = value;
        }
    }
}

// >>> 0x1b5468
// 0x1b5468: std::_Insertion_sort over the key predicate, as <algorithm> spells it (std::rotate inlined; its
// _Rotate is cache_file_tag_resource_sort_rotate, called with the distance and value type pointers it ignores)

static __forceinline void cache_file_tag_resource_rotate(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *mid, s_cache_file_tag_resource_relocation *last)
{
    if (first != mid && mid != last)
        cache_file_tag_resource_sort_rotate(first, mid, last, (long *)0, (s_cache_file_tag_resource_relocation *)0);
}
extern "C" void cache_file_tag_resource_sort_insertion_by_key(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    if (first != last)
        for (s_cache_file_tag_resource_relocation *next = first; ++next != last; )
            if (predicate(*next, *first))
            {
                s_cache_file_tag_resource_relocation *next1 = next;
                cache_file_tag_resource_rotate(first, next, ++next1);
            }
            else
            {
                s_cache_file_tag_resource_relocation *dest = next;
                for (s_cache_file_tag_resource_relocation *dest0 = dest; predicate(*next, *--dest0); )
                    dest = dest0;
                if (dest != next)
                {
                    s_cache_file_tag_resource_relocation *next1 = next;
                    cache_file_tag_resource_rotate(dest, next, ++next1);
                }
            }
}
// <<< 0x1b5468

// >>> 0x1b4520
// 0x1b4520: std::_Sort over the end-offset predicate, as <algorithm> spells it (make_heap and _Insertion_sort inlined;
// _Adjust_heap is cache_file_tag_resource_sort_adjust_heap; sort_heap is the identical copy
// main_game links as main_game_sort_heap)

static __forceinline void cache_file_tag_resource_make_heap(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_sort_predicate predicate)
{
    if (1 < last - first)
    {
        long bottom = last - first;
        for (long hole = bottom / 2; 0 < hole; )
        {
            --hole;
            cache_file_tag_resource_sort_adjust_heap(first, hole, bottom, s_cache_file_tag_resource_relocation(*(first + hole)), predicate);
        }
    }
}
static __forceinline void cache_file_tag_resource_insertion_sort(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_sort_predicate predicate)
{
    if (first != last)
        for (s_cache_file_tag_resource_relocation *next = first; ++next != last; )
            if (predicate(*next, *first))
            {
                s_cache_file_tag_resource_relocation *next1 = next;
                cache_file_tag_resource_rotate(first, next, ++next1);
            }
            else
            {
                s_cache_file_tag_resource_relocation *dest = next;
                for (s_cache_file_tag_resource_relocation *dest0 = dest; predicate(*next, *--dest0); )
                    dest = dest0;
                if (dest != next)
                {
                    s_cache_file_tag_resource_relocation *next1 = next;
                    cache_file_tag_resource_rotate(dest, next, ++next1);
                }
            }
}
extern "C" void cache_file_tag_resource_sort_by_offset(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, long ideal, s_cache_file_tag_resource_sort_predicate predicate)
{
    long count;
    for (; 32 < (count = last - first) && 0 < ideal; )
    {
        std::pair<s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_relocation *> mid = std::_Unguarded_partition(first, last, predicate);
        ideal /= 2, ideal += ideal / 2;
        if (mid.first - first < last - mid.second)
            cache_file_tag_resource_sort_by_offset(first, mid.first, ideal, predicate), first = mid.second;
        else
            cache_file_tag_resource_sort_by_offset(mid.second, last, ideal, predicate), last = mid.first;
    }
    if (32 < count)
    {
        cache_file_tag_resource_make_heap(first, last, predicate);
        main_game_sort_heap(first, last, predicate);
    }
    else if (1 < count)
        cache_file_tag_resource_insertion_sort(first, last, predicate);
}
// <<< 0x1b4520

// >>> 0x1b4750

extern "C" void cache_file_tag_resource_sort_by_key(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, long ideal, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    long count;
    for (; 32 < (count = last - first) && 0 < ideal; )
    {
        std::pair<s_cache_file_tag_resource_relocation *, s_cache_file_tag_resource_relocation *> mid = std::_Unguarded_partition(first, last, predicate);
        ideal /= 2, ideal += ideal / 2;
        if (mid.first - first < last - mid.second)
            cache_file_tag_resource_sort_by_key(first, mid.first, ideal, predicate), first = mid.second;
        else
            cache_file_tag_resource_sort_by_key(mid.second, last, ideal, predicate), last = mid.first;
    }
    if (32 < count)
    {
        long bottom = last - first;
        if (1 < bottom)
        {
            for (long hole = bottom / 2; 0 < hole; )
            {
                --hole;
                cache_file_tag_resource_sort_adjust_heap_by_key(first, hole, bottom, s_cache_file_tag_resource_relocation(*(first + hole)),
                    predicate);
            }
        }
        cache_file_tag_resource_sort_heap_by_key(first, last, predicate);
    }
    else if (1 < count)
        cache_file_tag_resource_sort_insertion_by_key(first, last, predicate);
}
// <<< 0x1b4750

// >>> 0x1b5670
// 0x1b5670: std::_Sort_heap over the memcmp predicate, as <algorithm> spells it (pop_heap inlined; _Adjust_heap is
// cache_file_tag_resource_sort_adjust_heap_by_key)

static __forceinline void cache_file_tag_resource_pop_heap(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_relocation *dest,
    s_cache_file_tag_resource_relocation value, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    *dest = *first;
    cache_file_tag_resource_sort_adjust_heap_by_key(first, 0, last - first, value, predicate);
}
static __forceinline void cache_file_tag_resource_pop_heap_0(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    cache_file_tag_resource_pop_heap(first, last - 1, last - 1, s_cache_file_tag_resource_relocation(*(last - 1)), predicate);
}
static __forceinline void cache_file_tag_resource_pop_heap(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    if (1 < last - first)
        cache_file_tag_resource_pop_heap_0(first, last, predicate);
}
extern "C" void cache_file_tag_resource_sort_heap_by_key(s_cache_file_tag_resource_relocation *first,
    s_cache_file_tag_resource_relocation *last, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    for (; 1 < last - first; --last)
        cache_file_tag_resource_pop_heap(first, last, predicate);
}
// <<< 0x1b5670

// @address 0x1c5ed8 cache_file_tag_resource_sort_push_heap_by_key
extern "C" void cache_file_tag_resource_sort_push_heap_by_key(s_cache_file_tag_resource_relocation *first, long hole, long top,
    s_cache_file_tag_resource_relocation value, s_cache_file_tag_resource_sort_key_predicate predicate)
{
    long parent = (hole - 1) / 2;
    while (top < hole && memcmp(&first[parent].rollover_location, &value.rollover_location, sizeof(value.rollover_location)) < 0) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}

// @address 0x22b9a8 cache_file_tag_resource_find_ready_slot
extern "C" long cache_file_tag_resource_find_ready_slot(const s_cache_file_bulk_reader_slot_set *set)
{
    long result = -1;
    unsigned long i = 0;
    const long ready_mask = set->mask_2;
    for (; i < NUMBEROF(set->slots); ++i) {
        if (TEST_BIT(ready_mask, i) && set->slots[i].bits.index == set->bits.offset) {
            result = i;
            break;
        }
    }
    return result;
}

void *tag_resource_available(const s_tag_resource *resource)
{
    void *result = 0;
    c_tag_resource_cache_file_access_cache *cache
        = g_geometry_globals.manager->m_threaded_tag_resource_cache.m_render_access.m_per_thread_access_cache[get_current_thread_index()];
    long resource_handle = resource->resource_handle;
    if (resource_handle != -1 && cache->m_cached_resource_handles[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)] != -1)
        result = cache->m_cached_resources[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
    return result;
}

unsigned char c_cache_file_resource_file_location_table::find_direct(
    long index, unsigned long offset, long unused, unsigned char *alternate, unsigned long *result)
{
    bool success = false;
    s_cache_file_resource_sections_location *entry = &handles[index];
    short first = entry->pageable_sublocation_table_index;
    if (first == -1)
    {
        s_cache_file_resource_file_location *node_base = elements;
        short node = entry->pageable_file_location_index;
        *alternate = 0;
        short next = node_base[node].streaming_sublocation_table_index;
        if (next != -1)
        {
            success = find_span(next, offset, unused, result);
        }
        else
        {
            *result = offset;
            success = true;
        }
    }
    else
    {
        short next = entry->optional_sublocation_table_index;
        if (next != -1 && find_span(next, offset, unused, result))
        {
            *alternate = 1;
            success = true;
        }
        else if (find_span(first, offset, unused, result))
        {
            *alternate = 0;
            success = true;
        }
    }
    return success;
}

unsigned char c_cache_file_resource_file_location_table::find_with_offset(
    // match: 0x22c6c0: without __restrict the found branches reorder li r3,1, the lwz of *result and the *alternate stb
    long index, unsigned long offset, long unused, unsigned char *__restrict alternate, unsigned long *__restrict result)
{
    bool success = false;
    s_cache_file_resource_sections_location *entry = &handles[index];
    short first = entry->pageable_sublocation_table_index;
    if (first == -1)
    {
        *alternate = 0;
        *result = offset;
        success = true;
    }
    else
    {
        short next = entry->optional_sublocation_table_index;
        if (next != -1 && find_span(next, offset, unused, result))
        {
            *result += entry->optional_location_offset;
            *alternate = 1;
            success = true;
        }
        else if (find_span(first, offset, unused, result))
        {
            *result += entry->pageable_location_offset;
            *alternate = 0;
            success = true;
        }
    }
    return success;
}

bool c_cache_file_resource_file_location_table::find_span(long list_index, unsigned long offset, long unused, unsigned long *result)
{
    bool found = false;
    const s_cache_file_resource_shared_page *page = &shared_pages.begin()[list_index];
    unsigned long packed = 0;
    for (long i = 0; i < page->stream_locations.count(); i++)
    {
        const s_cache_file_span *span = &page->stream_locations.begin()[i];
        if (offset < span->offset)
            break;
        if (offset - span->offset < span->size)
        {
            *result = packed - span->offset + offset;
            found = true;
            break;
        }
        packed += span->size;
    }
    return found;
}

static __forceinline s_structure_bsp_resources *cache_file_tag_resource_bsp_get_resources(
    const c_structure_bsp_resource_interface *resource_interface)
{
    unsigned int index = resource_interface->get_datum_index();
    s_geometry_storage_member *member = &g_geometry_globals.manager->m_threaded_tag_resource_cache.m_geometry_storage;
    s_geometry_second_base *secondary = member;
    return static_cast<s_structure_bsp_resources *>(
        secondary->m_per_thread_access_cache[get_current_thread_index()]->m_cached_resources[DATUM_INDEX_TO_ABSOLUTE_INDEX(index)]);
}
__forceinline const s_structure_bsp_resources *s_structure_bsp_resource::get_resources() const
{
    if (use_tag_resource)
        return cache_file_tag_resource_bsp_get_resources(&tag_resources);
    return (const s_structure_bsp_resources *)raw_resources.address;
}
static __forceinline bool scenario_tag_resource_structure_bsp_is_active(long structure_bsp_index)
{
    return structure_bsp_index >= 0 && structure_bsp_index < 16 && (g_active_structure_bsp_mask & (1 << structure_bsp_index)) != 0;
}
static __forceinline const structure_bsp *scenario_tag_resource_structure_bsp_get(long structure_bsp_index)
{
    const scenario *scenario_definition = global_scenario;
    return (const structure_bsp *)
        global_tag_instances[DATUM_INDEX_TO_ABSOLUTE_INDEX(
            ((scenario_structure_bsp_reference *)scenario_definition->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
            .definition;
}
void scenario_handle_tag_resource_lock(long thread_index)
{
    s_tag_resource_lock_cache_block *blocks = g_collision_bsp_cache.lock_blocks;
    memset(&blocks[thread_index], 0, sizeof(s_tag_resource_lock_cache_block));
    for (long structure_bsp_index = 0; structure_bsp_index < 16; structure_bsp_index++) {
        if (scenario_tag_resource_structure_bsp_is_active(structure_bsp_index)) {
            const structure_bsp *bsp = scenario_tag_resource_structure_bsp_get(structure_bsp_index);
const s_structure_bsp_resources *resources = bsp->resource_interface.get_resources();
            blocks[thread_index].collision_bsps[structure_bsp_index] = resources->collision_bsp;
resources = bsp->resource_interface.get_resources();
            blocks[thread_index].bounds[structure_bsp_index] = resources->bounds;
        }
    }
}

static __forceinline char *cache_file_tag_resource_buffer_end(const c_basic_buffer<void> &buffer)
{
    return (char *)buffer.m_address + buffer.m_size;
}
static __forceinline bool cache_file_tag_resource_buffer_contains(const c_basic_buffer<void> &outer, const c_basic_buffer<void> &inner)
{
    char *outer_address = (char *)outer.m_address;
    unsigned long outer_size = outer.m_size;
    char *address = (char *)inner.m_address;
    unsigned long size = inner.m_size;
    return address >= outer_address && address <= outer_address + outer_size && address + size >= outer_address && address + size <= outer_address + outer_size;
}

static __forceinline bool cache_file_tag_resource_page_key_less(const s_rollover_file_location &a, const s_rollover_file_location &b)
{
    return memcmp(&a, &b, sizeof(s_rollover_file_location)) < 0;
}

static __forceinline s_cache_file_tag_resource_relocation *cache_file_tag_resource_relocation_lower_bound(
    s_cache_file_tag_resource_relocation *first, s_cache_file_tag_resource_relocation *last, const s_rollover_file_location &key)
{
    long count = last - first;
    while (count > 0)
    {
        long half = count / 2;
        s_cache_file_tag_resource_relocation *middle = first + half;
        if (cache_file_tag_resource_page_key_less(middle->rollover_location, key))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}

// @address 0x1bf5c0 cache_file_resource_rollover_table_find_matching_entry
extern "C" bool cache_file_resource_rollover_table_find_matching_entry(c_cache_file_resource_rollover_table *list,
    const s_cache_file_runtime_definition *file, const s_cache_file_resource_file_location *page, c_basic_buffer<void> *buffer)
{
    bool result = false;
    s_rollover_file_location key;
    key.file = file->io_file_index;
    key.file_offset = file->file_offset + page->file_offset;
    key.file_size = page->file_size;
    key.memory_size = page->memory_size;
    s_cache_file_tag_resource_relocation *relocation = cache_file_tag_resource_relocation_lower_bound(list->entries, list->entries + list->count, key);
    if (relocation != list->entries + list->count && !cache_file_tag_resource_page_key_less(key, relocation->rollover_location) &&
        !cache_file_tag_resource_page_key_less(relocation->rollover_location, key))
    {
        if (cache_file_tag_resource_buffer_contains(list->m_entry_bounds, relocation->page_buffer))
        {
            result = true;
            *buffer = relocation->page_buffer;
        }
    }
    return result;
}

// @address 0x1bf778 cache_file_tag_resource_add_relocation
extern "C" void cache_file_tag_resource_add_relocation(c_cache_file_resource_rollover_table *list,
    const s_cache_file_runtime_definition *file, const s_cache_file_resource_file_location *page, c_basic_buffer<void> buffer)
{
    if (list->count == 16384)
        return;
    long index = list->count++;
    s_cache_file_tag_resource_relocation *relocation = &list->entries[index];
    relocation->rollover_location.file_offset = file->file_offset + page->file_offset;
    relocation->rollover_location.file_size = page->file_size;
    relocation->rollover_location.memory_size = page->memory_size;
    relocation->rollover_location.file = file->io_file_index;
    relocation->page_buffer = buffer;
    if (list->m_entry_bounds.m_size == 0)
        list->m_entry_bounds = buffer;
    if (list->m_entry_bounds.m_address > buffer.m_address)
    {
        c_basic_buffer<void> window(c_basic_buffer<void>::_uninitialized);
        window.m_address = buffer.m_address;
        window.m_size = cache_file_tag_resource_buffer_end(list->m_entry_bounds) - (char *)buffer.m_address;
        list->m_entry_bounds = window;
    }
    if (cache_file_tag_resource_buffer_end(list->m_entry_bounds) < cache_file_tag_resource_buffer_end(buffer))
    {
        c_basic_buffer<void> window(c_basic_buffer<void>::_uninitialized);
        window.m_address = list->m_entry_bounds.m_address;
        window.m_size = cache_file_tag_resource_buffer_end(buffer) - (char *)list->m_entry_bounds.m_address;
        list->m_entry_bounds = window;
    }
}

static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_intersection(c_basic_buffer<void> a, c_basic_buffer<void> b)
{
    char *start = (char *)MAX(a.m_address, b.m_address);
    char *end = cache_file_tag_resource_buffer_end(a) <= cache_file_tag_resource_buffer_end(b) ? cache_file_tag_resource_buffer_end(a)
                                                                                               : cache_file_tag_resource_buffer_end(b);
    c_basic_buffer<void> result(c_basic_buffer<void>::_uninitialized);
    result.m_address = start;
    result.m_size = end - start;
    return result;
}

static __forceinline bool cache_file_tag_resource_index_valid(long index, long count)
{
    const unsigned long &position = index;
    const unsigned long &limit = count;
    return position < limit;
}

static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_make(void *address, unsigned long size)
{
    c_basic_buffer<void> buffer(c_basic_buffer<void>::_uninitialized);
    buffer.m_address = address;
    buffer.m_size = size;
    return buffer;
}

static __forceinline void cache_file_tag_resource_copy(void *destination, const c_basic_buffer<void> &source)
{
    memcpy(destination, source.m_address, source.m_size);
}

// @address 0x1bf860 cache_file_resource_rollover_table_handle_resize
extern "C" void cache_file_resource_rollover_table_handle_resize(
    c_cache_file_resource_rollover_table *list, c_basic_buffer<void> old_buffer, c_basic_buffer<void> buffer)
{
    if (list->m_entry_bounds.m_size == 0)
        return;
    if (cache_file_tag_resource_buffer_contains(buffer, list->m_entry_bounds))
        return;
    if (list->m_entry_bounds.m_address < buffer.m_address)
    {
        const long &count = list->count;
        while (cache_file_tag_resource_index_valid(list->m_next_moved_entry_index, count))
        {
            s_cache_file_tag_resource_relocation *relocation = &list->entries[list->m_next_moved_entry_index];
            if (relocation->page_buffer.m_address >= buffer.m_address)
                break;
            if ((unsigned long)(cache_file_tag_resource_buffer_end(buffer) - cache_file_tag_resource_buffer_end(list->m_entry_bounds)) < relocation->page_buffer.m_size)
                break;
            const long &size = list->m_entry_bounds.m_size;
            char *start = (char *)list->m_entry_bounds.m_address;
            char *destination = start + size;
            list->m_entry_bounds = cache_file_tag_resource_buffer_make(
                list->m_entry_bounds.m_address, cache_file_tag_resource_buffer_end(list->m_entry_bounds) + relocation->page_buffer.m_size - start);
            c_basic_buffer<void> relocated(c_basic_buffer<void>::_uninitialized);
            relocated.m_address = destination;
            relocated.m_size = relocation->page_buffer.m_size;
            cache_file_tag_resource_copy(destination, relocation->page_buffer);
            relocation->page_buffer = relocated;
            list->m_next_moved_entry_index++;
        }
    }
    list->m_entry_bounds = cache_file_tag_resource_buffer_intersection(list->m_entry_bounds, buffer);
}
// >>> 0x1b0230

// <<< 0x1b0230

// @address 0xcc8 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_tag_resource_runtime_listener@@@
// @address 0x3c180 ??_7c_tag_resource_runtime_active_set@@6B@
// @address 0x3c200 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_tag_resource_runtime_active_set@@@
// @address 0x55a910 ?any_resources_active@c_cache_file_tag_resource_runtime_manager_storage@@UBA_NXZ
// @address 0x1c3400 ?is_resource_deferred@c_cache_file_tag_resource_runtime_manager_storage@@UBA_NJJ@Z
// @address 0x3c190 ??_7c_tag_resource_cache_file_prefetch_set@@6B@
// @address 0x3c210 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_tag_resource_paging_page_filter@@@
// @address 0x1c2818 ?page_is_necessary@c_cache_file_tag_resource_runtime_manager_storage@@UAA_NJ@Z
// @address 0x3c194 ??_7c_tag_resource_page_range_allocator@@6B@
// @address 0x1c3400 ?set_window@c_tag_resource_page_range_allocator@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
// @address 0x233de8 ?get_window@c_tag_resource_page_range_allocator@@UAAXPAUs_cache_file_tag_resource_window@@@Z
// @address 0x233de8 ?set_locked_window@c_tag_resource_page_range_allocator@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x233de8 ?lock_window@c_tag_resource_page_range_allocator@@UAAXXZ
// @address 0x3c214 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_tag_resource_page_range_allocator@@@
// @address 0x1c2a90 ?resize@c_cache_file_tag_resource_runtime_manager_storage@@UAA_NPAV?$c_basic_buffer@X@@KKJ@Z
// @address 0x1c2c40 ?get_window@c_cache_file_tag_resource_runtime_manager_storage@@UAAXPAUs_cache_file_tag_resource_window@@@Z
// @address 0x1c2ce0 ?reset_window@c_cache_file_tag_resource_runtime_manager_storage@@UAAXPAUs_cache_file_tag_resource_window@@@Z
// @address 0x1c2ca8 ?set_locked_window@c_cache_file_tag_resource_runtime_manager_storage@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x1c2cc8 ?lock_window@c_cache_file_tag_resource_runtime_manager_storage@@UAAXXZ
// @address 0x3c180 ??_7c_tag_resource_cache_file_reader@@6B@
// @address 0xdec ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_tag_resource_cache_file_reader@@@
// @address 0x1c2f20 ?update_io_state@c_cache_file_tag_resource_runtime_manager_storage@@UAAXXZ
// @address 0x200af8 ?wait_for_io@c_cache_file_tag_resource_runtime_manager_storage@@UAAXXZ
// @address 0x1c2f28 ?request_data@c_cache_file_tag_resource_runtime_manager_storage@@UAA_NPAVc_indirect_cache_file_bulk_read_iterator@@@Z
// @address 0x1c2fa0 ?request_data_async@c_cache_file_tag_resource_runtime_manager_storage@@UAA_NPBUs_indirect_cache_file_read_request@@PAVc_synchronized_long@@PAVc_asynchronous_io_marker@@@Z
// @address 0x3c190 ??_7c_indirect_cache_file_location_atlas@@6B@
// @address 0x998 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_indirect_cache_file_location_atlas@@@
// @address 0x1118a8 ?get_location@c_cache_file_tag_resource_runtime_manager_storage@@UAA_N_KPAUs_indirect_cache_file_location@@@Z
// @address 0x3c1b4 ??_7c_physical_memory_contiguous_region_listener@@6B@
// @address 0x3c230 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_physical_memory_contiguous_region_listener@@@
// @address 0x233de8 ?initialize_resize_buffer@c_cache_file_tag_resource_runtime_manager_storage@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x1c0380 ?resize_no_fail@c_cache_file_tag_resource_runtime_manager_storage@@UAAXV?$c_basic_buffer@X@@0@Z
// @address 0x233de8 ?dispose_resize_buffer@c_cache_file_tag_resource_runtime_manager_storage@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x3c190 ??_7s_cache_file_tag_resource_graph_interface@@6B@
// @address 0x3c23c ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bs_cache_file_tag_resource_graph_interface@@@
// @address 0x3c1b4 ??_7c_cache_file_resource_stoler@@6B@
// @address 0x3c240 ??_7c_cache_file_tag_resource_runtime_manager_storage@@6Bc_cache_file_tag_resource_window_allocator@@@
// @address 0x3c180 ??_7c_optional_cache_backend@@6B@


// @address 0x1b78 ??_7c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@6B@

// @address 0x110c ??_7c_cache_file_tag_resource_location_handler@@6B@

// @address 0x3c1c0 ??_7c_cache_file_tag_resource_runtime_listener_storage@@6B@

// @address 0x3c1e0 ??_7c_cache_file_tag_resource_codec_service@@6B@

// @address 0x3c1e8 ??_7c_cache_file_resource_optional_cache_backend@@6B@

STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_thread_access_storage, m_access_cache_storage) == 0x24, runtime_thread_access_storage_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_thread_access_storage, m_views) == 0x48, runtime_thread_access_view_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_runtime_thread_access_storage) == 0x80, runtime_thread_access_storage_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_cache_stoler) + offsetof(c_tag_resource_cache_stoler, m_stolen_blocks) == 0xc,
    runtime_file_slot_array_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_cache_stoler) == 8, runtime_file_slot_timestamp_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_pending_free_users) == 0x84, runtime_file_slot_bitmap_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_memory_stoler) == 0x88, runtime_file_slot_listener_offset);
STATIC_ASSERT_ABI32(sizeof(s_cache_file_tag_resource_runtime_resource_arrays) == 0x20, runtime_resource_arrays_size);

static __forceinline s_cache_file_runtime_handle_stack &cache_file_tag_resource_handles(
    c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_handles; }
static __forceinline s_data_array *&cache_file_tag_resource_definitions(c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_shared_file_handles; }
static __forceinline long &cache_file_tag_resource_active_handle(c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_zone_state.prefetching_shared_file_index; }
static __forceinline bool &cache_file_tag_resource_pending_map(c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_active_zone_changed; }
static __forceinline c_tag_resource_cache_new &cache_file_tag_resource_cache(c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_resource_cache.m_cache; }
static __forceinline c_cache_file_resource_uber_location_table &cache_file_tag_resource_elements(
    c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_element_set; }
static __forceinline c_cache_file_resource_rollover_table &cache_file_tag_resource_relocations(
    c_cache_file_tag_resource_runtime_manager_storage *manager)
{ return manager->m_relocations; }
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_handles) == 0x2b0bc, runtime_handles_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_shared_file_handles) == 0x2b0d0, runtime_definitions_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_element_set) == 0x2b0f4, runtime_elements_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_zone_names) == 0x50, runtime_slot_state_offset);

// @address 0x1c3df0 cache_file_tag_resource_compute_required_flags
extern "C" void cache_file_tag_resource_compute_required_flags(c_cache_file_tag_resource_runtime_manager *runtime, void *buffer, void *buffer2)
{
    s_cache_file_bit_vector_target target;
    const s_cache_file_resource_gestalt *block =
        (const s_cache_file_resource_gestalt *)runtime->m_active_tags_header->instances[(short)runtime->m_cache_file_resource_gestalt_index].definition;
    cache_file_tag_resource_bit_vector_target_initialize(&target, block->resources.count, buffer,
        g_cache_file_globals.tags_header->instance_count, buffer2, runtime->m_cache_streaming_data);
    cache_file_tag_resource_update_all_bits(&target, &block->global_zone_manifests);
    cache_file_tag_resource_update_masked_bits(&target, &block->default_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.active_bsp_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->static_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.active_bsp_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->dynamic_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.touched_bsp_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->designer_zone_manifests, runtime->m_active_zone_state.zone_state.active_designer_zone_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->cinematic_zone_manifests, runtime->m_active_zone_state.zone_state.active_cinematic_zone_mask);
    if (!runtime->m_active_zone_state.zone_state.using_designer_zones) {
        cache_file_tag_resource_update_all_bits(&target, &block->unattached_designer_zone_manifests);
    }
}

// @address 0x1c3ee0 cache_file_tag_resource_runtime_manager_set_active_zone_set
extern "C" void cache_file_tag_resource_runtime_manager_set_active_zone_set(c_cache_file_tag_resource_runtime_manager *runtime, void *buffer)
{
    s_cache_file_bit_vector_target target;
    const s_cache_file_resource_gestalt *block =
        (const s_cache_file_resource_gestalt *)runtime->m_active_tags_header->instances[(short)runtime->m_cache_file_resource_gestalt_index].definition;
    cache_file_tag_resource_bit_vector_target_initialize(&target, block->resources.count, buffer,
        g_cache_file_globals.tags_header->instance_count, 0, runtime->m_cache_streaming_data);
    cache_file_tag_resource_update_all_bits(&target, &block->global_zone_manifests);
    cache_file_tag_resource_update_masked_bits(&target, &block->default_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.pending_bsp_zone_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->static_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.pending_bsp_zone_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->dynamic_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.pending_bsp_zone_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->designer_zone_manifests, runtime->m_active_zone_state.zone_state.pending_designer_zone_mask);
    cache_file_tag_resource_update_masked_bits(&target, &block->cinematic_zone_manifests, runtime->m_active_zone_state.zone_state.pending_cinematic_zone_mask);
}

static __forceinline void cache_file_tag_resource_runtime_scratch_initialize(
    s_cache_file_bit_vector_target *scratch, long resource_count, void *resource_bits,
    long tag_count, void *tag_bits, unsigned char include_streamed_resources)
{
    scratch->actual_resource_count = resource_count;
    scratch->active_resources = (unsigned long *)resource_bits;
    scratch->actual_resource_owner_count = tag_count;
    scratch->active_resource_owners = (unsigned long *)tag_bits;
    scratch->cache_streaming_data = include_streamed_resources;
    // Full resource/tag flag words, matching the manager's [1024]/[625] flag arrays.
    if (scratch->active_resources)
        memset(scratch->active_resources, 0, sizeof(unsigned long) * 1024);
    if (scratch->active_resource_owners)
        memset(scratch->active_resource_owners, 0, sizeof(unsigned long) * 625);
}

// @address 0x1c4110 cache_file_tag_resource_compute_scenario_flags
extern "C" void cache_file_tag_resource_compute_scenario_flags(c_cache_file_tag_resource_runtime_manager_storage *runtime, unsigned long mask0,
    unsigned long mask1, unsigned long mask2, unsigned long mask3, void *buffer2)
{
    s_cache_file_bit_vector_target target;
    const s_cache_file_resource_gestalt *block =
        (const s_cache_file_resource_gestalt *)runtime->m_header->instances[(short)runtime->m_cache_file_resource_gestalt_index].definition;
    cache_file_tag_resource_runtime_scratch_initialize(&target, block->resources.count, 0,
        g_cache_file_globals.tags_header->instance_count, buffer2, runtime->m_streaming_enabled);
    cache_file_tag_resource_update_masked_bits(&target, &block->default_bsp_zone_manifests, mask0);
    cache_file_tag_resource_update_masked_bits(&target, &block->static_bsp_zone_manifests, mask0);
    cache_file_tag_resource_update_masked_bits(&target, &block->dynamic_bsp_zone_manifests, mask1);
    cache_file_tag_resource_update_masked_bits(&target, &block->designer_zone_manifests, mask2);
    cache_file_tag_resource_update_masked_bits(&target, &block->cinematic_zone_manifests, mask3);
    cache_file_tag_resource_update_all_bits(&target, &block->global_zone_manifests);
}

// @address 0x1c13b8 ?get_buffer@s_cache_file_tag_resource_page_reader@@UBA?AV?$c_basic_buffer@X@@XZ
c_basic_buffer<void> s_cache_file_tag_resource_page_reader::get_buffer() const
{
    return m_manager->m_relocations.m_entry_bounds;
}

STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_required_resource_flags) == 0x28294, runtime_required_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_active_resource_flags) == 0x29294, runtime_active_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_active_tag_flags) == 0x2a294, runtime_active_tag_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_locked) == 0x8b61d, runtime_locked_offset);
// @address 0x1bfee8 ??0c_cache_file_tag_resource_runtime_manager_storage@@QAA@XZ
c_cache_file_tag_resource_runtime_manager_storage::c_cache_file_tag_resource_runtime_manager_storage() :
    m_listener_link(&m_listener_storage),
    m_requested_buffer(), m_result_buffer(),
    m_handles(0), m_locked(false)
{
}

void c_cache_file_tag_resource_runtime_manager_storage::resize_no_fail(c_basic_buffer<void> old_buffer, c_basic_buffer<void> buffer)
{
    if (m_locked)
    {
        XPhysicalProtect(buffer.m_address, buffer.m_size, 4);
        cache_file_resource_rollover_table_handle_resize(&cache_file_tag_resource_relocations(this),
            old_buffer, buffer);
    }
}

static __forceinline void cache_file_resource_optional_cache_backend_initialize(c_cache_file_resource_optional_cache_backend *file_slots)
{
    file_slots->m_active = false;
    s_stolen_memory_user empty_slot = {};
    file_slots->m_cache_stoler.m_stolen_blocks[0] = empty_slot;
    file_slots->m_cache_stoler.m_stolen_blocks[1] = empty_slot;
    file_slots->m_cache_stoler.m_stolen_blocks[2] = empty_slot;
    file_slots->m_cache_stoler.m_stolen_blocks[3] = empty_slot;
    file_slots->m_cache_stoler.m_stolen_blocks[4] = empty_slot;
    file_slots->m_cache_stoler.m_stolen_blocks[5] = empty_slot;
}

static __forceinline void cache_file_tag_resource_cursor_reset(s_cache_file_resource_prefetch_map_state *cursor)
{
    cursor->insertion_point_index = -1;
    cursor->map_name.clear();
}

// @address 0x1c03e0 cache_file_tag_resource_runtime_manager_initialize
extern "C" void cache_file_tag_resource_runtime_manager_initialize(c_cache_file_tag_resource_runtime_manager_storage *storage, c_allocation_base *allocator)
{
    storage->m_streaming_enabled = CACHE_FILES_ENABLED && !g_utility_drive_mounted;
    storage->m_previous_game_mode = 0;
    storage->m_game_mode = 0;
    storage->m_cache_file_resource_gestalt_index = -1;
    cache_file_tag_resource_cache_initialize(&storage->m_resource_cache);
    g_physical_memory_globals.listener = storage;
    cache_file_resource_optional_cache_backend_initialize(&storage->m_optional_cache_backend);
    g_optional_cache_globals.cache_backends[1] = &storage->m_optional_cache_backend;
    storage->m_shared_file_handles = data_new("shared file handles", 5, sizeof(s_cache_file_runtime_definition), 0, (c_allocation_base *)&g_runtime_state_allocation);
    cache_file_tag_resource_cursor_reset(&storage->m_second_cursor);
    cache_file_tag_resource_cursor_reset(&storage->m_first_cursor);
}

static __forceinline bool cache_file_tag_resource_active_state_first_differs(
    const s_scenario_zone_state *a, const s_scenario_zone_state *b)
{
    return a->using_designer_zones != b->using_designer_zones || a->active_bsp_mask != b->active_bsp_mask || a->touched_bsp_mask != b->touched_bsp_mask || a->active_designer_zone_mask != b->active_designer_zone_mask || a->active_cinematic_zone_mask != b->active_cinematic_zone_mask;
}
static __forceinline bool cache_file_tag_resource_active_state_second_differs(
    const s_scenario_zone_state *a, const s_scenario_zone_state *b)
{
    return a->using_designer_zones != b->using_designer_zones || a->pending_bsp_zone_mask != b->pending_bsp_zone_mask || a->pending_designer_zone_mask != b->pending_designer_zone_mask || a->pending_cinematic_zone_mask != b->pending_cinematic_zone_mask;
}

// @address 0x1c3ce8 cache_file_tag_resource_set_active_state
extern "C" void cache_file_tag_resource_set_active_state(c_cache_file_tag_resource_runtime_manager_storage *manager, long, long,
    // match: 0x1c3ce8: without __restrict the lbz pair of the inlined active-state byte compare swaps r8/r9
    const s_scenario_zone_state *__restrict state)
{
    if (manager->m_locked)
        return;
    manager->m_required_resource_state_changed = !manager->m_state_valid
        || cache_file_tag_resource_active_state_first_differs(&manager->m_zone_state.zone_state, state);
    manager->m_active_resource_state_changed = cache_file_tag_resource_active_state_second_differs(&manager->m_zone_state.zone_state, state);
    manager->m_zone_state.zone_state = *state;
}

// @address 0x1c6ec8 cache_file_tag_resource_reset_active_state
extern "C" void cache_file_tag_resource_reset_active_state(void)
{
    s_scenario_zone_state state;
    memset(&state, 0, sizeof(state));
    state.using_designer_zones = 1;
    cache_file_tag_resource_set_active_state(g_geometry_globals.storage, -1, 0, &state);
}

static __forceinline void cache_file_tag_resource_flags_set(unsigned char *flags, unsigned char mask)
{
    *flags |= mask;
}

static __forceinline const s_tag_persistent_identifier *cache_file_tag_resource_file_key_find(
    const s_tag_persistent_identifier *first, const s_tag_persistent_identifier *last,
    const s_tag_persistent_identifier &key)
{
    for (; first != last; first++)
    {
        if (memcmp(&key, first, sizeof(s_tag_persistent_identifier)) == 0)
            break;
    }
    return first;
}

static __forceinline bool cache_file_tag_resource_file_key_list_find(const c_typed_tag_block<s_tag_persistent_identifier> *list,
    const s_tag_persistent_identifier &key, const s_tag_persistent_identifier **result)
{
    bool found = false;
    const s_tag_persistent_identifier *it = cache_file_tag_resource_file_key_find(list->begin(), list->begin() + list->count(), key);
    if (it != list->begin() + list->count())
    {
        *result = it;
        found = true;
    }
    return found;
}

// @address 0x22c818 cache_file_tag_resource_page_table_initialize
extern "C" void cache_file_tag_resource_page_table_initialize(s_data_array **table,
    const s_cache_file_tag_resource_file_header *header, const c_typed_tag_block<s_tag_persistent_identifier> *keys, long owner, long base_index)
{
    s_data_array *pages = *table;
    pages->valid = true;
    data_delete_all(pages);
    if (!header)
        return;
    unsigned long offset = header->offset;
    s_tag_persistent_identifier key = header->key;
    for (long page_index = 0; page_index < header->page_count;
        offset += ((header->pages[page_index].flags >> 2) + 0xfff) & ~0xfff, page_index++)
    {
        const s_cache_file_local_resource_location *page = &header->pages[page_index];
        long key_index = -1;
        if (page->flags & 1)
        {
            bool found = false;
            const s_tag_persistent_identifier *found_key;
            if (cache_file_tag_resource_file_key_list_find(keys, key, &found_key))
            {
                key_index = found_key - keys->begin();
                found = true;
            }
            if (!found)
                continue;
        }
        {
            long datum_index = datum_new_at_absolute_index(*table, page_index);
            s_cache_file_resource_file_location *datum = datum_get<s_cache_file_resource_file_location>(*table, datum_index);
            cache_file_tag_resource_flags_set(&datum->flags, 0x20);
            cache_file_tag_resource_flags_set(&datum->flags, 0x02);
            if (page->flags & 2)
                cache_file_tag_resource_flags_set(&datum->flags, 0x04);
            datum->codec_index = (unsigned char)key_index;
            datum->shared_file_index = owner;
            datum->shared_file_global_location_index = base_index != -1 ? page_index + base_index : -1;
            datum->file_offset = offset;
            datum->file_size = page->flags >> 2;
            datum->memory_size = page->memory_size;
            datum->hash = page->entire_checksum;
            datum->resource_reference_count = 0;
            datum->streaming_sublocation_table_index = -1;
        }
    }
}

// The runtime resources live in three arrays: a fixed array of 88-byte elements followed by two data arrays. An
// absolute index runs over all three; the datum of an element of the fixed array is made from its distance to the end.
// the datum index of an element of the set's fixed array (the same form as 0x21c490 / 0x21c4f8); the caller has
// checked the index against the array
static __forceinline long cache_file_resource_fixed_array_datum_index(const c_cache_file_resource_uber_location_table *set, long index)
{
    const c_cache_file_resource_file_location_table *array = set->m_file_location_table;
    // match: 0x22cb20: without it an index == -1 early-out (li r3,-1) appears and the array->elements subtraction drops
    __assume(index >= 0 && index < array->count);
    if (index == -1)
        return -1;
    const c_cache_file_resource_file_location_table *current = set->m_file_location_table;
    const char *element = reinterpret_cast<const char *>(current->elements) + (current->count - index) * long(sizeof(s_cache_file_resource_file_location));
    return (((element - reinterpret_cast<const char *>(array->elements)) / long(sizeof(s_cache_file_resource_file_location))) << 16) | index;
}
static __forceinline long cache_file_resource_data_array_datum_index(const s_data_array *array, long index)
{
    long result = -1;
    if (index != -1)
        result = (*(unsigned short *)(array->data + array->size * index) << 16) | index;
    return result;
}
static __forceinline bool cache_file_resource_index_in_range(long index, long base, long count)
{
    return index - base >= 0 && index - base < count;
}

static __forceinline char *cache_file_resource_data_array_get(const s_data_array *array, long datum_index)
{
    return array->data + DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) * 88;
}

// 0x21bfd8: the datum index of an absolute index
// >>> 0x21bfd8
extern "C" long cache_file_resource_get_datum_index(const c_cache_file_resource_uber_location_table *set, long index)
{
    long result = -1;
    if (cache_file_resource_index_in_range(index, 0, set->m_file_location_table->count))
    {
        result = cache_file_resource_fixed_array_datum_index(set, index);
    }
    else
    {
        long first_count = set->m_file_location_table->count;
        if (cache_file_resource_index_in_range(index, set->m_file_location_table->count, (*set->m_shared_location_table)->actual_count))
        {
            long datum_index = cache_file_resource_data_array_datum_index(*set->m_shared_location_table, index - first_count);
            result = (DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) + first_count) | (datum_index & 0xffff0000);
        }
        else
        {
            long second_count = (*set->m_shared_location_table)->maximum_count;
            long third_base = second_count + first_count;
            if (cache_file_resource_index_in_range(index, third_base, (*set->m_prefetch_location_table)->actual_count))
            {
                long datum_index = cache_file_resource_data_array_datum_index(*set->m_prefetch_location_table, index - second_count - first_count);
                result = (DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) + third_base) | (datum_index & 0xffff0000);
            }
        }
    }
    return result;
}
// <<< 0x21bfd8

// 0x21c388: the element of a datum index
// >>> 0x21c388
extern "C" s_cache_file_resource_file_location *cache_file_resource_get_element_by_datum(
    const c_cache_file_resource_uber_location_table *set, long datum_index)
{
    char *result = NULL;
    char *data;
    long offset;
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
    if (cache_file_resource_index_in_range(index, 0, set->m_file_location_table->count))
    {
        data = reinterpret_cast<char *>(set->m_file_location_table->elements);
        offset = index * 88;
    }
    else
    {
        const long &first_count = set->m_file_location_table->count;
        if (cache_file_resource_index_in_range(index, first_count, (*set->m_shared_location_table)->actual_count))
        {
            data = (*set->m_shared_location_table)->data;
            offset = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index - first_count) * 88;
        }
        else
        {
            if (cache_file_resource_index_in_range(index, (*set->m_shared_location_table)->maximum_count + first_count, (*set->m_prefetch_location_table)->actual_count))
                result = cache_file_resource_data_array_get(*set->m_prefetch_location_table, datum_index - (*set->m_shared_location_table)->maximum_count - first_count);
            return (s_cache_file_resource_file_location *)result;
        }
    }
    result = data + offset;
    return (s_cache_file_resource_file_location *)result;
}
// <<< 0x21c388

// >>> 0x21c168
// 0x21c168: the page and offset of a datum index's element
extern "C" unsigned long cache_file_resource_get_page_offset(const c_cache_file_resource_uber_location_table *set, long datum_index)
{
    unsigned long result = 0;
    char *data;
    long offset;
    const s_cache_file_resource_file_location *element;
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
    if (cache_file_resource_index_in_range(index, 0, set->m_file_location_table->count))
    {
        data = reinterpret_cast<char *>(set->m_file_location_table->elements);
        offset = index * 88;
    }
    else
    {
        const long &first_count = set->m_file_location_table->count;
        if (cache_file_resource_index_in_range(index, first_count, (*set->m_shared_location_table)->actual_count))
        {
            data = (*set->m_shared_location_table)->data;
            offset = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index - first_count) * 88;
        }
        else
        {
            if (cache_file_resource_index_in_range(index, (*set->m_shared_location_table)->maximum_count + first_count, (*set->m_prefetch_location_table)->actual_count))
            {
                element = (const s_cache_file_resource_file_location *)cache_file_resource_data_array_get(
                    *set->m_prefetch_location_table, datum_index - (*set->m_shared_location_table)->maximum_count - first_count);
                result = ((unsigned long)(unsigned short)element->shared_file_index << 20) | ((unsigned long)element->file_offset >> 12);
            }
            return result;
        }
    }
    element = (const s_cache_file_resource_file_location *)(data + offset);
    result = ((unsigned long)(unsigned short)element->shared_file_index << 20) | ((unsigned long)element->file_offset >> 12);
    return result;
}
// <<< 0x21c168

// >>> 0x21c278
// 0x21c278: the element of an absolute index
extern "C" s_cache_file_resource_file_location *cache_file_resource_get_element_by_index(
    const c_cache_file_resource_uber_location_table *set, long index)
{
    char *result = NULL;
    if (cache_file_resource_index_in_range(index, 0, set->m_file_location_table->count))
    {
        result = reinterpret_cast<char *>(set->get_first_element(index));
    }
    else
    {
        long first_count = set->m_file_location_table->count;
        if (cache_file_resource_index_in_range(index, set->m_file_location_table->count, (*set->m_shared_location_table)->actual_count))
        {
            result = cache_file_resource_data_array_get(*set->m_shared_location_table, cache_file_resource_data_array_datum_index(*set->m_shared_location_table, index - first_count));
        }
        else
        {
            long second_count = (*set->m_shared_location_table)->maximum_count;
            if (cache_file_resource_index_in_range(index, second_count + first_count, (*set->m_prefetch_location_table)->actual_count))
                result = cache_file_resource_data_array_get(
                    *set->m_prefetch_location_table, cache_file_resource_data_array_datum_index(*set->m_prefetch_location_table, index - second_count - first_count));
        }
    }
    return (s_cache_file_resource_file_location *)result;
}
// <<< 0x21c278

extern "C" long cache_file_resource_get_first_handle_datum(const c_cache_file_resource_uber_location_table *set, long index)
{
    c_cache_file_resource_file_location_table *array = set->m_file_location_table;
    long first = array->handles[index].pageable_file_location_index;
    if (first == -1)
        return -1;
    c_cache_file_resource_file_location_table *current = set->m_file_location_table;
    const char *element = reinterpret_cast<const char *>(current->elements) + (current->count - first) * long(sizeof(s_cache_file_resource_file_location));
    return (((element - reinterpret_cast<const char *>(array->elements)) / long(sizeof(s_cache_file_resource_file_location))) << 16) | first;
}

// @address 0x22d230 cache_file_tag_resource_cache_initialize
void cache_file_tag_resource_cache_initialize(s_cache_file_tag_resource_runtime_cache_storage *storage)
{
    c_tag_resource_cache_new *cache = &storage->m_cache;
    long &runtime_count=cache->m_do_not_allocate_beyond_size; runtime_count=0;
    cache->m_can_eat_up_memory = 1;
    cache->m_cache_controller.m_optional_caching_enabled = 1;
    cache->m_cache_controller.m_throttle_demand_to_io = 0;
    c_tag_resource_cache_thread_lock_lock_freeish *thread_lock = &cache->m_access_cache_thread_lock;
    thread_lock->m_blocking_update = false;
    thread_lock->m_access_cache_lock.setup(k_crit_section_simple_resource_cache_access_rw_lock, k_semaphore_simple_resource_cache_publish_rw_lock);
    thread_lock->m_available_caches.initialize(3);
    thread_lock->m_on_release_events.initialize(3);
    c_cache_file_tag_resource_runtime_thread_access_storage *access = &storage->m_render_access;
    cache->m_enable_optional_resources = true;
    cache->m_enable_incremental_publish = 1;
    cache->m_publish_every_frame = false;
    cache->m_use_fast_prediction = 1;
    cache->m_validate_all_pages = false;
    cache->m_idle_signal_flags = 0;
    access->m_access_lock.setup(k_crit_section_resource_threading_access_rw_lock, k_semaphore_resource_threading_access_rw_lock);
    c_cache_file_tag_resource_runtime_thread_access_storage::s_thread_views views;
    views.acquired.data = access->m_acquired_access_storage;
    views.caches.count = NUMBEROF(access->m_access_cache_storage);
    views.caches.data = access->m_access_cache_storage;
    views.acquired.count = NUMBEROF(access->m_acquired_access_storage);
    access->m_views = views;
    for (long *slot = access->m_views.acquired.data, *end = slot + access->m_views.acquired.count; slot != end; slot++)
        *slot = 0;
    for (c_tag_resource_cache_file_access_cache **slot = access->m_views.caches.data, **end = slot + access->m_views.caches.count; slot != end; slot++)
        *slot = NULL;
    access->m_resource_thread_access_lock = NULL;
}

// @address 0x98570 cache_file_resource_optional_cache_backend_try_to_steal_memory_internal
extern "C" void cache_file_resource_optional_cache_backend_try_to_steal_memory_internal(c_cache_file_resource_optional_cache_backend *slots, int request_index)
{
    if (slots->m_cache_stoler.m_stolen_blocks[request_index].pointer == NULL && slots->m_cache_stoler.m_stolen_blocks[request_index].pending != 0)
    {
        int token = slots->m_cache_stoler.m_stolen_blocks[request_index].size;
        bool all_empty = true;
        for (int next = request_index + 1; next < 6; next++)
        {
            if (slots->m_cache_stoler.m_stolen_blocks[next].pointer != NULL || (unsigned char)slots->m_cache_stoler.m_stolen_blocks[next].pending != 0)
            {
                all_empty = false;
                break;
            }
        }
        if (all_empty)
        {
            void *resource = slots->m_memory_stoler->try_to_steal_memory(token);
            if (resource != NULL)
                slots->m_cache_stoler.m_stolen_blocks[request_index].pointer = resource;
        }
    }
}

// @address 0x98b10 ?tag_resources_lock_game@@YAJXZ
long tag_resources_lock_game(void)
{
    int result = 0;
    c_cache_file_tag_resource_runtime_manager *storage = g_geometry_globals.manager;
    bool busy = false;
    if (storage->m_cache_file_resource_gestalt_index != -1) {
        busy = storage->m_threaded_tag_resource_cache.m_render_access.m_per_thread_acquired_access_cache[get_current_thread_index()] != 0;
    }
    if (!busy) {
        if (storage->m_cache_file_resource_gestalt_index != -1) {
            c_tag_resource_thread_access *sub = &storage->m_threaded_tag_resource_cache.m_render_access;
            sub->m_resource_access_state_read_write_lock.read_lock();
            c_tag_resource_cache_file_access_cache **values = sub->m_per_thread_access_cache;
            int slot = get_current_thread_index();
            c_tag_resource_cache_file_access_cache *access_cache = tag_resource_cache_thread_lock_lock_freeish_acquire_access_cache(sub->m_resource_thread_access_lock);
            values[slot] = access_cache;
            sub->m_per_thread_acquired_access_cache[slot] = 1;
        }
        result = 1;
        scenario_handle_tag_resource_lock(get_current_thread_index());
    }
    return result;
}

// @address 0x98bd8 tag_resource_cache_thread_lock_lock_freeish_acquire_access_cache
extern "C" c_tag_resource_cache_file_access_cache *tag_resource_cache_thread_lock_lock_freeish_acquire_access_cache(c_tag_resource_cache_thread_lock_lock_freeish *lock)
{
    c_tag_resource_cache_file_access_cache *result = 0;
    lock->m_access_cache_lock.read_lock();
    internal_critical_section_enter(47);
    c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache *cache = lock->m_active_access_cache;
    __lwsync();
    if (cache) {
        _InterlockedIncrement(&cache->m_reference_count);
        result = (c_tag_resource_cache_file_access_cache *)cache;
    }
    internal_critical_section_leave(47);
    return result;
}

// @address 0x98d50 ?tag_resources_unlock_game@@YAXAAJ@Z
void tag_resources_unlock_game(long & _sym_p0)
{
    if (*((int *)&_sym_p0) == 1) {
        tag_resource_shortcuts_handle_unlock();
        c_cache_file_tag_resource_runtime_manager *storage = g_geometry_globals.manager;
        if (storage->m_cache_file_resource_gestalt_index != -1) {
            c_tag_resource_thread_access *sub = &storage->m_threaded_tag_resource_cache.m_render_access;
            s_resource_access_cookie *cookie = sub->unlock_access_for_current_thread_internal(false);
            sub->m_resource_thread_access_lock->release_access_cache((c_tag_resource_cache_file_access_cache *)cookie);
        }
        *((int *)&_sym_p0) = 0;
    }
}

// @address 0x111820 ?get_page_position@c_cache_file_tag_resource_location_handler@@UAA_JJ@Z
__int64 c_cache_file_tag_resource_location_handler::get_page_position(long handle)
{
    return handle;
}

static __forceinline void cache_file_tag_resource_bit_vector_or(long count, unsigned long *dst, const unsigned long *src)
{
    for (long i = 0; i < (count + 31) >> 5; i++)
        dst[i] |= src[i];
}

// @address 0x230bd0 cache_file_tag_resource_update_bit_vector
extern "C" void cache_file_tag_resource_update_bit_vector(s_cache_file_bit_vector_target *target, const s_cache_file_zone_manifest *sources)
{
    if (target->active_resources)
    {
        cache_file_tag_resource_bit_vector_or(target->actual_resource_count, target->active_resources, (const unsigned long *)sources->required_resources_bitvector.address);
        if (target->cache_streaming_data)
            cache_file_tag_resource_bit_vector_or(target->actual_resource_count, target->active_resources, (const unsigned long *)sources->streamed_resources_bitvector.address);
    }
    if (target->active_resource_owners)
        cache_file_tag_resource_bit_vector_or(target->actual_resource_owner_count, target->active_resource_owners, (const unsigned long *)sources->active_resource_owners.address);
}

// @address 0x230aa0 cache_file_tag_resource_bit_vector_target_initialize
extern "C" s_cache_file_bit_vector_target *cache_file_tag_resource_bit_vector_target_initialize(
    s_cache_file_bit_vector_target *scratch, long resource_count, void *resource_bits,
    long tag_count, void *tag_bits, unsigned char include_streamed_resources)
{
    scratch->actual_resource_count = resource_count;
    scratch->active_resources = (unsigned long *)resource_bits;
    scratch->actual_resource_owner_count = tag_count;
    scratch->active_resource_owners = (unsigned long *)tag_bits;
    scratch->cache_streaming_data = include_streamed_resources;
    // Full resource/tag flag words, matching the manager's [1024]/[625] flag arrays.
    if (scratch->active_resources)
        memset(scratch->active_resources, 0, sizeof(unsigned long) * 1024);
    if (scratch->active_resource_owners)
        memset(scratch->active_resource_owners, 0, sizeof(unsigned long) * 625);
    return scratch;
}

// @address 0x230b10 cache_file_tag_resource_update_masked_bits
extern "C" void cache_file_tag_resource_update_masked_bits(s_cache_file_bit_vector_target *target, const s_tag_block *list, unsigned long mask)
{
    for (long i = 0; i < list->count; i++) {
        if ((1 << i) & mask)
            cache_file_tag_resource_update_bit_vector(target, TAG_BLOCK_GET_ELEMENT(list, i, s_cache_file_zone_manifest));
    }
}

// @address 0x230b70 cache_file_tag_resource_update_all_bits
extern "C" void cache_file_tag_resource_update_all_bits(s_cache_file_bit_vector_target *target, const s_tag_block *list)
{
    for (long i = 0; i < list->count; i++) {
        const s_cache_file_zone_manifest *source = TAG_BLOCK_GET_ELEMENT(list, i, s_cache_file_zone_manifest);
        cache_file_tag_resource_update_bit_vector(target, source);
    }
}

// @address 0x230cb0 ?get_permanent_resource_root_address@c_tag_resource_cache_file_datum_handler@@UAAPAXJ_N@Z
void *c_tag_resource_cache_file_datum_handler::get_permanent_resource_root_address(long resource_handle, bool optional)
{
    c_tag_resource_fixup root_address_fixup = get_root_address_fixup(resource_handle);
    c_basic_buffer<void> control_data = get_control_data(resource_handle, optional);
    // match: 0x230cb0: naming the control address before the fixup value puts the value first in the add (add r10,r10,r11)
    unsigned int control_address = address_from_pointer(control_data.m_address);
    unsigned int value = root_address_fixup.value & 0x1fffffff;
    void *result;
    switch (root_address_fixup.value >> 29)
    {
    case _tag_resource_fixup_value:
        result = pointer_from_address(value);
        break;
    case _tag_resource_fixup_control_offset:
        result = pointer_from_address(value + control_address);
        break;
    case _tag_resource_fixup_cache_offset:
        result = NULL;
        break;
    case _tag_resource_fixup_optional_offset:
        result = NULL;
        break;
    default:
        // match: 0x230cb0: drops the cmplwi 3 / bgt bounds check in front of the fixup-type jump table
        __assume(0);
    }
    return result;
}

// @address 0x35f40 k_tag_resource_handler_table
#if !defined(_XBOX) || defined(__clang__)
// Codec identifiers of the two tag-resource paging handlers.
static const s_tag_persistent_identifier k_tag_resource_paging_codec_identifier = { { 0x047adbec, 0x4bca4ea4, 0x9fc876f4, 0x520c8518 } };
static const s_tag_persistent_identifier k_tag_resource_paging_secondary_codec_identifier = { { 0x7eda2ab4, 0x80cf4905, 0x9343a8bd, 0xa0c7b36c } };
const s_tag_resource_handler_entry k_tag_resource_handler_table[2] = {
    { &k_tag_resource_paging_codec_identifier, tag_resource_paging_get_task_context },
    { &k_tag_resource_paging_secondary_codec_identifier, tag_resource_paging_get_secondary_context }
};
#endif

// @address 0x230d60 ?resolve@s_cache_file_tag_resource_handler_table_resolver@@UAAPAXPBUs_tag_persistent_identifier@@@Z
void *s_cache_file_tag_resource_handler_table_resolver::resolve(const s_tag_persistent_identifier *codec)
{
    void *context = NULL;
    for (unsigned long index = 0; index < 2; index++)
    {
        if (std::equal(codec->data, codec->data + 4, k_tag_resource_handler_table[index].key->data))
            context = k_tag_resource_handler_table[index].get_context();
    }
    return context;
}

extern "C" long tag_resource_fixed_array_get_second_handle(const c_cache_file_resource_uber_location_table *set, long index)
{
    c_cache_file_resource_file_location_table *array = set->m_file_location_table;
    long second = array->handles[index].optional_file_location_index;
    if (second == -1)
        return -1;
    c_cache_file_resource_file_location_table *current = set->m_file_location_table;
    const char *element = reinterpret_cast<const char *>(current->elements) + (current->count - second) * long(sizeof(s_cache_file_resource_file_location));
    return (((element - reinterpret_cast<const char *>(array->elements)) / long(sizeof(s_cache_file_resource_file_location))) << 16) | second;
}

long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_required_page_index(long resource_index)
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
    const s_cache_file_tag_resource_data *entry =
        &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_index)];
    return cache_file_resource_get_first_handle_datum(m_file_location_table, entry->location_index);
}

// looks up the entry of a resource and hands its fixup index to the fixed array
long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_optional_page_index(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    return tag_resource_fixed_array_get_second_handle(m_file_location_table, entry->location_index);
}

// >>> 0x866c8
// 0x866c8: the entry's first fixup is in the fixed array
bool c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::any_pageable_data(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    bool result = (entry->flags & 1) != 0;
    if (result && cache_file_resource_get_first_handle_datum(m_file_location_table, entry->location_index) == -1)
        result = false;
    return result;
}
// <<< 0x866c8

// >>> 0x86918
// 0x86918: the entry's second fixup is in the fixed array
bool c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::any_optional_data(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    bool result = ((entry->flags >> 1) & 1) != 0;
    if (result && tag_resource_fixed_array_get_second_handle(m_file_location_table, entry->location_index) == -1)
        result = false;
    return result;
}
// <<< 0x86918
// 0x1b3508: a page's request priority is its element's page offset
// @address 0x1c34e8 ?get_request_priority@c_cache_file_tag_resource_location_handler@@UAAKJ@Z
unsigned long c_cache_file_tag_resource_location_handler::get_request_priority(long handle)
{
    return cache_file_resource_get_page_offset(m_file_location_table, handle);
}

// 0x1b3498: copy the element's 64-byte hash pair when its tag is unclaimed and it is marked present
// @address 0x1c3478 ?get_page_hash@c_cache_file_tag_resource_location_handler@@UAA_NJPAUs_tag_resource_page_hash_pair@@@Z
bool c_cache_file_tag_resource_location_handler::get_page_hash(long handle, s_tag_resource_page_hash_pair *hash)
{
    bool result = false;
    const s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_datum(m_file_location_table, handle);
    if ((unsigned short)element->streaming_sublocation_table_index == 0xffff && (element->flags & 1))
    {
        memcpy(hash, element->checksum, sizeof(element->checksum));
        result = true;
    }
    return result;
}

// 0x1b3a50: remove the third resource range and reset the active resource set.
static __forceinline long cache_file_tag_resource_runtime_23_range_begin(const c_cache_file_resource_uber_location_table *const &elements, long which)
{
    switch (which)
    {
    case 0:
        return 0;
    case 1:
        return elements->m_file_location_table->count;
    default:
        return (*elements->m_shared_location_table)->maximum_count + elements->m_file_location_table->count;
    }
}
static __forceinline long cache_file_tag_resource_runtime_23_range_end(const c_cache_file_resource_uber_location_table *const &elements, long which)
{
    switch (which)
    {
    case 0:
        return elements->m_file_location_table->count;
    case 1:
        return (*elements->m_shared_location_table)->actual_count + cache_file_tag_resource_runtime_23_range_begin(elements, 1);
    default:
        return (*elements->m_prefetch_location_table)->actual_count + cache_file_tag_resource_runtime_23_range_begin(elements, 2);
    }
}
// @address 0x1c3a30 cache_file_tag_resource_runtime_manager_release_prefetch_shared_file
extern "C" void cache_file_tag_resource_runtime_manager_release_prefetch_shared_file(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    const c_cache_file_resource_uber_location_table *set;
    long index;
    c_tag_resource_cache_new *cache;
    c_tag_resource_page_table *table;
    long handle;
    s_data_array **definitions;
    if (manager->m_zone_state.prefetching_shared_file_index == -1)
        return;
    set = &manager->m_element_set;
    const c_cache_file_resource_uber_location_table *elements = set;
    index = cache_file_tag_resource_runtime_23_range_begin(elements, 2);
    long limit = cache_file_tag_resource_runtime_23_range_end(elements, 2);
    if (index != limit)
    {
        cache = &manager->m_resource_cache.m_cache;
        table = &cache->m_cache_page_table;
        do
        {
            handle = cache_file_resource_get_datum_index(set, index);
            tag_resource_page_table_flush_page_data_no_notification(table, handle);
            ::datum_delete(table->m_resource_page_data, handle);
            ::datum_delete(cache->m_cache_inverse_page_table.page_resource_references, handle);
            index = index + 1;
        } while (index != limit);
    }
    definitions = &manager->m_pending_locations;
    data_delete_all(*definitions);
    (*definitions)->valid = 0;
    manager->m_zone_state.prefetching_shared_file_index = -1;
    manager->m_active_zone_changed = 1;
}

extern "C" void cache_file_tag_resource_runtime_manager_release_header_shared_file(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    long paged_entry_index = cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index(manager);
    if (paged_entry_index == -1)
        return;
    long zone_handle = cache_file_tag_resource_runtime_handle(manager, paged_entry_index);
    if (zone_handle == -1)
        return;
    const c_cache_file_resource_uber_location_table *set = &manager->m_element_set;
    // match: 0x1c3bf8: reading the range start through manager (not set) keeps the second load of set->first for the range end
    long index = manager->m_element_set.m_file_location_table->count;
    long limit = (*set->m_shared_location_table)->actual_count + set->m_file_location_table->count;
    if (index != limit)
    {
        c_tag_resource_cache_new *cache = &manager->m_resource_cache.m_cache;
        c_tag_resource_page_table *table = &cache->m_cache_page_table;
        do
        {
            long handle = cache_file_resource_get_datum_index(set, index);
            tag_resource_page_table_flush_page_data_no_notification(table, handle);
            ::datum_delete(table->m_resource_page_data, handle);
            ::datum_delete(cache->m_cache_inverse_page_table.page_resource_references, handle);
            index = index + 1;
        } while (index != limit);
    }
    s_data_array **definitions = &manager->m_runtime_locations;
    data_delete_all(*definitions);
    (*definitions)->valid = 0;
}


// 0x21fe50: true when the tag's group is at least as deep under the model ancestors as under proj
// @address 0x230998 tag_resource_is_model_family_tag
extern "C" unsigned char tag_resource_is_model_family_tag(long tag_index)
{
    bool result = true;
    unsigned long model_tags[8];
    unsigned long proj_tag;
    int group_tag = (int)tag_get_group_tag(tag_index);
    int model_depth;
    {
        s_cache_file_ancestor_list ancestors;
        s_cache_file_ancestor_list *plist = &ancestors;
        plist->tags = model_tags;
        plist->count = 8;
        model_tags[0] = 'mode';
        model_tags[1] = 'obje';
        model_tags[2] = 'foot';
        model_tags[3] = 'sbsp';
        model_tags[4] = 'scnr';
        model_tags[5] = 'rmop';
        model_tags[6] = 'chdt';
        model_tags[7] = 'char';
        model_depth = tag_group_get_min_ancestor_depth(group_tag, *plist);
    }
    {
        s_cache_file_ancestor_list ancestors;
        s_cache_file_ancestor_list *plist = &ancestors;
        plist->count = 1;
        plist->tags = &proj_tag;
        proj_tag = 'proj';
        if (model_depth < tag_group_get_min_ancestor_depth(group_tag, *plist))
            result = false;
    }
    return result;
}
// 0x1afe48: find the next valid resource element in the owner's set
// @address 0x1bfe28 ?next_tracked_page_handle@s_cache_file_tag_resource_set_iterator@@UAA_NPAJ0@Z
bool s_cache_file_tag_resource_set_iterator::next_tracked_page_handle(long *out_handle, long *out_first_index)
{
    bool found = false;
    do
    {
        if (m_next_index >= m_resource_location_table->m_file_location_table->count + (*m_resource_location_table->m_shared_location_table)->maximum_count + (*m_resource_location_table->m_prefetch_location_table)->actual_count)
            return found;
        if (levels_is_index_in_range(m_resource_location_table, m_next_index) != 0)
        {
            const s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_index(m_resource_location_table, m_next_index);
            if ((unsigned long)element->memory_size > 0)
            {
                *out_handle = cache_file_resource_get_datum_index(m_resource_location_table, m_next_index);
                if (out_first_index != 0)
                    *out_first_index = element->resource_reference_count;
                found = true;
            }
        }
        m_next_index = m_next_index + 1;
    } while (!found);
    return found;
}
// @address 0x1c1aa8 ?add_element_relocation@s_cache_file_tag_resource_page_visitor@@UAAXJV?$c_basic_buffer@X@@@Z
void s_cache_file_tag_resource_page_visitor::add_element_relocation(long datum_index, c_basic_buffer<void> buffer)
{
    const s_cache_file_resource_file_location *element =
        cache_file_resource_get_element_by_datum(&cache_file_tag_resource_elements(m_manager), datum_index);
    short slot = element->shared_file_index;
    long handle = cache_file_tag_resource_runtime_handle(m_manager, slot);
    if (handle != -1)
    {
        s_cache_file_runtime_definition *definition = cache_file_tag_resource_get_slot_definition(m_manager, slot);
        cache_file_tag_resource_add_relocation(&cache_file_tag_resource_relocations(m_manager), definition, element, buffer);
    }
}

// 0x1b3b40: when the given path has a new index, bind its page table and mark its element range
// @address 0x1c3b20 cache_file_tag_resource_runtime_manager_acquire_prefetch_shared_file
extern "C" void cache_file_tag_resource_runtime_manager_acquire_prefetch_shared_file(c_cache_file_tag_resource_runtime_manager_storage *manager, long index, const char *path)
{
    if (index != -1)
    {
        cache_file_tag_resource_active_handle(manager) = index;
        char *header = cache_file_try_to_get_shared_resource_usage(path);
        const c_typed_tag_block<s_tag_persistent_identifier> *keys = cache_file_tag_resource_get_play_list_keys(manager);
        cache_file_tag_resource_page_table_initialize(&manager->m_pending_locations,
            (const s_cache_file_tag_resource_file_header *)header, keys, -2, 0);
        const c_cache_file_resource_uber_location_table *elements = &cache_file_tag_resource_elements(manager);
        long datum = cache_file_tag_resource_runtime_23_range_begin(elements, 2);
        long limit = cache_file_tag_resource_runtime_23_range_end(elements, 2);
        if (datum != limit)
        {
            do
            {
                long datum_index = cache_file_resource_get_datum_index(elements, datum);
                tag_resource_cache_track_element((tag_resource_external_access_set_object *)&cache_file_tag_resource_cache(manager), datum_index, 0);
                datum = datum + 1;
            } while (datum != limit);
        }
        cache_file_tag_resource_pending_map(manager) = 1;
    }
}

// 0x1b3828: switches the active map file to the pending one once the page table is idle

static __forceinline bool cache_file_tag_resource_map_file_index_valid(long index)
{
    return index >= 0 && index < 15;
}
static __forceinline bool cache_file_tag_resource_map_file_valid(const char *path)
{
    bool result = false;
    long index = cached_map_files_find_map(path);
    if (index != -1 && cache_file_tag_resource_map_file_index_valid(index))
        result = true;
    return result;
}
// @address 0x1c3808 cache_file_tag_resource_runtime_manager_process_prefetching_requests
extern "C" void cache_file_tag_resource_runtime_manager_process_prefetching_requests(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    if (!manager->m_zone_names.m_second.map_name.is_empty())
    {
        if (strncmp(manager->m_zone_names.m_first.map_name.get_string(),
            manager->m_zone_names.m_second.map_name.get_string(), manager->m_zone_names.m_second.map_name.max_length()) != 0)
        {
            manager->m_resource_cache.m_cache.m_cache_page_table.m_include_unreferenced = false;
            if (tag_resource_page_table_prefetching_is_idle(&manager->m_resource_cache.m_cache.m_cache_page_table))
                cache_file_tag_resource_runtime_manager_release_prefetch_shared_file(manager);
            if (cache_file_tag_resource_active_handle(manager) != -1 || cache_file_tag_resource_pending_map(manager))
                return;
            long handle = manager->m_zone_names.m_zone_set_index;
            if (handle != -1)
            {
                if (datum_get<s_cache_file_runtime_definition>(cache_file_tag_resource_definitions(manager), handle)->flags & 1)
                    xenon_game_state_globals.pending_file_index = -1;
                datum_delete((s_data_array *)cache_file_tag_resource_definitions(manager), handle);
                manager->m_zone_names.m_zone_set_index = -1;
                manager->m_zone_names.m_first.map_name.clear();
            }
            if (manager->m_zone_names.m_zone_set_index != -1
                || !cache_file_is_ready(manager->m_zone_names.m_second.map_name.get_string()))
                return;
            long index = cache_file_tag_resource_runtime_manager_find_existing_shared_file_datum_index(manager, manager->m_zone_names.m_second.map_name.get_string());
            if (index == -1)
            {
                long new_index = -1;
                if (cache_file_tag_resource_map_file_valid(manager->m_zone_names.m_second.map_name.get_string()))
                {
                    new_index = datum_new_at_absolute_index((s_data_array *)cache_file_tag_resource_definitions(manager), 4);
                    cache_file_tag_resource_runtime_manager_open_cache_file((s_cache_file_runtime_handle_set *)manager, new_index,
                        manager->m_zone_names.m_second.map_name.get_string(), NULL, true);
                }
                index = new_index;
                if (new_index != -1)
                    manager->m_zone_names.m_zone_set_index = new_index;
            }
            cache_file_tag_resource_runtime_manager_acquire_prefetch_shared_file(manager, index,
                manager->m_zone_names.m_second.map_name.get_string());
            manager->m_zone_names.m_first = manager->m_zone_names.m_second;
            manager->m_zone_names.m_second.map_name.clear();
        }
        else if (manager->m_zone_names.m_first.insertion_point_index != manager->m_zone_names.m_second.insertion_point_index)
        {
            manager->m_resource_cache.m_cache.m_cache_page_table.m_include_unreferenced = false;
            if (tag_resource_page_table_prefetching_is_idle(&manager->m_resource_cache.m_cache.m_cache_page_table))
            {
                manager->m_zone_names.m_first = manager->m_zone_names.m_second;
                manager->m_zone_names.m_second.map_name.clear();
                cache_file_tag_resource_pending_map(manager) = true;
            }
        }
    }
}

static __forceinline s_cache_file_runtime_definition *cache_file_tag_resource_slot_definition(
    c_cache_file_tag_resource_runtime_manager_storage *manager, short slot)
{
    int handle = cache_file_tag_resource_runtime_handle(manager, slot);
    return datum_get<s_cache_file_runtime_definition>(cache_file_tag_resource_definitions(manager), handle);
}

bool c_cache_file_tag_resource_runtime_manager_storage::get_location(unsigned __int64 datum_index, s_indirect_cache_file_location *location)
{
    const s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_datum(
        m_window_allocator.m_file_location_table, (long)datum_index);
    location->file_index = cache_file_tag_resource_slot_definition(this, element->shared_file_index)->io_file_index;
    location->offset = cache_file_tag_resource_slot_definition(this, element->shared_file_index)->file_offset + element->file_offset;
    location->valid_size = element->file_size;
    return true;
}

bool c_cache_file_tag_resource_runtime_manager_storage::page_is_necessary(long resource_index)
{
    bool result = false;
    if (m_zone_state.prefetching_shared_file_index != -1) {
        s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_datum(
            &m_element_set, resource_index);
        if (element->shared_file_index != -1 && (element->flags & 2)) {
            if (!(element->flags & 4) || m_streaming_enabled) {
                s_cache_file_tag_resource_file_header *file
                    = (s_cache_file_tag_resource_file_header *)cache_file_try_to_get_shared_resource_usage(
                    m_zone_names.m_first.map_name.get_string());
                bool available = false;
                if (file) {
                    long zone_index = m_zone_names.m_first.insertion_point_index;
                    if (zone_index == -1) zone_index = 0;
                    if (zone_index >= 0 && zone_index < file->zone_count) {
                        const s_cache_file_insertion_point_resource_usage *usage = &file->insertion_point_usages[zone_index];
                        const c_typed_tag_block<s_cache_file_resource_shared_file> *play_list = cache_file_tag_resource_get_play_list_strings(
                            this);
                        if ((unsigned long)element->shared_file_index < (unsigned long)play_list->count() &&
                            (element->shared_file_global_location_index != -1 && element->shared_file_global_location_index >= 0 && element->shared_file_global_location_index < file->resource_count &&
                                bit_vector_test(usage->shared_required_locations, element->shared_file_global_location_index)))
                            available = true;
                        else if (element->shared_file_index == -2 &&
                            (element->shared_file_global_location_index != -1 && element->shared_file_global_location_index >= 0 && element->shared_file_global_location_index < file->page_count &&
                                bit_vector_test(usage->local_required_locations, element->shared_file_global_location_index)))
                            available = true;
                    }
                } else {
                    if (cache_file_tag_resource_runtime_handle(this, element->shared_file_index)
                        == m_zone_state.prefetching_shared_file_index)
                        available = true;
                }
                if (available)
                    result = (!(element->flags & 4) && !(element->flags & 8)) || m_streaming_enabled;
            }
        }
    }
    return result;
}

// 0x1b13f8: advance to the next element whose page location still matches its owning file
// @address 0x1c13d8 ?next_page@s_cache_file_tag_resource_page_reader@@UAA_NPAJPAV?$c_basic_buffer@X@@PA_N@Z
bool s_cache_file_tag_resource_page_reader::next_page(
    long *out_handle, c_basic_buffer<void> *buffer, bool *out_pending)
{
    bool found = false;
    do
    {
        c_cache_file_tag_resource_runtime_manager_storage *manager = m_manager;
        const c_cache_file_resource_uber_location_table *elements = &cache_file_tag_resource_elements(manager);
        if (m_index >= elements->m_file_location_table->count + (*elements->m_shared_location_table)->maximum_count + (*elements->m_prefetch_location_table)->actual_count)
            break;
        if (levels_is_index_in_range(elements, m_index))
        {
            const s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_index(elements, m_index);
            if (cache_file_tag_resource_runtime_handle(manager, element->shared_file_index) != -1)
            {
                s_cache_file_runtime_definition *definition = cache_file_tag_resource_slot_definition(manager, element->shared_file_index);
                if (cache_file_resource_rollover_table_find_matching_entry(&cache_file_tag_resource_relocations(manager),
                        definition, element, buffer))
                {
                    long handle = cache_file_resource_get_datum_index(
                        &cache_file_tag_resource_elements(m_manager), m_index);
                    const s_cache_file_tag_resource_file_header *header = definition->tag_data;
                    bool valid = true;
                    if (header)
                    {
                        const c_typed_tag_block<s_cache_file_resource_shared_file> *names =
                            cache_file_tag_resource_get_play_list_strings(m_manager);
                        long base;
                        if ((unsigned long)element->shared_file_index < (unsigned long)names->count())
                            base = -(*names)[element->shared_file_index].global_location_index_offset;
                        else
                            base = 0;
                        long page_index = element->shared_file_global_location_index + base;
                        if (page_index == -1 || page_index < 0 || page_index >= header->page_count ||
                            memcmp(&element->hash, &header->pages[page_index].entire_checksum, sizeof(element->hash)) != 0)
                            valid = false;
                    }
                    if (valid)
                    {
                        found = true;
                        *out_handle = handle;
                    }
                }
            }
        }
        m_index++;
    } while (!found);
    if (found)
        *out_pending = false;
    return found;
}

// @address 0x1c1c60 cache_file_tag_resource_runtime_manager_try_to_open_shared_file
extern "C" bool cache_file_tag_resource_runtime_manager_try_to_open_shared_file(c_cache_file_tag_resource_runtime_manager_storage *manager, long index)
{
    bool result = false;
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_get_play_list_strings(manager);
    const s_cache_file_resource_shared_file *entry = &(*block)[index];
    if (cache_file_tag_resource_map_file_valid(entry->file_name))
    {
        unsigned char has_pages = (entry->flags >> 2) & 1;
        if (has_pages)
        {
            char *header = cache_file_try_to_get_shared_resource_usage(entry->file_name);
            const c_typed_tag_block<s_tag_persistent_identifier> *keys = cache_file_tag_resource_get_play_list_keys(manager);
            cache_file_tag_resource_page_table_initialize(&manager->m_runtime_locations,
                (const s_cache_file_tag_resource_file_header *)header, keys, index, entry->global_location_index_offset);
            long datum = cache_file_tag_resource_runtime_23_range_begin(&cache_file_tag_resource_elements(manager), 1);
            long limit = cache_file_tag_resource_runtime_23_range_end(&cache_file_tag_resource_elements(manager), 1);
            if (datum != limit)
            {
                do
                {
                    long datum_index = cache_file_resource_get_datum_index(&cache_file_tag_resource_elements(manager), datum);
                    tag_resource_cache_track_element((tag_resource_external_access_set_object *)&cache_file_tag_resource_cache(manager), datum_index, 0);
                    datum = datum + 1;
                } while (datum != limit);
            }
        }
        int slot = cache_file_tag_resource_runtime_slot(index);
        do
        {
            if (cache_file_tag_resource_runtime_handle(manager, index) != -1)
                break;
            long handle = datum_new_at_absolute_index((s_data_array *)cache_file_tag_resource_definitions(manager), slot);
            if (handle != -1)
            {
                cache_file_tag_resource_runtime_manager_open_cache_file((s_cache_file_runtime_handle_set *)manager, handle, entry->file_name, entry, false);
                result = true;
                cache_file_tag_resource_handles(manager)[slot] = handle;
            }
        } while (false);
    }
    return result;
}

// 0x1b1f80: reset the map-file definitions, bind the active game-state file as the default definition and load the
// play-list entries that are not deferred
static __forceinline bool cache_file_tag_resource_active_game_state_file_valid()
{
    long file_index = xenon_game_state_globals.active_file_index;
    return file_index >= 0 && (file_index >= 0 ? file_index < 15 : false);
}
// @address 0x1c1f60 cache_file_tag_resource_runtime_manager_initialize_files
extern "C" void cache_file_tag_resource_runtime_manager_initialize_files(c_cache_file_tag_resource_runtime_manager_storage *manager, long game_mode)
{
    s_data_array *definitions = cache_file_tag_resource_definitions(manager);
    definitions->valid = true;
    data_delete_all((s_data_array *)definitions);
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_get_play_list_strings(manager);
    cache_file_tag_resource_handles(manager).m_count = block->count() + 1;
    s_cache_file_runtime_handle_stack *handles = &cache_file_tag_resource_handles(manager);
    std::fill(handles->begin(), handles->end(), (unsigned long)-1);

    long index = datum_new_at_absolute_index((s_data_array *)cache_file_tag_resource_definitions(manager), 0);
    s_cache_file_runtime_definition *definition
        = datum_get<s_cache_file_runtime_definition>(cache_file_tag_resource_definitions(manager), index);
    bool bound = false;
    if (cache_file_tag_resource_active_game_state_file_valid())
    {
        definition->io_file_index = xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].bulk_read_handle;
        bound = true;
    }
    if (bound && cache_file_tag_resource_active_game_state_file_valid())
        definition->file_offset = xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].header.map_file_offsets[1];
    if (cache_file_tag_resource_active_game_state_file_valid())
        definition->file_handle = xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].handle;
    if (cache_file_tag_resource_active_game_state_file_valid())
        definition->overlapped_handle = xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].overlapped_handle;
    char *tag_data = NULL;
    if (cache_file_tag_resource_active_game_state_file_valid())
    {
        s_cached_map_file *file = &xenon_game_state_globals.files[xenon_game_state_globals.active_file_index];
        if (file->header.valid_shared_resource_usage)
            tag_data = (char *)file->header.trailing_fields;
    }
    definition->tag_data = (s_cache_file_tag_resource_file_header *)tag_data;
    cache_file_tag_resource_handles(manager)[0] = index;
#if !defined(_XBOX) || defined(__clang__)
    // Slot -1 is the active map. The other slots can be signed shared files.
    g_local_mod_resources = bound && port_mod_map_is_overlay(
        xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].header.source_path);
#endif

    for (long i = 0; i < block->count(); i++)
    {
        unsigned char deferred = ((*block)[i].flags >> 1) & 1;
        if (!deferred)
            cache_file_tag_resource_runtime_manager_try_to_open_shared_file(manager, i);
    }
}

// 0x1b21e0: load the play-list entries that are deferred (skipping slots that already have handles)
// @address 0x1c21c0 cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files
extern "C" void cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_get_play_list_strings(manager);
    long i = 0;
    if (block->count() > 0) {
        do {
            unsigned char deferred = ((*block)[i].flags >> 1) & 1;
            if (deferred) {
                if (cache_file_tag_resource_runtime_handle(manager, i) == -1)
                    cache_file_tag_resource_runtime_manager_try_to_open_shared_file(manager, i);
            }
            i++;
        } while (i < block->count());
    }
}

static __forceinline bool cache_file_tag_resource_external_access_dirty(const s_cache_file_tag_resource_external_access_flush_view *state)
{
    return state->state.ran_out_of_quanta || state->state.ran_out_of_atoms
        || state->state.ran_out_of_molecule_atoms || state->state.ran_out_of_molecules;
}
static __forceinline s_data_array *cache_file_tag_resource_page_blocks(const s_lruv_cache *cache)
{ return (s_data_array *)cache->blocks.block_data; }
static __forceinline bool tag_resource_cache_stoler_stolen_block_can_reclaim(const c_tag_resource_cache_stoler *data, long index)
{
    if (data->m_stolen_blocks[index].pointer && !data->m_stolen_blocks[index].pinned)
    {
        if (!data->m_stolen_blocks[index].pending || (unsigned long)(data->m_current_age - data->m_stolen_blocks[index].hint_age) > 2)
            return true;
    }
    return false;
}
// @address 0x1c2490 cache_file_tag_resource_runtime_manager_idle
extern "C" void cache_file_tag_resource_runtime_manager_idle(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    if (manager->m_cache_file_resource_gestalt_index != -1)
    {
        manager->pump_io();
        tag_resource_cache_new_update(&manager->m_resource_cache.m_cache);
        s_cache_file_tag_resource_external_access_flush_view *external_access
            = manager->m_listener_link.m_flush_view;
        if (external_access && cache_file_tag_resource_external_access_dirty(external_access))
        {
            unsigned long current_time = GetTickCount();
            if (current_time - external_access->last_flush_time >= 5000)
            {
                external_access->last_flush_time = GetTickCount();
                tag_resource_cache_reset_state(&external_access->state);
            }
        }
        cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files(manager);
        cache_file_tag_resource_runtime_manager_process_prefetching_requests(manager);
    }
    c_cache_file_resource_optional_cache_backend *slots = &manager->m_optional_cache_backend;
    if (slots->m_active)
    {
        for (long slot_index = 0; slot_index < 6; slot_index++)
        {
            if (tag_resource_cache_stoler_stolen_block_can_reclaim(&slots->m_cache_stoler, slot_index))
                cache_file_resource_optional_cache_backend_free_memory(slots, slot_index, slots->m_cache_stoler.m_stolen_blocks[slot_index].pointer);
        }
    }
    slots->m_cache_stoler.m_current_age++;
    if (cache_file_tag_resource_buffer_end(manager->m_requested_buffer) > cache_file_tag_resource_buffer_end(manager->m_result_buffer)
        && (char *)manager->m_window.m_address > cache_file_tag_resource_buffer_end(manager->m_result_buffer))
    {
        c_tag_resource_page_table::c_tag_resource_lruv_cache &lruv = manager->m_resource_cache.m_cache.m_cache_page_table.m_resource_page_lruv_cache;
        lruv.m_storage_allocator->get_window(&lruv.m_lruv_data);
        s_lruv_cache *target = lruv.m_lruv_cache;
        long used_page_bytes = -1;
        target->maximum_page_count = (unsigned long)lruv.m_lruv_data.m_size >> lruv.m_allocation_alignment;
        if (target->maximum_page_count && cache_file_tag_resource_page_blocks(target))
            used_page_bytes = ((unsigned long)target->maximum_page_count / cache_file_tag_resource_page_blocks(target)->maximum_count) << 3;
        target->fragmentation_threshold = used_page_bytes;
    }
}

// @address 0x1bf3e0 cache_file_async_decompression_task_initiate_decompression_task
extern "C" bool cache_file_async_decompression_task_initiate_decompression_task(s_cache_file_tag_resource_page_request *request,
    c_cache_file_tag_resource_codec_service *state, s_cache_file_runtime_definition *definition, s_cache_file_resource_file_location *element,
    const s_indirect_cache_file_read_request *query, c_synchronized_long *bytes_read, c_asynchronous_io_marker *marker)
{
    request->marker = marker;
    long slot = query->hash_source_index;
    request->active_decompressor_identifier = slot;
    c_sound_cache_hash_source *source;
    if (slot == -1)
    {
        s_cache_file_tag_resource_stream_storage *stream_storage = &state->m_uncompressed_decompressor;
        char *memory = stream_storage->memory;
        s_cache_file_tag_resource_memory_stream *stream = (s_cache_file_tag_resource_memory_stream *)new (
            align_pointer(memory, 2)) s_cache_file_tag_resource_memory_stream();
        stream_storage->object = stream;
        source = (c_sound_cache_hash_source *)stream;
    }
    else if ((slot & (long)0x80000000) == 0)
    {
        source = state->sources[slot]->get_hash_source();
    }
    else
    {
        const s_cache_file_resource_streaming_sublocation_table *cursor_sources = state->m_sublocation_tables.begin();
        source = (c_sound_cache_hash_source *)cache_file_tag_resource_cursor_new(&state->m_streaming_sublocation_decompressor, &cursor_sources[slot & 0x7fffffff].source);
    }
    request->active_decompressor = source;
    state->busy = true;
    request->active_decompression_buffer = state->m_decompression_scratch_buffer;
    request->success = false;
    request->task_done = 0;
    request->task_abort_signal.set(0);
    const s_gui_custom_bitmap_storage_hash *expected_hash = query->validate_hash ? &query->expected_hash : NULL;
    c_basic_buffer<void> destination(query->storage, 0, query->uncompressed_size);
    request->task_id = gui_custom_bitmap_storage_queue_async_read(
        _async_priority_predicted,
        (void *)definition->overlapped_handle,
        (definition->file_offset + element->file_offset + query->offset),
        query->size,
        expected_hash,
        request->active_decompression_buffer,
        request->active_decompressor,
        destination,
        &request->success,
        &request->task_abort_signal,
        bytes_read,
        &request->done);
    if (request->task_id != -1)
    {
        c_asynchronous_io_marker *marker_arg = request->marker;
        __lwsync();
        _InterlockedExchange(&marker_arg->io_status, 2);
    }
    else
        cache_file_bulk_reader_complete_request(request, state);
    return request->task_id != -1;
}
bool c_cache_file_tag_resource_runtime_manager_storage::request_data_async(const s_indirect_cache_file_read_request *query,
    c_synchronized_long *bytes_read_counter, c_asynchronous_io_marker *bulk_reader_marker)
{
#if defined(_XBOX) && !defined(__clang__)
    bool result;
#else
    bool result = false;
#endif
    if (m_page_cursor.task_id != -1 || m_page_storage.busy)
        return result;
    long slot = query->hash_source_index;
    c_cache_file_tag_resource_codec_service *state = &m_page_storage;
    bool ready;
    if (slot == -1)
        ready = state->m_uncompressed_decompressor.object == 0;
    else if ((slot & (long)0x80000000) == 0)
        ready = state->sources[slot]->is_empty();
    else
        ready = state->m_streaming_sublocation_decompressor.object == 0;
    if (!ready)
        return result;
    s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_datum(
        m_window_allocator.m_file_location_table, (long)query->location_identifier);
    result = cache_file_async_decompression_task_initiate_decompression_task(&m_page_cursor, state,
        cache_file_tag_resource_get_slot_definition(this, element->shared_file_index),
        element, query,
        bytes_read_counter, bulk_reader_marker);
    return result;
}

// @address 0x77dee0 g_asynchronous_io_arena

static __forceinline void cache_file_tag_resource_runtime_file_reference_create(s_file_reference *reference, const char *name)
{
    memset(reference, 0, sizeof(s_file_reference));
    reference->signature = 'filo';
    reference->location = -1;
    reference->handle = (void *)-1;
    file_reference_set_name(reference, name);
}

// @address 0x22b1d0 asynchronous_io_arena_open_file
// the arena is always g_asynchronous_io_arena
extern "C" bool asynchronous_io_arena_open_file(c_asynchronous_io_arena *arena, long file_index, long flags, const char *file_name)
{
    arena = &g_asynchronous_io_arena;
    s_file_reference file;
    cache_file_tag_resource_runtime_file_reference_create(&file, file_name);
    c_static_string<256> full_path;
    file_location_get_full_path(file.location, file.path, full_path.get_buffer(), 256);
    void *handle = CreateFileA(full_path.get_string(), 0x80000000, 3, 0, 3, 0x70000000, 0);
    if (handle != (void *)-1) {
#if !defined(_XBOX) || defined(__clang__)
        if (!port_cache_io_bind(arena->m_io_completion_port, handle, file_index)) {
            CloseHandle(handle);
            return false;
        }
#else
        CreateIoCompletionPort(handle, arena->m_io_completion_port, file_index, 1);
#endif
        arena->files[file_index].file = handle;
        arena->files[file_index].outstanding_io_count = 0;
        arena->valid_files.set(file_index, true);
        return true;
    }
#if !defined(_XBOX) || defined(__clang__)
    return false;
#else
    c_static_string<256> error;
    error.print("failed to open '%s', GetLastError()==%d", full_path.get_string(), GetLastError());
    main_halt_and_display_errors();
#endif
}

// @address 0x22b700 asynchronous_io_arena_handle_bulk_reads

// @address 0x3ea84 ??_7c_cache_file_tag_resource_bulk_reader@@6B@

extern "C" void asynchronous_io_arena_handle_bulk_reads(c_asynchronous_io_arena *p0, c_indirect_cache_file_location_atlas *p1,
    c_cache_file_tag_resource_codec_service *p2, c_indirect_cache_file_bulk_read_iterator *p3, c_basic_buffer<void> p4)
{
    unsigned long total_bytes;
    int out_100;
    c_basic_buffer<void> read_buffer(c_basic_buffer<void>::_uninitialized);
    s_indirect_cache_file_read_request req;
    char pad_260[12];
    s_sound_cache_hash_state hash_state;
    char pad_417[111];

    p3->reset();
    total_bytes = 0;
    req.storage.m_address = 0;
    req.storage.m_size = 0;
    bool cont = p3->next(&req, &out_100);
    if (!cont)
        return;
    unsigned long magic = 0x1fffffff;
    do {
        long result = 5;
        if (req.hash_source_index == -1) {
            unsigned long count = (req.size + magic) >> 29;
            unsigned long i = 0;
            if (count != 0) {
                do {
                    result = cache_file_read_single_request_synchronous(p0, p1, p3, &req, (i & 7) << 29, 0x20000000, 0, 0, &total_bytes);
                    i++;
                } while (i < count);
            }
        } else {
            bool ready = false;
            result = 3;
            read_buffer.m_address = req.storage.m_address;
            read_buffer.m_size = req.uncompressed_size;
            c_sound_cache_hash_source *source = (c_sound_cache_hash_source *)p2->create(req.location_identifier, req.hash_source_index, read_buffer);
            c_cache_file_tag_resource_bulk_reader reader;
            int z = 1;
            c_asynchronous_io_marker *marker = reader.m_markers;
            do {
                z--;
                marker->io_status = 0;
                ++marker;
            } while (z >= 0);
            reader.m_io_arena = p0;
            reader.m_atlas = p1;
            reader.m_iterator = p3;
            reader.m_request = &req;
            unsigned long *total_ptr = &total_bytes;
            reader.m_pending_requests = 0;
            reader.m_total_bytes = total_ptr;
            cache_file_bulk_reader_initialize_hash_state(&hash_state, req.size, p4, source, req.validate_hash);
            while (true) {
                bool done = (hash_state.read_failed != 0) || (hash_state.read_completed != 0);
                if (done)
                    break;
                if (hash_state.read_failed == 0)
                    cache_file_bulk_reader_update_reads(&hash_state, &reader);
                if (hash_state.read_failed == 0 && hash_state.read_completed == 0)
                    cache_file_bulk_reader_update_hash(&hash_state);
                if (hash_state.read_failed != 0)
                    cache_file_bulk_reader_finish_pending_reads(&hash_state, &reader);
            }
            if (hash_state.read_completed != 0) {
                if (req.validate_hash == 0 || cache_file_bulk_reader_test_expected_hash(&hash_state, &req.expected_hash))
                    ready = true;
                else
                    result = 4;
            }
            if (ready)
                result = 0;
            p2->release(req.location_identifier, req.hash_source_index, source);
        }
        p3->finished(out_100, result);
        cont = p3->next(&req, &out_100);
    } while (cont);
}
bool c_cache_file_tag_resource_runtime_manager_storage::request_data(c_indirect_cache_file_bulk_read_iterator *iterator)
{
    c_cache_file_tag_resource_codec_service *state = &m_page_storage;
    state->busy = true;
    c_indirect_cache_file_location_atlas *atlas = this;
    asynchronous_io_arena_handle_bulk_reads(&g_asynchronous_io_arena, atlas, state, iterator, state->m_decompression_scratch_buffer);
    m_page_storage.busy = false;
    return true;
}

bool c_cache_file_tag_resource_runtime_manager_storage::resize(c_basic_buffer<void> *result, unsigned long minimum_size, unsigned long desired_size, long flags)
{
    bool success = false;
    if (minimum_size <= m_buffer.m_size)
    {
        unsigned long available = static_cast<char *>(m_window.m_address) - static_cast<char *>(m_buffer.m_address);
        while (available < minimum_size)
        {
            unsigned long previous_available = available;
            cache_file_tag_resource_slots_release_last(&m_optional_cache_backend);
            available = static_cast<char *>(m_window.m_address) - static_cast<char *>(m_buffer.m_address);
            if (previous_available == available)
                break;
        }
        if (minimum_size <= available)
        {
            m_requested_buffer = cache_file_tag_resource_buffer_get_range(
                m_buffer, 0, desired_size > m_buffer.m_size ? m_buffer.m_size : desired_size);
            m_result_buffer = cache_file_tag_resource_buffer_get_range(m_buffer, 0, desired_size > available ? available : desired_size);
            *result = m_result_buffer;
            success = true;
        }
    }
    return success;
}

void c_cache_file_tag_resource_runtime_manager_storage::get_window(s_cache_file_tag_resource_window *out)
{
    char *end = static_cast<char *>(m_window.m_address);
    if (m_requested_window.get_end() <= end)
        end = m_requested_window.get_end();
    s_cache_file_tag_resource_window window;
    window.m_start = static_cast<char *>(m_buffer.m_address);
    window.m_size = end - window.m_start;
    m_result_window = window;
    *out = window;
}

void c_cache_file_tag_resource_runtime_manager_storage::set_locked_window(c_basic_buffer<void> window)
{
    m_locked_window = window;
    m_map_initialized = false;
}

void c_cache_file_tag_resource_runtime_manager_storage::lock_window()
{
    m_map_initialized = true;
}

void c_cache_file_tag_resource_runtime_manager_storage::reset_window(s_cache_file_tag_resource_window *out)
{
    s_cache_file_tag_resource_window window;
    char *begin = static_cast<char *>(m_buffer.m_address);
    char *end = static_cast<char *>(m_buffer.m_address);
    window.m_start = begin;
    window.m_size = begin - end;
    m_result_window = window;
    m_requested_window = window;
    *out = window;
}



void c_cache_file_tag_resource_runtime_manager_storage::update_io_state()
{
    pump_io();
}

void c_cache_file_tag_resource_runtime_manager_storage::wait_for_io()
{
    main_loop_pregame();
}

// @address 0x1c3fb8 ?commit_active_zones@c_cache_file_tag_resource_runtime_manager@@QAAXXZ
void c_cache_file_tag_resource_runtime_manager::commit_active_zones()
{
    unsigned char changed[16];
    long buf_29f0[628];
    long buf_2020[1024];
    long buf_1020[1024];
    bool any_init = m_dirty_active_resource_mask || m_dirty_pending_resource_mask || m_dirty_prefetch_map_state;
    bool any = any_init;
    if (m_dirty_active_resource_mask)
    {
        cache_file_tag_resource_compute_required_flags(this, buf_2020, buf_29f0);
        memcpy(m_required_resource_flags, buf_2020, sizeof(buf_2020));
        memcpy(m_active_tag_flags, buf_29f0, sizeof(m_active_tag_flags));
        m_dirty_active_resource_mask = false;
    }
    if (m_dirty_pending_resource_mask)
    {
        cache_file_tag_resource_runtime_manager_set_active_zone_set(this, buf_1020);
        memcpy(m_active_resource_flags, buf_1020, sizeof(m_active_resource_flags));
        m_dirty_pending_resource_mask = false;
    }
    if (any)
    {
        c_tag_resource_cache_new *page = &m_threaded_tag_resource_cache.m_cache;
        changed[0] = 0;
        tag_resource_cache_controller_mark_necessary_resources(&page->m_cache_controller, (void *)page->m_zone_set_resource_set, &page->m_cache_address_cache, &changed[0]);
        if (page->m_zone_set_prefetch_set)
            tag_resource_page_table_mark_prefetch_pages(&page->m_cache_page_table, page->m_zone_set_prefetch_set);
        bool valid = page->m_enable_incremental_publish == 0 || changed[0] != 0;
        page->m_flush_optional_pages_on_load = valid;
        page->m_load_optional_resources_in_idle = 1;
        c_tag_resource_page_table *table = &page->m_cache_page_table;
        table->m_pending_state.begin(table->m_resource_page_data);
        table->m_async_requests_idle = false;
    }
}
// @address 0x1c3248 resource_owner_traversal_mark_parentage
extern "C" void resource_owner_traversal_mark_parentage(c_resource_owner_traversal *traversal, const s_cache_file_tag_parentage *parentage)
{
    long tag_index = parentage->child_tag.index;
    if (tag_index != -1 && tag_try_and_get_unsafe(parentage->child_tag.group_tag, tag_index) &&
        (traversal->root_tag_index == tag_index || tag_resource_is_model_family_tag(tag_index)))
    {
        long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(parentage->child_tag.index);
        if (!bit_vector_test(traversal->valid_resource_owners, absolute_index))
        {
            bit_vector_set(traversal->valid_resource_owners, absolute_index);
            traversal->indent++;
            for (long i = 0; i < parentage->child_indices.count(); i++)
            {
                long child_index = parentage->child_indices[i];
                resource_owner_traversal_mark_parentage(traversal, &traversal->resource_gestalt->parentages[child_index]);
            }
            traversal->indent--;
        }
    }
}

static __forceinline bool cache_file_tag_parentage_less(const s_cache_file_tag_parentage &parentage, long tag_index)
{
    return parentage.child_tag.index < tag_index;
}
static __forceinline const s_cache_file_tag_parentage *cache_file_tag_parentage_lower_bound(
    const s_cache_file_tag_parentage *first, const s_cache_file_tag_parentage *last, long tag_index)
{
    long count = last - first;
    while (count > 0)
    {
        long half = count / 2;
        const s_cache_file_tag_parentage *middle = first + half;
        if (cache_file_tag_parentage_less(*middle, tag_index))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
// @address 0x1c30a0 ?collect_tag_resources@c_cache_file_tag_resource_runtime_manager_storage@@UAA_NJPAXPAUs_cache_file_tag_resource_graph_visitor@@@Z
bool c_cache_file_tag_resource_runtime_manager_storage::collect_tag_resources(long tag_index, void *context, s_cache_file_tag_resource_graph_visitor *visitor)
{
    const s_cache_file_resource_gestalt *graph = get_gestalt();
    bool result = true;
    unsigned long visited[625];
    memset(visited, 0, sizeof(visited));
    c_resource_owner_traversal traversal;
    traversal.root_tag_index = tag_index;
    traversal.resource_gestalt = graph;
    traversal.valid_resource_owners = visited;
    traversal.indent = 0;
    if (tag_index != NONE)
    {
        const s_cache_file_tag_parentage *parentage = cache_file_tag_parentage_lower_bound(
            graph->parentages.begin(), graph->parentages.end(), tag_index);
        if (parentage->child_tag.index == tag_index)
            resource_owner_traversal_mark_parentage(&traversal, parentage);
    }
    for (long index = 0; result && index < graph->resources.count; index++)
    {
        const s_cache_file_tag_resource_data *resource = &((const s_cache_file_tag_resource_data *)graph->resources.address)[index];
        if (resource->resource_handle_salt != NONE && resource->owner_tag.index != NONE &&
            bit_vector_test(visited, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource->owner_tag.index)))
        {
            result = visitor->visit(context, (resource->resource_handle_salt << 16) | index);
        }
    }
    return result;
}

// 0x141b80: the location of a datum index's resource element. A local element's location is its file index with
// the high bit clear (NONE stays NONE); a shared element's location is its shared page index with the high bit set
// and its size comes from the set's shared page table.
// @address 0x151bf0 ?get_page_location@c_cache_file_tag_resource_location_handler@@UAA_NJPAUs_tag_resource_page_location@@@Z
bool c_cache_file_tag_resource_location_handler::get_page_location(long handle, s_tag_resource_page_location *location)
{
    const s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_datum(m_file_location_table, handle);

    location->offset = 0;
    location->size = element->file_size;
    unsigned char flags = element->flags;
    if (TEST_BIT(flags, 5))
    {
        location->expected_hash = element->hash;
        location->validate_hash = true;
    }
    else if (TEST_BIT(flags, 0))
    {
        location->expected_hash = element->hash;
        location->validate_hash = true;
    }
    else
    {
        location->validate_hash = false;
    }

    if (element->streaming_sublocation_table_index == NONE)
    {
#if !defined(_XBOX) || defined(__clang__)
        // An imported page can retain its original digest. Keep all shared
        // page checks, and the normal read, decompression and conversion path.
        if (g_local_mod_resources && element->shared_file_index == -1)
            location->validate_hash = false;
#endif
        location->uncompressed_size = element->memory_size;
        long file_index = element->codec_index;
        location->hash_source_index = file_index != NONE ? file_index & 0x7fffffff : NONE;
    }
    else
    {
        location->uncompressed_size = m_file_location_table->m_file_location_table->shared_pages.begin()[element->streaming_sublocation_table_index].total_memory_size;
        location->hash_source_index = element->streaming_sublocation_table_index | 0x80000000;
    }
    return true;
}

// 0x141860: a local element's size, or its shared page's total size
// @address 0x1518d0 ?get_page_size@c_cache_file_tag_resource_location_handler@@UAAJI@Z
long c_cache_file_tag_resource_location_handler::get_page_size(unsigned int handle)
{
    const s_cache_file_resource_file_location *element = cache_file_resource_get_element_by_datum(m_file_location_table, handle);
    if (element->streaming_sublocation_table_index == NONE)
        return element->memory_size;
    return m_file_location_table->m_file_location_table->shared_pages.begin()[element->streaming_sublocation_table_index].total_memory_size;
}
static __forceinline void cache_file_tag_resource_window_extend_start(c_basic_buffer<void> *window, unsigned long size)
{
    window->m_address = static_cast<char *>(window->m_address) - size;
    window->m_size += size;
}
// @address 0x1c2d20 ?try_to_steal_memory@c_cache_file_tag_resource_runtime_manager_storage@@UAAPAXK@Z
void * c_cache_file_tag_resource_runtime_manager_storage::try_to_steal_memory(unsigned long size)
{
    void *result = NULL;
    unsigned long available = m_result_window.available(m_window);
    if (available < size)
    {
        unsigned long needed = size - available;
        unsigned long shrink_size = size > needed ? needed : size;
        c_tag_resource_page_table::c_tag_resource_lruv_cache *cache = &m_resource_cache.m_cache.m_cache_page_table.m_resource_page_lruv_cache;
        s_lruv_cache *lruv = (s_lruv_cache *)cache->m_lruv_cache;
        unsigned long shrink_pages = ((shrink_size + (1 << cache->m_allocation_alignment) - 1) & (-1 << cache->m_allocation_alignment)) >> cache->m_allocation_alignment;
        unsigned long used_pages = 0;
        if (lruv->first_block_index != -1)
        {
            s_data_array *data = (s_data_array *)lruv->blocks.block_data;
            s_lruv_cache_block *block = datum_get<s_lruv_cache_block>(data, lruv->last_block_index);
            used_pages = block->first_page_index + block->page_count;
        }
        unsigned long page_count = MAX(lruv->maximum_page_count - shrink_pages, used_pages);
        tag_resource_lruv_cache_allocate_buffer(cache, page_count << cache->m_allocation_alignment);
    }
    if (m_result_window.available(m_window) >= size)
    {
        cache_file_tag_resource_window_extend_start(&m_window, size);
        result = m_window.m_address;
    }
    return result;
}

// 0x1b1658: c_cache_file_tag_resource_runtime_manager::dispose_from_old_map
// @address 0x3c254 ??_7s_cache_file_tag_resource_page_visitor@@6B@

// @address 0x3c1f8 ??_7c_cache_file_tag_resource_setup_iterator@@6B@

// @address 0x3c1fc ??_7s_cache_file_tag_resource_set_iterator@@6B@

static __forceinline bool cache_file_tag_resource_page_is_ready(const s_tag_resource_page_datum *page) { return page->m_state >= 3; }
__forceinline void c_tag_resource_cache_thread_lock_lock_freeish::lock_for_blocking_update()
{
    m_access_cache_lock.write_lock();
    m_blocking_update = true;
}
__forceinline void c_tag_resource_cache_thread_lock_lock_freeish::unlock_for_blocking_update()
{
    m_access_cache_lock.write_unlock();
    m_blocking_update = false;
}
__forceinline void c_tag_resource_cache_new::prepare_for_disposal_from_old_map()
{
    m_access_cache_thread_lock.lock_for_blocking_update();
    m_thread_access_state_locked = true;
    revoke_active_access_cache();
    release_unlocked_resources(true);
    m_access_cache_thread_lock.unlock_for_blocking_update();
    m_thread_access_state_locked = false;
    m_cache_controller.prepare_for_disposal_from_old_map((c_tag_resource_address_cache_control_interface *)&m_cache_address_cache);
    m_cache_page_table.cancel_async_and_block_until_async_done((c_tag_resource_page_table_io_listener *)&m_page_table_io_listener);
}
__forceinline void c_tag_resource_cache_new::unsetup_bulk_tracked_resources(c_cache_file_tag_resource_setup_iterator *iterator)
{
    long resource_handle;
    while (iterator->next_tracked_resource_handle(&resource_handle))
        end_tracking_resource(resource_handle);
}
__forceinline void c_tag_resource_cache_new::unsetup_bulk_tracked_pages(s_cache_file_tag_resource_set_iterator *iterator)
{
    long resource_handle;
    while (iterator->next_tracked_page_handle(&resource_handle, NULL))
    {
        long handle = resource_handle;
        c_tag_resource_page_table *table = &m_cache_page_table;
        tag_resource_page_table_flush_page_data_no_notification(table, handle);
        ::datum_delete((::s_data_array *)table->m_resource_page_data, handle);
        ::datum_delete((::s_data_array *)m_cache_inverse_page_table.page_resource_references, handle);
    }
}
static __forceinline void cache_file_tag_resource_buffer_clear(c_basic_buffer<void> *buffer)
{
    buffer->m_address = NULL;
    buffer->m_size = 0;
}
static __forceinline void cache_file_tag_resource_flags_clear(c_wrapped_flags *flags)
{
    flags->m_bit_storage = NULL;
    flags->m_bit_count = 0;
}
static __forceinline void cache_file_tag_resource_shared_files_clear(s_cache_file_tag_resource_runtime_shared_file_arrays *files)
{
    files->m_pages.set_elements(NULL, 0);
    files->m_requests.set_elements(NULL, 0);
}
_STD_BEGIN
template<class _RanIt,
    class _Pr> inline
    void sort(_RanIt _First, _RanIt _Last, _Pr _Pred)
    {	// order [_First, _Last), using _Pred
    _DEBUG_RANGE(_First, _Last);
    _DEBUG_POINTER(_Pred);
    cache_file_tag_resource_sort_by_offset(_CHECKED_BASE(_First), _CHECKED_BASE(_Last), _Last - _First, _Pred);
    }
_STD_END
__forceinline void c_cache_file_tag_resource_codec_service::dispose_from_old_map(c_cache_file_tag_resource_runtime_listener_storage *allocator)
{
    source_count = 0;
    allocator->deallocate(m_decompression_scratch_buffer.m_address);
    cache_file_tag_resource_buffer_clear(&m_decompression_scratch_buffer);
}
__forceinline void c_cache_file_resource_rollover_table::sort()
{
    std::sort(begin(), end(), s_cache_file_tag_resource_sort_predicate());
    reset_cursor();
}
__forceinline void c_cache_file_tag_resource_runtime_listener_storage::reset()
{
    cache_file_tag_resource_buffer_clear(&m_second);
    cache_file_tag_resource_buffer_clear(&m_first);
}
static __forceinline void cache_file_tag_resource_visit_ready_pages(
    c_cache_file_tag_resource_runtime_manager_storage *manager,
    s_cache_file_tag_resource_page_visitor_interface *visitor,
    s_cache_file_runtime_definition_iterator *page_iterator)
{
    page_iterator->m_iterator.data = manager->m_resource_cache.m_cache.m_cache_page_table.m_resource_page_data;
    page_iterator->m_iterator.absolute_index = -1;
    page_iterator->m_iterator.index = -1;
    while (page_iterator->next())
    {
        long handle = page_iterator->m_iterator.index;
        const s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(
            manager->m_resource_cache.m_cache.m_cache_page_table.m_resource_page_data, handle);
        if (cache_file_tag_resource_page_is_ready(page))
            visitor->add_element_relocation(handle, page->buffer);
    }
}
// @address 0x1c1638 cache_file_tag_resource_runtime_manager_dispose_from_old_map
extern "C" void cache_file_tag_resource_runtime_manager_dispose_from_old_map(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    s_cache_file_runtime_definition_iterator page_iterator;
    s_cache_file_tag_resource_runtime_cache_storage *resource_cache = &manager->m_resource_cache;
    c_cache_file_tag_resource_runtime_thread_access_storage *thread_access = resource_cache ? &resource_cache->m_render_access : NULL;
    thread_access->m_access_lock.write_lock();
    thread_access->m_resource_thread_access_lock = NULL;
    thread_access->m_access_lock.write_unlock();
    c_tag_resource_cache_new *cache = &resource_cache->m_cache;
    cache->prepare_for_disposal_from_old_map();

    s_cache_file_tag_resource_page_visitor visitor;
    visitor.m_manager = manager;
    cache_file_tag_resource_visit_ready_pages(manager, &visitor, &page_iterator);
    cache_file_tag_resource_runtime_manager_release_prefetch_shared_file(manager);
    cache_file_tag_resource_runtime_manager_release_header_shared_file(manager);

    s_cache_file_resource_gestalt *gestalt = (s_cache_file_resource_gestalt *)manager->m_header->instances[
        (short)manager->m_cache_file_resource_gestalt_index].definition;
    c_cache_file_tag_resource_setup_iterator setup_iterator(gestalt, manager->m_streaming_enabled);
    manager->m_resource_cache.m_cache.unsetup_bulk_tracked_resources(&setup_iterator);

    c_cache_file_resource_uber_location_table *element_set = &manager->m_element_set;
    s_cache_file_tag_resource_set_iterator set_iterator(element_set, manager->m_streaming_enabled);
    manager->m_resource_cache.m_cache.unsetup_bulk_tracked_pages(&set_iterator);
    if (manager->m_optional_cache_backend.m_active)
        optional_cache_terminate_allocations();
    for (long index = 0; index < 6; index++)
        manager->m_optional_cache_backend.m_cache_stoler.m_stolen_blocks[index].pending = false;
    cache_file_tag_resource_buffer_clear(&manager->m_buffer);
    cache->dispose_from_old_map();
    element_set->m_file_location_table = NULL;
    element_set->m_shared_location_table = NULL;
    element_set->m_prefetch_location_table = NULL;
    data_dispose(manager->m_pending_locations);
    data_dispose(manager->m_runtime_locations);
    cache_file_tag_resource_shared_files_clear(&manager->m_shared_files);
    c_cache_file_tag_resource_runtime_listener_storage *allocator = &manager->m_listener_storage;
    manager->m_page_storage.dispose_from_old_map(allocator);
    manager->m_window_allocator.m_file_location_table = NULL;
    manager->m_datum_handler.dispose_from_old_map();
    allocator->deallocate(manager->m_interop_buffer.m_address);
    cache_file_tag_resource_buffer_clear(&manager->m_interop_buffer);
    cache_file_tag_resource_buffer_clear(&manager->m_interop_buffer);
    allocator->deallocate(manager->m_resource_runtime_data.get_elements());
    manager->m_resource_runtime_data.set_elements(NULL, 0);
    cache_file_tag_resource_runtime_manager_dispose_files(manager);
    manager->m_cache_file_resource_gestalt_index = -1;
    manager->m_listener_storage.reset();
    manager->m_relocations.sort();
    g_physical_memory_globals.current_stage--;
    cache_file_tag_resource_buffer_clear(&manager->m_region);
}

template <typename t_element, typename t_value, typename t_compare>
static __forceinline member_compare_val_t<t_element, t_value, t_compare> member_compare_val(t_value t_element::*member, const t_value &value, t_compare)
{
    return member_compare_val_t<t_element, t_value, t_compare>(member, value);
}
template <typename t_container, typename t_predicate, typename t_iterator>
static __forceinline bool find_if_container_value(const t_container &container, t_predicate predicate, t_iterator *out_value_iterator)
{
    bool result = false;
    t_iterator iterator = std::find_if(container.begin(), container.end(), predicate);
    if (iterator != container.end())
    {
        *out_value_iterator = iterator;
        result = true;
    }
    return result;
}
template <typename t_type>
static __forceinline c_wrapped_array<t_type> cache_file_tag_block_get_elements(const s_tag_block &block)
{
    c_wrapped_array<t_type> elements;
    elements.set_elements((t_type *)block.address, block.count);
    return elements;
}
static __forceinline void *cache_file_tag_get(const tag_header *header, long tag_index)
{
    return header->instances[(short)tag_index].definition;
}
static __forceinline void cache_file_tag_resource_physical_memory_push_stage()
{
    long next_stage = g_physical_memory_globals.current_stage + 1;
    g_physical_memory_globals.stages[next_stage] = g_physical_memory_globals.stages[g_physical_memory_globals.current_stage];
    g_physical_memory_globals.current_stage = next_stage;
}
static __forceinline c_basic_buffer<void> cache_file_tag_resource_physical_memory_get_stage_buffer()
{
    const physical_stage *stage = &g_physical_memory_globals.stages[g_physical_memory_globals.current_stage];
    char *begin = static_cast<char *>(physical_memory_map_physical_address(stage->begin));
    char *end = static_cast<char *>(physical_memory_map_physical_address(stage->end));
    c_basic_buffer<void> buffer(c_basic_buffer<void>::_uninitialized);
    buffer.m_address = begin;
    buffer.m_size = end - begin;
    return buffer;
}
static __forceinline void cache_file_tag_resource_buffer_copy(c_basic_buffer<void> & destination, const c_basic_buffer<void> &source)
{
    destination = source;
}
static __forceinline void cache_file_tag_resource_reset_allocation_buffer(c_cache_file_tag_resource_runtime_listener_storage *allocator)
{
    cache_file_tag_resource_buffer_copy(allocator->m_first, allocator->m_second);
}
static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_get_remaining(const c_basic_buffer<void> &buffer, void *position)
{
    c_basic_buffer<void> remaining(c_basic_buffer<void>::_uninitialized);
    remaining.m_address = position;
    remaining.m_size = buffer.m_size - ((char *)position - (char *)buffer.m_address);
    return remaining;
}
static __forceinline void *cache_file_tag_resource_buffer_end_for_map(const c_basic_buffer<void> &buffer)
{
    return offset_pointer(buffer.m_address, buffer.m_size);
}
static __forceinline bool cache_file_tag_resource_flag_test(unsigned short flags, int bit)
{
    return (flags >> bit) & 1;
}
// @address 0x3c24c ??_7s_cache_file_tag_resource_page_reader@@6B@

static __forceinline void cache_file_tag_resource_read_page_table(c_tag_resource_cache_new *cache, s_cache_file_tag_resource_page_reader *reader)
{
    tag_resource_page_table_restore_pages(&cache->m_cache_page_table, reader, (c_tag_resource_page_table_io_listener *)&cache->m_page_table_io_listener);
}
static __forceinline void *cache_file_tag_resource_allocate(c_allocation_base *allocator, unsigned int size, const char *name)
{
    return allocator->allocate(size, name);
}
#if defined(_XBOX) && !defined(__clang__)
__forceinline void s_cache_file_tag_resource_runtime_cache_storage::initialize_for_new_map(
    long resource_count, long maximum_page_count,
    c_tag_resource_runtime_listener *runtime_listener, c_tag_resource_cache_file_reader *file_reader,
    c_tag_resource_cache_file_datum_handler *datum_handler, c_cache_file_tag_resource_location_handler *page_allocator,
    c_tag_resource_runtime_active_set *first_interface, c_tag_resource_cache_file_prefetch_set *second_interface,
    c_allocation_base *allocator, c_tag_resource_page_range_allocator *range_allocator)
{
    tag_resource_cache_new_initialize_for_new_map(get_resource_cache(), resource_count, maximum_page_count, 0, runtime_listener, file_reader,
        datum_handler, page_allocator, first_interface, second_interface, allocator, range_allocator);
    c_cache_file_tag_resource_runtime_thread_access_storage *thread_access = this ? &m_render_access : NULL;
    thread_access->m_access_lock.write_lock();
    thread_access->m_resource_thread_access_lock = &get_resource_cache()->m_access_cache_thread_lock;
    thread_access->m_access_lock.write_unlock();
}
#else
void s_cache_file_tag_resource_runtime_cache_storage::initialize_for_new_map(long resource_count, long maximum_page_count,
    c_cache_file_tag_resource_runtime_manager_storage *manager, c_allocation_base *allocator)
{
    tag_resource_cache_new_initialize_for_new_map(get_resource_cache(), resource_count, maximum_page_count, 0, manager, manager,
        &manager->m_datum_handler, &manager->m_window_allocator, manager, manager, allocator, manager);
    c_cache_file_tag_resource_runtime_thread_access_storage *thread_access = this ? &m_render_access : NULL;
    thread_access->m_access_lock.write_lock();
    thread_access->m_resource_thread_access_lock = &get_resource_cache()->m_access_cache_thread_lock;
    thread_access->m_access_lock.write_unlock();
}
#endif
// data_new with data_initialize, inlined into the map's data arrays
static __forceinline s_data_array *cache_file_tag_resource_data_new(const char *name, long maximum_count, long size, c_allocation_base *allocator)
{
    s_data_array *data = static_cast<s_data_array *>(
        allocator->allocate(sizeof(s_data_array) + ((maximum_count + 31) >> 5) * 4 + maximum_count * size, name));
    if (data)
    {
        char *storage = reinterpret_cast<char *>(data + 1);
        data_initialize_disconnected(data, name, maximum_count, size, 0, allocator, storage + maximum_count * size);
        data->data = storage;
        data->offset_to_data = storage - (char *)data;
        data->flags &= ~2;
        data->flags &= ~1;
        memset(data->in_use_bit_vector, 0, ((maximum_count + 31) >> 5) * 4);
        data->flags |= 4;
    }
    return data;
}
__forceinline void c_cache_file_tag_resource_runtime_listener_storage::initialize(c_basic_buffer<void> buffer)
{
    m_first = buffer;
    m_second = buffer;
    m_second.m_address = (char *)m_second.m_address + buffer.m_size;
    m_second.m_size -= buffer.m_size;
}
__forceinline void c_tag_resource_cache_new::setup_bulk_tracked_pages(s_cache_file_tag_resource_set_iterator *iterator)
{
    long resource_handle;
    long page_handle;
    while (iterator->next_tracked_page_handle(&resource_handle, &page_handle))
        tag_resource_cache_track_element((tag_resource_external_access_set_object *)this, resource_handle, page_handle);
}
__forceinline void c_tag_resource_cache_new::setup_bulk_tracked_resources(c_cache_file_tag_resource_setup_iterator *iterator)
{
    long resource_handle;
    while (iterator->next_tracked_resource_handle(&resource_handle))
        tag_resource_cache_new_setup_bulk_tracked_resources(this, resource_handle, 0);
}
__forceinline void c_cache_file_resource_rollover_table::reset()
{
    count = 0;
    cache_file_tag_resource_buffer_clear(&m_entry_bounds);
}
static __forceinline void cache_file_tag_resource_named_value_reset(s_cache_file_resource_prefetch_map_state *value)
{
    value->insertion_point_index = NONE;
    value->map_name.clear();
}
__forceinline void c_cache_file_resource_rollover_table::sort_by_key()
{
    s_cache_file_tag_resource_relocation *first = begin();
    s_cache_file_tag_resource_relocation *last = end();
    cache_file_tag_resource_sort_by_key(first, last, last - first, s_cache_file_tag_resource_sort_key_predicate());
}
static __forceinline bool cache_file_tag_resource_has_runtime_locations(c_cache_file_tag_resource_runtime_manager_storage *manager)
{
    return cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index(manager) != NONE;
}
template <typename t_layout_table_owner>
__forceinline void c_cache_file_tag_resource_runtime_manager_storage::initialize_layout_table(
    const t_layout_table_owner *owner, c_cache_file_decompressor_registry *codec_resolver)
{
    m_page_storage.initialize(
        &m_listener_storage, owner->layout_table.codec_definitions, codec_resolver, owner->layout_table.streaming_sublocation_tables);
    m_shared_files.initialize(owner->layout_table.streaming_sublocation_tables, owner->layout_table.file_locations, owner->layout_table.default_locations);
}
__forceinline void c_cache_file_tag_resource_runtime_manager_storage::initialize_external_access()
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)cache_file_tag_get(m_header, m_cache_file_resource_gestalt_index);
    tag_resource_cache_initialize_hash_table(&m_external_access, gestalt->external_access_list,
        gestalt->external_access_blocks[0], gestalt->external_access_blocks[1],
        gestalt->external_access_blocks[2], gestalt->external_access_blocks[3]);
}
// @address 0x1c05b8 ?initialize_for_new_map@c_cache_file_tag_resource_runtime_manager@@QAAXPAUtag_header@@JJV?$c_wrapped_array@PBUs_cache_file_tag_resource_vtable@@@@PAUc_cache_file_decompressor_registry@@@Z
void c_cache_file_tag_resource_runtime_manager::initialize_for_new_map(tag_header *header, long game_mode, long cache_file_resource_gestalt_index,
    c_wrapped_array<const s_cache_file_tag_resource_vtable *> resource_vtables, c_cache_file_decompressor_registry *codec_resolver)
{
    c_cache_file_tag_resource_runtime_manager_storage *manager = (c_cache_file_tag_resource_runtime_manager_storage *)this;
#if !defined(_XBOX) || defined(__clang__)
    // Start here, after tag validation. Failed opens must not consume the
    // previous map's relocation history before a retry can use it.
    port_resource_begin_map();
#endif
    long previous_game_mode = manager->m_previous_game_mode;
    cache_file_tag_resource_physical_memory_push_stage();
    c_basic_buffer<void> region = cache_file_tag_resource_physical_memory_get_stage_buffer();
    _physical_memory_malloc((memory_stage)6, NULL, region.m_size, 10, NULL, NONE);
    manager->m_region = region;
    c_cache_file_tag_resource_runtime_listener_storage *allocator = &manager->m_listener_storage;
    allocator->initialize(region);
    manager->m_header = header;
    manager->m_previous_game_mode = manager->m_game_mode;
    manager->m_game_mode = game_mode;
    manager->m_cache_file_resource_gestalt_index = cache_file_resource_gestalt_index;
    cache_file_tag_resource_runtime_manager_initialize_files(manager, game_mode);

    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)cache_file_tag_get(
        manager->m_header, manager->m_cache_file_resource_gestalt_index);
    manager->m_zone_state.reset();
    manager->m_zone_names.reset();
    manager->m_active_zone_changed = false;
    manager->m_required_resource_state_changed = true;
    manager->m_state_valid = false;

    long resource_type_count = gestalt->resource_definitions.count;
    for (long resource_type_index = 0; resource_type_index < resource_type_count; resource_type_index++)
    {
        const s_cache_file_tag_resource_definition *resource_type = &(
            (const s_cache_file_tag_resource_definition *)gestalt->resource_definitions.address)[resource_type_index];
        const s_cache_file_tag_resource_vtable *const *vtable;
        if (find_if_container_value(resource_vtables,
                member_compare_val(&s_cache_file_tag_resource_vtable::resource_identifier, resource_type->identifier, c_memcmp_equals()), &vtable))
            manager->m_resource_vtables[resource_type_index] = *vtable;
        else
            manager->m_resource_vtables[resource_type_index] = NULL;
    }

    long layout_table_index = NONE;
    for (long tag_index = 0; tag_index < header->count; tag_index++)
    {
        if (header->tags[tag_index].group_tag == 'play')
            layout_table_index = header->tags[tag_index].tag_index;
    }
    if (layout_table_index != NONE)
    {
        const s_cache_file_resource_layout_table_definition *layout_table =
            (const s_cache_file_resource_layout_table_definition *)cache_file_tag_get(header, layout_table_index);
        if (layout_table)
            manager->initialize_layout_table(layout_table, codec_resolver);
        else
            manager->initialize_layout_table(gestalt, codec_resolver);
    }
    else
    {
        manager->initialize_layout_table(gestalt, codec_resolver);
    }

    long location_count = cache_file_tag_resource_has_runtime_locations(manager) ? 320 : 0;
    manager->m_runtime_locations = (s_data_array *)cache_file_tag_resource_data_new(
        "runtime resource locations", location_count, 88, (c_allocation_base *)allocator);
    manager->m_pending_locations = (s_data_array *)cache_file_tag_resource_data_new("runtime resource locations", 320, 88, (c_allocation_base *)allocator);
    manager->m_element_set.initialize(
        (c_cache_file_resource_file_location_table *)&manager->m_shared_files, &manager->m_runtime_locations, &manager->m_pending_locations);
    main_loop_pregame();

    // match: 0x1c05b8: without the zero-bit rotates four later adds swap their operands (add r29,r11,r28)
    unsigned long runtime_data_size = _rotl(_rotl((unsigned long)gestalt->resources.count, 0), 0) * sizeof(s_cache_file_resource_runtime_data_new);
    s_cache_file_resource_runtime_data_new *runtime_data = (s_cache_file_resource_runtime_data_new *)cache_file_tag_resource_allocate(
        &manager->m_listener_storage, runtime_data_size, "resource runtime data");
    memset(runtime_data, 0, runtime_data_size);
    manager->m_resource_runtime_data.set_elements(runtime_data, gestalt->resources.count);
    manager->m_datum_handler.initialize_for_new_map(manager->m_header, manager->m_cache_file_resource_gestalt_index, manager->m_resource_runtime_data,
            manager->m_streaming_enabled, &manager->m_element_set);
    manager->m_window_allocator.m_file_location_table = &manager->m_element_set;
    main_loop_pregame();

    s_cache_file_tag_interop_bulk_sizer sizer;
    sizer.alignment_bits = 0;
    sizer.total_size = 0;
    long resource_count = gestalt->resources.count;
    for (long resource_index = 0; resource_index < resource_count; resource_index++)
    {
        const s_cache_file_tag_resource_data *resource = &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[resource_index];
        cache_file_tag_resource_accumulate_interop_types(resource, &sizer, NULL, NULL);
        if (cache_file_tag_resource_flag_test(resource->flags, 1))
        {
            cache_file_tag_resource_accumulate_interop_types(resource, &sizer, NULL, NULL);
            sizer.add_type_manually(resource->control_alignment_bits, resource->control_size);
        }
    }
    unsigned long interop_size = sizer.get_unaligned_total_allocation_size();
    c_basic_buffer<void> interop_buffer(cache_file_tag_resource_allocate(&manager->m_listener_storage, interop_size,
        "resource interop data"), interop_size);
    manager->m_interop_buffer = interop_buffer;

    s_cache_file_tag_interop_bulk_sizer runtime_sizer;
    runtime_sizer.alignment_bits = 0;
    runtime_sizer.total_size = 0;
    resource_count = gestalt->resources.count;
    for (long resource_index = 0; resource_index < resource_count; resource_index++)
    {
        const s_cache_file_tag_resource_data *resource = &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[resource_index];
        unsigned long interop_offset;
        unsigned long interop_buffer_size;
        if (cache_file_tag_resource_accumulate_interop_types(resource, &runtime_sizer, &interop_offset, &interop_buffer_size))
            manager->m_resource_runtime_data[resource_index].m_interop_buffer = cache_file_tag_resource_buffer_get_range(
                manager->m_interop_buffer, interop_offset, interop_buffer_size);
        unsigned long optional_offset;
        unsigned long optional_size;
        if (cache_file_tag_resource_flag_test(resource->flags, 1)
            && cache_file_tag_resource_accumulate_interop_types(resource, &runtime_sizer, &optional_offset, &optional_size))
            manager->m_resource_runtime_data[resource_index].m_optional_interop_buffer = cache_file_tag_resource_buffer_get_range(
                manager->m_interop_buffer, optional_offset, optional_size);
        if (cache_file_tag_resource_flag_test(resource->flags, 1))
        {
            unsigned long control_offset = runtime_sizer.get_next_offset_manual(resource->control_alignment_bits);
            runtime_sizer.add_type_manually(resource->control_alignment_bits, resource->control_size);
            // match: 0x1c05b8: the copy helper takes the page-buffer address as its first operand.
            cache_file_tag_resource_buffer_copy(manager->m_resource_runtime_data[resource_index].m_optional_control_buffer,
                cache_file_tag_resource_buffer_get_range(manager->m_interop_buffer, control_offset, runtime_sizer.get_size() - control_offset));
            memcpy(manager->m_resource_runtime_data[resource_index].m_optional_control_buffer.m_address,
                (char *)gestalt->naive_control_data.address + resource->control_offset_offset, resource->control_size);
        }
    }

    s_cache_file_tag_resource_runtime_cache_storage *resource_cache = &manager->m_resource_cache;
    c_tag_resource_cache_new *cache = &resource_cache->m_cache;
#if defined(_XBOX) && !defined(__clang__)
    manager->m_resource_cache.initialize_for_new_map(gestalt->resources.count, manager->m_element_set.get_maximum_count(),
        manager, manager, &manager->m_datum_handler, &manager->m_window_allocator,
        manager,
        manager, (c_allocation_base *)allocator, manager);
#else
    manager->m_resource_cache.initialize_for_new_map(
        gestalt->resources.count, manager->m_element_set.get_maximum_count(), manager, allocator);
#endif

    s_cache_file_tag_resource_set_iterator set_iterator(&manager->m_element_set, manager->m_streaming_enabled);
    cache->setup_bulk_tracked_pages(&set_iterator);
    c_cache_file_tag_resource_setup_iterator setup_iterator((s_cache_file_resource_gestalt *)gestalt, manager->m_streaming_enabled);
    cache->setup_bulk_tracked_resources(&setup_iterator);

    manager->initialize_external_access();
    cache_file_tag_resource_reset_allocation_buffer(&manager->m_listener_storage);
    manager->bind_file_slots();
    manager->m_map_initialized = true;
    c_basic_buffer<void> remaining = manager->m_listener_storage.m_second;
    manager->m_buffer = c_cache_file_tag_resource_runtime_buffer(manager->m_region, 0, manager->m_region.m_size - remaining.m_size);
    void *window_start = cache_file_tag_resource_buffer_end_for_map(manager->m_buffer);
    manager->m_window = c_cache_file_tag_resource_runtime_buffer(manager->m_buffer, window_start);
    if (manager->m_buffer.m_size >= gestalt->minimum_complete_pageable_data_size)
        manager->m_resource_cache.m_cache.enable_optional_resources(true);

    if (manager->m_locked)
    {
        if (game_mode == 3)
        {
            if (previous_game_mode == 3)
                cache_file_tag_resource_runtime_manager_start_prefetching_map(manager, (short)manager->m_first_cursor.insertion_point_index, manager->m_first_cursor.map_name.get_string());
            else
                cache_file_tag_resource_runtime_manager_start_prefetching_map(manager, (short)manager->m_second_cursor.insertion_point_index, manager->m_second_cursor.map_name.get_string());
            cache_file_tag_resource_named_value_reset(&manager->m_first_cursor);
            cache_file_tag_resource_named_value_reset(&manager->m_second_cursor);
            cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files(manager);
            cache_file_tag_resource_runtime_manager_process_prefetching_requests(manager);
        }
        cache_file_resource_rollover_table_handle_resize(
            &manager->m_relocations, manager->m_region, manager->m_buffer);
        manager->m_relocations.sort_by_key();
        c_basic_buffer<void> window = manager->m_relocations.m_entry_bounds;
        if (window.m_size != 0)
        {
            s_cache_file_tag_resource_page_reader reader;
            reader.m_manager = manager;
            reader.m_index = 0;
            cache_file_tag_resource_read_page_table(&manager->m_resource_cache.m_cache, &reader);
        }
        manager->m_relocations.reset();
        manager->m_locked = false;
    }
#if !defined(_XBOX) || defined(__clang__)
    // Every adopted page passed through set_page_ready, which recorded
    // its converted contents in the new table. Drop everything left over.
    port_resource_finish_relocation();
#endif
}


STATIC_ASSERT(offsetof(s_cache_file_resource_shared_page, stream_locations) == 4, resource_shared_page_subpages_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_page_request, done) == 8, resource_request_done_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_tag_resource_page_request, active_decompressor_identifier) == 0x18, resource_request_slot_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_locked_window) == 0x2acf0, resource_locked_window_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_region) == 0x2b0b4, resource_region_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_streaming_enabled) == 0x8b61c, resource_streaming_enabled_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_locked_window) == 0x2acf0, resource_manager_locked_window_offset);
STATIC_ASSERT_ABI32(
    offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_zone_state) + offsetof(s_scenario_zone_state, active_bsp_mask) == 0x30,
    resource_state_mask_offset);
STATIC_ASSERT(sizeof(s_cache_file_local_resource_location) == 0x1c, resource_file_page_size);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_file_header, resource_count) == 0x10, resource_file_count_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_file_header, page_count) == 0x12, resource_file_page_count_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_file_header, offset) == 0x14, resource_file_offset_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_file_header, pages) == 0x28, resource_file_pages_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_file_header, zone_count) == 0x2328, resource_file_zone_count_offset);
STATIC_ASSERT(offsetof(s_cache_file_tag_resource_file_header, insertion_point_usages) == 0x232c, resource_insertion_point_usages_offset);
STATIC_ASSERT(sizeof(s_cache_file_insertion_point_resource_usage) == 0xac, cache_file_insertion_point_resource_usage_size);
STATIC_ASSERT(offsetof(s_cache_file_bulk_reader_slot_set, slots) == 8, resource_bulk_slots_offset);
STATIC_ASSERT(offsetof(s_tag_resource_page_datum, buffer) == 0xc, resource_page_entry_buffer_offset);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_page_table) == 0x64, resource_page_table_size);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_cache_controller) == 0x64, resource_controller_size);

STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, busy) == 0x244, runtime_page_busy_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_codec_service) == 0x248, runtime_page_state_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_file_location_table, m_handle_count) == 0x10, runtime_fixed_array_handle_count_offset);

STATIC_ASSERT(sizeof(s_cache_file_resource_sections_location) == 0x10, runtime_handle_pair_size);
STATIC_ASSERT(offsetof(s_cache_file_resource_sections_location, pageable_location_offset) == 4, runtime_handle_first_fixup_offset);
STATIC_ASSERT(offsetof(s_cache_file_resource_sections_location, optional_location_offset) == 8, runtime_handle_second_fixup_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_file_location_table, handles) == 0x14, runtime_handle_array_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler) == 0x1c, runtime_datum_handler_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_state_valid) == 0x25c,
    runtime_storage_state_valid_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_required_resource_state_changed) == 0x25d,
    runtime_storage_required_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_active_resource_state_changed) == 0x25e,
    runtime_storage_active_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_active_zone_changed) == 0x25f,
    runtime_storage_active_zone_changed_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_tag_resource_runtime_cache_storage, m_render_access) == 0x320, runtime_cache_render_access_offset);
STATIC_ASSERT_ABI32(sizeof(s_cache_file_tag_resource_runtime_cache_storage) == 0x3a0, runtime_cache_storage_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_resource_cache) == 0x2ad00, runtime_manager_cache_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager_storage, m_listener_storage) == 0x2b0a0, runtime_manager_listener_offset);
