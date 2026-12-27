#include <xtl.h>
#include "memory/game_state_globals.h"
#if !defined(_XBOX) || defined(__clang__)
#include "memory/checkpoint_array_owners.h"
#endif
// blamlibxbox/game_state_procs.obj: from the records 0x19bb40 0x19c388 0x19c418 0x19c7f0 0x1d67a0 0x1d6890 0x1ebb68 0x1ebb90 0x1ebc40 0x1ebcb8 0x1ebd10 0x1ebda8 0x1f4628 0x222d88 0x222da0 0x7079e8 0x707cc0 0x70b758 0x70b8c8
// @flags /TP /O2 /Oc
#include "saved_games/game_state_procs_externs.h"
#include "cache/restricted_memory_regions.h"
#include "cache/restricted_memory.h"
#include "cseries/crt_xdk.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "main/main.h"
#include "saved_games/game_state_procs.h"
#include "cseries/async_xoverlapped_memory.h"
#include "cache/cache_files_windows.h"
#include "saved_games/game_state.h"
#include "multithreading/synchronized_value.h"
#include <ppcintrinsics.h>
#include <stdlib.h>

#include "saved_games/game_state_lock.h"
#include "saved_games/game_state_procs_types.h"
#include "objects/object_broadphase.h"
#include "physics/havok.h"
#include "camera/observer.h"
#include "game/player_training.h"
#include "cache/cache_files_pending_load_types.h"
#include "game/game_state_procs_types.h"
#include "memory/physical_memory_map.h"


// @address 0x1abab0 ?restricted_region_handle_gamestate_load@@YAXXZ
void restricted_region_handle_gamestate_load()
{
#if !defined(_XBOX) || defined(__clang__)
    // The save has replaced the primary buffer. Rebind owners before the
    // per-region callbacks relocate array storage and publish TLS pointers.
    g_checkpoint_array_owners.restore();
#endif
    for (long region_index = 0; region_index < 5; region_index++) {
        c_restricted_memory *region = &g_restricted_regions[region_index];
        if (region->m_primary_section->m_owner_thread != -1) {
            region->set_user_addresses_internal((unsigned char *)region->m_primary_section->m_address);
        }
        for (long mirror_index = 0; mirror_index < 4; mirror_index++) {
            region->m_mirrors[mirror_index].valid.peek();
        }
    }
}

// The default handler optional_cache_initialize installs as handlers[0]: its allocator hands out
// memory stage 4, and set_mode builds its pool.
// @address 0x77de84 ?g_fallback_optional_cache@@3Uc_fallback_optional_cache_backend@@A
c_fallback_optional_cache_backend g_fallback_optional_cache = c_fallback_optional_cache_backend(_memory_stage_map_configuration);

// @address 0x1ac2f8 game_state_compressor_lock
extern "C" unsigned char game_state_compressor_lock(c_game_state_compressor *buffer)
{
    bool result = false;
    if (buffer->m_locked == 0) {
        void *token = _optional_cache_try_to_allocate(_optional_cache_user_game_state_compressor, _optional_cache_user_cant_fail_blocking, 0x400000, &g_game_state_compressor_optional_cache_callback);
        buffer->m_compressed_game_state_buffer = static_cast<s_game_state_compression_buffer *>(token);
        if (token != 0) {
            buffer->m_compressed_game_state_buffer_size = 0x400000;
        }
        result = (token != 0);
        if (result != 0) {
            buffer->m_locked = 1;
            buffer->m_lock_pending = 0;
        }
    }
    return result;
}

// @address 0x1ac388 game_state_compressor_unlock
extern "C" void game_state_compressor_unlock(c_game_state_compressor *buffer)
{
    if (buffer->m_locked != 0) {
        ::_optional_cache_free(_optional_cache_user_game_state_compressor, buffer->m_compressed_game_state_buffer);
        buffer->m_compressed_game_state_buffer = 0;
        buffer->m_compressed_game_state_buffer_size = 0;
        buffer->m_locked = 0;
        buffer->m_compressed_game_state_size = 0;
        buffer->m_status = _game_state_compressor_idle;
    }
}

// @address 0x1ac760 ?terminate@c_game_state_compressor_callback@@UAAXPBX@Z
void c_game_state_compressor_callback::terminate(const void *)
{
    if (game_state_globals.game_state_compressor.m_locked != 0) {
        game_state_compressor_unlock(&game_state_globals.game_state_compressor);
    }
}

