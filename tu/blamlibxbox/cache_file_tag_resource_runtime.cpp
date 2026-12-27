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
#include "cache/tag_resource_external_access_hash_table.h"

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
#include "cache/cache_file_codec_work.h"
#include "tag_files/tag_resource_cache_external_access.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "scenario/scenario.h"
#include "cseries/async_helpers.h"
#include "cache/tag_resource_cache_thread_lock.h"
#include "memory/lruv_block_types.h"
#include "memory/lruv_block_header_types.h"
#include "cache/cache_file_ancestor_list_types.h"
#include "cache/tag_resource_shortcut_cache_types.h"
#include "cache/async_io_file_types.h"
#include "tag_files/tag_resource_types.h"
#include "geometry/geometry_block_types.h"
#include "cache/synchronization_semaphore_types.h"
#include "cache/async_io_last_read_types.h"
#include "cache/critical_sections_types.h"
#include "multithreading/read_write_lock.h"
#include "memory/lruv_cache_types.h"
#include "cache/geometry_storage.h"
#include "physics/collision_bsp_cache_types.h"
#include "cache/physical_memory_map.h"
#include "cache/indirect_cache_file_read_result_types.h"
#include "cache/map_file_index_types.h"

// @address 0x76b8d0 g_resource_runtime_manager
extern "C" {
s_resource_runtime_manager_allocation g_resource_runtime_manager = { 0, 0, 0, (c_cache_file_tag_resource_allocator *)&g_runtime_state_allocation };
}

#include "memory/physical_memory_map.h"
#include "cache/cache_file_resource_gestalt.h"
// @address 0x8c3f05 g_utility_drive_mounted
// @address 0x1bf0c0 ?decompress_buffer@c_cache_file_streamed_sublocation_decompressor@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
// @address 0x1c0210 ??0c_tag_resource_cache_new@@QAA@XZ
// @address 0x1c4de0 ??$_Unguarded_partition@PAUs_rollover_entry_estimated@@Uc_rollover_location_ordering@@@std@@YA?AU?$pair@PAUs_rollover_entry_estimated@@PAU1@@0@PAUs_rollover_entry_estimated@@0Uc_rollover_location_ordering@@@Z
// @address 0x1c5a58 ??$_Med3@PAUs_rollover_entry_estimated@@Uc_rollover_location_ordering@@@std@@YAXPAUs_rollover_entry_estimated@@00Uc_rollover_location_ordering@@@Z
// @address 0x1c48d0 ??$_Unguarded_partition@PAUs_rollover_entry_estimated@@Uc_rollover_address_ordering@@@std@@YA?AU?$pair@PAUs_rollover_entry_estimated@@PAU1@@0@PAUs_rollover_entry_estimated@@0Uc_rollover_address_ordering@@@Z
// @address 0x1c5730 ??$_Med3@PAUs_rollover_entry_estimated@@Uc_rollover_address_ordering@@@std@@YAXPAUs_rollover_entry_estimated@@00Uc_rollover_address_ordering@@@Z
// @address 0x22c6c0 ?get_streaming_location_io_offset@c_cache_file_resource_file_location_table@@QAAEJKJPAEPAK@Z
// @address 0x1c2770 ?is_resource_required@c_cache_file_tag_resource_runtime_manager@@UBA_NJJ@Z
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
// @address 0x97a40 ?register_resource@c_cache_file_tag_resource_runtime_manager@@UAA_NJJPAX@Z
// @address 0x1c26c8 ?unregister_resource@c_cache_file_tag_resource_runtime_manager@@UAAXJJPAX@Z
// @address 0x22c5d0 ?get_streaming_location_cached_offset@c_cache_file_resource_file_location_table@@QAAEJKJPAEPAK@Z
// @address 0x22c7a0 ?get_streaming_sublocation_offset@c_cache_file_resource_file_location_table@@QAA_NJKJPAK@Z
// @address 0x1aa0d8 ?scenario_handle_tag_resource_lock@@YAXJ@Z
// @address 0x22cfd8 cache_file_resource_uber_location_table_get_pageable_location_handle
// @address 0x22d040 cache_file_resource_uber_location_table_get_optional_location_handle
// @address 0x1c3408 ?get_required_page_index@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAJJ@Z
// @address 0x1c3440 ?get_optional_page_index@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAJJ@Z
// @address 0x1c4480 ??$construct@PBUs_cache_file_resource_streaming_sublocation_table@@@?$c_typed_opaque_data@Vc_cache_file_streamed_sublocation_decompressor@@$0BI@$01@@QAAPAVc_cache_file_streamed_sublocation_decompressor@@PBUs_cache_file_resource_streaming_sublocation_table@@@Z
// @address 0x1c4730 cache_file_tag_resource_sort_by_key
// @address 0x966c8 ?any_pageable_data@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
// @address 0x96918 ?any_optional_data@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
// @address 0x1befc0 ?allocate@c_cache_file_tag_resource_runtime_control_allocation@@UAAPAXIPBD@Z
// @address 0x233de8 ?deallocate@c_cache_file_tag_resource_runtime_control_allocation@@UAAXPAX@Z
// @address 0x1bf298 ?begin_decompression@c_cache_file_tag_resource_codec_service@@UAAPAVc_cache_file_decompressor@@_KJV?$c_basic_buffer@X@@@Z
// @address 0x1bf2a8 ?begin_decompression@c_cache_file_tag_resource_codec_service@@QAAPAVc_cache_file_decompressor@@JV?$c_basic_buffer@X@@@Z
// @address 0x1c5448 cache_file_tag_resource_sort_insertion_by_key
// @address 0x1c4500 cache_file_tag_resource_sort_by_offset
// @address 0x1c5650 cache_file_tag_resource_sort_heap_by_key
// @address 0x22cb20 cache_file_resource_uber_location_table_get_location_handle
// @address 0x22ccb0 cache_file_resource_uber_location_table_get_location_sort_key
// @address 0x22cdc0 cache_file_resource_uber_location_table_get_location
// @address 0x22ced0 cache_file_resource_uber_location_table_get_location_from_handle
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
#include "cache/cache_file_tag_resource_runtime_interface.h"

#include "multithreading/thread_tls.h"
#include "memory/bit_vectors.h"
#include "cache/cache_file_builtin_decompressors.h"
#include "tag_files/tag_resource_internals_types.h"
#include "tag_files/tag_vertex_buffers.h"
struct c_cache_file_tag_interop_bulk_sizer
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
struct c_cache_file_page_restorer
{
    virtual c_basic_buffer<void> get_restored_page_range() const;
    virtual bool next_page(long *out_handle, c_basic_buffer<void> *buffer, bool *out_pending);
    c_cache_file_tag_resource_runtime_manager *m_self;
    long m_next_file_location_index;
};
struct s_cache_file_shared_resource_usage;
// bits of s_cache_file_tag_resource_runtime_shared_file::flags
enum e_cache_file_tag_resource_runtime_shared_file_bit
{
    _cache_file_tag_resource_runtime_shared_file_locked_bit = 0
};

struct s_cache_file_tag_resource_runtime_shared_file
{
    short identifier;
    unsigned short flags;
    void *async_io_file_handle;
    void *overlapped_file_handle;
    long indirect_file_handle;
    s_cache_file_shared_resource_usage *shared_resource_usage;
    long io_offset;
    long io_lock_cookie;
};
struct tag_resource_external_access_entry8;
struct tag_resource_external_access_entry20;
#include "saved_games/game_state_xenon_types.h"
struct s_data_array;
struct s_cache_file_tag_resource_runtime_shared_file_iterator
{
    void *m_datum;
    s_data_iterator m_iterator;
    __forceinline bool next()
    {
        m_datum = data_iterator_next(&m_iterator);
        return m_datum != 0;
    }
};
struct c_cache_file_zone_resource_collector
{
    long actual_resource_count;
    unsigned long *active_resources;
    long actual_resource_owner_count;
    unsigned long *active_resource_owners;
    unsigned char cache_streaming_data;
};
#include <new>
struct c_rollover_location_ordering
{
    char m_unused;
    bool operator()(const s_rollover_entry_estimated &a, const s_rollover_entry_estimated &b) const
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
// bits of s_cache_file_local_resource_location::flags
enum e_cache_file_local_resource_location_bit
{
    _cache_file_local_resource_location_uses_codec_bit = 0,
    _cache_file_local_resource_location_dvd_only_bit
};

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
struct s_cache_file_shared_resource_usage
{
    // cache_file_try_to_get_shared_resource_usage returns &s_cache_file_header::trailing_fields.
    long shared_layout_identifier[4];
    unsigned short shared_location_count;
    unsigned short local_location_count;
    unsigned long first_file_offset;
    s_tag_persistent_identifier codec_identifier;
    s_cache_file_local_resource_location local_locations[320];
    unsigned char insertion_point_usage_count;
    s_cache_file_insertion_point_resource_usage insertion_point_usages[1];
};
// 0x1b1ac8: add a relocation for a datum index's element when its slot handle is present
struct c_tag_resource_cache_file_page_persister
{
    virtual void persist_page(long datum_index, c_basic_buffer<void> buffer) = 0;
};
struct c_cache_file_page_persister : public c_tag_resource_cache_file_page_persister
{
    virtual void persist_page(long datum_index, c_basic_buffer<void> buffer);
    c_cache_file_tag_resource_runtime_manager *m_self;
};
// 0x1019e0: the definition and element words of a datum index (the owner is a view 20 bytes into the handle set)
// 0x1b1c80: load a play-list entry's map file: bind its page table, mark its element range and allocate its slot handle
// 0x1b2fc8: when the active handle is set and the flag is clear, ask the slot's source (or the
// default/fallback emptiness value) whether the resource still needs loading; if so, resolve the
// datum's element and definition and hand them to the 0x1af400 worker
#include "multithreading/synchronized_value.h"
#include "cache/asynchronous_io_marker_types.h"
#include "cache/cache_file_bulk_reader_types.h"
#include "tag_files/file_reference.h"
#include "main/main_halt.h"
// 0x1b2f50: run one bulk read through the async io arena while the busy flag is held
class c_indirect_cache_file_location_atlas;
class c_indirect_cache_file_bulk_read_iterator;
#include "cache/indirect_cache_file_bulk_read_iterator.h"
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

__forceinline void c_cache_file_tag_resource_runtime_manager::bind_file_slots()
{
    c_cache_file_resource_stoler *allocator = this;
    m_optional_cache_backend.m_memory_stoler = allocator;
}

inline c_tag_resource_cache_new::c_tag_resource_cache_new()
{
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
        result = m_threaded_tag_resource_cache.unlock_access_for_current_thread_internal(true);
    return result;
}

c_basic_buffer<void> c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_control_data(long resource_handle, bool is_optional)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    const c_basic_buffer<void> *buffer;
    // match: 0x96410: only the selected buffer path is initialized.
    c_basic_buffer<void> data(c_basic_buffer<void>::_uninitialized);
    if (is_optional)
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
unsigned long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_pageable_location_offset(long resource_handle)
{
    if (any_pageable_data(resource_handle))
    {
        const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
        const s_cache_file_tag_resource_data *entry =
            &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
        return m_file_location_table->m_file_location_table->m_resource_sections.begin()[entry->location_index].pageable_location_offset;
    }
    return 0;
}

c_wrapped_array<const s_tag_resource_fixup_location>
c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_control_fixups(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    return c_wrapped_array<const s_tag_resource_fixup_location>(
        static_cast<const s_tag_resource_fixup_location *>(entry->control_fixups.elements), entry->control_fixups.count);
}

// @address 0x96878 ?get_optional_offset@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAAKJ@Z
unsigned long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_optional_location_offset(long resource_handle)
{
    if (any_optional_data(resource_handle))
    {
        const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
        const s_cache_file_tag_resource_data *entry =
            &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
        return m_file_location_table->m_file_location_table->m_resource_sections.begin()[entry->location_index].optional_location_offset;
    }
    return 0;
}

c_basic_buffer<void> c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_interop_buffer(long resource_handle, bool is_optional)
{
    c_basic_buffer<void> *buffer;
    if (is_optional)
        buffer = &m_resource_runtime_data[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)].m_optional_interop_buffer;
    else
        buffer = &m_resource_runtime_data[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)].m_interop_buffer;
    return *buffer;
}

c_wrapped_array<const s_tag_resource_interop_location>
c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_interop_locations(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    return c_wrapped_array<const s_tag_resource_interop_location>(entry->interops.elements, entry->interops.count);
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

bool c_cache_file_tag_resource_runtime_manager::register_resource(long tag_index, long resource_type, void *resource)
{
    bool result = false;
    if (tag_try_and_get_unsafe(tag_get_group_tag(tag_index), tag_index)) {
        if (m_vtable_mapping[resource_type] && m_vtable_mapping[resource_type]->on_load_from_cache_file)
            result = m_vtable_mapping[resource_type]->on_load_from_cache_file(tag_index, resource);
        else
            result = true;
    }
    return result;
}

void *c_physical_memory_allocation::allocate(unsigned int size, const char *name)
{
    return ::_physical_memory_malloc((memory_stage)m_memory_stage, (char const *)(NULL), size, FLAG(_physical_memory_minidump_bit), (char const *)(NULL), -1);
}

void c_cache_file_tag_resource_runtime_manager::unregister_resource(long tag_index, long resource_type, void *resource)
{
    if (m_vtable_mapping[resource_type] && m_vtable_mapping[resource_type]->on_dispose_from_cache &&
        tag_try_and_get_unsafe(tag_get_group_tag(tag_index), tag_index))
        m_vtable_mapping[resource_type]->on_dispose_from_cache(tag_index, resource);
}

bool c_cache_file_tag_resource_runtime_manager::is_resource_required(long resource_owner, long resource_handle) const
{
    return bit_vector_test(m_active_resources_mask, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle));
}

bool c_cache_file_tag_resource_runtime_manager::is_resource_pending(long resource_owner, long resource_handle) const
{
    return !bit_vector_test(m_active_resources_mask, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle))
        && bit_vector_test(m_pending_resources_mask, DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle));
}

// @address 0x1befa8 ?shrink_for_buyback@c_tag_resource_page_range_allocator@@UAAXPAV?$c_basic_buffer@X@@K@Z
void c_tag_resource_page_range_allocator::shrink_for_buyback(c_basic_buffer<void> *in_out_range, unsigned long new_size)
{
    try_to_resize_contiguous_range(in_out_range, new_size, new_size, 0);
}

// >>> 0x1aefe0
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_control_allocation, m_available_region) == 4, runtime_listener_first_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_control_allocation, m_allocated_region) == 0xc, runtime_listener_second_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_runtime_control_allocation) == 0x14, runtime_listener_size);
void *c_cache_file_tag_resource_runtime_control_allocation::allocate(unsigned int size, const char *name)
{
    unsigned long aligned_size = (size + 3) & ~3;
    void *const &top = m_allocated_region.m_address;
    m_allocated_region.m_address = (char *)m_allocated_region.m_address - aligned_size;
    m_allocated_region.m_size += aligned_size;
    return top;
}
// <<< 0x1aefe0

// @address 0x1bf0b0 ?begin@c_cache_file_uncompressed_decompressor@@UAA_NV?$c_basic_buffer@X@@@Z
bool c_cache_file_uncompressed_decompressor::begin(c_basic_buffer<void> output_buffer)
{
    m_output_buffer = output_buffer;
    return true;
}

// @address 0x1befe8 ?decompress_buffer@c_cache_file_uncompressed_decompressor@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
bool c_cache_file_uncompressed_decompressor::decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer)
{
    // match: 0x1befe8: reading the size through a reference schedules its lwz from the homed argument before mr r28,r5
    const c_basic_buffer<void> &source = input_buffer;
    unsigned long size = source.m_size;
    bool result = false;
    // match: 0x1befe8: a named stream pointer orders the final position add as add r11,size,position
    c_cache_file_uncompressed_decompressor *decompressor = this;
    int &position = decompressor->m_bytes_processed;
    if (position + size <= m_output_buffer.m_size) {
        c_basic_buffer<void> buffer = m_output_buffer;
        void *destination = buffer.get_range(position, size);
        memcpy(destination, source.m_address, size);
        if (out_decompressed_buffer)
            *out_decompressed_buffer = c_basic_buffer<void>(destination, size);
        result = true;
        position += size;
    }
    return result;
}

// @address 0x1bf070 ?finish@c_cache_file_uncompressed_decompressor@@UAA_NPAV?$c_basic_buffer@X@@@Z
bool c_cache_file_uncompressed_decompressor::finish(c_basic_buffer<void> *out_decompressed_buffer)
{
    if (out_decompressed_buffer && (unsigned long)m_bytes_processed == m_output_buffer.m_size)
    {
        out_decompressed_buffer->m_address = NULL;
        out_decompressed_buffer->m_size = 0;
    }
    return m_bytes_processed == m_output_buffer.m_size;
}

// @address 0x1bf1b0 ?finish@c_cache_file_streamed_sublocation_decompressor@@UAA_NPAV?$c_basic_buffer@X@@@Z
bool c_cache_file_streamed_sublocation_decompressor::finish(c_basic_buffer<void> *out_decompressed_buffer)
{

    if (out_decompressed_buffer != NULL && (unsigned long)m_bytes_processed >= (unsigned long)m_sublocation_byte_end)
    {
        out_decompressed_buffer->m_address = NULL;
        out_decompressed_buffer->m_size = 0;
    }
    return (unsigned long)m_bytes_processed >= (unsigned long)m_sublocation_byte_end;
}


// @address 0x1bf1f0 ?initialize@c_cache_file_tag_resource_codec_service@@QAAXPAVc_allocation_base@@V?$c_wrapped_array@$$CBUs_tag_persistent_identifier@@@@PAVc_cache_file_decompressor_registry@@V?$c_wrapped_array@$$CBUs_cache_file_resource_streaming_sublocation_table@@@@@Z
void c_cache_file_tag_resource_codec_service::initialize(c_allocation_base *allocator,
    c_wrapped_array<const s_tag_persistent_identifier> codec_definitions, c_cache_file_decompressor_registry *cache_file_decompressor_registry,
    c_wrapped_array<const s_cache_file_resource_streaming_sublocation_table> streaming_sublocation_tables)
{
    m_sublocation_tables = streaming_sublocation_tables;
    m_actual_runtime_decompressor_count = codec_definitions.count();
    for (int index = 0; index < codec_definitions.count(); ++index) {
        m_actual_runtime_decompressors[index] = cache_file_decompressor_registry->find_decompressor_service(&codec_definitions[index]);
    }
    c_basic_buffer<void> buffer(c_basic_buffer<void>::_uninitialized);
    buffer.m_address = allocator->allocate(0x20000, "decompression buffer");
    buffer.m_size = 0x20000;
    this->m_decompression_scratch_buffer = buffer;
}

__forceinline c_cache_file_decompressor *c_cache_file_tag_resource_codec_service::create_decompressor(long decompressor_identifier)
{
    c_cache_file_decompressor *decompressor;
    if (decompressor_identifier == -1)
    {
        decompressor = m_uncompressed_decompressor.construct();
    }
    else if ((decompressor_identifier & (long)0x80000000) == 0)
    {
        decompressor = m_actual_runtime_decompressors[decompressor_identifier]->create_decompressor();
    }
    else
    {
        const s_cache_file_resource_streaming_sublocation_table *sublocation_tables = m_sublocation_tables.begin();
        decompressor = m_streaming_sublocation_decompressor.construct(&sublocation_tables[decompressor_identifier & 0x7fffffff]);
    }
    return decompressor;
}

__forceinline bool c_cache_file_tag_resource_codec_service::decompressor_available(long decompressor_identifier) const
{
    bool available;
    if (decompressor_identifier == -1)
        available = !m_uncompressed_decompressor.alive();
    else if ((decompressor_identifier & (long)0x80000000) == 0)
        available = m_actual_runtime_decompressors[decompressor_identifier]->decompressor_available();
    else
        available = !m_streaming_sublocation_decompressor.alive();
    return available;
}

__forceinline void c_cache_file_tag_resource_codec_service::destruct_decompressors()
{
    m_uncompressed_decompressor.destruct_if_alive();
    m_streaming_sublocation_decompressor.destruct_if_alive();
}

// @address 0x1bf390 ?dispose_decompressor@c_cache_file_tag_resource_codec_service@@UAAX_KJPAVc_cache_file_decompressor@@@Z
void c_cache_file_tag_resource_codec_service::dispose_decompressor(unsigned long long location_identifier, long decompressor_identifier,
    c_cache_file_decompressor *decompressor)
{
    if (decompressor_identifier == -1)
    {
        m_uncompressed_decompressor.destruct();
        return;
    }
    if ((decompressor_identifier & (long)0x80000000) == 0)
    {
        m_actual_runtime_decompressors[decompressor_identifier]->dispose_decompressor(decompressor);
        return;
    }
    m_streaming_sublocation_decompressor.destruct();
}

// @address 0x1bfa00 ?initialize@c_cache_file_resource_optional_cache_backend@@UAAXW4e_map_memory_configuration@@PAUs_optional_cache_user_memory_configuration@@@Z
void c_cache_file_resource_optional_cache_backend::initialize(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *user_memory_configurations)
{
    m_active = true;
}

