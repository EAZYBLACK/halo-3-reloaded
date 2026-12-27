// blamlibxbox/game_state_xenon.obj: from the records 0x1d6308 0x1f3318 0x1f35f8 0x1f3730 0x1f3798 0x1f5428 0x1f5530 0x1f55f0 0x1f56e0 0x1f5bc0 0x707c88
// @flags /TP /O2 /Oc
// @address 0x205ac0 cached_map_file_read_header
// @address 0x206150 cache_map_file_nuke
#include "saved_games/game_state_xenon_externs.h"
#include "saved_games/game_state.h"
#include <ppcintrinsics.h>
#include <string.h>

#include "cache/cache_files.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cache/cache_file_mods.h"
#include "cache/cache_file_byte_swap.h"
#endif
#include "saved_games/game_state_xenon.h"
#include "cache/cache_files_windows.h"
#include "cseries/cseries.h"
#include "cseries/async.h"
#include "cseries/async_helpers.h"
#include "cseries/file_handle_types.h"
#include "cache/map_file_index_types.h"
#include "cseries/create_file_task_types.h"
#include "multithreading/synchronized_value.h"
#include "cache/cache_file_header.h"
#include "saved_games/game_state_memory_mapping_types.h"
#include "saved_games/game_state_xenon_types.h"
#include <new>
#include "cseries/async_completion.h"
#include "cseries/xdk_filetime.h"
#include "cache/cache_files_pending_load_types.h"
#include "cseries/crt_xdk.h"
#include "main/main_halt.h"
#include "networking/logic/network_storage_cache_services.h"
extern "C" bool levels_path_is_dlc(const char *path);
// @address 0x206080 ?cached_map_file_get_path@@YAXW4e_map_file_index@@PADI@Z

// @address 0x94f90 ?simple_yield_function@@YA_NPAVc_synchronized_long@@@Z
// @address 0x5b4d08 CompareFileTime
// @address 0x2037e8 ??0s_cache_file_table_of_contents@@QAA@XZ
s_cache_file_table_of_contents::s_cache_file_table_of_contents()
    : s_cache_file_table_of_contents_base(this)
{
}

// @address 0x9d0920 ?cache_file_table_of_contents@@3Us_cache_file_table_of_contents@@A
s_cache_file_table_of_contents cache_file_table_of_contents;

static __forceinline bool cached_map_file_is_runnable(long map_file_index)
{
    unsigned long mismatch_mask;
    bool result = true;
    if (!cached_map_file_dependencies_loaded(
            &cache_file_table_of_contents.cached_map_files[map_file_index].header, &mismatch_mask))
    {
#if !defined(_XBOX) || defined(__clang__)
        cache_file_mod_log(cache_file_table_of_contents.cached_map_files[map_file_index].header.name, "shared map timestamp mismatch");
#endif
        result = false;
    }
    return result;
}

// @address 0x203b00 cached_map_file_open_for_running_off_dvd
extern "C" bool cached_map_file_open_for_running_off_dvd(long map_file_index, const char *scenario_name)
{
    unsigned long start_time = GetTickCount();
    char clean_path[256];
    clean_path[0] = 0;
    bool success = false;
    s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[map_file_index];

    canonicalize_map_path(scenario_name, clean_path);
    // TU2: an external map's content package is mounted before the map is opened
    if (levels_path_is_dlc(clean_path))
        content_catalogue_open_dlc(clean_path, true);
#if !defined(_XBOX) || defined(__clang__)
    cache_file_mod_log(clean_path, "opening direct");
#endif
    if (cached_map_file_open((s_file_handle *)&file->handle, clean_path) && cached_map_file_read_header(map_file_index) &&
        cached_map_file_is_runnable(map_file_index))
    {
        char *file_path = &file->header.path[0];
        strncpy(file_path, clean_path, sizeof(clean_path));
        success = true;
        file_path[sizeof(clean_path) - 1] = 0;
    }
    else
    {
#if !defined(_XBOX) || defined(__clang__)
        cache_file_mod_log(clean_path, "could not open or validate map");
#endif
        cached_map_file_close(map_file_index);
    }
    if (success)
    {
        unsigned long elapsed = GetTickCount() - start_time;
    }
    return success;
}