// The image's three after-unlock procs in slot order (0x74b130..0x74b13c). March 2007's debug table
// holds only the first two; the third slot is the shared empty body at 0x5bec98, a proc compiled
// empty in release whose name did not survive.
// @address 0x76b168 after_save_procs
#if !defined(_XBOX) || defined(__clang__)
static void game_state_unlock_proc_empty(long)
{
}

extern "C" {
void (*after_save_procs[3])(long) =
{
    havok_load_from_game_state,
    object_broaphase_load_from_game_state,
    game_state_unlock_proc_empty
};
}
#endif
// @address 0x1a2178 ?unlock_resources_and_resume_render_thread@@YAXK@Z

// @address 0x1e66e8 game_state_call_after_save_procs
extern "C" void game_state_call_after_save_procs(long game_state_proc_flags)
{
    _InterlockedExchange(&g_game_state_locked.value, 0);
    long token = ::tag_resources_lock_game();
    for (short i = 0; (unsigned short)i < 3; ++i) {
        after_save_procs[i](game_state_proc_flags);
    }
    ::tag_resources_unlock_game(token);
    g_game_state_proc_globals.state.set(0);
    unlock_resources_and_resume_render_thread(g_game_state_proc_globals.thread_inlock_token);
}

// The image's four before-save procs in slot order (0x74b120..0x74b130); March 2007's
// game_state_procs.obj table holds the same four functions in the same order.
// @address 0x76b158 before_save_procs
extern "C" {
void (*before_save_procs[4])(long) =
{
    object_broaphase_save_to_game_state,
    havok_save_to_game_state,
    observer_initialize_before_saved_game,
    player_training_handle_saved_game
};
}

// @address 0x1e65f8 game_state_call_before_save_procs
extern "C" {
// @address 0x95690 D3DDevice_IsFencePending
// @address 0x1a4e20 D3DDevice_BlockOnFence
// @address 0x757664 g_game_state_render_fence
// @address 0x9907c0 g_optional_cache_globals
}

extern "C" void game_state_call_before_save_procs(int game_state_proc_flags)
{
    int fence;
    short current;
    short next;
    long token;
    g_game_state_proc_globals.thread_inlock_token = _internal_halt_render_thread_and_lock_resources("..\\saved_games\\game_state_procs.cpp", 219);
    fence = g_game_state_render_fence;
    D3DDevice_IsFencePending(fence);
    D3DDevice_BlockOnFence(fence);
    g_game_state_proc_globals.state.set(2);
    token = ::tag_resources_lock_game();
    next = 0;
    do {
        current = (short)next;
        before_save_procs[current](game_state_proc_flags);
        next = (short)(current + 1);
    } while ((unsigned short)next < 4);
    ::tag_resources_unlock_game(token);
    _InterlockedExchange(&g_game_state_locked.value, 1);
    if ((game_state_proc_flags & FLAG(_defer_writing_signature_bit)) == 0) {
        game_state_security_write_signature((unsigned char)(((unsigned int)game_state_proc_flags >> _use_insecure_signature_bit) & 1), 0);
    }
}

// @address 0x1fc030 optional_cache_initialize
extern "C" void optional_cache_initialize(void)
{
    g_optional_cache_globals.cache_backends[0] = &g_fallback_optional_cache;
    g_optional_cache_globals.active_cache_backend = 0;
    g_optional_cache_globals.active_cache_users[_optional_cache_user_cache_file_copying] = 0;
}

// @address 0x1fc058 optional_cache_memory_initialize
extern "C" void optional_cache_memory_initialize(e_map_memory_configuration map_configuration)
{
    s_optional_cache_user_memory_configuration descriptions[6];

    c_optional_cache_backend *handler = 0;
    if (map_configuration != _map_memory_configuration_main_menu && map_configuration != _map_memory_configuration_campaign_epilogue) {
        handler = g_optional_cache_globals.cache_backends[1];
    }
    if (handler == 0) {
        handler = g_optional_cache_globals.cache_backends[0];
    }
    g_optional_cache_globals.active_cache_backend = handler;

    for (long index = 0; index < 6; index++) {
        if (g_optional_cache_globals.cache_users[index].callback != 0) {
            g_optional_cache_globals.cache_users[index].callback->get_memory_configuration(map_configuration, &descriptions[index]);
        } else {
            descriptions[index].maximum_priority = _optional_cache_user_can_fail;
            descriptions[index].maximum_size = 0;
        }
    }

    g_optional_cache_globals.active_cache_backend->initialize(map_configuration, descriptions);
}