// @address 0x1bfa10 ?dispose@c_cache_file_resource_optional_cache_backend@@UAAXXZ
void c_cache_file_resource_optional_cache_backend::dispose()
{
    m_active = false;
}

// @address 0x1bfa20 ?try_to_allocate@c_cache_file_resource_optional_cache_backend@@UAAPAXJJJPAVc_optional_cache_user_callback@@@Z
void *c_cache_file_resource_optional_cache_backend::try_to_allocate(long slot_index, long priority, long size, c_optional_cache_user_callback *listener)
{
    return try_to_steal_memory(slot_index, priority, size, listener);
}

// @address 0x1bfa28 ?deallocate@c_cache_file_resource_optional_cache_backend@@UAAXJPAX@Z
void c_cache_file_resource_optional_cache_backend::deallocate(long slot_index, void *resource)
{
    m_cache_stoler.m_stolen_blocks[slot_index].callback = NULL;
    m_cache_stoler.m_stolen_blocks[slot_index].pinned = false;
    cache_file_resource_optional_cache_backend_free_memory(this, slot_index, resource);
}

static __forceinline void tag_resource_cache_stoler_hint_pending_steal(c_tag_resource_cache_stoler *data, int slot_index, int size)
{
    s_stolen_memory_user *request = &data->m_stolen_blocks[slot_index];
    if (request->pinned == 0 || request->pointer == NULL)
    {
        if (request->pending == 0)
            request->pending = 1;
        request->hint_age = data->m_current_age;
        request->size = size;
    }
}
// @address 0x1bfa48 ?try_to_steal_memory@c_cache_file_resource_optional_cache_backend@@QAAPAXHHHPAVc_optional_cache_user_callback@@@Z
void *c_cache_file_resource_optional_cache_backend::try_to_steal_memory(int slot_index, int priority, int size, c_optional_cache_user_callback *listener)
{
    void *result = NULL;
#if !defined(_XBOX) || defined(__clang__)
    // A released slot may still own storage below another live allocation.
    // Keep its physical size for the eventual window advance. A larger request
    // must retry after the slots above it have been released.
    const s_stolen_memory_user &held = m_cache_stoler.m_stolen_blocks[slot_index];
    if (held.pointer != NULL)
    {
        if (size > held.size)
            return NULL;
        size = held.size;
    }
#endif
    tag_resource_cache_stoler_hint_pending_steal(&m_cache_stoler, slot_index, size);
    if (m_cache_stoler.m_stolen_blocks[(__int64)slot_index].pointer == NULL)
    {
        if (priority == _optional_cache_user_cant_fail_blocking)
            try_to_steal_memory_blocking(slot_index);
        else
            cache_file_resource_optional_cache_backend_try_to_steal_memory_internal(this, slot_index);
    }
    if (m_cache_stoler.m_stolen_blocks[(__int64)slot_index].pointer != NULL)
    {
        m_pending_free_users.set(slot_index, false);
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
            void *resource = m_memory_stoler->steal_memory_shouldnt_fail(token);
            if (resource != NULL)
                m_cache_stoler.m_stolen_blocks[slot_index].pointer = resource;
        }
    }
}

