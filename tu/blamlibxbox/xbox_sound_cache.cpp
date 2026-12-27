// blamlibxbox/xbox_sound_cache.obj: from the records 0xfaa18 0x137aa8 0x1f6050 0x1f6118 0x1f6230 0x1f6298 0x1f62d0 0x21a850 0x21a998 0x21aaa8 0x21ab38
// @compiler xdk6130
// @flags /TP /O1 /Oc
// @address 0x76b844 g_runtime_state_allocation
#include "memory/data_types.h"
#include "memory/runtime_state_allocation.h"
#include "memory/datum_index.h"
#include "tag_files/tag_types.h"

// @address 0x206c90 ?sound_cache_new@@YAXXZ
// @address 0x206d58 ?sound_cache_flush_all_sound_guaranteed@@YAXXZ
// @address 0x94740 ?data_iterator_next@@YAPAXPAUs_data_iterator@@@Z
// @address 0x915a8 ?async_idle@@YAXXZ
// @address 0x90608 GetTickCount
// @address 0x1fc628 ?data_new@@YAPAUs_data_array@@PBDJJJPAVc_allocation_base@@@Z
// @address 0x297aa8 ?lruv_new@@YAPAUs_lruv_cache@@PBDJJJPAXP6AX1J_N@ZP6A_N1J@ZP6AE1J@ZPAVc_allocation_base@@J@Z
// @address 0x111828 ?submit_indirect_async_read@c_asynchronous_io_arena@@QAA_NPAVc_indirect_cache_file_location_atlas@@PBUs_indirect_cache_file_read_request@@PAVc_asynchronous_io_marker@@@Z
#include <ppcintrinsics.h>
#include "cache/xbox_sound_cache.h"
#include "cseries/async.h"
#include "memory/lruv_cache.h"
#include "memory/lruv_cache_inline.h"
#include "memory/data.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "memory/lruv_block_types.h"
#include "memory/lruv_block_header_types.h"
#include "cache/cache_files.h"
#include "memory/physical_memory_map.h"


#include "sound/sound_cache_inline.h"
#include "memory/normal_allocation.h"
#include "cache/geometry_globals.h"
#include "cseries/crt_xdk.h"
#include "memory/data_iterator_noalias.h"
#include "cache/indirect_cache_file_reader_types.h"
#include "cache/cache_file_codec_work.h"
#include "cache/indirect_cache_file_read_result_types.h"
#include "sound/sound_classes_types.h"

struct s_xbox_sound_cache_iterator
{
    s_cache_sound_datum *datum;
    s_data_iterator iterator;
};

static __forceinline s_cache_sound_datum *sound_cache_get_datum(long block_index)
{
    return datum_get_typed<s_cache_sound_datum>(xbox_sound_cache_globals.cache_sounds, block_index);
}


// match: 0x147a18, 0x10a8e0: keeps release frameless with shift/add datum scaling; removal adds stwu frame+pdata, mulli scaling, record-form bit tests
#pragma optimize("t", on)

// @address 0x147a18 sound_cache_sound_finished
extern "C" void sound_cache_sound_finished(s_sound_permutation_chunk *sound_permutation_chunk)
{
    s_xbox_sound_cache_globals *globals = &xbox_sound_cache_globals;
    s_cache_sound_datum *cache_sound = sound_cache_get_datum(sound_permutation_chunk->cache_block_index);
    cache_sound->software_reference_count--;
    if (!sound_cache_locked_block_proc(0, sound_permutation_chunk->cache_block_index)) {
        long io_status = cache_sound->io_marker.io_status;
        __lwsync();
        if (io_status == _asynchronous_io_failure) {
            lruv_block_delete(globals->cache, sound_permutation_chunk->cache_block_index, false);
        }
    }
}


static __forceinline bool xbox_sound_cache_sound_available(const s_cache_sound_datum *cache_sound)
{
    long io_status = cache_sound->io_marker.io_status;
    __lwsync();
    return io_status == _asynchronous_io_success;
}

static __forceinline bool xbox_sound_cache_sound_io_pending(const s_cache_sound_datum *cache_sound)
{
    long io_status = cache_sound->io_marker.io_status;
    __lwsync();
    return io_status == _asynchronous_io_failure;
}