// @address 0x203c58 cache_file_try_to_get_shared_resource_usage
extern "C" char *cache_file_try_to_get_shared_resource_usage(const char *dvd_path)
{
    char *result = NULL;
    long file_index = cached_map_files_find_map(dvd_path);
    if (cache_map_file_can_use_for_io(file_index))
    {
        s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[file_index];
        if (file->header.valid_shared_resource_usage)
            result = (char *)file->header.trailing_fields;
    }
    return result;
}

static __forceinline bool cached_map_file_index_valid(long file_index)
{
    return file_index >= 0 && file_index <= 14;
}

// @address 0x203cc0 cache_map_file_can_use_for_io
bool cache_map_file_can_use_for_io(long map_file_index)
{
    bool result = false;

    if (map_file_index != -1 && cached_map_file_index_valid(map_file_index))
    {
        if (cache_file_table_of_contents.cached_map_files[map_file_index].header.path[0])
        {
            if (map_file_index == cache_file_table_of_contents.open_map_file_index ||
                map_file_index == cache_file_table_of_contents.locked_map_file_index ||
                map_file_index == _first_ui_cached_map_file || map_file_index == _first_multiplayer_shared_cached_map_file || map_file_index == _first_single_player_shared_cached_map_file)
                result = true;
        }
    }
    return result;
}

// @address 0x9fe260 cache_file_copy_globals

// @address 0x2059b8 cache_files_individual_map_size
extern "C" long cache_files_individual_map_size(const char *map_name)
{
    long result = 0;
    long file_index = cached_map_files_find_map(map_name);
    if (file_index != -1 && cached_map_file_index_valid(file_index))
        result = cache_file_table_of_contents.cached_map_files[file_index].header.size;
    else if (cache_files_get_file_status(map_name) == _cache_file_loading &&
        cache_file_copy_globals.copy_state >= _cache_copy_state_find_free_map_and_clear_header)
        result = cache_file_copy_globals.source_file_size;
    return result;
}

bool cached_map_file_read_header(long map_file_index)
{
#if !defined(_XBOX) || defined(__clang__)
    c_synchronized_long done(0);
    c_synchronized_long bytes_read(0);
    s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[map_file_index];
    if (async_read_position(file->handle, file->buffer, sizeof(file->buffer), 0, _async_category_none,
            _async_priority_blocking_generic, &bytes_read, &done) == -1)
        return false;
#else
    bool success = false;
    c_synchronized_long done(0);
    c_synchronized_long bytes_read(0);
    char file_name[256];
    s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[map_file_index];

    cached_map_file_get_path((e_map_file_index)map_file_index, file_name, sizeof(file_name));
    async_read_position(file->handle, file->buffer, sizeof(file->buffer), 0, _async_category_none,
        _async_priority_blocking_generic, &bytes_read, &done);
#endif
    internal_async_yield_until_done(&done, simple_yield_function, false, false, 0, 0);
#if !defined(_XBOX) || defined(__clang__)
    if (bytes_read.peek() != sizeof(file->buffer))
        return false;
    // Convert a disk header once, even when the SDK supplied host-order fields.
    if (memcmp(file->buffer, "head", 4) == 0 && memcmp(&file->header.footer_signature, "foot", 4) == 0)
        cache_file_header_to_host(&file->header);
    // Check the actual source length for both retail and offline maps.
    {
        s_file_handle handle = { file->handle };
        c_synchronized_long size_done(0);
        unsigned long length = 0;
        if (async_get_file_size(handle, &length, _async_category_none,
                _async_priority_blocking_generic, &size_done) == -1)
            return false;
        internal_async_yield_until_done(&size_done, simple_yield_function, false, false, 0, 0);
        if (length == 0xffffffffu || length < (unsigned long)file->header.size)
        {
            cache_file_mod_log("direct read", "file shorter than declared size");
            return false;
        }
        return cache_file_header_verify(&file->header, "direct read", false);
    }
#else
    if (bytes_read.peek() == sizeof(file->buffer) &&
        ::cache_file_header_verify((s_cache_file_header const *)file->buffer, (char const *)(file_name), false))
        success = true;
    return success;
#endif
}