// @address 0x1bfd88 ?next_tracked_resource_handle@c_cache_file_tag_resource_setup_iterator@@UAA_NPAJ@Z
bool c_cache_file_tag_resource_setup_iterator::next_tracked_resource_handle(long *out_resource_handle)
{
    bool found = false;
    do
    {
        if (m_next_index >= (unsigned long)m_resource_gestalt->resources.count)
            return found;
        const s_cache_file_tag_resource_data *entry = &((const s_cache_file_tag_resource_data *)m_resource_gestalt->resources.address)[m_next_index];
        if (entry->resource_handle_salt != -1 && entry->cache_file_build_time_type_index != -1
            && (m_cache_streaming_data != 0 || (((const s_cache_file_tag_resource_definition *)m_resource_gestalt->resource_definitions.address)[entry->cache_file_build_time_type_index].flags & FLAG(_tag_resource_data_is_streamed_bit)) == 0))
        {
            found = true;
            *out_resource_handle = (entry->resource_handle_salt << 16) | m_next_index;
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

// @address 0x1c12c0 accumulate_interop_types
extern "C" bool accumulate_interop_types(const s_cache_file_tag_resource_data *resource_data,
    c_cache_file_tag_interop_bulk_sizer *sizer,
    unsigned long *offset, unsigned long *size)
{
    bool result = false;
    if (resource_data->interops.count > 0)
    {
        unsigned long first_alignment_bits = k_tag_resource_interop_types[resource_data->interops.elements[0].interop_type_index]->alignment_bits;
        unsigned long start = (sizer->total_size + (1 << first_alignment_bits) - 1) & (-1 << first_alignment_bits);
        for (long interop_index = 0; interop_index < resource_data->interops.count; interop_index++)
        {
            const s_tag_resource_interop_type *type = k_tag_resource_interop_types[resource_data->interops.elements[interop_index].interop_type_index];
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

// @address 0x1c1b48 cache_file_tag_resource_runtime_manager_get_shared_file_block
extern "C" c_typed_tag_block<s_cache_file_resource_shared_file> *cache_file_tag_resource_runtime_manager_get_shared_file_block(
    c_cache_file_tag_resource_runtime_manager *manager)
{
    s_cache_file_resource_gestalt *default_block =
        (s_cache_file_resource_gestalt *)manager->m_active_tags_header->instances[(short)manager->m_cache_file_resource_gestalt_index].definition;
    long found = cache_file_tag_resource_find_tag(manager->m_active_tags_header, 'play');
    if (found != -1) {
        s_cache_file_resource_layout_table_definition *block
            = (s_cache_file_resource_layout_table_definition *)manager->m_active_tags_header->instances[(short)found].definition;
        if (block != 0)
            return &block->layout_table.shared_files;
    }
    return &default_block->layout_table.shared_files;
}

// @address 0x1c1bd8 cache_file_tag_resource_runtime_manager_get_codec_definition_block
extern "C" c_typed_tag_block<s_tag_persistent_identifier> *cache_file_tag_resource_runtime_manager_get_codec_definition_block(
    c_cache_file_tag_resource_runtime_manager *manager)
{
    s_cache_file_resource_gestalt *default_block =
        (s_cache_file_resource_gestalt *)manager->m_active_tags_header->instances[(short)manager->m_cache_file_resource_gestalt_index].definition;
    long found = cache_file_tag_resource_find_tag(manager->m_active_tags_header, 'play');
    if (found != -1) {
        s_cache_file_resource_layout_table_definition *block
            = (s_cache_file_resource_layout_table_definition *)manager->m_active_tags_header->instances[(short)found].definition;
        if (block != 0)
            return &block->layout_table.codec_definitions;
    }
    return &default_block->layout_table.codec_definitions;
}

#pragma pack(push, 4)
struct s_cache_file_runtime_handle_set;
static __forceinline c_shared_file_datum_index_list &cache_file_tag_resource_handles(
    c_cache_file_tag_resource_runtime_manager *manager);
static __forceinline s_data_array *&cache_file_tag_resource_definitions(c_cache_file_tag_resource_runtime_manager *manager);
static __forceinline long &cache_file_tag_resource_active_handle(c_cache_file_tag_resource_runtime_manager *manager);
static __forceinline bool &cache_file_tag_resource_pending_map(c_cache_file_tag_resource_runtime_manager *manager);
static __forceinline c_tag_resource_cache_new &cache_file_tag_resource_cache(c_cache_file_tag_resource_runtime_manager *manager);

#pragma pack(pop)

static __forceinline int cache_file_tag_resource_runtime_manager_get_manager_shared_file_absolute_index(int index)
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
static __forceinline int cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(c_cache_file_tag_resource_runtime_manager *manager, int shared_file_block_index)
{
    int slot = cache_file_tag_resource_runtime_manager_get_manager_shared_file_absolute_index(shared_file_block_index);
    if (slot == 4)
        return manager->m_prefetching_state.prefetching_shared_file_index;
    return cache_file_tag_resource_handles(manager)[slot];
}

static __forceinline void cache_file_tag_resource_definition_set_pending(long *file_index, unsigned short *flags, long value)
{
    *file_index = value;
    *flags |= 1;
}

// @address 0x1c1e18 cache_file_tag_resource_runtime_manager_open_cache_file
void cache_file_tag_resource_runtime_manager_open_cache_file(
    s_cache_file_runtime_handle_set *set, long shared_file_handle_datum_index, const char *map_name, const s_cache_file_resource_shared_file *reference_shared_file, bool lock_on_open)
{
    // The handle set is the manager's storage; the handle-set spelling stays because
    // include/cache/cache_file_tag_resource_runtime.h owns this declaration.
    c_cache_file_tag_resource_runtime_manager *manager = (c_cache_file_tag_resource_runtime_manager *)set;
    s_cache_file_tag_resource_runtime_shared_file *definition
        = datum_get<s_cache_file_tag_resource_runtime_shared_file>(cache_file_tag_resource_definitions(manager), shared_file_handle_datum_index);
    if (lock_on_open)
    {
        long file_index = cached_map_files_find_map(map_name);
        cache_file_table_of_contents.locked_map_file_index = file_index;
        cache_file_tag_resource_definition_set_pending(&definition->io_lock_cookie, &definition->flags, file_index);
    }
    {
        long file_index = cached_map_files_find_map(map_name);
        if (cache_map_file_can_use_for_io(file_index))
            definition->indirect_file_handle = cache_file_table_of_contents.cached_map_files[file_index].bulk_read_handle;
    }
    {
        long file_index = cached_map_files_find_map(map_name);
        if (cache_map_file_can_use_for_io(file_index))
            definition->async_io_file_handle = cache_file_table_of_contents.cached_map_files[file_index].handle;
    }
    {
        long file_index = cached_map_files_find_map(map_name);
        if (cache_map_file_can_use_for_io(file_index))
            definition->overlapped_file_handle = cache_file_table_of_contents.cached_map_files[file_index].overlapped_handle;
    }
    if (reference_shared_file != NULL && (reference_shared_file->flags & FLAG(_cache_file_resource_shared_file_use_header_io_offset_bit)) == 0)
        definition->io_offset = reference_shared_file->io_offset;
    else
    {
        long file_index = cached_map_files_find_map(map_name);
        if (cache_map_file_can_use_for_io(file_index))
            definition->io_offset = cache_file_table_of_contents.cached_map_files[file_index].header.map_file_offsets[1];
    }
    definition->shared_resource_usage = (s_cache_file_shared_resource_usage *)cache_file_try_to_get_shared_resource_usage(map_name);
}

// @address 0x1c2270 cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index
extern "C" int cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index(c_cache_file_tag_resource_runtime_manager *manager)
{
    int result = -1;
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_runtime_manager_get_shared_file_block(manager);
    int index = 0;
    if (block->count() > 0) {
        do {
            unsigned char flag = ((*block)[index].flags >> _cache_file_resource_shared_file_use_header_locations_bit) & 1;
            if (flag)
                result = index;
            index++;
        } while (index < block->count());
    }
    return result;
}

// @address 0x1c22d8 cache_file_tag_resource_runtime_manager_find_existing_shared_file_datum_index
extern "C" int cache_file_tag_resource_runtime_manager_find_existing_shared_file_datum_index(c_cache_file_tag_resource_runtime_manager *manager, const char *map_name)
{
    int result = -1;
    char name[264];
    name[0] = 0;
    canonicalize_map_path(map_name, name);
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_runtime_manager_get_shared_file_block(manager);
    int index = 0;
    if (block->count() > 0) {
        int offset = 0;
        do {
            char entry_name[256];
            entry_name[0] = 0;
            canonicalize_map_path((*block)[index].file_name, entry_name);
            if (::csstricmp((char const *)(name), (char const *)(entry_name)) == 0) {
                result = cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(manager, index);
                break;
            }
            ++index;
            offset += 264;
        } while (index < block->count());
    }
    return result;
}

// @address 0x1c27a8 ?is_resource_pending@c_cache_file_tag_resource_runtime_manager@@UBA_NJJ@Z

static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_get_range(c_basic_buffer<void> buffer, unsigned long offset, unsigned long size)
{
    return c_basic_buffer<void>(buffer, offset, size);
}

static __forceinline void tag_resource_cache_stoler_terminate_block(c_cache_file_resource_optional_cache_backend *slots, long stolen_block_index)
{
    s_stolen_memory_user *slot = &slots->m_cache_stoler.m_stolen_blocks[stolen_block_index];
    if (slot->pinned)
        slot->callback->terminate(slot->pointer);
    else
        cache_file_resource_optional_cache_backend_free_memory(slots, stolen_block_index, slot->pointer);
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

// The free room between the end of a range and the start of the memory other systems have borrowed.
static __forceinline unsigned long cache_file_tag_resource_buffer_space_before(const c_basic_buffer<void> &range, const c_basic_buffer<void> &borrowed)
{
    return static_cast<char *>(borrowed.m_address) - range.m_size - static_cast<char *>(range.m_address);
}
// @address 0x1c2e48 ?steal_memory_shouldnt_fail@c_cache_file_tag_resource_runtime_manager@@UAAPAXK@Z
void * c_cache_file_tag_resource_runtime_manager::steal_memory_shouldnt_fail(unsigned long size)
{
    void *result = try_to_steal_memory(size);
    if (!result) {
        unsigned long available = cache_file_tag_resource_buffer_space_before(m_actual_resource_storage_range, m_stoler_range);
        if (available < size) {
            unsigned long needed = size - available;
            tag_resource_cache_new_try_to_buyback_memory_blocking(&m_threaded_tag_resource_cache, needed > size ? size : needed);
        }
        result = try_to_steal_memory(size);
    }
    return result;
}

// @address 0x1c2ef8 ?return_memory@c_cache_file_tag_resource_runtime_manager@@UAAXPAXK@Z
void c_cache_file_tag_resource_runtime_manager::return_memory(void *pointer, unsigned long size)
{
    c_basic_buffer<void> &window = m_stoler_range;
    window.m_address = static_cast<char *>(window.m_address) + size;
    window.m_size -= size;
}

// @address 0x1c3340 cache_file_tag_resource_runtime_manager_get_shared_cache_file
extern "C" s_cache_file_tag_resource_runtime_shared_file *cache_file_tag_resource_runtime_manager_get_shared_cache_file(
    c_cache_file_tag_resource_runtime_manager *manager, long shared_file_index)
{
    unsigned long handle;
    if (shared_file_index == -1) {
        shared_file_index = 0;
    } else if (shared_file_index == -2 || (shared_file_index = shared_file_index + 1) == 4) {
        shared_file_index = 4;
    }
    if (shared_file_index == 4)
        handle = manager->m_prefetching_state.prefetching_shared_file_index;
    else
        handle = cache_file_tag_resource_handles(manager)[shared_file_index];
    return datum_get<s_cache_file_tag_resource_runtime_shared_file>(cache_file_tag_resource_definitions(manager), handle);
}

// @address 0x1c23b0 cache_file_tag_resource_runtime_manager_dispose_files
extern "C" void cache_file_tag_resource_runtime_manager_dispose_files(c_cache_file_tag_resource_runtime_manager *manager)
{
    s_data_array **definitions = &cache_file_tag_resource_definitions(manager);
    s_cache_file_tag_resource_runtime_shared_file_iterator iterator;
    iterator.m_iterator.absolute_index = -1;
    iterator.m_iterator.index = -1;
    iterator.m_iterator.data = (s_data_array *)*definitions;
    while (iterator.next()) {
        if (datum_get<s_cache_file_tag_resource_runtime_shared_file>(*definitions, iterator.m_iterator.index)->flags & FLAG(_cache_file_tag_resource_runtime_shared_file_locked_bit))
            cache_file_table_of_contents.locked_map_file_index = -1;
        ::datum_delete(*definitions, iterator.m_iterator.index);
    }
    s_data_array *array = *definitions;
    cache_file_tag_resource_handles(manager).m_count = 0;
    array->valid = false;
    cache_file_tag_resource_active_handle(manager) = -1;
    cache_file_tag_resource_pending_map(manager) = false;
    manager->m_prefetching_state.reset();
}

// @address 0x1c3398 ?is_streamed@c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
bool c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::is_streamed(long resource_handle)
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
    const s_cache_file_tag_resource_data *entry
        = &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
    return (bool)(_rotl(((const s_cache_file_tag_resource_definition *)gestalt->resource_definitions.address)[entry->cache_file_build_time_type_index].flags, 32 - _cache_file_resource_has_optional_data_bit) & 1)
        && !m_cache_streaming_data;
}

// @address 0x1c4200 tag_resources_lock_render
extern "C" void tag_resources_lock_render(void)
{
    c_cache_file_tag_resource_runtime_manager *storage = g_resource_runtime_manager.m_live_object;
    if (storage->m_cache_file_resource_gestalt_index != -1) {
        c_tag_resource_thread_access *sub = &storage->m_threaded_tag_resource_cache;
        sub->m_resource_access_state_read_write_lock.read_lock();
        c_tag_resource_cache_file_access_cache **values = sub->m_per_thread_access_cache.begin();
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
    return g_resource_runtime_manager.m_live_object->unlock_for_render_access();
}

bool scenario_active_zone_is_tag_available(long tag_index)
{
    return tag_index != NONE
        && bit_vector_test(g_resource_runtime_manager.m_live_object->m_active_resource_owners_mask, DATUM_INDEX_TO_ABSOLUTE_INDEX(tag_index));
}

// @address 0x1c4340 ?destruct_if_alive@s_dynamic_resource_predictor_allocation@c_cache_file_tag_resource_runtime_manager@@QAAXXZ
void c_cache_file_tag_resource_runtime_manager::s_dynamic_resource_predictor_allocation::destruct_if_alive()
{
    if (m_live_object) {
        m_live_object = 0;
        m_allocator->deallocate(m_opaque_storage.m_address);
        m_opaque_storage.m_address = 0;
        m_opaque_storage.m_size = 0;
    }
}

// @address 0x1c43a8 cache_file_tag_resources_dispose
// shell_dispose passes &g_resource_runtime_manager; the body works on the global itself.
extern "C" int cache_file_tag_resources_dispose(s_resource_runtime_manager_allocation *globals)
{
    c_cache_file_tag_resource_runtime_manager *storage = g_resource_runtime_manager.m_live_object;
    storage->m_codec_service.destruct_decompressors();
    c_thread_safeish_tag_resource_cache *member = &storage->m_threaded_tag_resource_cache;
    member->m_resource_access_state_read_write_lock.~c_read_write_lock();
    member->m_access_cache_thread_lock.m_access_cache_lock.~c_read_write_lock();
    storage->m_dynamic_resource_predictor.destruct_if_alive();
    g_resource_runtime_manager.m_live_object = NULL;
    int result = g_resource_runtime_manager.m_allocator->deallocate(g_resource_runtime_manager.m_opaque_storage.address);
    g_resource_runtime_manager.m_opaque_storage.address = NULL;
    g_resource_runtime_manager.m_opaque_storage.size = 0;
    return result;
}

// @address 0x3c1d4 ??_7c_cache_file_streamed_sublocation_decompressor@@6B@
// @address 0x1bf0b0 ?begin@c_cache_file_streamed_sublocation_decompressor@@UAA_NV?$c_basic_buffer@X@@@Z

static __forceinline c_basic_buffer<void> cache_file_tag_resource_buffer_range(const c_basic_buffer<void> &buffer, unsigned long offset, unsigned long size)
{
    c_basic_buffer<void> result(c_basic_buffer<void>::_uninitialized);
    result.m_address = buffer.get_range(offset, size);
    result.m_size = size;
    // match: 0x1bf0c0: the explicit return copy keeps the pre-RA moves and register priorities.
    return c_basic_buffer<void>(result);
}

// >>> 0x1af0e0
// 0x1af0e0: copies the part of the input that each sublocation covers to the sublocation's place in the output,
// and advances by the input's size
bool c_cache_file_streamed_sublocation_decompressor::decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer)
{
    unsigned long size = input_buffer.m_size;
    unsigned long offset = 0;
    for (long index = 0; index < m_sublocation_table->stream_locations.count(); index++)
    {
        const s_tag_resource_streaming_sublocation *sublocation = &m_sublocation_table->stream_locations.begin()[index];
        unsigned long position = m_bytes_processed;
        unsigned long start = MAX(sublocation->memory_offset, position);
        unsigned long sublocation_end = sublocation->memory_size + sublocation->memory_offset;
        unsigned long limit = position + size;
        unsigned long end = sublocation_end > limit ? limit : sublocation_end;
        if (start < end)
        {
            c_basic_buffer<void> destination = m_output_buffer;
            c_basic_buffer<void> sublocation_buffer = cache_file_tag_resource_buffer_range(destination, offset, sublocation->memory_size);
            c_basic_buffer<void> source = cache_file_tag_resource_buffer_range(input_buffer, start - position, end - start);
            c_basic_buffer<void> target = cache_file_tag_resource_buffer_range(sublocation_buffer, start - sublocation->memory_offset, end - start);
            memcpy(target.m_address, source.m_address, source.m_size);
        }
        offset += sublocation->memory_size;
    }
    if (out_decompressed_buffer)
        *out_decompressed_buffer = input_buffer;
    m_bytes_processed += size;
    return true;
}
// <<< 0x1af0e0

// >>> 0x1af2c8
// 0x1af2c8: creates the decompressor for an identifier and gives it the output buffer

// @address 0x3c1c8 ??_7c_cache_file_uncompressed_decompressor@@6B@

c_cache_file_decompressor *c_cache_file_tag_resource_codec_service::begin_decompression(
    long decompressor_identifier, c_basic_buffer<void> output_buffer)
{
    c_cache_file_decompressor *decompressor;
    if (decompressor_identifier == -1)
    {
        decompressor = m_uncompressed_decompressor.construct();
        decompressor->begin(output_buffer);
    }
    else if ((decompressor_identifier & (long)0x80000000) == 0)
    {
        decompressor = m_actual_runtime_decompressors[decompressor_identifier]->begin_decompression(output_buffer);
    }
    else
    {
        const s_cache_file_resource_streaming_sublocation_table *sublocation_tables = m_sublocation_tables.begin();
        decompressor = m_streaming_sublocation_decompressor.construct(&sublocation_tables[decompressor_identifier & 0x7fffffff]);
        decompressor->begin(output_buffer);
    }
    return decompressor;
}
// <<< 0x1af2c8

// >>> 0x1af2b8
c_cache_file_decompressor *c_cache_file_tag_resource_codec_service::begin_decompression(unsigned long long location_identifier,
    long decompressor_identifier, c_basic_buffer<void> output_buffer)
{
    return begin_decompression(decompressor_identifier, output_buffer);
}
// <<< 0x1af2b8

static __forceinline void cache_file_tag_resource_sort_swap(s_rollover_entry_estimated *a, s_rollover_entry_estimated *b)
{
    s_rollover_entry_estimated temp = *b;
    *b = *a;
    *a = temp;
}

template std::pair<s_rollover_entry_estimated *, s_rollover_entry_estimated *>
std::_Unguarded_partition<s_rollover_entry_estimated *, c_rollover_address_ordering>(
    s_rollover_entry_estimated *, s_rollover_entry_estimated *, c_rollover_address_ordering);

template std::pair<s_rollover_entry_estimated *, s_rollover_entry_estimated *>
std::_Unguarded_partition<s_rollover_entry_estimated *, c_rollover_location_ordering>(
    s_rollover_entry_estimated *, s_rollover_entry_estimated *, c_rollover_location_ordering);

static __forceinline void cache_file_tag_resource_push_heap(s_rollover_entry_estimated *first, long hole, long top,
    const s_rollover_entry_estimated &value, c_rollover_address_ordering predicate)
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
void cache_file_tag_resource_sort_adjust_heap(s_rollover_entry_estimated *first, long hole, long bottom,
    s_rollover_entry_estimated value, c_rollover_address_ordering predicate)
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
void cache_file_tag_resource_sort_adjust_heap_by_key(s_rollover_entry_estimated *first, long hole, long bottom,
    s_rollover_entry_estimated value, c_rollover_location_ordering predicate)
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
extern "C" inline void cache_file_tag_resource_sort_rotate(s_rollover_entry_estimated *first, s_rollover_entry_estimated *mid,
    s_rollover_entry_estimated *last, long *distance_type, s_rollover_entry_estimated *value_type)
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
            s_rollover_entry_estimated *start = first + factor;
            s_rollover_entry_estimated *hole = start;
            s_rollover_entry_estimated value = *hole;
            s_rollover_entry_estimated *next = hole + shift;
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

static __forceinline void cache_file_tag_resource_rotate(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *mid, s_rollover_entry_estimated *last)
{
    if (first != mid && mid != last)
        cache_file_tag_resource_sort_rotate(first, mid, last, (long *)0, (s_rollover_entry_estimated *)0);
}
extern "C" void cache_file_tag_resource_sort_insertion_by_key(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_location_ordering predicate)
{
    if (first != last)
        for (s_rollover_entry_estimated *next = first; ++next != last; )
            if (predicate(*next, *first))
            {
                s_rollover_entry_estimated *next1 = next;
                cache_file_tag_resource_rotate(first, next, ++next1);
            }
            else
            {
                s_rollover_entry_estimated *dest = next;
                for (s_rollover_entry_estimated *dest0 = dest; predicate(*next, *--dest0); )
                    dest = dest0;
                if (dest != next)
                {
                    s_rollover_entry_estimated *next1 = next;
                    cache_file_tag_resource_rotate(dest, next, ++next1);
                }
            }
}
// <<< 0x1b5468

// >>> 0x1b4520
// 0x1b4520: std::_Sort over the end-offset predicate, as <algorithm> spells it (make_heap and _Insertion_sort inlined;
// _Adjust_heap is cache_file_tag_resource_sort_adjust_heap; sort_heap is the identical copy
// main_game links as main_game_sort_heap)

static __forceinline void cache_file_tag_resource_make_heap(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_address_ordering predicate)
{
    if (1 < last - first)
    {
        long bottom = last - first;
        for (long hole = bottom / 2; 0 < hole; )
        {
            --hole;
            cache_file_tag_resource_sort_adjust_heap(first, hole, bottom, s_rollover_entry_estimated(*(first + hole)), predicate);
        }
    }
}
static __forceinline void cache_file_tag_resource_insertion_sort(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_address_ordering predicate)
{
    if (first != last)
        for (s_rollover_entry_estimated *next = first; ++next != last; )
            if (predicate(*next, *first))
            {
                s_rollover_entry_estimated *next1 = next;
                cache_file_tag_resource_rotate(first, next, ++next1);
            }
            else
            {
                s_rollover_entry_estimated *dest = next;
                for (s_rollover_entry_estimated *dest0 = dest; predicate(*next, *--dest0); )
                    dest = dest0;
                if (dest != next)
                {
                    s_rollover_entry_estimated *next1 = next;
                    cache_file_tag_resource_rotate(dest, next, ++next1);
                }
            }
}
extern "C" void cache_file_tag_resource_sort_by_offset(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, long ideal, c_rollover_address_ordering predicate)
{
    long count;
    for (; 32 < (count = last - first) && 0 < ideal; )
    {
        std::pair<s_rollover_entry_estimated *, s_rollover_entry_estimated *> mid = std::_Unguarded_partition(first, last, predicate);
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

extern "C" void cache_file_tag_resource_sort_by_key(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, long ideal, c_rollover_location_ordering predicate)
{
    long count;
    for (; 32 < (count = last - first) && 0 < ideal; )
    {
        std::pair<s_rollover_entry_estimated *, s_rollover_entry_estimated *> mid = std::_Unguarded_partition(first, last, predicate);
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
                cache_file_tag_resource_sort_adjust_heap_by_key(first, hole, bottom, s_rollover_entry_estimated(*(first + hole)),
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

static __forceinline void cache_file_tag_resource_pop_heap(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, s_rollover_entry_estimated *dest,
    s_rollover_entry_estimated value, c_rollover_location_ordering predicate)
{
    *dest = *first;
    cache_file_tag_resource_sort_adjust_heap_by_key(first, 0, last - first, value, predicate);
}
static __forceinline void cache_file_tag_resource_pop_heap_0(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_location_ordering predicate)
{
    cache_file_tag_resource_pop_heap(first, last - 1, last - 1, s_rollover_entry_estimated(*(last - 1)), predicate);
}
static __forceinline void cache_file_tag_resource_pop_heap(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_location_ordering predicate)
{
    if (1 < last - first)
        cache_file_tag_resource_pop_heap_0(first, last, predicate);
}
extern "C" void cache_file_tag_resource_sort_heap_by_key(s_rollover_entry_estimated *first,
    s_rollover_entry_estimated *last, c_rollover_location_ordering predicate)
{
    for (; 1 < last - first; --last)
        cache_file_tag_resource_pop_heap(first, last, predicate);
}
// <<< 0x1b5670

// @address 0x1c5ed8 cache_file_tag_resource_sort_push_heap_by_key
extern "C" void cache_file_tag_resource_sort_push_heap_by_key(s_rollover_entry_estimated *first, long hole, long top,
    s_rollover_entry_estimated value, c_rollover_location_ordering predicate)
{
    long parent = (hole - 1) / 2;
    while (top < hole && memcmp(&first[parent].rollover_location, &value.rollover_location, sizeof(value.rollover_location)) < 0) {
        first[hole] = first[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first[hole] = value;
}

// @address 0x22b9a8 ?find_next_output_packet_index@c_simple_io_pipe@@QBAJXZ
long c_simple_io_pipe::find_next_output_packet_index() const
{
    long result = -1;
    unsigned long i = 0;
    const long valid_packets = m_valid_packets;
    for (; i < NUMBEROF(m_packets); ++i) {
        if (TEST_BIT(valid_packets, i) && m_packets[i].sequence_id.sequence_id == m_identifiers.next_write_id) {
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
        = g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache.m_per_thread_access_cache[get_current_thread_index()];
    long resource_handle = resource->resource_handle;
    if (resource_handle != -1 && cache->m_cached_resource_handles[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)] != -1)
        result = cache->m_cached_resources[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
    return result;
}

unsigned char c_cache_file_resource_file_location_table::get_streaming_location_cached_offset(
    long resource_sections_index, unsigned long offset, long size, unsigned char *out_use_optional_stream, unsigned long *out_actual_offset)
{
    bool success = false;
    const s_cache_file_resource_sections_location *entry = &m_resource_sections[resource_sections_index];
    short first = entry->pageable_sublocation_table_index;
    if (first == -1)
    {
        const s_cache_file_resource_file_location *node_base = m_file_locations.begin();
        short node = entry->pageable_file_location_index;
        *out_use_optional_stream = 0;
        short next = node_base[node].streaming_sublocation_table_index;
        if (next != -1)
        {
            success = get_streaming_sublocation_offset(next, offset, size, out_actual_offset);
        }
        else
        {
            *out_actual_offset = offset;
            success = true;
        }
    }
    else
    {
        short next = entry->optional_sublocation_table_index;
        if (next != -1 && get_streaming_sublocation_offset(next, offset, size, out_actual_offset))
        {
            *out_use_optional_stream = 1;
            success = true;
        }
        else if (get_streaming_sublocation_offset(first, offset, size, out_actual_offset))
        {
            *out_use_optional_stream = 0;
            success = true;
        }
    }
    return success;
}

unsigned char c_cache_file_resource_file_location_table::get_streaming_location_io_offset(
    // match: 0x22c6c0: without __restrict the found branches reorder li r3,1, the lwz of *result and the *alternate stb
    long resource_sections_index, unsigned long offset, long size, unsigned char *__restrict out_use_optional_stream, unsigned long *__restrict out_actual_offset)
{
    bool success = false;
    const s_cache_file_resource_sections_location *entry = &m_resource_sections[resource_sections_index];
    short first = entry->pageable_sublocation_table_index;
    if (first == -1)
    {
        *out_use_optional_stream = 0;
        *out_actual_offset = offset;
        success = true;
    }
    else
    {
        short next = entry->optional_sublocation_table_index;
        if (next != -1 && get_streaming_sublocation_offset(next, offset, size, out_actual_offset))
        {
            *out_actual_offset += entry->optional_location_offset;
            *out_use_optional_stream = 1;
            success = true;
        }
        else if (get_streaming_sublocation_offset(first, offset, size, out_actual_offset))
        {
            *out_actual_offset += entry->pageable_location_offset;
            *out_use_optional_stream = 0;
            success = true;
        }
    }
    return success;
}

bool c_cache_file_resource_file_location_table::get_streaming_sublocation_offset(long sublocation_table_index, unsigned long offset, long size, unsigned long *out_actual_offset)
{
    bool found = false;
    const s_cache_file_resource_streaming_sublocation_table *page = &m_streaming_sublocation_tables.begin()[sublocation_table_index];
    unsigned long packed = 0;
    for (long i = 0; i < page->stream_locations.count(); i++)
    {
        const s_tag_resource_streaming_sublocation *span = &page->stream_locations.begin()[i];
        if (offset < span->memory_offset)
            break;
        if (offset - span->memory_offset < span->memory_size)
        {
            *out_actual_offset = packed - span->memory_offset + offset;
            found = true;
            break;
        }
        packed += span->memory_size;
    }
    return found;
}

static __forceinline s_structure_bsp_resources *cache_file_tag_resource_bsp_get_resources(
    const c_structure_bsp_resource_interface *resource_interface)
{
    unsigned int index = resource_interface->get_datum_index();
    c_tag_resource_thread_access *secondary = &g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache;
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

static __forceinline s_rollover_entry_estimated *cache_file_tag_resource_relocation_lower_bound(
    s_rollover_entry_estimated *first, s_rollover_entry_estimated *last, const s_rollover_file_location &key)
{
    long count = last - first;
    while (count > 0)
    {
        long half = count / 2;
        s_rollover_entry_estimated *middle = first + half;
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
    const s_cache_file_tag_resource_runtime_shared_file *shared_file, const s_cache_file_resource_file_location *file_location, c_basic_buffer<void> *out_page_buffer)
{
    bool result = false;
    s_rollover_file_location key;
    key.file = shared_file->indirect_file_handle;
    key.file_offset = shared_file->io_offset + file_location->file_offset;
    key.file_size = file_location->file_size;
    key.memory_size = file_location->memory_size;
    s_rollover_entry_estimated *relocation = cache_file_tag_resource_relocation_lower_bound(list->m_estimated_rollover_entries, list->m_estimated_rollover_entries + list->count, key);
    if (relocation != list->m_estimated_rollover_entries + list->count && !cache_file_tag_resource_page_key_less(key, relocation->rollover_location) &&
        !cache_file_tag_resource_page_key_less(relocation->rollover_location, key))
    {
        if (cache_file_tag_resource_buffer_contains(list->m_entry_bounds, relocation->page_buffer))
        {
            result = true;
            *out_page_buffer = relocation->page_buffer;
        }
    }
    return result;
}

// @address 0x1bf778 cache_file_resource_rollover_table_try_to_add_entry
extern "C" void cache_file_resource_rollover_table_try_to_add_entry(c_cache_file_resource_rollover_table *list,
    const s_cache_file_tag_resource_runtime_shared_file *shared_file, const s_cache_file_resource_file_location *file_location, c_basic_buffer<void> page_buffer)
{
    if (list->count == 16384)
        return;
    long index = list->count++;
    s_rollover_entry_estimated *relocation = &list->m_estimated_rollover_entries[index];
    relocation->rollover_location.file_offset = shared_file->io_offset + file_location->file_offset;
    relocation->rollover_location.file_size = file_location->file_size;
    relocation->rollover_location.memory_size = file_location->memory_size;
    relocation->rollover_location.file = shared_file->indirect_file_handle;
    relocation->page_buffer = page_buffer;
    if (list->m_entry_bounds.m_size == 0)
        list->m_entry_bounds = page_buffer;
    if (list->m_entry_bounds.m_address > page_buffer.m_address)
    {
        c_basic_buffer<void> window(c_basic_buffer<void>::_uninitialized);
        window.m_address = page_buffer.m_address;
        window.m_size = cache_file_tag_resource_buffer_end(list->m_entry_bounds) - (char *)page_buffer.m_address;
        list->m_entry_bounds = window;
    }
    if (cache_file_tag_resource_buffer_end(list->m_entry_bounds) < cache_file_tag_resource_buffer_end(page_buffer))
    {
        c_basic_buffer<void> window(c_basic_buffer<void>::_uninitialized);
        window.m_address = list->m_entry_bounds.m_address;
        window.m_size = cache_file_tag_resource_buffer_end(page_buffer) - (char *)list->m_entry_bounds.m_address;
        list->m_entry_bounds = window;
    }
}

static __forceinline c_basic_buffer<void> buffer_intersection(c_basic_buffer<void> a, c_basic_buffer<void> b)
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
    c_cache_file_resource_rollover_table *list, c_basic_buffer<void> old_resize_range, c_basic_buffer<void> new_resize_range)
{
    if (list->m_entry_bounds.m_size == 0)
        return;
    if (cache_file_tag_resource_buffer_contains(new_resize_range, list->m_entry_bounds))
        return;
    if (list->m_entry_bounds.m_address < new_resize_range.m_address)
    {
        const long &count = list->count;
        while (cache_file_tag_resource_index_valid(list->m_next_moved_entry_index, count))
        {
            s_rollover_entry_estimated *relocation = &list->m_estimated_rollover_entries[list->m_next_moved_entry_index];
            if (relocation->page_buffer.m_address >= new_resize_range.m_address)
                break;
            if ((unsigned long)(cache_file_tag_resource_buffer_end(new_resize_range) - cache_file_tag_resource_buffer_end(list->m_entry_bounds)) < relocation->page_buffer.m_size)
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
    list->m_entry_bounds = buffer_intersection(list->m_entry_bounds, new_resize_range);
}
// >>> 0x1b0230

// <<< 0x1b0230

// @address 0xcc8 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_tag_resource_runtime_listener@@@
// @address 0x3c180 ??_7c_tag_resource_runtime_active_set@@6B@
// @address 0x3c200 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_tag_resource_runtime_active_set@@@
// @address 0x55a910 ?any_resources_active@c_cache_file_tag_resource_runtime_manager@@UBA_NXZ
// @address 0x1c3400 ?is_resource_deferred@c_cache_file_tag_resource_runtime_manager@@UBA_NJJ@Z
// @address 0x3c190 ??_7c_tag_resource_cache_file_prefetch_set@@6B@
// @address 0x3c210 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_tag_resource_paging_page_filter@@@
// @address 0x1c2818 ?should_prefetch_location@c_cache_file_tag_resource_runtime_manager@@UAA_NJ@Z
// @address 0x3c194 ??_7c_tag_resource_page_range_allocator@@6B@
// @address 0x1c3400 ?try_to_grab_restore_range@c_tag_resource_page_range_allocator@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
// @address 0x233de8 ?reclaim_stolen_memory@c_tag_resource_page_range_allocator@@UAAXPAV?$c_basic_buffer@X@@@Z
// @address 0x233de8 ?make_range_writeable@c_tag_resource_page_range_allocator@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x233de8 ?make_range_read_only@c_tag_resource_page_range_allocator@@UAAXXZ
// @address 0x3c214 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_tag_resource_page_range_allocator@@@
// @address 0x1c2a90 ?try_to_resize_contiguous_range@c_cache_file_tag_resource_runtime_manager@@UAA_NPAV?$c_basic_buffer@X@@KKJ@Z
// @address 0x1c2c40 ?reclaim_stolen_memory@c_cache_file_tag_resource_runtime_manager@@UAAXPAV?$c_basic_buffer@X@@@Z
// @address 0x1c2ce0 ?release_allocation@c_cache_file_tag_resource_runtime_manager@@UAAXPAV?$c_basic_buffer@X@@@Z
// @address 0x1c2ca8 ?make_range_writeable@c_cache_file_tag_resource_runtime_manager@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x1c2cc8 ?make_range_read_only@c_cache_file_tag_resource_runtime_manager@@UAAXXZ
// @address 0x3c180 ??_7c_tag_resource_cache_file_reader@@6B@
// @address 0xdec ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_tag_resource_cache_file_reader@@@
// @address 0x1c2f20 ?update_io_state@c_cache_file_tag_resource_runtime_manager@@UAAXXZ
// @address 0x200af8 ?spinning_for_blocking_io@c_cache_file_tag_resource_runtime_manager@@UAAXXZ
// @address 0x1c2f28 ?request_data@c_cache_file_tag_resource_runtime_manager@@UAA_NPAVc_indirect_cache_file_bulk_read_iterator@@@Z
// @address 0x1c2fa0 ?request_data_async@c_cache_file_tag_resource_runtime_manager@@UAA_NPBUs_indirect_cache_file_read_request@@PAVc_synchronized_long@@PAVc_asynchronous_io_marker@@@Z
// @address 0x3c190 ??_7c_indirect_cache_file_location_atlas@@6B@
// @address 0x998 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_indirect_cache_file_location_atlas@@@
// @address 0x1118a8 ?get_location@c_cache_file_tag_resource_runtime_manager@@UAA_N_KPAUs_indirect_cache_file_location@@@Z
// @address 0x3c1b4 ??_7c_physical_memory_contiguous_region_listener@@6B@
// @address 0x3c230 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_physical_memory_contiguous_region_listener@@@
// @address 0x233de8 ?initialize_resize_buffer@c_cache_file_tag_resource_runtime_manager@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x1c0380 ?resize_no_fail@c_cache_file_tag_resource_runtime_manager@@UAAXV?$c_basic_buffer@X@@0@Z
// @address 0x233de8 ?dispose_resize_buffer@c_cache_file_tag_resource_runtime_manager@@UAAXV?$c_basic_buffer@X@@@Z
// @address 0x3c190 ??_7c_tag_resource_prediction_atom_generator@@6B@
// @address 0x3c23c ??_7c_cache_file_tag_resource_runtime_manager@@6Bs_cache_file_tag_resource_graph_interface@@@
// @address 0x3c1b4 ??_7c_cache_file_resource_stoler@@6B@
// @address 0x3c240 ??_7c_cache_file_tag_resource_runtime_manager@@6Bc_cache_file_tag_resource_window_allocator@@@
// @address 0x3c180 ??_7c_optional_cache_backend@@6B@


// @address 0x1b78 ??_7c_cache_file_tag_resource_datum_handler@c_cache_file_tag_resource_runtime_manager@@6B@

// @address 0x110c ??_7c_cache_file_tag_resource_location_handler@@6B@

// @address 0x3c1c0 ??_7c_cache_file_tag_resource_runtime_control_allocation@@6B@

// @address 0x3c1e0 ??_7c_cache_file_tag_resource_codec_service@@6B@

// @address 0x3c1e8 ??_7c_cache_file_resource_optional_cache_backend@@6B@

STATIC_ASSERT_ABI32(offsetof(c_tag_resource_thread_access, m_per_thread_access_cache_storage) == 0x24, runtime_thread_access_storage_offset);
STATIC_ASSERT_ABI32(offsetof(c_tag_resource_thread_access, m_per_thread_acquired_access_cache) == 0x48, runtime_thread_access_view_offset);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_thread_access) == 0x80, runtime_thread_access_storage_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_cache_stoler) + offsetof(c_tag_resource_cache_stoler, m_stolen_blocks) == 0xc,
    runtime_file_slot_array_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_cache_stoler) == 8, runtime_file_slot_timestamp_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_pending_free_users) == 0x84, runtime_file_slot_bitmap_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_optional_cache_backend, m_memory_stoler) == 0x88, runtime_file_slot_listener_offset);

static __forceinline c_shared_file_datum_index_list &cache_file_tag_resource_handles(
    c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_shared_file_datum_indices; }
static __forceinline s_data_array *&cache_file_tag_resource_definitions(c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_shared_file_handles; }
static __forceinline long &cache_file_tag_resource_active_handle(c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_active_zone_state.prefetching_shared_file_index; }
static __forceinline bool &cache_file_tag_resource_pending_map(c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_dirty_prefetch_map_state; }
static __forceinline c_tag_resource_cache_new &cache_file_tag_resource_cache(c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_threaded_tag_resource_cache; }
static __forceinline c_cache_file_resource_uber_location_table &cache_file_tag_resource_elements(
    c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_uber_location_table; }
static __forceinline c_cache_file_resource_rollover_table &cache_file_tag_resource_relocations(
    c_cache_file_tag_resource_runtime_manager *manager)
{ return manager->m_rollover_table; }
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_shared_file_datum_indices) == 0x2b0bc, runtime_handles_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_shared_file_handles) == 0x2b0d0, runtime_definitions_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_uber_location_table) == 0x2b0f4, runtime_elements_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_prefetching_state) == 0x50, runtime_slot_state_offset);

// @address 0x1c3df0 cache_file_tag_resource_runtime_manager_collect_active_resources
extern "C" void cache_file_tag_resource_runtime_manager_collect_active_resources(c_cache_file_tag_resource_runtime_manager *runtime, void *out_active_resources, void *out_active_resource_owners)
{
    c_cache_file_zone_resource_collector target;
    const s_cache_file_resource_gestalt *block =
        (const s_cache_file_resource_gestalt *)runtime->m_active_tags_header->instances[(short)runtime->m_cache_file_resource_gestalt_index].definition;
    cache_file_zone_resource_collector_initialize(&target, block->resources.count, out_active_resources,
        g_cache_file_globals.tags_header->instance_count, out_active_resource_owners, runtime->m_cache_streaming_data);
    cache_file_zone_resource_collector_add_all_zones(&target, &block->global_zone_manifests);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->default_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.active_bsp_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->static_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.active_bsp_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->dynamic_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.touched_bsp_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->designer_zone_manifests, runtime->m_active_zone_state.zone_state.active_designer_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->cinematic_zone_manifests, runtime->m_active_zone_state.zone_state.active_cinematic_zone_mask);
    if (!runtime->m_active_zone_state.zone_state.using_designer_zones) {
        cache_file_zone_resource_collector_add_all_zones(&target, &block->unattached_designer_zone_manifests);
    }
}

// @address 0x1c3ee0 cache_file_tag_resource_runtime_manager_collect_pending_resources
extern "C" void cache_file_tag_resource_runtime_manager_collect_pending_resources(c_cache_file_tag_resource_runtime_manager *runtime, void *out_pending_resources)
{
    c_cache_file_zone_resource_collector target;
    const s_cache_file_resource_gestalt *block =
        (const s_cache_file_resource_gestalt *)runtime->m_active_tags_header->instances[(short)runtime->m_cache_file_resource_gestalt_index].definition;
    cache_file_zone_resource_collector_initialize(&target, block->resources.count, out_pending_resources,
        g_cache_file_globals.tags_header->instance_count, 0, runtime->m_cache_streaming_data);
    cache_file_zone_resource_collector_add_all_zones(&target, &block->global_zone_manifests);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->default_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.pending_bsp_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->static_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.pending_bsp_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->dynamic_bsp_zone_manifests, runtime->m_active_zone_state.zone_state.pending_bsp_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->designer_zone_manifests, runtime->m_active_zone_state.zone_state.pending_designer_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->cinematic_zone_manifests, runtime->m_active_zone_state.zone_state.pending_cinematic_zone_mask);
}

static __forceinline void cache_file_tag_resource_runtime_scratch_initialize(
    c_cache_file_zone_resource_collector *scratch, long resource_count, void *resource_bits,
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

// @address 0x1c4110 cache_file_tag_resource_runtime_manager_mark_available_tags
extern "C" void cache_file_tag_resource_runtime_manager_mark_available_tags(c_cache_file_tag_resource_runtime_manager *runtime, unsigned long active_bsp_zone_mask,
    unsigned long touched_bsp_zone_mask, unsigned long active_designer_zone_mask, unsigned long active_cinematic_zone_mask, void *out_active_tags_flags)
{
    c_cache_file_zone_resource_collector target;
    const s_cache_file_resource_gestalt *block =
        (const s_cache_file_resource_gestalt *)runtime->m_active_tags_header->instances[(short)runtime->m_cache_file_resource_gestalt_index].definition;
    cache_file_tag_resource_runtime_scratch_initialize(&target, block->resources.count, 0,
        g_cache_file_globals.tags_header->instance_count, out_active_tags_flags, runtime->m_cache_streaming_data);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->default_bsp_zone_manifests, active_bsp_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->static_bsp_zone_manifests, active_bsp_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->dynamic_bsp_zone_manifests, touched_bsp_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->designer_zone_manifests, active_designer_zone_mask);
    cache_file_zone_resource_collector_add_zone_mask(&target, &block->cinematic_zone_manifests, active_cinematic_zone_mask);
    cache_file_zone_resource_collector_add_all_zones(&target, &block->global_zone_manifests);
}

// @address 0x1c13b8 ?get_restored_page_range@c_cache_file_page_restorer@@UBA?AV?$c_basic_buffer@X@@XZ
c_basic_buffer<void> c_cache_file_page_restorer::get_restored_page_range() const
{
    return m_self->m_rollover_table.m_entry_bounds;
}

STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_resources_mask) == 0x28294, runtime_required_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_pending_resources_mask) == 0x29294, runtime_active_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_active_resource_owners_mask) == 0x2a294, runtime_active_tag_flags_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_pages_for_next_map) == 0x8b61d, runtime_locked_offset);
// @address 0x1bfee8 ??0c_cache_file_tag_resource_runtime_manager@@QAA@XZ
c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_runtime_manager() :
    m_dynamic_resource_predictor(&m_cache_file_resource_allocation),
    m_desired_resource_storage_range(), m_actual_resource_storage_range(),
    m_shared_file_datum_indices(0), m_cache_pages_for_next_map(false)
{
}