// @address 0x10a8e0 ?_sound_cache_sound_request@@YAKJPAUs_sound_permutation_chunk@@K@Z
unsigned long _sound_cache_sound_request(long tag_index, s_sound_permutation_chunk *sound, unsigned long request_flags)
{
    unsigned long result = 0;
    bool reference = (request_flags & 2) != 0;
    bool pending = false;
    if (sound->file_offset_internal != -1 && sound->cache_block_index == -1 && tag_index != -1 && (request_flags & 1) != 0)
        sound_cache_start_loading_sound(tag_index, sound, &pending);
    if (sound->cache_block_index != -1) {
        lruv_block_touch(xbox_sound_cache_globals.cache, sound->cache_block_index);
        s_cache_sound_datum *cache_sound = sound_cache_get_datum(sound->cache_block_index);
        if (xbox_sound_cache_sound_available(cache_sound))
            result |= FLAG(_sound_cache_entry_available_bit);
        if (xbox_sound_cache_sound_io_pending(cache_sound))
            result |= FLAG(_sound_cache_entry_failed_to_start_io_bit);
        if (reference) {
            cache_sound->software_reference_count++;
            result |= FLAG(_sound_cache_entry_added_reference_bit);
        }
    }
    if ((result & FLAG(_sound_cache_entry_available_bit)) == 0 && (result & FLAG(_sound_cache_entry_failed_to_start_io_bit)) == 0 && sound->cache_block_index != -1)
        result |= FLAG(_sound_cache_entry_loading_bit);
    if (pending)
        result |= FLAG(_sound_cache_entry_failed_to_start_io_bit);
    return result;
}

// ?sound_cache_new@@YAXXZ
void sound_cache_new(void)
{
    s_xbox_sound_cache_globals *globals = &xbox_sound_cache_globals;

    globals->cache_sounds = data_new("xbox sound", 512, sizeof(s_cache_sound_datum), 0, &g_runtime_state_allocation);
    globals->cache = lruv_new("xbox sound cache", 512, 14, 512, 0, sound_cache_delete_block_proc,
        sound_cache_locked_block_proc, 0, &g_runtime_state_allocation, -1);
    globals->cache->hole_algorithm = _lruv_hole_algorithm_blend;
    globals->base_address = ::_physical_memory_malloc(_memory_stage_game_initialize, (char const *)(0), 0x800000, 0, (char const *)(0), -1);
}


static __forceinline void xbox_sound_cache_iterator_begin(s_xbox_sound_cache_iterator *iterator, s_data_array *data)
{
    iterator->iterator.data = data;
    iterator->iterator.absolute_index = -1;
    iterator->iterator.index = -1;
}
static __forceinline bool xbox_sound_cache_sound_locked(long block_index)
{
    s_cache_sound_datum *sound = sound_cache_get_datum(block_index);
    bool locked = sound->software_reference_count != 0 || sound->hardware_reference_count != 0;
    if (!locked) {
        long io_status = sound->io_marker.io_status;
        __lwsync();
        if (io_status == _asynchronous_io_in_progress)
            locked = true;
    }
    return locked;
}
static __forceinline void xbox_sound_cache_sound_delete(s_sound_permutation_chunk *sound)
{
    if (sound->cache_block_index != -1)
        lruv_block_delete(xbox_sound_cache_globals.cache, sound->cache_block_index, false);
}

// ?sound_cache_flush_all_sound_guaranteed@@YAXXZ
void sound_cache_flush_all_sound_guaranteed(void)
{
    unsigned long start_time = GetTickCount();
    s_xbox_sound_cache_iterator iterator;
    xbox_sound_cache_iterator_begin(&iterator, xbox_sound_cache_globals.cache_sounds);
    while ((iterator.datum = (s_cache_sound_datum *)data_iterator_next(&iterator.iterator)) != 0) {
        s_cache_sound_datum *sound = iterator.datum;
        while (xbox_sound_cache_sound_locked(iterator.iterator.index)) {
            async_idle();
            g_resource_runtime_manager.m_live_object->pump_io();
#if !defined(_XBOX) || defined(__clang__)
            // The timeout can release audio references, but the host still owns
            // the buffer and embedded marker until we consume its I/O packet.
            if (GetTickCount() - start_time >= 5000) {
                if (sound->io_marker.request_completed())
                    break;
                Sleep(1);
            }
#else
            if (GetTickCount() - start_time >= 5000)
                break;
#endif
        }
        xbox_sound_cache_sound_delete(sound->sound);
    }
}