// @address 0x205b80 cached_map_file_dependencies_loaded
bool cached_map_file_dependencies_loaded(const s_cache_file_header *header, unsigned long *out_failed_maps)
{
    bool all_match = true;

    out_failed_maps[0] = 0;
    for (long slot = 0; slot < 3; slot++)
    {
        if (header->shared_map_usage & (1 << slot))
        {
            bool match = false;
            long file_index = -1;

            switch (slot)
            {
            case 0: file_index = 0; break;
            case 1: file_index = 1; break;
            case 2: file_index = 2; break;
            }

            if (cache_file_table_of_contents.cached_map_files[file_index].header.path[0] &&
                CompareFileTime(&cache_file_table_of_contents.cached_map_files[file_index].header.creation_date, &header->shared_creation_date[slot]) ==
                    0)
                match = true;
            if (!match)
            {
                all_match = false;
                out_failed_maps[slot >> 5] |= 1 << (slot & 31);
            }
        }
    }
    return all_match;
}

// @address 0x205c70 cached_map_files_find_map
long cached_map_files_find_map(const char *path)
{
    long result = -1;
    char clean_path[256];

    clean_path[0] = 0;
    canonicalize_map_path(path, clean_path);
    for (long file_index = 0; file_index < k_cached_map_files_count; file_index++)
    {
        if (csstricmp(clean_path, cache_file_table_of_contents.cached_map_files[file_index].header.path) == 0)
        {
            result = file_index;
            break;
        }
    }
    return result;
}

// 0x1f5bc0
extern "C" long cache_map_file_nuke(long map_file_index, long category, long priority, unsigned char *out_success_signal, void *out_nuke_signal)
{
    s_async_task task;
    s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[map_file_index];

    memset(file->buffer, 0, sizeof(file->buffer));
    task.write_file.handle = file->handle;
    task.write_file.count = sizeof(file->buffer);
    task.write_file.buffer = file->buffer;
    task.write_file.result = out_success_signal;
    return async_task_add_ex((e_async_priority)priority, &task, (e_async_category)category,
        (e_async_completion (*)(s_async_task *))async_nuke_file_callback, (c_synchronized_long *)out_nuke_signal, true);
}

// @address 0x96c50c g_game_state_async_file_state

// @address 0x1e6160 ?game_state_create_or_open_file@@YAXXZ
void game_state_create_or_open_file(void)
{
    char filename[256];
    s_create_file_task task;
    long file_index = 0;
    void **handle_ptr = g_game_state_async_file_state.file_handles;
    long done_value;
    do {
        c_synchronized_long done0(0);
        c_synchronized_long done1(0);
        csnzprintf(filename, sizeof(filename), "cache1:\\savegame%d.bin", file_index);
        memset(&task, 0, sizeof(task));
        strncpy(task.file_name, filename, sizeof(task.file_name));
        task.file_name[sizeof(task.file_name) - 1] = 0;
        task.access_mode = 0xc0000000;
        task.sharing_mode = 0;
        task.creation_flags = 4;
        task.file_attributes = 0;
        task.file = (s_file_handle *)handle_ptr;
        task.create_directories = false;
        async_task_add_ex(_async_priority_blocking_generic, (s_async_task *)&task,
            _async_category_saved_games, async_create_file_callback, &done0, true);
        internal_async_yield_until_done(&done0, simple_yield_function, false, false, 0, 0);
        bool file_open = (*handle_ptr != NULL) && (*handle_ptr != (void *)-1);
        if (file_open) {
            async_set_file_size(*(s_file_handle *)handle_ptr, 0x7e0000, _async_category_saved_games,
                _async_priority_blocking_generic, &done1, &done0);
            internal_async_yield_until_done(&done0, simple_yield_function, false, false, 0, 0);
        }
        done_value = done1.peek();
        if (done_value != 1)
            main_halt_and_display_errors();
        file_index++;
        handle_ptr++;
    } while (file_index < 2);
    g_game_state_async_file_state.slot_valid[2] = done_value;
}