void c_cache_file_tag_resource_runtime_manager::resize_no_fail(c_basic_buffer<void> old_contiguous_region, c_basic_buffer<void> new_contiguous_region)
{
    if (m_cache_pages_for_next_map)
    {
        XPhysicalProtect(new_contiguous_region.m_address, new_contiguous_region.m_size, 4);
        cache_file_resource_rollover_table_handle_resize(&cache_file_tag_resource_relocations(this),
            old_contiguous_region, new_contiguous_region);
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
extern "C" void cache_file_tag_resource_runtime_manager_initialize(c_cache_file_tag_resource_runtime_manager *storage, c_allocation_base *initialization_allocator)
{
    storage->m_cache_streaming_data = CACHE_FILES_ENABLED && !g_utility_drive_mounted;
    storage->m_last_game_mode = _game_mode_none;
    storage->m_active_game_mode = _game_mode_none;
    storage->m_cache_file_resource_gestalt_index = -1;
    thread_safeish_tag_resource_cache_initialize(&storage->m_threaded_tag_resource_cache);
    physical_memory_globals.listener = storage;
    cache_file_resource_optional_cache_backend_initialize(&storage->m_optional_cache_backend);
    g_optional_cache_globals.cache_backends[1] = &storage->m_optional_cache_backend;
    storage->m_shared_file_handles = data_new("shared file handles", 5, sizeof(s_cache_file_tag_resource_runtime_shared_file), 0, (c_allocation_base *)&g_runtime_state_allocation);
    cache_file_tag_resource_cursor_reset(&storage->m_last_game_prefetch_state);
    cache_file_tag_resource_cursor_reset(&storage->m_last_ui_prefetch_state);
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

// @address 0x1c3ce8 cache_file_tag_resource_runtime_manager_set_zone_state
extern "C" void cache_file_tag_resource_runtime_manager_set_zone_state(c_cache_file_tag_resource_runtime_manager *manager, long, long,
    // match: 0x1c3ce8: without __restrict the lbz pair of the inlined active-state byte compare swaps r8/r9
    const s_scenario_zone_state *__restrict new_zone_state)
{
    if (manager->m_cache_pages_for_next_map)
        return;
    manager->m_dirty_active_resource_mask = !manager->m_loaded_any_resources
        || cache_file_tag_resource_active_state_first_differs(&manager->m_active_zone_state.zone_state, new_zone_state);
    manager->m_dirty_pending_resource_mask = cache_file_tag_resource_active_state_second_differs(&manager->m_active_zone_state.zone_state, new_zone_state);
    manager->m_active_zone_state.zone_state = *new_zone_state;
}

// @address 0x1c6ec8 scenario_resources_unload_active_zone_set
extern "C" void scenario_resources_unload_active_zone_set(void)
{
    s_scenario_zone_state state;
    memset(&state, 0, sizeof(state));
    state.using_designer_zones = true;
    cache_file_tag_resource_runtime_manager_set_zone_state(g_resource_runtime_manager.m_live_object, -1, 0, &state);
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

// @address 0x22c818 cache_file_resource_runtime_location_table_initialize_shared_usage
extern "C" void cache_file_resource_runtime_location_table_initialize_shared_usage(s_data_array **table,
    const s_cache_file_shared_resource_usage *resource_usage, const c_typed_tag_block<s_tag_persistent_identifier> *codec_definition_block, long shared_file_identifier, long global_location_index_offset)
{
    s_data_array *pages = *table;
    pages->valid = true;
    data_delete_all(pages);
    if (!resource_usage)
        return;
    unsigned long offset = resource_usage->first_file_offset;
    s_tag_persistent_identifier key = resource_usage->codec_identifier;
    for (long page_index = 0; page_index < resource_usage->local_location_count;
        offset += ((resource_usage->local_locations[page_index].flags >> 2) + 0xfff) & ~0xfff, page_index++)
    {
        const s_cache_file_local_resource_location *page = &resource_usage->local_locations[page_index];
        long key_index = -1;
        if (page->flags & FLAG(_cache_file_local_resource_location_uses_codec_bit))
        {
            bool found = false;
            const s_tag_persistent_identifier *found_key;
            if (cache_file_tag_resource_file_key_list_find(codec_definition_block, key, &found_key))
            {
                key_index = found_key - codec_definition_block->begin();
                found = true;
            }
            if (!found)
                continue;
        }
        {
            long datum_index = datum_new_at_absolute_index(*table, page_index);
            s_cache_file_resource_file_location *datum = datum_get<s_cache_file_resource_file_location>(*table, datum_index);
            cache_file_tag_resource_flags_set(&datum->flags, FLAG(_cache_file_location_full_checksum_valid_only_bit));
            cache_file_tag_resource_flags_set(&datum->flags, FLAG(_cache_file_location_shared_required_bit));
            if (page->flags & FLAG(_cache_file_local_resource_location_dvd_only_bit))
                cache_file_tag_resource_flags_set(&datum->flags, FLAG(_cache_file_location_shared_required_dvd_only_bit));
            datum->codec_index = (unsigned char)key_index;
            datum->shared_file_index = shared_file_identifier;
            datum->shared_file_global_location_index = global_location_index_offset != -1 ? page_index + global_location_index_offset : -1;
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
    // match: 0x22cb20: without it an index == -1 early-out (li r3,-1) appears and the array->m_file_locations.begin() subtraction drops
    __assume(index >= 0 && index < array->m_file_locations.count());
    if (index == -1)
        return -1;
    const c_cache_file_resource_file_location_table *current = set->m_file_location_table;
    const char *element = reinterpret_cast<const char *>(current->m_file_locations.begin()) + (current->m_file_locations.count() - index) * long(sizeof(s_cache_file_resource_file_location));
    return (((element - reinterpret_cast<const char *>(array->m_file_locations.begin())) / long(sizeof(s_cache_file_resource_file_location))) << 16) | index;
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
extern "C" long cache_file_resource_uber_location_table_get_location_handle(const c_cache_file_resource_uber_location_table *set, long location_index)
{
    long result = -1;
    if (cache_file_resource_index_in_range(location_index, 0, set->m_file_location_table->m_file_locations.count()))
    {
        result = cache_file_resource_fixed_array_datum_index(set, location_index);
    }
    else
    {
        long first_count = set->m_file_location_table->m_file_locations.count();
        if (cache_file_resource_index_in_range(location_index, set->m_file_location_table->m_file_locations.count(), set->m_shared_location_table->m_header_file_locations->actual_count))
        {
            long datum_index = cache_file_resource_data_array_datum_index(set->m_shared_location_table->m_header_file_locations, location_index - first_count);
            result = (DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) + first_count) | (datum_index & 0xffff0000);
        }
        else
        {
            long second_count = set->m_shared_location_table->m_header_file_locations->maximum_count;
            long third_base = second_count + first_count;
            if (cache_file_resource_index_in_range(location_index, third_base, set->m_prefetch_location_table->m_header_file_locations->actual_count))
            {
                long datum_index = cache_file_resource_data_array_datum_index(set->m_prefetch_location_table->m_header_file_locations, location_index - second_count - first_count);
                result = (DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) + third_base) | (datum_index & 0xffff0000);
            }
        }
    }
    return result;
}
// <<< 0x21bfd8

// 0x21c388: the element of a datum index
// >>> 0x21c388
extern "C" s_cache_file_resource_file_location *cache_file_resource_uber_location_table_get_location_from_handle(
    const c_cache_file_resource_uber_location_table *set, long datum_index)
{
    char *result = NULL;
    char *data;
    long offset;
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
    if (cache_file_resource_index_in_range(index, 0, set->m_file_location_table->m_file_locations.count()))
    {
        data = (char *)set->m_file_location_table->m_file_locations.begin();
        offset = index * 88;
    }
    else
    {
        const long &first_count = set->m_file_location_table->m_file_locations.count();
        if (cache_file_resource_index_in_range(index, first_count, set->m_shared_location_table->m_header_file_locations->actual_count))
        {
            data = set->m_shared_location_table->m_header_file_locations->data;
            offset = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index - first_count) * 88;
        }
        else
        {
            if (cache_file_resource_index_in_range(index, set->m_shared_location_table->m_header_file_locations->maximum_count + first_count, set->m_prefetch_location_table->m_header_file_locations->actual_count))
                result = cache_file_resource_data_array_get(set->m_prefetch_location_table->m_header_file_locations, datum_index - set->m_shared_location_table->m_header_file_locations->maximum_count - first_count);
            return (s_cache_file_resource_file_location *)result;
        }
    }
    result = data + offset;
    return (s_cache_file_resource_file_location *)result;
}
// <<< 0x21c388

// >>> 0x21c168
// 0x21c168: the page and offset of a datum index's element
extern "C" unsigned long cache_file_resource_uber_location_table_get_location_sort_key(const c_cache_file_resource_uber_location_table *set, long datum_index)
{
    unsigned long result = 0;
    char *data;
    long offset;
    const s_cache_file_resource_file_location *element;
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
    if (cache_file_resource_index_in_range(index, 0, set->m_file_location_table->m_file_locations.count()))
    {
        data = (char *)set->m_file_location_table->m_file_locations.begin();
        offset = index * 88;
    }
    else
    {
        const long &first_count = set->m_file_location_table->m_file_locations.count();
        if (cache_file_resource_index_in_range(index, first_count, set->m_shared_location_table->m_header_file_locations->actual_count))
        {
            data = set->m_shared_location_table->m_header_file_locations->data;
            offset = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index - first_count) * 88;
        }
        else
        {
            if (cache_file_resource_index_in_range(index, set->m_shared_location_table->m_header_file_locations->maximum_count + first_count, set->m_prefetch_location_table->m_header_file_locations->actual_count))
            {
                element = (const s_cache_file_resource_file_location *)cache_file_resource_data_array_get(
                    set->m_prefetch_location_table->m_header_file_locations, datum_index - set->m_shared_location_table->m_header_file_locations->maximum_count - first_count);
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
extern "C" s_cache_file_resource_file_location *cache_file_resource_uber_location_table_get_location(
    const c_cache_file_resource_uber_location_table *set, long location_index)
{
    char *result = NULL;
    if (cache_file_resource_index_in_range(location_index, 0, set->m_file_location_table->m_file_locations.count()))
    {
        result = (char *)set->get_first_element(location_index);
    }
    else
    {
        long first_count = set->m_file_location_table->m_file_locations.count();
        if (cache_file_resource_index_in_range(location_index, set->m_file_location_table->m_file_locations.count(), set->m_shared_location_table->m_header_file_locations->actual_count))
        {
            result = cache_file_resource_data_array_get(set->m_shared_location_table->m_header_file_locations, cache_file_resource_data_array_datum_index(set->m_shared_location_table->m_header_file_locations, location_index - first_count));
        }
        else
        {
            long second_count = set->m_shared_location_table->m_header_file_locations->maximum_count;
            if (cache_file_resource_index_in_range(location_index, second_count + first_count, set->m_prefetch_location_table->m_header_file_locations->actual_count))
                result = cache_file_resource_data_array_get(
                    set->m_prefetch_location_table->m_header_file_locations, cache_file_resource_data_array_datum_index(set->m_prefetch_location_table->m_header_file_locations, location_index - second_count - first_count));
        }
    }
    return (s_cache_file_resource_file_location *)result;
}
// <<< 0x21c278

extern "C" long cache_file_resource_uber_location_table_get_pageable_location_handle(const c_cache_file_resource_uber_location_table *set, long resource_sections_index)
{
    c_cache_file_resource_file_location_table *array = set->m_file_location_table;
    long first = array->m_resource_sections[resource_sections_index].pageable_file_location_index;
    if (first == -1)
        return -1;
    c_cache_file_resource_file_location_table *current = set->m_file_location_table;
    const char *element = reinterpret_cast<const char *>(current->m_file_locations.begin()) + (current->m_file_locations.count() - first) * long(sizeof(s_cache_file_resource_file_location));
    return (((element - reinterpret_cast<const char *>(array->m_file_locations.begin())) / long(sizeof(s_cache_file_resource_file_location))) << 16) | first;
}

// @address 0x22d230 thread_safeish_tag_resource_cache_initialize
void thread_safeish_tag_resource_cache_initialize(c_thread_safeish_tag_resource_cache *storage)
{
    c_tag_resource_cache_new *cache = storage;
    long &runtime_count=cache->m_do_not_allocate_beyond_size; runtime_count=0;
    cache->m_can_eat_up_memory = 1;
    cache->m_cache_controller.m_optional_caching_enabled = 1;
    cache->m_cache_controller.m_throttle_demand_to_io = 0;
    c_tag_resource_cache_thread_lock_lock_freeish *thread_lock = &cache->m_access_cache_thread_lock;
    thread_lock->m_blocking_update = false;
    thread_lock->m_access_cache_lock.setup(k_crit_section_simple_resource_cache_access_rw_lock, k_semaphore_simple_resource_cache_publish_rw_lock);
    thread_lock->m_available_cache_list.initialize(3);
    thread_lock->m_released_cache_list.initialize(3);
    c_tag_resource_thread_access *access = storage;
    cache->m_enable_optional_resources = true;
    cache->m_enable_incremental_publish = 1;
    cache->m_publish_every_frame = false;
    cache->m_use_fast_prediction = 1;
    cache->m_validate_all_pages = false;
    cache->m_idle_signal_flags = 0;
    access->m_resource_access_state_read_write_lock.setup(k_crit_section_resource_threading_access_rw_lock, k_semaphore_resource_threading_access_rw_lock);
    access->m_per_thread_acquired_access_cache.set_elements(
        access->m_per_thread_acquired_access_cache_storage, NUMBEROF(access->m_per_thread_acquired_access_cache_storage));
    access->m_per_thread_access_cache.set_elements(
        access->m_per_thread_access_cache_storage, NUMBEROF(access->m_per_thread_access_cache_storage));
    for (long *slot = access->m_per_thread_acquired_access_cache.begin(), *end = access->m_per_thread_acquired_access_cache.end(); slot != end; slot++)
        *slot = 0;
    for (c_tag_resource_cache_file_access_cache **slot = access->m_per_thread_access_cache.begin(), **end = access->m_per_thread_access_cache.end();
        slot != end; slot++)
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
    c_cache_file_tag_resource_runtime_manager *storage = g_resource_runtime_manager.m_live_object;
    bool busy = false;
    if (storage->m_cache_file_resource_gestalt_index != -1) {
        busy = storage->m_threaded_tag_resource_cache.m_per_thread_acquired_access_cache[get_current_thread_index()] != 0;
    }
    if (!busy) {
        if (storage->m_cache_file_resource_gestalt_index != -1) {
            c_tag_resource_thread_access *sub = &storage->m_threaded_tag_resource_cache;
            sub->m_resource_access_state_read_write_lock.read_lock();
            c_tag_resource_cache_file_access_cache **values = sub->m_per_thread_access_cache.begin();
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
    internal_critical_section_enter(k_crit_section_resource_cache_publish);
    c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache *cache = lock->m_active_access_cache;
    __lwsync();
    if (cache) {
        _InterlockedIncrement(&cache->m_reference_count);
        result = (c_tag_resource_cache_file_access_cache *)cache;
    }
    internal_critical_section_leave(k_crit_section_resource_cache_publish);
    return result;
}

// @address 0x98d50 ?tag_resources_unlock_game@@YAXAAJ@Z
void tag_resources_unlock_game(long & _sym_p0)
{
    if (*((int *)&_sym_p0) == 1) {
        tag_resource_shortcuts_handle_unlock();
        c_cache_file_tag_resource_runtime_manager *storage = g_resource_runtime_manager.m_live_object;
        if (storage->m_cache_file_resource_gestalt_index != -1) {
            c_tag_resource_thread_access *sub = &storage->m_threaded_tag_resource_cache;
            s_resource_access_cookie *cookie = sub->unlock_access_for_current_thread_internal(false);
            sub->m_resource_thread_access_lock->release_access_cache((c_tag_resource_cache_file_access_cache *)cookie);
        }
        *((int *)&_sym_p0) = 0;
    }
}

// @address 0x111820 ?get_location_indirect_identifier@c_cache_file_tag_resource_location_handler@@UAA_JJ@Z
__int64 c_cache_file_tag_resource_location_handler::get_location_indirect_identifier(long handle)
{
    return handle;
}

static __forceinline void cache_file_tag_resource_bit_vector_or(long count, unsigned long *dst, const unsigned long *src)
{
    for (long i = 0; i < (count + 31) >> 5; i++)
        dst[i] |= src[i];
}

// @address 0x230bd0 cache_file_zone_resource_collector_add_single_zone
extern "C" void cache_file_zone_resource_collector_add_single_zone(c_cache_file_zone_resource_collector *target, const s_cache_file_zone_manifest *zone_manifest)
{
    if (target->active_resources)
    {
        cache_file_tag_resource_bit_vector_or(target->actual_resource_count, target->active_resources, (const unsigned long *)zone_manifest->required_resources_bitvector.address);
        if (target->cache_streaming_data)
            cache_file_tag_resource_bit_vector_or(target->actual_resource_count, target->active_resources, (const unsigned long *)zone_manifest->streamed_resources_bitvector.address);
    }
    if (target->active_resource_owners)
        cache_file_tag_resource_bit_vector_or(target->actual_resource_owner_count, target->active_resource_owners, (const unsigned long *)zone_manifest->active_resource_owners.address);
}

// @address 0x230aa0 cache_file_zone_resource_collector_initialize
extern "C" c_cache_file_zone_resource_collector *cache_file_zone_resource_collector_initialize(
    c_cache_file_zone_resource_collector *scratch, long resource_count, void *resource_bits,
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

// @address 0x230b10 cache_file_zone_resource_collector_add_zone_mask
extern "C" void cache_file_zone_resource_collector_add_zone_mask(c_cache_file_zone_resource_collector *target, const s_tag_block *zone_block, unsigned long zone_mask)
{
    for (long i = 0; i < zone_block->count; i++) {
        if ((1 << i) & zone_mask)
            cache_file_zone_resource_collector_add_single_zone(target, TAG_BLOCK_GET_ELEMENT(zone_block, i, s_cache_file_zone_manifest));
    }
}

// @address 0x230b70 cache_file_zone_resource_collector_add_all_zones
extern "C" void cache_file_zone_resource_collector_add_all_zones(c_cache_file_zone_resource_collector *target, const s_tag_block *zone_block)
{
    for (long i = 0; i < zone_block->count; i++) {
        const s_cache_file_zone_manifest *source = TAG_BLOCK_GET_ELEMENT(zone_block, i, s_cache_file_zone_manifest);
        cache_file_zone_resource_collector_add_single_zone(target, source);
    }
}

// @address 0x230cb0 ?get_permanent_resource_root_address@c_tag_resource_cache_file_datum_handler@@UAAPAXJ_N@Z
void *c_tag_resource_cache_file_datum_handler::get_permanent_resource_root_address(long resource_handle, bool is_optional)
{
    c_tag_resource_fixup root_address_fixup = get_root_address_fixup(resource_handle);
    c_basic_buffer<void> control_data = get_control_data(resource_handle, is_optional);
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

// @address 0x35f40 k_runtime_decompressor_table
#if !defined(_XBOX) || defined(__clang__)
// The two packing methods the game itself knows: xor and deflate.
static const s_tag_persistent_identifier k_xor_cache_file_codec_identifier = { { 0x047adbec, 0x4bca4ea4, 0x9fc876f4, 0x520c8518 } };
static const s_tag_persistent_identifier k_eslib_cache_file_codec_identifier = { { 0x7eda2ab4, 0x80cf4905, 0x9343a8bd, 0xa0c7b36c } };
const s_cache_file_runtime_decompressor_table_entry k_runtime_decompressor_table[2] = {
    { &k_xor_cache_file_codec_identifier, get_xor_cache_file_runtime_decompressor_service },
    { &k_eslib_cache_file_codec_identifier, get_eslib_cache_file_runtime_decompressor_service }
};
#endif

// @address 0x230d60 ?find_decompressor_service@c_cache_file_runtime_decompressor_registry@@UAAPAVc_cache_file_decompressor_service@@PBUs_tag_persistent_identifier@@@Z
c_cache_file_decompressor_service *c_cache_file_runtime_decompressor_registry::find_decompressor_service(
    const s_tag_persistent_identifier *decompressor_identifier)
{
    c_cache_file_decompressor_service *decompressor_service = NULL;
    for (unsigned long index = 0; index < 2; index++)
    {
        if (std::equal(decompressor_identifier->data, decompressor_identifier->data + 4, k_runtime_decompressor_table[index].identifier->data))
            decompressor_service = k_runtime_decompressor_table[index].get_decompressor_service_proc();
    }
    return decompressor_service;
}

extern "C" long cache_file_resource_uber_location_table_get_optional_location_handle(const c_cache_file_resource_uber_location_table *set, long resource_sections_index)
{
    c_cache_file_resource_file_location_table *array = set->m_file_location_table;
    long second = array->m_resource_sections[resource_sections_index].optional_file_location_index;
    if (second == -1)
        return -1;
    c_cache_file_resource_file_location_table *current = set->m_file_location_table;
    const char *element = reinterpret_cast<const char *>(current->m_file_locations.begin()) + (current->m_file_locations.count() - second) * long(sizeof(s_cache_file_resource_file_location));
    return (((element - reinterpret_cast<const char *>(array->m_file_locations.begin())) / long(sizeof(s_cache_file_resource_file_location))) << 16) | second;
}

long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_pageable_location_handle(long resource_handle)
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)m_tags_header->instances[(short)m_cache_file_resource_gestalt_index].definition;
    const s_cache_file_tag_resource_data *entry =
        &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[DATUM_INDEX_TO_ABSOLUTE_INDEX(resource_handle)];
    return cache_file_resource_uber_location_table_get_pageable_location_handle(m_file_location_table, entry->location_index);
}

// looks up the entry of a resource and hands its fixup index to the fixed array
long c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::get_optional_location_handle(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    return cache_file_resource_uber_location_table_get_optional_location_handle(m_file_location_table, entry->location_index);
}

// >>> 0x866c8
// 0x866c8: the entry's first fixup is in the fixed array
bool c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::any_pageable_data(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    bool result = (entry->flags & FLAG(_cache_file_resource_has_pageable_data_bit)) != 0;
    if (result && cache_file_resource_uber_location_table_get_pageable_location_handle(m_file_location_table, entry->location_index) == -1)
        result = false;
    return result;
}
// <<< 0x866c8

// >>> 0x86918
// 0x86918: the entry's second fixup is in the fixed array
bool c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler::any_optional_data(long resource_handle)
{
    const s_cache_file_tag_resource_data *entry = get_entry(resource_handle);
    bool result = ((entry->flags >> _cache_file_resource_has_optional_data_bit) & 1) != 0;
    if (result && cache_file_resource_uber_location_table_get_optional_location_handle(m_file_location_table, entry->location_index) == -1)
        result = false;
    return result;
}
// <<< 0x86918
// 0x1b3508: a page's request priority is its element's page offset
// @address 0x1c34e8 ?get_location_file_sort_key@c_cache_file_tag_resource_location_handler@@UAAKJ@Z
unsigned long c_cache_file_tag_resource_location_handler::get_location_file_sort_key(long handle)
{
    return cache_file_resource_uber_location_table_get_location_sort_key(m_file_location_table, handle);
}

// 0x1b3498: copy the element's 64-byte hash pair when its tag is unclaimed and it is marked present
// @address 0x1c3478 ?try_to_get_location_checksum@c_cache_file_tag_resource_location_handler@@UAA_NJPAUs_cache_file_resource_checksum@@@Z
bool c_cache_file_tag_resource_location_handler::try_to_get_location_checksum(long handle, s_cache_file_resource_checksum *hash)
{
    bool result = false;
    const s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location_from_handle(m_file_location_table, handle);
    if ((unsigned short)element->streaming_sublocation_table_index == 0xffff && (element->flags & FLAG(_cache_file_location_all_checksums_valid_bit)))
    {
        memcpy(hash, element->checksum, sizeof(element->checksum));
        result = true;
    }
    return result;
}

// 0x1b3a50: remove the third resource range and reset the active resource set.
static __forceinline long cache_file_resource_uber_location_table_get_first_shared_location_index(
    const c_cache_file_resource_uber_location_table *const &elements)
{
    return elements->m_file_location_table->m_file_locations.count();
}
static __forceinline long cache_file_resource_uber_location_table_get_one_past_last_shared_location_index(
    const c_cache_file_resource_uber_location_table *const &elements)
{
    return elements->m_shared_location_table->m_header_file_locations->actual_count
        + cache_file_resource_uber_location_table_get_first_shared_location_index(elements);
}
static __forceinline long cache_file_resource_uber_location_table_get_first_prefetch_location_index(
    const c_cache_file_resource_uber_location_table *const &elements)
{
    return elements->m_shared_location_table->m_header_file_locations->maximum_count + elements->m_file_location_table->m_file_locations.count();
}
static __forceinline long cache_file_resource_uber_location_table_get_one_past_last_prefetch_location_index(
    const c_cache_file_resource_uber_location_table *const &elements)
{
    return elements->m_prefetch_location_table->m_header_file_locations->actual_count
        + cache_file_resource_uber_location_table_get_first_prefetch_location_index(elements);
}
// @address 0x1c3a30 cache_file_tag_resource_runtime_manager_release_prefetch_shared_file
extern "C" void cache_file_tag_resource_runtime_manager_release_prefetch_shared_file(c_cache_file_tag_resource_runtime_manager *manager)
{
    const c_cache_file_resource_uber_location_table *set;
    long index;
    c_tag_resource_cache_new *cache;
    c_tag_resource_page_table *table;
    long handle;
    s_data_array **definitions;
    if (manager->m_active_zone_state.prefetching_shared_file_index == -1)
        return;
    set = &manager->m_uber_location_table;
    const c_cache_file_resource_uber_location_table *elements = set;
    index = cache_file_resource_uber_location_table_get_first_prefetch_location_index(elements);
    long limit = cache_file_resource_uber_location_table_get_one_past_last_prefetch_location_index(elements);
    if (index != limit)
    {
        cache = &manager->m_threaded_tag_resource_cache;
        table = &cache->m_cache_page_table;
        do
        {
            handle = cache_file_resource_uber_location_table_get_location_handle(set, index);
            tag_resource_page_table_flush_page_data_no_notification(table, handle);
            ::datum_delete(table->m_resource_page_data, handle);
            ::datum_delete(cache->m_cache_inverse_page_table.page_resource_references, handle);
            index = index + 1;
        } while (index != limit);
    }
    definitions = &manager->m_prefetch_location_table.m_header_file_locations;
    data_delete_all(*definitions);
    (*definitions)->valid = 0;
    manager->m_active_zone_state.prefetching_shared_file_index = -1;
    manager->m_dirty_prefetch_map_state = 1;
}

extern "C" void cache_file_tag_resource_runtime_manager_release_header_shared_file(c_cache_file_tag_resource_runtime_manager *manager)
{
    long paged_entry_index = cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index(manager);
    if (paged_entry_index == -1)
        return;
    long zone_handle = cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(manager, paged_entry_index);
    if (zone_handle == -1)
        return;
    const c_cache_file_resource_uber_location_table *set = &manager->m_uber_location_table;
    // match: 0x1c3bf8: reading the range start through manager (not set) keeps the second load of set->first for the range end
    long index = manager->m_uber_location_table.m_file_location_table->m_file_locations.count();
    long limit = set->m_shared_location_table->m_header_file_locations->actual_count + set->m_file_location_table->m_file_locations.count();
    if (index != limit)
    {
        c_tag_resource_cache_new *cache = &manager->m_threaded_tag_resource_cache;
        c_tag_resource_page_table *table = &cache->m_cache_page_table;
        do
        {
            long handle = cache_file_resource_uber_location_table_get_location_handle(set, index);
            tag_resource_page_table_flush_page_data_no_notification(table, handle);
            ::datum_delete(table->m_resource_page_data, handle);
            ::datum_delete(cache->m_cache_inverse_page_table.page_resource_references, handle);
            index = index + 1;
        } while (index != limit);
    }
    s_data_array **definitions = &manager->m_shared_location_table.m_header_file_locations;
    data_delete_all(*definitions);
    (*definitions)->valid = 0;
}


// 0x21fe50: true when the tag's group is at least as deep under the model ancestors as under proj
// @address 0x230998 predicted_resources_can_predict_through_tag
extern "C" unsigned char predicted_resources_can_predict_through_tag(long tag_index)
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
// @address 0x1bfe28 ?next_tracked_page_handle@c_cache_file_resource_location_setup_iterator@@UAA_NPAJ0@Z
bool c_cache_file_resource_location_setup_iterator::next_tracked_page_handle(long *out_resource_handle, long *out_resource_reference_count)
{
    bool found = false;
    do
    {
        if (m_next_index >= m_resource_location_table->m_file_location_table->m_file_locations.count() + m_resource_location_table->m_shared_location_table->m_header_file_locations->maximum_count + m_resource_location_table->m_prefetch_location_table->m_header_file_locations->actual_count)
            return found;
        if (cache_file_resource_uber_location_table_usable_location(m_resource_location_table, m_next_index) != 0)
        {
            const s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location(m_resource_location_table, m_next_index);
            if ((unsigned long)element->memory_size > 0)
            {
                *out_resource_handle = cache_file_resource_uber_location_table_get_location_handle(m_resource_location_table, m_next_index);
                if (out_resource_reference_count != 0)
                    *out_resource_reference_count = element->resource_reference_count;
                found = true;
            }
        }
        m_next_index = m_next_index + 1;
    } while (!found);
    return found;
}
// @address 0x1c1aa8 ?persist_page@c_cache_file_page_persister@@UAAXJV?$c_basic_buffer@X@@@Z
void c_cache_file_page_persister::persist_page(long datum_index, c_basic_buffer<void> buffer)
{
    const s_cache_file_resource_file_location *element =
        cache_file_resource_uber_location_table_get_location_from_handle(&cache_file_tag_resource_elements(m_self), datum_index);
    short slot = element->shared_file_index;
    long handle = cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(m_self, slot);
    if (handle != -1)
    {
        s_cache_file_tag_resource_runtime_shared_file *definition = cache_file_tag_resource_runtime_manager_get_shared_cache_file(m_self, slot);
        cache_file_resource_rollover_table_try_to_add_entry(&cache_file_tag_resource_relocations(m_self), definition, element, buffer);
    }
}

// 0x1b3b40: when the given path has a new index, bind its page table and mark its element range
// @address 0x1c3b20 cache_file_tag_resource_runtime_manager_acquire_prefetch_shared_file
extern "C" void cache_file_tag_resource_runtime_manager_acquire_prefetch_shared_file(c_cache_file_tag_resource_runtime_manager *manager, long shared_file_index, const char *map_name)
{
    if (shared_file_index != -1)
    {
        cache_file_tag_resource_active_handle(manager) = shared_file_index;
        char *header = cache_file_try_to_get_shared_resource_usage(map_name);
        const c_typed_tag_block<s_tag_persistent_identifier> *keys = cache_file_tag_resource_runtime_manager_get_codec_definition_block(manager);
        cache_file_resource_runtime_location_table_initialize_shared_usage(&manager->m_prefetch_location_table.m_header_file_locations,
            (const s_cache_file_shared_resource_usage *)header, keys, -2, 0);
        const c_cache_file_resource_uber_location_table *elements = &cache_file_tag_resource_elements(manager);
        long datum = cache_file_resource_uber_location_table_get_first_prefetch_location_index(elements);
        long limit = cache_file_resource_uber_location_table_get_one_past_last_prefetch_location_index(elements);
        if (datum != limit)
        {
            do
            {
                long datum_index = cache_file_resource_uber_location_table_get_location_handle(elements, datum);
                cache_file_tag_resource_cache(manager).begin_tracking_page(datum_index, 0);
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
extern "C" void cache_file_tag_resource_runtime_manager_process_prefetching_requests(c_cache_file_tag_resource_runtime_manager *manager)
{
    if (!manager->m_prefetching_state.requested_prefetch.map_name.is_empty())
    {
        if (strncmp(manager->m_prefetching_state.active_prefetch.map_name.get_string(),
            manager->m_prefetching_state.requested_prefetch.map_name.get_string(), manager->m_prefetching_state.requested_prefetch.map_name.max_length()) != 0)
        {
            manager->m_threaded_tag_resource_cache.m_cache_page_table.m_prefetching_can_run = false;
            if (tag_resource_page_table_prefetching_is_idle(&manager->m_threaded_tag_resource_cache.m_cache_page_table))
                cache_file_tag_resource_runtime_manager_release_prefetch_shared_file(manager);
            if (cache_file_tag_resource_active_handle(manager) != -1 || cache_file_tag_resource_pending_map(manager))
                return;
            long handle = manager->m_prefetching_state.prefetching_shared_file_index;
            if (handle != -1)
            {
                if (datum_get<s_cache_file_tag_resource_runtime_shared_file>(cache_file_tag_resource_definitions(manager),
                    handle)->flags & FLAG(_cache_file_tag_resource_runtime_shared_file_locked_bit))
                    cache_file_table_of_contents.locked_map_file_index = -1;
                datum_delete((s_data_array *)cache_file_tag_resource_definitions(manager), handle);
                manager->m_prefetching_state.prefetching_shared_file_index = -1;
                manager->m_prefetching_state.active_prefetch.map_name.clear();
            }
            if (manager->m_prefetching_state.prefetching_shared_file_index != -1
                || !cache_file_is_ready(manager->m_prefetching_state.requested_prefetch.map_name.get_string()))
                return;
            long index = cache_file_tag_resource_runtime_manager_find_existing_shared_file_datum_index(manager, manager->m_prefetching_state.requested_prefetch.map_name.get_string());
            if (index == -1)
            {
                long new_index = -1;
                if (cache_file_tag_resource_map_file_valid(manager->m_prefetching_state.requested_prefetch.map_name.get_string()))
                {
                    new_index = datum_new_at_absolute_index((s_data_array *)cache_file_tag_resource_definitions(manager), 4);
                    cache_file_tag_resource_runtime_manager_open_cache_file((s_cache_file_runtime_handle_set *)manager, new_index,
                        manager->m_prefetching_state.requested_prefetch.map_name.get_string(), NULL, true);
                }
                index = new_index;
                if (new_index != -1)
                    manager->m_prefetching_state.prefetching_shared_file_index = new_index;
            }
            cache_file_tag_resource_runtime_manager_acquire_prefetch_shared_file(manager, index,
                manager->m_prefetching_state.requested_prefetch.map_name.get_string());
            manager->m_prefetching_state.active_prefetch = manager->m_prefetching_state.requested_prefetch;
            manager->m_prefetching_state.requested_prefetch.map_name.clear();
        }
        else if (manager->m_prefetching_state.active_prefetch.insertion_point_index != manager->m_prefetching_state.requested_prefetch.insertion_point_index)
        {
            manager->m_threaded_tag_resource_cache.m_cache_page_table.m_prefetching_can_run = false;
            if (tag_resource_page_table_prefetching_is_idle(&manager->m_threaded_tag_resource_cache.m_cache_page_table))
            {
                manager->m_prefetching_state.active_prefetch = manager->m_prefetching_state.requested_prefetch;
                manager->m_prefetching_state.requested_prefetch.map_name.clear();
                cache_file_tag_resource_pending_map(manager) = true;
            }
        }
    }
}

static __forceinline s_cache_file_tag_resource_runtime_shared_file *cache_file_tag_resource_slot_definition(
    c_cache_file_tag_resource_runtime_manager *manager, short slot)
{
    int handle = cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(manager, slot);
    return datum_get<s_cache_file_tag_resource_runtime_shared_file>(cache_file_tag_resource_definitions(manager), handle);
}

bool c_cache_file_tag_resource_runtime_manager::get_location(unsigned __int64 location_identifier, s_indirect_cache_file_location *out_location)
{
    const s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location_from_handle(
        m_resource_location_handler.m_file_location_table, (long)location_identifier);
    out_location->file_index = cache_file_tag_resource_slot_definition(this, element->shared_file_index)->indirect_file_handle;
    out_location->offset = cache_file_tag_resource_slot_definition(this, element->shared_file_index)->io_offset + element->file_offset;
    out_location->valid_size = element->file_size;
    return true;
}

bool c_cache_file_tag_resource_runtime_manager::should_prefetch_location(long resource_index)
{
    bool result = false;
    if (m_active_zone_state.prefetching_shared_file_index != -1) {
        s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location_from_handle(
            &m_uber_location_table, resource_index);
        if (element->shared_file_index != -1 && (element->flags & FLAG(_cache_file_location_shared_required_bit))) {
            if (!(element->flags & FLAG(_cache_file_location_shared_required_dvd_only_bit)) || m_cache_streaming_data) {
                s_cache_file_shared_resource_usage *file
                    = (s_cache_file_shared_resource_usage *)cache_file_try_to_get_shared_resource_usage(
                    m_prefetching_state.active_prefetch.map_name.get_string());
                bool available = false;
                if (file) {
                    long zone_index = m_prefetching_state.active_prefetch.insertion_point_index;
                    if (zone_index == -1) zone_index = 0;
                    if (zone_index >= 0 && zone_index < file->insertion_point_usage_count) {
                        const s_cache_file_insertion_point_resource_usage *usage = &file->insertion_point_usages[zone_index];
                        const c_typed_tag_block<s_cache_file_resource_shared_file> *play_list = cache_file_tag_resource_runtime_manager_get_shared_file_block(
                            this);
                        if ((unsigned long)element->shared_file_index < (unsigned long)play_list->count() &&
                            (element->shared_file_global_location_index != -1 && element->shared_file_global_location_index >= 0 && element->shared_file_global_location_index < file->shared_location_count &&
                                bit_vector_test(usage->shared_required_locations, element->shared_file_global_location_index)))
                            available = true;
                        else if (element->shared_file_index == -2 &&
                            (element->shared_file_global_location_index != -1 && element->shared_file_global_location_index >= 0 && element->shared_file_global_location_index < file->local_location_count &&
                                bit_vector_test(usage->local_required_locations, element->shared_file_global_location_index)))
                            available = true;
                    }
                } else {
                    if (cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(this, element->shared_file_index)
                        == m_active_zone_state.prefetching_shared_file_index)
                        available = true;
                }
                if (available)
                    result = (!(element->flags & FLAG(_cache_file_location_shared_required_dvd_only_bit)) &&
                        !(element->flags & FLAG(_cache_file_location_required_dvd_only_bit))) || m_cache_streaming_data;
            }
        }
    }
    return result;
}

// 0x1b13f8: advance to the next element whose page location still matches its owning file
// @address 0x1c13d8 ?next_page@c_cache_file_page_restorer@@UAA_NPAJPAV?$c_basic_buffer@X@@PA_N@Z
bool c_cache_file_page_restorer::next_page(
    long *out_handle, c_basic_buffer<void> *buffer, bool *out_pending)
{
    bool found = false;
    do
    {
        c_cache_file_tag_resource_runtime_manager *manager = m_self;
        const c_cache_file_resource_uber_location_table *elements = &cache_file_tag_resource_elements(manager);
        if (m_next_file_location_index >= elements->m_file_location_table->m_file_locations.count() + elements->m_shared_location_table->m_header_file_locations->maximum_count + elements->m_prefetch_location_table->m_header_file_locations->actual_count)
            break;
        if (cache_file_resource_uber_location_table_usable_location(elements, m_next_file_location_index))
        {
            const s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location(elements, m_next_file_location_index);
            if (cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(manager, element->shared_file_index) != -1)
            {
                s_cache_file_tag_resource_runtime_shared_file *definition = cache_file_tag_resource_slot_definition(manager, element->shared_file_index);
                if (cache_file_resource_rollover_table_find_matching_entry(&cache_file_tag_resource_relocations(manager),
                        definition, element, buffer))
                {
                    long handle = cache_file_resource_uber_location_table_get_location_handle(
                        &cache_file_tag_resource_elements(m_self), m_next_file_location_index);
                    const s_cache_file_shared_resource_usage *header = definition->shared_resource_usage;
                    bool valid = true;
                    if (header)
                    {
                        const c_typed_tag_block<s_cache_file_resource_shared_file> *names =
                            cache_file_tag_resource_runtime_manager_get_shared_file_block(m_self);
                        long base;
                        if ((unsigned long)element->shared_file_index < (unsigned long)names->count())
                            base = -(*names)[element->shared_file_index].global_location_index_offset;
                        else
                            base = 0;
                        long page_index = element->shared_file_global_location_index + base;
                        if (page_index == -1 || page_index < 0 || page_index >= header->local_location_count ||
                            memcmp(&element->hash, &header->local_locations[page_index].entire_checksum, sizeof(element->hash)) != 0)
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
        m_next_file_location_index++;
    } while (!found);
    if (found)
        *out_pending = false;
    return found;
}

// @address 0x1c1c60 cache_file_tag_resource_runtime_manager_try_to_open_shared_file
extern "C" bool cache_file_tag_resource_runtime_manager_try_to_open_shared_file(c_cache_file_tag_resource_runtime_manager *manager, long shared_file_block_index)
{
    bool result = false;
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_runtime_manager_get_shared_file_block(manager);
    const s_cache_file_resource_shared_file *entry = &(*block)[shared_file_block_index];
    if (cache_file_tag_resource_map_file_valid(entry->file_name))
    {
        unsigned char has_pages = (entry->flags >> _cache_file_resource_shared_file_use_header_locations_bit) & 1;
        if (has_pages)
        {
            char *header = cache_file_try_to_get_shared_resource_usage(entry->file_name);
            const c_typed_tag_block<s_tag_persistent_identifier> *keys = cache_file_tag_resource_runtime_manager_get_codec_definition_block(manager);
            cache_file_resource_runtime_location_table_initialize_shared_usage(&manager->m_shared_location_table.m_header_file_locations,
                (const s_cache_file_shared_resource_usage *)header, keys, shared_file_block_index, entry->global_location_index_offset);
            long datum = cache_file_resource_uber_location_table_get_first_shared_location_index(&cache_file_tag_resource_elements(manager));
            long limit = cache_file_resource_uber_location_table_get_one_past_last_shared_location_index(&cache_file_tag_resource_elements(manager));
            if (datum != limit)
            {
                do
                {
                    long datum_index = cache_file_resource_uber_location_table_get_location_handle(&cache_file_tag_resource_elements(manager), datum);
                    cache_file_tag_resource_cache(manager).begin_tracking_page(datum_index, 0);
                    datum = datum + 1;
                } while (datum != limit);
            }
        }
        int slot = cache_file_tag_resource_runtime_manager_get_manager_shared_file_absolute_index(shared_file_block_index);
        do
        {
            if (cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(manager, shared_file_block_index) != -1)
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
    long file_index = cache_file_table_of_contents.open_map_file_index;
    return file_index >= 0 && (file_index >= 0 ? file_index < k_cached_map_files_count : false);
}
// @address 0x1c1f60 cache_file_tag_resource_runtime_manager_initialize_files
extern "C" void cache_file_tag_resource_runtime_manager_initialize_files(c_cache_file_tag_resource_runtime_manager *manager, long game_mode)
{
    s_data_array *definitions = cache_file_tag_resource_definitions(manager);
    definitions->valid = true;
    data_delete_all((s_data_array *)definitions);
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_runtime_manager_get_shared_file_block(manager);
    cache_file_tag_resource_handles(manager).m_count = block->count() + 1;
    c_shared_file_datum_index_list *handles = &cache_file_tag_resource_handles(manager);
    std::fill(handles->begin(), handles->end(), (unsigned long)-1);

    long index = datum_new_at_absolute_index((s_data_array *)cache_file_tag_resource_definitions(manager), 0);
    s_cache_file_tag_resource_runtime_shared_file *definition
        = datum_get<s_cache_file_tag_resource_runtime_shared_file>(cache_file_tag_resource_definitions(manager), index);
    bool bound = false;
    if (cache_file_tag_resource_active_game_state_file_valid())
    {
        definition->indirect_file_handle = cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].bulk_read_handle;
        bound = true;
    }
    if (bound && cache_file_tag_resource_active_game_state_file_valid())
        definition->io_offset = cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].header.map_file_offsets[1];
    if (cache_file_tag_resource_active_game_state_file_valid())
        definition->async_io_file_handle = cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].handle;
    if (cache_file_tag_resource_active_game_state_file_valid())
        definition->overlapped_file_handle = cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].overlapped_handle;
    char *tag_data = NULL;
    if (cache_file_tag_resource_active_game_state_file_valid())
    {
        s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index];
        if (file->header.valid_shared_resource_usage)
            tag_data = (char *)file->header.trailing_fields;
    }
    definition->shared_resource_usage = (s_cache_file_shared_resource_usage *)tag_data;
    cache_file_tag_resource_handles(manager)[0] = index;
#if !defined(_XBOX) || defined(__clang__)
    // Slot -1 is the active map. The other slots can be signed shared files.
    g_local_mod_resources = bound && port_mod_map_is_overlay(
        cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].header.path);
#endif

    for (long i = 0; i < block->count(); i++)
    {
        unsigned char deferred = ((*block)[i].flags >> _cache_file_resource_shared_file_optional_bit) & 1;
        if (!deferred)
            cache_file_tag_resource_runtime_manager_try_to_open_shared_file(manager, i);
    }
}

// 0x1b21e0: load the play-list entries that are deferred (skipping slots that already have handles)
// @address 0x1c21c0 cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files
extern "C" void cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files(c_cache_file_tag_resource_runtime_manager *manager)
{
    c_typed_tag_block<s_cache_file_resource_shared_file> *block = cache_file_tag_resource_runtime_manager_get_shared_file_block(manager);
    long i = 0;
    if (block->count() > 0) {
        do {
            unsigned char deferred = ((*block)[i].flags >> _cache_file_resource_shared_file_optional_bit) & 1;
            if (deferred) {
                if (cache_file_tag_resource_runtime_manager_get_manager_shared_file_datum_index(manager, i) == -1)
                    cache_file_tag_resource_runtime_manager_try_to_open_shared_file(manager, i);
            }
            i++;
        } while (i < block->count());
    }
}

static __forceinline bool cache_file_tag_resource_external_access_dirty(const c_tag_resource_cache_dynamic_predictor *state)
{
    return state->m_ran_out_of_quanta || state->m_ran_out_of_atoms
        || state->m_ran_out_of_molecule_atoms || state->m_ran_out_of_molecules;
}
static __forceinline s_data_array *cache_file_tag_resource_page_blocks(const s_lruv_cache *cache)
{ return (s_data_array *)cache->blocks.block_data; }
static __forceinline bool tag_resource_cache_stoler_stolen_block_can_reclaim(const c_tag_resource_cache_stoler *data, long stolen_block_index)
{
    if (data->m_stolen_blocks[stolen_block_index].pointer && !data->m_stolen_blocks[stolen_block_index].pinned)
    {
        if (!data->m_stolen_blocks[stolen_block_index].pending || (unsigned long)(data->m_current_age - data->m_stolen_blocks[stolen_block_index].hint_age) > 2)
            return true;
    }
    return false;
}
// @address 0x1c2490 cache_file_tag_resource_runtime_manager_idle
extern "C" void cache_file_tag_resource_runtime_manager_idle(c_cache_file_tag_resource_runtime_manager *manager)
{
    if (manager->m_cache_file_resource_gestalt_index != -1)
    {
        manager->pump_io();
        tag_resource_cache_new_idle(&manager->m_threaded_tag_resource_cache);
        c_tag_resource_cache_dynamic_predictor *external_access
            = manager->m_dynamic_resource_predictor.m_live_object;
        if (external_access && cache_file_tag_resource_external_access_dirty(external_access))
        {
            unsigned long current_time = GetTickCount();
            if (current_time - external_access->m_last_reset_time >= 5000)
            {
                external_access->m_last_reset_time = GetTickCount();
                tag_resource_cache_dynamic_predictor_reset(external_access);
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
    if (cache_file_tag_resource_buffer_end(manager->m_desired_resource_storage_range) > cache_file_tag_resource_buffer_end(manager->m_actual_resource_storage_range)
        && (char *)manager->m_stoler_range.m_address > cache_file_tag_resource_buffer_end(manager->m_actual_resource_storage_range))
    {
        c_tag_resource_page_table::c_tag_resource_lruv_cache &lruv = manager->m_threaded_tag_resource_cache.m_cache_page_table.m_resource_page_lruv_cache;
        lruv.m_storage_allocator->reclaim_stolen_memory(&lruv.m_lruv_data);
        s_lruv_cache *target = lruv.m_lruv_cache;
        long used_page_bytes = -1;
        target->maximum_page_count = (unsigned long)lruv.m_lruv_data.m_size >> lruv.m_allocation_alignment;
        if (target->maximum_page_count && cache_file_tag_resource_page_blocks(target))
            used_page_bytes = ((unsigned long)target->maximum_page_count / cache_file_tag_resource_page_blocks(target)->maximum_count) << 3;
        target->fragmentation_threshold = used_page_bytes;
    }
}

// @address 0x1bf3e0 ?initiate_decompression_task@c_cache_file_async_decompression_task@@QAA_NPAVc_cache_file_tag_resource_codec_service@@PBUs_cache_file_tag_resource_runtime_shared_file@@PBUs_cache_file_resource_file_location@@ABUs_indirect_cache_file_read_request@@PAVc_synchronized_long@@PAVc_asynchronous_io_marker@@@Z
bool c_cache_file_async_decompression_task::initiate_decompression_task(c_cache_file_tag_resource_codec_service *codec_service,
    const s_cache_file_tag_resource_runtime_shared_file *shared_file, const s_cache_file_resource_file_location *file_location,
    const s_indirect_cache_file_read_request &read_request, c_synchronized_long *out_bytes_read_progress, c_asynchronous_io_marker *task_io_marker)
{
    m_task_io_marker = task_io_marker;
    long decompressor_identifier = read_request.decompressor_identifier;
    m_active_decompressor_identifier = decompressor_identifier;
    m_active_decompressor = codec_service->create_decompressor(decompressor_identifier);
    codec_service->m_decompression_buffer_locked = true;
    m_active_decompression_buffer = codec_service->m_decompression_scratch_buffer;
    m_task_success = false;
    m_task_done = 0;
    m_task_abort_signal.set(0);
    const s_network_http_request_hash *verify_decompression_hash = read_request.valid_checksum ? &read_request.checksum : NULL;
    c_basic_buffer<void> output_buffer(read_request.storage, 0, read_request.used_storage_size);
    m_task_id = async_decompress_file_section(
        _async_priority_predicted,
        (void *)shared_file->overlapped_file_handle,
        (shared_file->io_offset + file_location->file_offset + read_request.offset),
        read_request.unaligned_read_size,
        verify_decompression_hash,
        m_active_decompression_buffer,
        m_active_decompressor,
        output_buffer,
        &m_task_success,
        &m_task_abort_signal,
        out_bytes_read_progress,
        &m_task_done_async);
    if (m_task_id != -1)
    {
        c_asynchronous_io_marker *marker = m_task_io_marker;
        __lwsync();
        _InterlockedExchange(&marker->io_status, 2);
    }
    else
        cleanup_decompression_task(codec_service);
    return m_task_id != -1;
}
bool c_cache_file_tag_resource_runtime_manager::request_data_async(const s_indirect_cache_file_read_request *read_request,
    c_synchronized_long *out_bytes_read_progress, c_asynchronous_io_marker *out_async_request_done)
{
#if defined(_XBOX) && !defined(__clang__)
    bool result;
#else
    bool result = false;
#endif
    if (!m_decompression_task.can_queue_task() || m_codec_service.m_decompression_buffer_locked)
        return result;
    long decompressor_identifier = read_request->decompressor_identifier;
    c_cache_file_tag_resource_codec_service *codec_service = &m_codec_service;
    if (!codec_service->decompressor_available(decompressor_identifier))
        return result;
    s_cache_file_resource_file_location *file_location = cache_file_resource_uber_location_table_get_location_from_handle(
        m_resource_location_handler.m_file_location_table, (long)read_request->location_identifier);
    result = m_decompression_task.initiate_decompression_task(codec_service,
        cache_file_tag_resource_runtime_manager_get_shared_cache_file(this, file_location->shared_file_index),
        file_location, *read_request,
        out_bytes_read_progress, out_async_request_done);
    return result;
}

// @address 0x77dee0 g_cache_file_io_arena

static __forceinline void cache_file_tag_resource_runtime_file_reference_create(s_file_reference *reference, const char *name)
{
    memset(reference, 0, sizeof(s_file_reference));
    reference->signature = 'filo';
    reference->location = -1;
    reference->handle = (void *)-1;
    file_reference_set_name(reference, name);
}

// @address 0x22b1d0 asynchronous_io_arena_open_file
// the arena is always g_cache_file_io_arena
extern "C" bool asynchronous_io_arena_open_file(c_asynchronous_io_arena *arena, long file_index, long flags, const char *file_name)
{
    arena = &g_cache_file_io_arena;
    s_file_reference file;
    cache_file_tag_resource_runtime_file_reference_create(&file, file_name);
    c_static_string<256> full_path;
    file_location_get_full_path(file.location, file.path, full_path.get_buffer(), 256);
    void *handle = CreateFileA(full_path.get_string(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING | FILE_FLAG_RANDOM_ACCESS, 0);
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

// @address 0x22b700 cache_file_read_multiple_requests_synchronous

// @address 0x3ea84 ??_7c_synchronous_bulk_reader_stream@@6B@

extern "C" void cache_file_read_multiple_requests_synchronous(c_asynchronous_io_arena *io_arena, c_indirect_cache_file_location_atlas *location_atlas,
    c_cache_file_tag_resource_codec_service *decompression_service, c_indirect_cache_file_bulk_read_iterator *read_iterator, c_basic_buffer<void> decompression_buffer)
{
    unsigned long total_bytes;
    int request_index;
    c_basic_buffer<void> output_buffer(c_basic_buffer<void>::_uninitialized);
    s_indirect_cache_file_read_request request;

    read_iterator->reset();
    total_bytes = 0;
    request.storage.m_address = 0;
    request.storage.m_size = 0;
    bool valid = read_iterator->next(&request, &request_index);
    if (!valid)
        return;
    unsigned long magic = 0x1fffffff;
    do {
        long result = _indirect_cache_file_read_failure_unknown;
        if (request.decompressor_identifier == -1) {
            unsigned long count = (request.unaligned_read_size + magic) >> 29;
            unsigned long i = 0;
            if (count != 0) {
                do {
                    result = cache_file_read_single_request_synchronous(io_arena, location_atlas, read_iterator, &request, (i & 7) << 29, 0x20000000, 0, 0, &total_bytes);
                    i++;
                } while (i < count);
            }
        } else {
            bool success = false;
            result = _indirect_cache_file_read_decompression_failure;
            output_buffer.m_address = request.storage.m_address;
            output_buffer.m_size = request.used_storage_size;
            c_cache_file_decompressor *decompressor = decompression_service->begin_decompression(
                request.location_identifier, request.decompressor_identifier, output_buffer);
            c_synchronous_bulk_reader_stream read_stream;
            int z = 1;
            c_asynchronous_io_marker *marker = read_stream.m_io_markers;
            do {
                z--;
                marker->io_status = _asynchronous_io_failure;
                ++marker;
            } while (z >= 0);
            read_stream.m_io_arena = io_arena;
            read_stream.m_location_atlas = location_atlas;
            read_stream.m_read_iterator = read_iterator;
            read_stream.m_master_read_request = &request;
            unsigned long *total_io_size = &total_bytes;
            read_stream.m_io_markers_in_use = 0;
            read_stream.m_total_io_size = total_io_size;
            c_cache_file_decompression_task decompression_task(
                request.unaligned_read_size, decompression_buffer, decompressor, request.valid_checksum);
            while (!decompression_task.done())
                decompression_task.run_decompression_loop(&read_stream);
            if (decompression_task.m_decompression_finished != 0) {
                if (request.valid_checksum == 0 || decompression_task.finish_and_verify_hash(&request.checksum))
                    success = true;
                else
                    result = _indirect_cache_file_read_checksum_mismatch_failure;
            }
            if (success)
                result = _indirect_cache_file_read_success;
            decompression_service->dispose_decompressor(request.location_identifier, request.decompressor_identifier, decompressor);
        }
        read_iterator->finished(request_index, result);
        valid = read_iterator->next(&request, &request_index);
    } while (valid);
}
bool c_cache_file_tag_resource_runtime_manager::request_data(c_indirect_cache_file_bulk_read_iterator *synchronous_read_iterator)
{
    c_cache_file_tag_resource_codec_service *codec_service = &m_codec_service;
    codec_service->m_decompression_buffer_locked = true;
    c_indirect_cache_file_location_atlas *atlas = this;
    cache_file_read_multiple_requests_synchronous(&g_cache_file_io_arena, atlas, codec_service, synchronous_read_iterator, codec_service->m_decompression_scratch_buffer);
    m_codec_service.m_decompression_buffer_locked = false;
    return true;
}

bool c_cache_file_tag_resource_runtime_manager::try_to_resize_contiguous_range(c_basic_buffer<void> *in_out_range, unsigned long minimum_new_size, unsigned long desired_new_size, long minimum_free_size)
{
    bool success = false;
    if (minimum_new_size <= m_resource_storage_range.m_size)
    {
        unsigned long available = static_cast<char *>(m_stoler_range.m_address) - static_cast<char *>(m_resource_storage_range.m_address);
        while (available < minimum_new_size)
        {
            unsigned long previous_available = available;
            cache_file_tag_resource_slots_release_last(&m_optional_cache_backend);
            available = static_cast<char *>(m_stoler_range.m_address) - static_cast<char *>(m_resource_storage_range.m_address);
            if (previous_available == available)
                break;
        }
        if (minimum_new_size <= available)
        {
            m_desired_resource_storage_range = cache_file_tag_resource_buffer_get_range(
                m_resource_storage_range, 0, desired_new_size > m_resource_storage_range.m_size ? m_resource_storage_range.m_size : desired_new_size);
            m_actual_resource_storage_range = cache_file_tag_resource_buffer_get_range(m_resource_storage_range, 0, desired_new_size > available ? available : desired_new_size);
            *in_out_range = m_actual_resource_storage_range;
            success = true;
        }
    }
    return success;
}

void c_cache_file_tag_resource_runtime_manager::reclaim_stolen_memory(c_basic_buffer<void> *in_out_range)
{
    char *end = static_cast<char *>(m_stoler_range.m_address);
    char *desired_end = static_cast<char *>(m_desired_resource_storage_range.m_address) + m_desired_resource_storage_range.m_size;
    if (desired_end <= end)
        end = desired_end;
    c_basic_buffer<void> window(c_basic_buffer<void>::_uninitialized);
    window.m_address = m_resource_storage_range.m_address;
    window.m_size = end - static_cast<char *>(window.m_address);
    m_actual_resource_storage_range = window;
    *in_out_range = window;
}

void c_cache_file_tag_resource_runtime_manager::make_range_writeable(c_basic_buffer<void> range)
{
    m_writeable_range = range;
    m_actual_storage_range_read_locked = false;
}

void c_cache_file_tag_resource_runtime_manager::make_range_read_only()
{
    m_actual_storage_range_read_locked = true;
}

void c_cache_file_tag_resource_runtime_manager::release_allocation(c_basic_buffer<void> *in_out_range)
{
    c_basic_buffer<void> window(c_basic_buffer<void>::_uninitialized);
    char *begin = static_cast<char *>(m_resource_storage_range.m_address);
    char *end = static_cast<char *>(m_resource_storage_range.m_address);
    window.m_address = begin;
    window.m_size = begin - end;
    m_actual_resource_storage_range = window;
    m_desired_resource_storage_range = window;
    *in_out_range = window;
}

void c_cache_file_tag_resource_runtime_manager::update_io_state()
{
    pump_io();
}

void c_cache_file_tag_resource_runtime_manager::spinning_for_blocking_io()
{
    main_loop_pregame();
}

// @address 0x1c3fb8 ?commit_zone_state@c_cache_file_tag_resource_runtime_manager@@QAAXXZ
void c_cache_file_tag_resource_runtime_manager::commit_zone_state()
{
    unsigned char changed[16];
    long buf_29f0[628];
    long buf_2020[1024];
    long buf_1020[1024];
    bool any_init = m_dirty_active_resource_mask || m_dirty_pending_resource_mask || m_dirty_prefetch_map_state;
    bool any = any_init;
    if (m_dirty_active_resource_mask)
    {
        cache_file_tag_resource_runtime_manager_collect_active_resources(this, buf_2020, buf_29f0);
        memcpy(m_active_resources_mask, buf_2020, sizeof(buf_2020));
        memcpy(m_active_resource_owners_mask, buf_29f0, sizeof(m_active_resource_owners_mask));
        m_dirty_active_resource_mask = false;
    }
    if (m_dirty_pending_resource_mask)
    {
        cache_file_tag_resource_runtime_manager_collect_pending_resources(this, buf_1020);
        memcpy(m_pending_resources_mask, buf_1020, sizeof(m_pending_resources_mask));
        m_dirty_pending_resource_mask = false;
    }
    if (any)
    {
        c_tag_resource_cache_new *page = &m_threaded_tag_resource_cache;
        changed[0] = 0;
        tag_resource_cache_controller_mark_necessary_resources(&page->m_cache_controller, (void *)page->m_zone_set_resource_set, &page->m_cache_address_cache, &changed[0]);
        if (page->m_zone_set_prefetch_set)
            tag_resource_page_table_mark_prefetch_pages(&page->m_cache_page_table, page->m_zone_set_prefetch_set);
        bool valid = page->m_enable_incremental_publish == 0 || changed[0] != 0;
        page->m_flush_optional_pages_on_load = valid;
        page->m_load_optional_resources_in_idle = 1;
        c_tag_resource_page_table *table = &page->m_cache_page_table;
        table->m_pending_state.begin(table->m_resource_page_data);
        table->finished_pending_iteration = false;
    }
}
// @address 0x1c3248 resource_owner_traversal_mark_parentage
extern "C" void resource_owner_traversal_mark_parentage(c_resource_owner_traversal *traversal, const s_cache_file_tag_parentage *parentage)
{
    long tag_index = parentage->child_tag.index;
    if (tag_index != -1 && tag_try_and_get_unsafe(parentage->child_tag.group_tag, tag_index) &&
        (traversal->root_tag_index == tag_index || predicted_resources_can_predict_through_tag(tag_index)))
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
// @address 0x1c30a0 ?collect_tag_resources@c_cache_file_tag_resource_runtime_manager@@UAA_NJJPAVc_tag_resource_prediction_atom_collector@@@Z
bool c_cache_file_tag_resource_runtime_manager::collect_tag_resources(long tag_index, long prediction_atom, c_tag_resource_prediction_atom_collector *resource_cache_predictor)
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
            result = resource_cache_predictor->add_resource(prediction_atom, (resource->resource_handle_salt << 16) | index);
        }
    }
    return result;
}

// 0x141b80: the location of a datum index's resource element. A local element's location is its file index with
// the high bit clear (NONE stays NONE); a shared element's location is its shared page index with the high bit set
// and its size comes from the set's shared page table.
// @address 0x151bf0 ?get_location_sub_location@c_cache_file_tag_resource_location_handler@@UAA_NJPAUs_indirect_cache_file_sub_location@@@Z
bool c_cache_file_tag_resource_location_handler::get_location_sub_location(long handle, s_indirect_cache_file_sub_location *location)
{
    const s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location_from_handle(m_file_location_table, handle);

    location->offset = 0;
    location->unaligned_read_size = element->file_size;
    unsigned char flags = element->flags;
    if (TEST_BIT(flags, _cache_file_location_full_checksum_valid_only_bit))
    {
        location->checksum = element->hash;
        location->valid_checksum = true;
    }
    else if (TEST_BIT(flags, _cache_file_location_all_checksums_valid_bit))
    {
        location->checksum = element->hash;
        location->valid_checksum = true;
    }
    else
    {
        location->valid_checksum = false;
    }

    if (element->streaming_sublocation_table_index == NONE)
    {
#if !defined(_XBOX) || defined(__clang__)
        // An imported page can retain its original digest. Keep all shared
        // page checks, and the normal read, decompression and conversion path.
        if (g_local_mod_resources && element->shared_file_index == -1)
            location->valid_checksum = false;
#endif
        location->used_storage_size = element->memory_size;
        long file_index = element->codec_index;
        location->decompressor_identifier = file_index != NONE ? file_index & 0x7fffffff : NONE;
    }
    else
    {
        location->used_storage_size = m_file_location_table->m_file_location_table->m_streaming_sublocation_tables.begin()[element->streaming_sublocation_table_index].total_memory_size;
        location->decompressor_identifier = element->streaming_sublocation_table_index | 0x80000000;
    }
    return true;
}

// 0x141860: a local element's size, or its shared page's total size
// @address 0x1518d0 ?get_location_memory_size@c_cache_file_tag_resource_location_handler@@UAAJI@Z
long c_cache_file_tag_resource_location_handler::get_location_memory_size(unsigned int handle)
{
    const s_cache_file_resource_file_location *element = cache_file_resource_uber_location_table_get_location_from_handle(m_file_location_table, handle);
    if (element->streaming_sublocation_table_index == NONE)
        return element->memory_size;
    return m_file_location_table->m_file_location_table->m_streaming_sublocation_tables.begin()[element->streaming_sublocation_table_index].total_memory_size;
}
static __forceinline void cache_file_tag_resource_window_extend_start(c_basic_buffer<void> *window, unsigned long size)
{
    window->m_address = static_cast<char *>(window->m_address) - size;
    window->m_size += size;
}
// @address 0x1c2d20 ?try_to_steal_memory@c_cache_file_tag_resource_runtime_manager@@UAAPAXK@Z
void * c_cache_file_tag_resource_runtime_manager::try_to_steal_memory(unsigned long size)
{
    void *result = NULL;
    unsigned long available = cache_file_tag_resource_buffer_space_before(m_actual_resource_storage_range, m_stoler_range);
    if (available < size)
    {
        unsigned long needed = size - available;
        unsigned long shrink_size = size > needed ? needed : size;
        c_tag_resource_page_table::c_tag_resource_lruv_cache *cache = &m_threaded_tag_resource_cache.m_cache_page_table.m_resource_page_lruv_cache;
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
        tag_resource_lruv_cache_shrink(cache, page_count << cache->m_allocation_alignment);
    }
    if (cache_file_tag_resource_buffer_space_before(m_actual_resource_storage_range, m_stoler_range) >= size)
    {
        cache_file_tag_resource_window_extend_start(&m_stoler_range, size);
        result = m_stoler_range.m_address;
    }
    return result;
}

// 0x1b1658: c_cache_file_tag_resource_runtime_manager::dispose_from_old_map
// @address 0x3c254 ??_7c_cache_file_page_persister@@6B@

// @address 0x3c1f8 ??_7c_cache_file_tag_resource_setup_iterator@@6B@

// @address 0x3c1fc ??_7c_cache_file_resource_location_setup_iterator@@6B@

static __forceinline bool cache_file_tag_resource_page_is_necessary(const s_tag_resource_page_datum *page) { return page->m_state >= _tag_resource_page_state_valid; }
__forceinline void c_tag_resource_cache_new::prepare_for_disposal_from_old_map()
{
    m_access_cache_thread_lock.lock_for_blocking_update();
    m_thread_access_state_locked = true;
    revoke_active_access_cache();
    release_unlocked_resources(true);
    m_access_cache_thread_lock.unlock_for_blocking_update();
    m_thread_access_state_locked = false;
    m_cache_controller.prepare_for_disposal_from_old_map(&m_cache_address_cache.m_controller_interface);
    m_cache_page_table.cancel_async_and_block_until_async_done((c_tag_resource_page_table_io_listener *)&m_page_table_io_listener);
}
__forceinline void c_tag_resource_cache_new::unsetup_bulk_tracked_resources(c_cache_file_tag_resource_setup_iterator *setup_iterator)
{
    long resource_handle;
    while (setup_iterator->next_tracked_resource_handle(&resource_handle))
        end_tracking_resource(resource_handle);
}
__forceinline void c_tag_resource_cache_new::unsetup_bulk_tracked_pages(c_cache_file_resource_location_setup_iterator *setup_iterator)
{
    long resource_handle;
    while (setup_iterator->next_tracked_page_handle(&resource_handle, NULL))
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
static __forceinline void cache_file_tag_resource_file_locations_clear(c_cache_file_resource_file_location_table *table)
{
    table->m_file_locations.set_elements(NULL, 0);
    table->m_resource_sections.set_elements(NULL, 0);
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
__forceinline void c_cache_file_tag_resource_codec_service::dispose(c_cache_file_tag_resource_runtime_control_allocation *allocator)
{
    m_actual_runtime_decompressor_count = 0;
    allocator->deallocate(m_decompression_scratch_buffer.m_address);
    cache_file_tag_resource_buffer_clear(&m_decompression_scratch_buffer);
}
__forceinline void c_cache_file_resource_rollover_table::prepare_for_next_map()
{
    std::sort(begin(), end(), c_rollover_address_ordering());
    reset_cursor();
}
__forceinline void c_cache_file_tag_resource_runtime_control_allocation::clear_allocation_space()
{
    cache_file_tag_resource_buffer_clear(&m_allocated_region);
    cache_file_tag_resource_buffer_clear(&m_available_region);
}
static __forceinline void cache_file_tag_resource_visit_ready_pages(
    c_cache_file_tag_resource_runtime_manager *manager,
    c_tag_resource_cache_file_page_persister *visitor,
    s_cache_file_tag_resource_runtime_shared_file_iterator *page_iterator)
{
    page_iterator->m_iterator.data = manager->m_threaded_tag_resource_cache.m_cache_page_table.m_resource_page_data;
    page_iterator->m_iterator.absolute_index = -1;
    page_iterator->m_iterator.index = -1;
    while (page_iterator->next())
    {
        long handle = page_iterator->m_iterator.index;
        const s_tag_resource_page_datum *page = datum_get<s_tag_resource_page_datum>(
            manager->m_threaded_tag_resource_cache.m_cache_page_table.m_resource_page_data, handle);
        if (cache_file_tag_resource_page_is_necessary(page))
            visitor->persist_page(handle, page->buffer);
    }
}
// @address 0x1c1638 cache_file_tag_resource_runtime_manager_dispose_from_old_map
extern "C" void cache_file_tag_resource_runtime_manager_dispose_from_old_map(c_cache_file_tag_resource_runtime_manager *manager)
{
    s_cache_file_tag_resource_runtime_shared_file_iterator page_iterator;
    c_thread_safeish_tag_resource_cache *resource_cache = &manager->m_threaded_tag_resource_cache;
    c_tag_resource_thread_access *thread_access = resource_cache;
    thread_access->m_resource_access_state_read_write_lock.write_lock();
    thread_access->m_resource_thread_access_lock = NULL;
    thread_access->m_resource_access_state_read_write_lock.write_unlock();
    c_tag_resource_cache_new *cache = resource_cache;
    cache->prepare_for_disposal_from_old_map();

    c_cache_file_page_persister visitor;
    visitor.m_self = manager;
    cache_file_tag_resource_visit_ready_pages(manager, &visitor, &page_iterator);
    cache_file_tag_resource_runtime_manager_release_prefetch_shared_file(manager);
    cache_file_tag_resource_runtime_manager_release_header_shared_file(manager);

    s_cache_file_resource_gestalt *gestalt = (s_cache_file_resource_gestalt *)manager->m_active_tags_header->instances[
        (short)manager->m_cache_file_resource_gestalt_index].definition;
    c_cache_file_tag_resource_setup_iterator setup_iterator(gestalt, manager->m_cache_streaming_data);
    manager->m_threaded_tag_resource_cache.unsetup_bulk_tracked_resources(&setup_iterator);

    c_cache_file_resource_uber_location_table *element_set = &manager->m_uber_location_table;
    c_cache_file_resource_location_setup_iterator set_iterator(element_set, manager->m_cache_streaming_data);
    manager->m_threaded_tag_resource_cache.unsetup_bulk_tracked_pages(&set_iterator);
    if (manager->m_optional_cache_backend.m_active)
        optional_cache_terminate_allocations();
    for (long index = 0; index < 6; index++)
        manager->m_optional_cache_backend.m_cache_stoler.m_stolen_blocks[index].pending = false;
    cache_file_tag_resource_buffer_clear(&manager->m_resource_storage_range);
    cache->dispose_from_old_map();
    element_set->m_file_location_table = NULL;
    element_set->m_shared_location_table = NULL;
    element_set->m_prefetch_location_table = NULL;
    data_dispose(manager->m_prefetch_location_table.m_header_file_locations);
    data_dispose(manager->m_shared_location_table.m_header_file_locations);
    cache_file_tag_resource_file_locations_clear(&manager->m_file_location_table);
    c_cache_file_tag_resource_runtime_control_allocation *allocator = &manager->m_cache_file_resource_allocation;
    manager->m_codec_service.dispose(allocator);
    manager->m_resource_location_handler.m_file_location_table = NULL;
    manager->m_resource_datum_handler.dispose_from_old_map();
    allocator->deallocate(manager->m_resource_interop_buffer.m_address);
    cache_file_tag_resource_buffer_clear(&manager->m_resource_interop_buffer);
    cache_file_tag_resource_buffer_clear(&manager->m_resource_interop_buffer);
    allocator->deallocate(manager->m_resource_runtime_data.get_elements());
    manager->m_resource_runtime_data.set_elements(NULL, 0);
    cache_file_tag_resource_runtime_manager_dispose_files(manager);
    manager->m_cache_file_resource_gestalt_index = -1;
    manager->m_cache_file_resource_allocation.clear_allocation_space();
    manager->m_rollover_table.prepare_for_next_map();
    physical_memory_globals.current_stage--;
    cache_file_tag_resource_buffer_clear(&manager->m_cache_file_resource_allocation_region);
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
    long next_stage = physical_memory_globals.current_stage + 1;
    physical_memory_globals.stages[next_stage] = physical_memory_globals.stages[physical_memory_globals.current_stage];
    physical_memory_globals.current_stage = next_stage;
}
static __forceinline c_basic_buffer<void> cache_file_tag_resource_physical_memory_get_stage_buffer()
{
    const s_physical_memory_stage *stage = &physical_memory_globals.stages[physical_memory_globals.current_stage];
    char *begin = static_cast<char *>(physical_memory_map_physical_address(stage->low_address));
    char *end = static_cast<char *>(physical_memory_map_physical_address(stage->high_address));
    c_basic_buffer<void> buffer(c_basic_buffer<void>::_uninitialized);
    buffer.m_address = begin;
    buffer.m_size = end - begin;
    return buffer;
}
static __forceinline void cache_file_tag_resource_buffer_copy(c_basic_buffer<void> & destination, const c_basic_buffer<void> &source)
{
    destination = source;
}
static __forceinline void cache_file_tag_resource_reset_allocation_buffer(c_cache_file_tag_resource_runtime_control_allocation *allocator)
{
    cache_file_tag_resource_buffer_copy(allocator->m_available_region, allocator->m_allocated_region);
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
// @address 0x3c24c ??_7c_cache_file_page_restorer@@6B@

static __forceinline void cache_file_tag_resource_read_page_table(c_tag_resource_cache_new *cache, c_cache_file_page_restorer *reader)
{
    tag_resource_page_table_restore_pages(&cache->m_cache_page_table, reader, (c_tag_resource_page_table_io_listener *)&cache->m_page_table_io_listener);
}
static __forceinline void *cache_file_tag_resource_allocate(c_allocation_base *allocator, unsigned int size, const char *name)
{
    return allocator->allocate(size, name);
}
#if defined(_XBOX) && !defined(__clang__)
__forceinline void c_thread_safeish_tag_resource_cache::initialize_for_new_map(
    long resource_count, long maximum_page_count,
    c_tag_resource_runtime_listener *runtime_listener, c_tag_resource_cache_file_reader *file_reader,
    c_tag_resource_cache_file_datum_handler *datum_handler, c_cache_file_tag_resource_location_handler *page_allocator,
    c_tag_resource_runtime_active_set *first_interface, c_tag_resource_cache_file_prefetch_set *second_interface,
    c_allocation_base *allocator, c_tag_resource_page_range_allocator *range_allocator)
{
    tag_resource_cache_new_initialize_for_new_map(get_resource_cache(), resource_count, maximum_page_count, 0, runtime_listener, file_reader,
        datum_handler, page_allocator, first_interface, second_interface, allocator, range_allocator);
    c_tag_resource_thread_access *thread_access = get_thread_access();
    thread_access->m_resource_access_state_read_write_lock.write_lock();
    thread_access->m_resource_thread_access_lock = &get_resource_cache()->m_access_cache_thread_lock;
    thread_access->m_resource_access_state_read_write_lock.write_unlock();
}
#else
void c_thread_safeish_tag_resource_cache::initialize_for_new_map(long resource_count, long maximum_page_count,
    c_cache_file_tag_resource_runtime_manager *manager, c_allocation_base *allocator)
{
    tag_resource_cache_new_initialize_for_new_map(get_resource_cache(), resource_count, maximum_page_count, 0, manager, manager,
        &manager->m_resource_datum_handler, &manager->m_resource_location_handler, manager, manager, allocator, manager);
    c_tag_resource_thread_access *thread_access = get_thread_access();
    thread_access->m_resource_access_state_read_write_lock.write_lock();
    thread_access->m_resource_thread_access_lock = &get_resource_cache()->m_access_cache_thread_lock;
    thread_access->m_resource_access_state_read_write_lock.write_unlock();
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
        data->flags &= ~FLAG(_data_array_disconnected_bit);
        data->flags &= ~FLAG(_data_array_can_disconnect_bit);
        memset(data->in_use_bit_vector, 0, ((maximum_count + 31) >> 5) * 4);
        data->flags |= FLAG(_data_array_protection_bit);
    }
    return data;
}
__forceinline void c_cache_file_tag_resource_runtime_control_allocation::set_allocation_space(c_basic_buffer<void> allocation_range)
{
    m_available_region = allocation_range;
    m_allocated_region = allocation_range;
    m_allocated_region.m_address = (char *)m_allocated_region.m_address + allocation_range.m_size;
    m_allocated_region.m_size -= allocation_range.m_size;
}
__forceinline void c_tag_resource_cache_new::setup_bulk_tracked_pages(c_cache_file_resource_location_setup_iterator *setup_iterator)
{
    long resource_handle;
    long page_handle;
    while (setup_iterator->next_tracked_page_handle(&resource_handle, &page_handle))
        begin_tracking_page(resource_handle, page_handle);
}
__forceinline void c_tag_resource_cache_new::setup_bulk_tracked_resources(c_cache_file_tag_resource_setup_iterator *setup_iterator)
{
    long resource_handle;
    while (setup_iterator->next_tracked_resource_handle(&resource_handle))
        tag_resource_cache_new_begin_tracking_resource(this, resource_handle, 0);
}
__forceinline void c_cache_file_resource_rollover_table::clear()
{
    count = 0;
    cache_file_tag_resource_buffer_clear(&m_entry_bounds);
}
static __forceinline void cache_file_tag_resource_named_value_reset(s_cache_file_resource_prefetch_map_state *value)
{
    value->insertion_point_index = NONE;
    value->map_name.clear();
}
__forceinline void c_cache_file_resource_rollover_table::prepare_for_restore()
{
    s_rollover_entry_estimated *first = begin();
    s_rollover_entry_estimated *last = end();
    cache_file_tag_resource_sort_by_key(first, last, last - first, c_rollover_location_ordering());
}
static __forceinline bool cache_file_tag_resource_has_runtime_locations(c_cache_file_tag_resource_runtime_manager *manager)
{
    return cache_file_tag_resource_runtime_manager_find_header_shared_file_block_index(manager) != NONE;
}
template <typename t_layout_table_owner>
__forceinline void c_cache_file_tag_resource_runtime_manager::initialize_layout_table(
    const t_layout_table_owner *owner, c_cache_file_decompressor_registry *codec_resolver)
{
    m_codec_service.initialize(
        &m_cache_file_resource_allocation, owner->layout_table.codec_definitions, codec_resolver, owner->layout_table.streaming_sublocation_tables);
    m_file_location_table.initialize_for_new_map(owner->layout_table.streaming_sublocation_tables, owner->layout_table.file_locations, owner->layout_table.default_locations);
}
__forceinline void c_cache_file_tag_resource_runtime_manager::initialize_external_access()
{
    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)cache_file_tag_get(m_active_tags_header, m_cache_file_resource_gestalt_index);
    tag_resource_cache_precompiled_predictor_setup(&m_precomputed_resource_predictor, gestalt->prediction_table.molecule_keys,
        gestalt->prediction_table.quanta, gestalt->prediction_table.atoms,
        gestalt->prediction_table.molecule_atoms, gestalt->prediction_table.molecules);
}
// @address 0x1c05b8 ?initialize_for_new_map@c_cache_file_tag_resource_runtime_manager@@QAAXPAUtag_header@@JJV?$c_wrapped_array@PBUs_cache_file_tag_resource_vtable@@@@PAUc_cache_file_decompressor_registry@@@Z
void c_cache_file_tag_resource_runtime_manager::initialize_for_new_map(tag_header *tags_header, long game_mode, long cache_file_resource_gestalt_index,
    c_wrapped_array<const s_cache_file_tag_resource_vtable *> global_resource_vtable_table, c_cache_file_decompressor_registry *cache_file_decompressor_registry)
{
    c_cache_file_tag_resource_runtime_manager *manager = (c_cache_file_tag_resource_runtime_manager *)this;
#if !defined(_XBOX) || defined(__clang__)
    // Start here, after tag validation. Failed opens must not consume the
    // previous map's relocation history before a retry can use it.
    port_resource_begin_map();
#endif
    long previous_game_mode = manager->m_last_game_mode;
    cache_file_tag_resource_physical_memory_push_stage();
    c_basic_buffer<void> region = cache_file_tag_resource_physical_memory_get_stage_buffer();
    _physical_memory_malloc(_memory_stage_resize_locked, NULL, region.m_size,
        FLAG(_physical_memory_allocation_tracked_externally_bit) | FLAG(_physical_memory_internal_lock_entire_resize_region_bit), NULL, NONE);
    manager->m_cache_file_resource_allocation_region = region;
    c_cache_file_tag_resource_runtime_control_allocation *allocator = &manager->m_cache_file_resource_allocation;
    allocator->set_allocation_space(region);
    manager->m_active_tags_header = tags_header;
    manager->m_last_game_mode = manager->m_active_game_mode;
    manager->m_active_game_mode = game_mode;
    manager->m_cache_file_resource_gestalt_index = cache_file_resource_gestalt_index;
    cache_file_tag_resource_runtime_manager_initialize_files(manager, game_mode);

    const s_cache_file_resource_gestalt *gestalt = (const s_cache_file_resource_gestalt *)cache_file_tag_get(
        manager->m_active_tags_header, manager->m_cache_file_resource_gestalt_index);
    manager->m_active_zone_state.reset();
    manager->m_prefetching_state.reset();
    manager->m_dirty_prefetch_map_state = false;
    manager->m_dirty_active_resource_mask = true;
    manager->m_loaded_any_resources = false;

    long resource_type_count = gestalt->resource_definitions.count;
    for (long resource_type_index = 0; resource_type_index < resource_type_count; resource_type_index++)
    {
        const s_cache_file_tag_resource_definition *resource_type = &(
            (const s_cache_file_tag_resource_definition *)gestalt->resource_definitions.address)[resource_type_index];
        const s_cache_file_tag_resource_vtable *const *vtable;
        if (find_if_container_value(global_resource_vtable_table,
                member_compare_val(&s_cache_file_tag_resource_vtable::resource_identifier, resource_type->identifier, c_memcmp_equals()), &vtable))
            manager->m_vtable_mapping[resource_type_index] = *vtable;
        else
            manager->m_vtable_mapping[resource_type_index] = NULL;
    }

    long layout_table_index = NONE;
    for (long tag_index = 0; tag_index < tags_header->count; tag_index++)
    {
        if (tags_header->tags[tag_index].group_tag == 'play')
            layout_table_index = tags_header->tags[tag_index].tag_index;
    }
    if (layout_table_index != NONE)
    {
        const s_cache_file_resource_layout_table_definition *layout_table =
            (const s_cache_file_resource_layout_table_definition *)cache_file_tag_get(tags_header, layout_table_index);
        if (layout_table)
            manager->initialize_layout_table(layout_table, cache_file_decompressor_registry);
        else
            manager->initialize_layout_table(gestalt, cache_file_decompressor_registry);
    }
    else
    {
        manager->initialize_layout_table(gestalt, cache_file_decompressor_registry);
    }

    long location_count = cache_file_tag_resource_has_runtime_locations(manager) ? 320 : 0;
    manager->m_shared_location_table.m_header_file_locations = (s_data_array *)cache_file_tag_resource_data_new(
        "runtime resource locations", location_count, 88, (c_allocation_base *)allocator);
    manager->m_prefetch_location_table.m_header_file_locations = (s_data_array *)cache_file_tag_resource_data_new("runtime resource locations", 320, 88, (c_allocation_base *)allocator);
    manager->m_uber_location_table.initialize_for_new_map(
        &manager->m_file_location_table, &manager->m_shared_location_table, &manager->m_prefetch_location_table);
    main_loop_pregame();

    // match: 0x1c05b8: without the zero-bit rotates four later adds swap their operands (add r29,r11,r28)
    unsigned long runtime_data_size = _rotl(_rotl((unsigned long)gestalt->resources.count, 0), 0) * sizeof(s_cache_file_resource_runtime_data_new);
    s_cache_file_resource_runtime_data_new *runtime_data = (s_cache_file_resource_runtime_data_new *)cache_file_tag_resource_allocate(
        &manager->m_cache_file_resource_allocation, runtime_data_size, "resource runtime data");
    memset(runtime_data, 0, runtime_data_size);
    manager->m_resource_runtime_data.set_elements(runtime_data, gestalt->resources.count);
    manager->m_resource_datum_handler.initialize_for_new_map(manager->m_active_tags_header, manager->m_cache_file_resource_gestalt_index, manager->m_resource_runtime_data,
            manager->m_cache_streaming_data, &manager->m_uber_location_table);
    manager->m_resource_location_handler.m_file_location_table = &manager->m_uber_location_table;
    main_loop_pregame();

    c_cache_file_tag_interop_bulk_sizer sizer;
    sizer.alignment_bits = 0;
    sizer.total_size = 0;
    long resource_count = gestalt->resources.count;
    for (long resource_index = 0; resource_index < resource_count; resource_index++)
    {
        const s_cache_file_tag_resource_data *resource = &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[resource_index];
        accumulate_interop_types(resource, &sizer, NULL, NULL);
        if (cache_file_tag_resource_flag_test(resource->flags, _cache_file_resource_has_optional_data_bit))
        {
            accumulate_interop_types(resource, &sizer, NULL, NULL);
            sizer.add_type_manually(resource->control_alignment_bits, resource->control_size);
        }
    }
    unsigned long interop_size = sizer.get_unaligned_total_allocation_size();
    c_basic_buffer<void> interop_buffer(cache_file_tag_resource_allocate(&manager->m_cache_file_resource_allocation, interop_size,
        "resource interop data"), interop_size);
    manager->m_resource_interop_buffer = interop_buffer;

    c_cache_file_tag_interop_bulk_sizer runtime_sizer;
    runtime_sizer.alignment_bits = 0;
    runtime_sizer.total_size = 0;
    resource_count = gestalt->resources.count;
    for (long resource_index = 0; resource_index < resource_count; resource_index++)
    {
        const s_cache_file_tag_resource_data *resource = &((const s_cache_file_tag_resource_data *)gestalt->resources.address)[resource_index];
        unsigned long interop_offset;
        unsigned long interop_buffer_size;
        if (accumulate_interop_types(resource, &runtime_sizer, &interop_offset, &interop_buffer_size))
            manager->m_resource_runtime_data[resource_index].m_interop_buffer = cache_file_tag_resource_buffer_get_range(
                manager->m_resource_interop_buffer, interop_offset, interop_buffer_size);
        unsigned long optional_offset;
        unsigned long optional_size;
        if (cache_file_tag_resource_flag_test(resource->flags, _cache_file_resource_has_optional_data_bit)
            && accumulate_interop_types(resource, &runtime_sizer, &optional_offset, &optional_size))
            manager->m_resource_runtime_data[resource_index].m_optional_interop_buffer = cache_file_tag_resource_buffer_get_range(
                manager->m_resource_interop_buffer, optional_offset, optional_size);
        if (cache_file_tag_resource_flag_test(resource->flags, _cache_file_resource_has_optional_data_bit))
        {
            unsigned long control_offset = runtime_sizer.get_next_offset_manual(resource->control_alignment_bits);
            runtime_sizer.add_type_manually(resource->control_alignment_bits, resource->control_size);
            // match: 0x1c05b8: the copy helper takes the page-buffer address as its first operand.
            cache_file_tag_resource_buffer_copy(manager->m_resource_runtime_data[resource_index].m_optional_control_buffer,
                cache_file_tag_resource_buffer_get_range(manager->m_resource_interop_buffer, control_offset, runtime_sizer.get_size() - control_offset));
            memcpy(manager->m_resource_runtime_data[resource_index].m_optional_control_buffer.m_address,
                (char *)gestalt->naive_control_data.address + resource->control_offset_offset, resource->control_size);
        }
    }

    c_thread_safeish_tag_resource_cache *resource_cache = &manager->m_threaded_tag_resource_cache;
    c_tag_resource_cache_new *cache = resource_cache;
#if defined(_XBOX) && !defined(__clang__)
    manager->m_threaded_tag_resource_cache.initialize_for_new_map(gestalt->resources.count, manager->m_uber_location_table.get_maximum_location_count(),
        manager, manager, &manager->m_resource_datum_handler, &manager->m_resource_location_handler,
        manager,
        manager, (c_allocation_base *)allocator, manager);
#else
    manager->m_threaded_tag_resource_cache.initialize_for_new_map(
        gestalt->resources.count, manager->m_uber_location_table.get_maximum_location_count(), manager, allocator);
#endif

    c_cache_file_resource_location_setup_iterator set_iterator(&manager->m_uber_location_table, manager->m_cache_streaming_data);
    cache->setup_bulk_tracked_pages(&set_iterator);
    c_cache_file_tag_resource_setup_iterator setup_iterator((s_cache_file_resource_gestalt *)gestalt, manager->m_cache_streaming_data);
    cache->setup_bulk_tracked_resources(&setup_iterator);

    manager->initialize_external_access();
    cache_file_tag_resource_reset_allocation_buffer(&manager->m_cache_file_resource_allocation);
    manager->bind_file_slots();
    manager->m_actual_storage_range_read_locked = true;
    c_basic_buffer<void> remaining = manager->m_cache_file_resource_allocation.m_allocated_region;
    manager->m_resource_storage_range = c_cache_file_tag_resource_runtime_buffer(manager->m_cache_file_resource_allocation_region, 0, manager->m_cache_file_resource_allocation_region.m_size - remaining.m_size);
    void *window_start = cache_file_tag_resource_buffer_end_for_map(manager->m_resource_storage_range);
    manager->m_stoler_range = c_cache_file_tag_resource_runtime_buffer(manager->m_resource_storage_range, window_start);
    if (manager->m_resource_storage_range.m_size >= gestalt->minimum_complete_pageable_data_size)
        manager->m_threaded_tag_resource_cache.enable_optional_resources(true);

    if (manager->m_cache_pages_for_next_map)
    {
        if (game_mode == _game_mode_ui_shell)
        {
            if (previous_game_mode == _game_mode_ui_shell)
                cache_file_tag_resource_runtime_manager_start_prefetching_map(manager, (short)manager->m_last_ui_prefetch_state.insertion_point_index, manager->m_last_ui_prefetch_state.map_name.get_string());
            else
                cache_file_tag_resource_runtime_manager_start_prefetching_map(manager, (short)manager->m_last_game_prefetch_state.insertion_point_index, manager->m_last_game_prefetch_state.map_name.get_string());
            cache_file_tag_resource_named_value_reset(&manager->m_last_ui_prefetch_state);
            cache_file_tag_resource_named_value_reset(&manager->m_last_game_prefetch_state);
            cache_file_tag_resource_runtime_manager_try_to_open_optional_shared_files(manager);
            cache_file_tag_resource_runtime_manager_process_prefetching_requests(manager);
        }
        cache_file_resource_rollover_table_handle_resize(
            &manager->m_rollover_table, manager->m_cache_file_resource_allocation_region, manager->m_resource_storage_range);
        manager->m_rollover_table.prepare_for_restore();
        c_basic_buffer<void> window = manager->m_rollover_table.m_entry_bounds;
        if (window.m_size != 0)
        {
            c_cache_file_page_restorer reader;
            reader.m_self = manager;
            reader.m_next_file_location_index = 0;
            cache_file_tag_resource_read_page_table(&manager->m_threaded_tag_resource_cache, &reader);
        }
        manager->m_rollover_table.clear();
        manager->m_cache_pages_for_next_map = false;
    }
#if !defined(_XBOX) || defined(__clang__)
    // Every adopted page passed through set_page_ready, which recorded
    // its converted contents in the new table. Drop everything left over.
    port_resource_finish_relocation();
#endif
}


STATIC_ASSERT(offsetof(s_cache_file_resource_streaming_sublocation_table, stream_locations) == 4, resource_shared_page_subpages_offset);
STATIC_ASSERT(offsetof(c_cache_file_async_decompression_task, m_task_done_async) == 8, resource_request_done_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_async_decompression_task, m_active_decompressor_identifier) == 0x18, resource_request_slot_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_writeable_range) == 0x2acf0, resource_locked_window_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_allocation_region) == 0x2b0b4, resource_region_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_streaming_data) == 0x8b61c, resource_streaming_enabled_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_writeable_range) == 0x2acf0, resource_manager_locked_window_offset);
STATIC_ASSERT_ABI32(
    offsetof(c_cache_file_tag_resource_runtime_manager, m_active_zone_state) + offsetof(s_scenario_zone_state, active_bsp_mask) == 0x30,
    resource_state_mask_offset);
STATIC_ASSERT(sizeof(s_cache_file_local_resource_location) == 0x1c, resource_file_page_size);
STATIC_ASSERT(offsetof(s_cache_file_shared_resource_usage, shared_location_count) == 0x10, resource_file_count_offset);
STATIC_ASSERT(offsetof(s_cache_file_shared_resource_usage, local_location_count) == 0x12, resource_file_page_count_offset);
STATIC_ASSERT(offsetof(s_cache_file_shared_resource_usage, first_file_offset) == 0x14, resource_file_offset_offset);
STATIC_ASSERT(offsetof(s_cache_file_shared_resource_usage, local_locations) == 0x28, resource_file_pages_offset);
STATIC_ASSERT(offsetof(s_cache_file_shared_resource_usage, insertion_point_usage_count) == 0x2328, resource_file_zone_count_offset);
STATIC_ASSERT(offsetof(s_cache_file_shared_resource_usage, insertion_point_usages) == 0x232c, resource_insertion_point_usages_offset);
STATIC_ASSERT(sizeof(s_cache_file_insertion_point_resource_usage) == 0xac, cache_file_insertion_point_resource_usage_size);
STATIC_ASSERT(offsetof(s_tag_resource_page_datum, buffer) == 0xc, resource_page_entry_buffer_offset);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_page_table) == 0x64, resource_page_table_size);
STATIC_ASSERT_ABI32(sizeof(c_tag_resource_cache_controller) == 0x64, resource_controller_size);

STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_codec_service, m_decompression_buffer_locked) == 0x244, runtime_page_busy_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_codec_service) == 0x248, runtime_page_state_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_resource_file_location_table, m_resource_sections) == 0x10, runtime_resource_sections_offset);

STATIC_ASSERT(sizeof(s_cache_file_resource_sections_location) == 0x10, runtime_handle_pair_size);
STATIC_ASSERT(offsetof(s_cache_file_resource_sections_location, pageable_location_offset) == 4, runtime_handle_first_fixup_offset);
STATIC_ASSERT(offsetof(s_cache_file_resource_sections_location, optional_location_offset) == 8, runtime_handle_second_fixup_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_tag_resource_runtime_manager::c_cache_file_tag_resource_datum_handler) == 0x1c, runtime_datum_handler_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_loaded_any_resources) == 0x25c,
    runtime_storage_state_valid_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_active_resource_mask) == 0x25d,
    runtime_storage_required_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_pending_resource_mask) == 0x25e,
    runtime_storage_active_resource_state_changed_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_dirty_prefetch_map_state) == 0x25f,
    runtime_storage_active_zone_changed_offset);
STATIC_ASSERT_ABI32(sizeof(c_thread_safeish_tag_resource_cache) == 0x3a0, runtime_cache_storage_size);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_threaded_tag_resource_cache) == 0x2ad00, runtime_manager_cache_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_tag_resource_runtime_manager, m_cache_file_resource_allocation) == 0x2b0a0, runtime_manager_listener_offset);