// @address 0x206e70 sound_cache_locked_block_proc
extern "C" bool sound_cache_locked_block_proc(void *client_data, long block_index)
{
    s_cache_sound_datum *cache_sound = sound_cache_get_datum(block_index);
    bool locked = cache_sound->software_reference_count != 0 || cache_sound->hardware_reference_count != 0;
    if (!locked) {
        long io_status = cache_sound->io_marker.io_status;
        __lwsync();
        if (io_status == _asynchronous_io_in_progress) {
            locked = true;
        }
    }
    return locked;
}

// @address 0x206ed8 ?sound_cache_delete_block_proc@@YAXPAXJ_N@Z
void sound_cache_delete_block_proc(void *unused_context, long block_index, bool deleting_during_block_alloc)
{
    s_cache_sound_datum *cache_sound = sound_cache_get_datum(block_index);
    cache_sound->sound->cache_block_index = -1;
    s_xbox_sound_cache_globals *globals = &xbox_sound_cache_globals;
    ::datum_delete(globals->cache_sounds, block_index);
}

// @address 0x22b398 cache_file_read_single_request_initiate
extern "C" bool cache_file_read_single_request_initiate(c_asynchronous_io_arena *io_arena,
    c_indirect_cache_file_location_atlas *location_atlas,c_indirect_cache_file_bulk_read_iterator *read_iterator,
 const s_indirect_cache_file_read_request *read_request,unsigned long offset,unsigned long subrequest_read_size,
 const c_basic_buffer<void> *optional_storage_buffer,unsigned long *out_used_storage_buffer_size,c_asynchronous_io_marker *out_bulk_io_marker)
{
 s_indirect_cache_file_read_request partial_request=*read_request;
 partial_request.offset+=offset;
 partial_request.storage=optional_storage_buffer?*optional_storage_buffer:read_request->storage.slice(offset,subrequest_read_size);
 unsigned long bytes_to_read=subrequest_read_size>read_request->unaligned_read_size-offset?read_request->unaligned_read_size-offset:subrequest_read_size;
 partial_request.unaligned_read_size=bytes_to_read;
 if(optional_storage_buffer) *out_used_storage_buffer_size=bytes_to_read;
 s_indirect_cache_file_read_request submission=partial_request;
 bool success=io_arena->submit_indirect_async_read(location_atlas,&submission,out_bulk_io_marker);
 if(read_iterator) read_iterator->read_progress(bytes_to_read,true);
 if(!success && read_iterator) read_iterator->read_progress(0,false);
 return success;
}

static __forceinline unsigned long xbox_sound_cache_align_size(unsigned long size)
{
    return (size + 4095) & ~4095;
}
// @address 0x22b4e0 cache_file_read_single_request_synchronous
extern "C" long cache_file_read_single_request_synchronous(c_asynchronous_io_arena *io_arena, c_indirect_cache_file_location_atlas *location_atlas,
    c_indirect_cache_file_bulk_read_iterator *read_iterator, const s_indirect_cache_file_read_request *read_request, unsigned long offset,
    unsigned long subrequest_read_size, const c_basic_buffer<void> *optional_storage_buffer, unsigned long *out_used_storage_buffer_size, unsigned long *in_out_total_load_size)
{
    c_asynchronous_io_marker marker;
    marker.set_io_status(_asynchronous_io_failure);
    long result;
    if (cache_file_read_single_request_initiate(io_arena, location_atlas, read_iterator, read_request, offset, 0x20000000, 0, 0, &marker)) {
        while (!marker.request_completed()) {
            io_arena->update_with_quantum_entanglement(false);
            if (read_iterator)
                read_iterator->read_progress(0, true);
        }
        result = marker.get_io_status() == _asynchronous_io_success ? _indirect_cache_file_read_success : _indirect_cache_file_read_io_failure;
        *in_out_total_load_size += read_iterator ? marker.unaligned_requested_size : xbox_sound_cache_align_size(marker.unaligned_requested_size);
    } else {
        result = _indirect_cache_file_read_failure_unknown;
    }
    return result;
}
// @address 0x22b5f0 ?read@c_synchronous_bulk_reader_stream@@UAA_NV?$c_basic_buffer@X@@KPAKJ@Z
bool c_synchronous_bulk_reader_stream::read(
    c_basic_buffer<void> buffer, unsigned long offset, unsigned long *out_used_size, long read_index)
{
    bool result = cache_file_read_single_request_initiate(m_io_arena, m_location_atlas, m_read_iterator, m_master_read_request,
        offset, buffer.m_size, &buffer, out_used_size, &m_io_markers[read_index]);
    if (result)
    {
        *m_total_io_size += *out_used_size;
        m_io_markers_in_use |= 1 << read_index;
    }
    return result;
}