// @address 0x1fc108 optional_cache_terminate_allocations
extern "C" void optional_cache_terminate_allocations(void)
{
    for (long index = 0; index < 6; index++) {
        if (g_optional_cache_globals.active_cache_users[index >> 5] & (1 << (index & 31))) {
            g_optional_cache_globals.cache_users[index].callback->terminate(g_optional_cache_globals.cache_users[index].allocated_memory);
        }
    }
}

// @address 0x1fc180 optional_cache_memory_dispose
extern "C" void optional_cache_memory_dispose(void)
{
    optional_cache_terminate_allocations();
    c_optional_cache_backend *handler = g_optional_cache_globals.active_cache_backend;
    if (handler != 0) {
        handler->dispose();
        g_optional_cache_globals.active_cache_backend = 0;
    }
}

// @address 0x1fc1d8 _optional_cache_try_to_allocate
extern "C" void *_optional_cache_try_to_allocate(long index, long priority, long allocation_size, c_optional_cache_user_callback *listener)
{
    void *token = 0;
    c_optional_cache_backend *current = g_optional_cache_globals.active_cache_backend;
    if (current != 0) {
        token = current->try_to_allocate(index, priority, allocation_size, listener);
        if (token != 0) {
            s_optional_cache_user *entry = &g_optional_cache_globals.cache_users[index];
            entry->allocated_memory = token;
            entry->callback = listener;
            g_optional_cache_globals.active_cache_users[index >> 5] |= 1 << (index & 31);
        }
    }
    return token;
}

// @address 0x1fc270 ?_optional_cache_free@@YAXJPAX@Z
void _optional_cache_free(long index, void *pointer)
{
    g_optional_cache_globals.active_cache_backend->deallocate(index, pointer);
    g_optional_cache_globals.active_cache_users[index >> 5] &= ~(1 << (index & 31));
}


extern "C" {
// @address 0x9fe260 cache_file_copy_globals
// @address 0x77de98 g_cache_file_copy_optional_cache_callback
}

// @address 0x204b88 cache_file_copy_allocate_buffer
extern "C" void cache_file_copy_allocate_buffer(long desired_buffer_size)
{
    if (cache_file_copy_globals.buffer_size != desired_buffer_size) {
        cache_file_copy_release_buffer();
        char *buffer = static_cast<char *>(_optional_cache_try_to_allocate(_optional_cache_user_cache_file_copying, _optional_cache_user_can_fail, desired_buffer_size, &g_cache_file_copy_optional_cache_callback));
        cache_file_copy_globals.buffer = buffer;
        if (buffer != 0) {
            cache_file_copy_globals.buffer_size = desired_buffer_size;
        }
    }
}

// @address 0x233930 screenshots_loader_initialize
extern "C" void screenshots_loader_initialize(void)
{
    g_optional_cache_globals.cache_users[_optional_cache_user_screenshots].callback = &g_screenshots_optional_cache_callback;
}

// @address 0x233948 screenshots_loader_dispose
extern "C" void screenshots_loader_dispose(void)
{
    g_optional_cache_globals.cache_users[_optional_cache_user_screenshots].callback = 0;
}


extern "C" {
// @address 0x5a4060 atexit
}


extern "C" {
// @address 0x77de9c g_copy_decompressor
}

// @address 0x71de88 game_state_initialize_stream_state
extern "C" void game_state_initialize_stream_state(void)
{
    g_copy_decompressor.m_copy_bytes_progress.value = 0;
    g_copy_decompressor.m_copy_in_progress.value = 0;
    g_copy_decompressor.m_overlapped_result.done.value = 0;
    g_copy_decompressor.m_overlapped_result.done.set(0);
    g_copy_decompressor.m_copy_buffer.m_address = 0;
    g_copy_decompressor.m_copy_buffer.m_size = 0;
    atexit(game_state_dispose_stream_state);
}

// @address 0x721a98 game_state_dispose_stream_state
extern "C" void game_state_dispose_stream_state(void)
{
}

s_game_state_proc_globals g_game_state_proc_globals;
s_optional_cache_globals g_optional_cache_globals;