// @address 0x22b680 ?read_finished@c_synchronous_bulk_reader_stream@@UAA_NJPAKPA_N@Z
bool c_synchronous_bulk_reader_stream::read_finished(
    long read_index, unsigned long *out_used_size, bool *out_actual_read_success)
{
    bool result = false;
    if ((m_io_markers_in_use & (1 << read_index)) != 0)
    {
        long status = m_io_markers[read_index].io_status;
        __lwsync();
        if (status != 2)
        {
            long final_status = m_io_markers[read_index].io_status;
            result = true;
            __lwsync();
            if (final_status == 1)
            {
                *out_used_size = m_io_markers[read_index].unaligned_requested_size;
                *out_actual_read_success = true;
            }
            else
            {
                *out_actual_read_success = false;
            }
        }
    }
    return result;
}


static __forceinline c_asynchronous_io_marker *xbox_sound_cache_datum_marker(s_cache_sound_datum *cache_sound)
{
    return &cache_sound->io_marker;
}
static __forceinline long &xbox_sound_cache_datum_tag_index(s_cache_sound_datum *cache_sound)
{
    return cache_sound->owner_tag_index;
}
static __forceinline bool xbox_sound_cache_sound_class_is_dialog(long sound_class)
{
    return sound_class == _sound_class_scripted_mission_dialog || sound_class == _sound_class_scripted_cortana_gravemind_channel || sound_class == _sound_class_scripted_cortana_mission || sound_class == _sound_class_music;
}
static __forceinline bool xbox_sound_cache_sound_class_is_music(long sound_class)
{
    return sound_class == _sound_class_music || sound_class == _sound_class_cinematic_music;
}
static __forceinline bool xbox_sound_cache_sound_class_is_high_priority(long sound_class)
{
    return xbox_sound_cache_sound_class_is_dialog(sound_class) || xbox_sound_cache_sound_class_is_music(sound_class);
}
static __forceinline unsigned char xbox_sound_cache_read_permutation_chunk(const cache_file_tag_instance *instance,
    const s_sound_permutation_chunk *chunk, long size, const c_basic_buffer<void> &buffer, c_asynchronous_io_marker *marker)
{
    struct sound_definition
    {
        unsigned short flags;
        signed char sound_class;
        char pad3[0x18 - 3];
        long resource_index;            
    };
    unsigned char success = false;
    const sound_definition *sound = (const sound_definition *)instance->definition;
    if (sound->resource_index != -1) {
        long chunk_resource_index = chunk->file_offset_internal;
        success = g_resource_runtime_manager.m_live_object->resource_stream_async(sound->resource_index,
            xbox_sound_cache_sound_class_is_high_priority(sound->sound_class), chunk_resource_index, size, buffer, marker);
    }
    return success;
}
// @address 0x206f10 sound_cache_start_loading_sound
extern "C" void sound_cache_start_loading_sound(long tag_index, s_sound_permutation_chunk *sound, bool *out_failed_to_start)
{
    s_xbox_sound_cache_globals *globals = &xbox_sound_cache_globals;
    long size = sound->get_sample_size();
    *out_failed_to_start = false;
    if ((size & 0xfff) != 0)
        size = (size | 0xfff) + 1;
    long block_index = lruv_block_new(globals->cache, -1, size, 0);
    if (block_index != -1) {
        void *block_address = (char *)globals->base_address + lruv_get_block_address(globals->cache, block_index);
        datum_new_at_index(globals->cache_sounds, block_index);
        s_cache_sound_datum *cache_sound = sound_cache_get_datum(block_index);
        sound->cache_block_index = block_index;
        xbox_sound_cache_datum_tag_index(cache_sound) = tag_index;
        const cache_file_tag_instance *instance = &global_tag_instances[datum_index_to_absolute_index(tag_index)];
        cache_sound->sound = sound;
        cache_sound->software_reference_count = 0;
        cache_sound->hardware_reference_count = 0;
        if (!xbox_sound_cache_read_permutation_chunk(instance, sound, sound->get_sample_size(), c_basic_buffer<void>(block_address, size),
                xbox_sound_cache_datum_marker(cache_sound)))
        {
            s_lruv_cache *lruv = globals->cache;
            *out_failed_to_start = true;
            lruv_block_delete(lruv, block_index, false);
        }
    }
}

// @address 0x8046b4 xbox_sound_cache_globals
