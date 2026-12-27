// blamlibxbox/cache_files_windows.obj: from the records 0x81ac8 0x81c70 0x81dc8 0x81e90 0x81f88 0x84310 0x1b3790 0x1f3018 0x1f31c0 0x1f3228 0x1f33e8 0x1f3500 0x1f36d8 0x1f3828 0x1f38b8 0x1f39b8 0x1f3a00 0x1f3b00 0x1f3bf8 0x1f3df8 0x1f43d0 0x1f4460 0x1f44c8 0x1f4530 0x1f4698 0x1f46e8 0x1f4778 0x1f5280 0x1f5390 0x1f54c8 0x1f5750 0x1f5828 0x1f5970 0x1f5aa0 0x1f5af0 0x1f5c40 0x1f5ca8 0x1f5d50 0x70b8c0 0x1f4848
#include "cache/cache_files_windows_async.h"
#include "cache/cache_file_codec_work.h"
#include "cache/cache_file_byte_swap.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cache/cache_file_lifecycle.h"
#endif
#include "memory/basic_buffer.h"
#include "memory/tls_globals.h"
#include "main/global_preferences_scope_lock.h"
#include "tag_files/file_open_disposition_types.h"
#include "tag_files/files_windows_types.h"
#include <xtl.h>
#include "multithreading/thread_tls.h"
#include <string.h>
#include <ppcintrinsics.h>
#include "memory/static_arrays.h"
#include "multithreading/synchronization.h"
#include "cache/cache_files.h"
#include "cache/cache_file_header.h"
#include "cache/cache_files_windows.h"
#include "tag_files/files_windows_globals.h"
#include "saved_games/game_state_procs.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "saved_games/game_state_xenon.h"
#include "cseries/cseries.h"
#include "cseries/async.h"
#include "cseries/async_queue.h"
#include "cseries/file_handle_types.h"
#include "cache/map_file_index_types.h"
#include "cache/cache_file_progress_types.h"
#include "cseries/create_file_task_types.h"
#include "multithreading/threads.h"
#include "main/game_preferences_types.h"
#include "main/global_preferences_scope_lock_inlines.h"
#include "main/game_preferences_inlines.h"
#include "cseries/async_globals.h"
#include "multithreading/synchronization_types.h"
#include "cseries/async_helpers.h"
#include "cseries/language_types.h"
#include "cseries/language.h"
#include "shell/utility_drive.h"
#include "math/real_constant_pool_access.h"
#include "saved_games/game_state_procs_externs.h"
#include "multithreading/synchronized_value.h"
#include "saved_games/game_state_xenon_types.h"
#include "cache/cache_files_pending_load_types.h"
#include "cache/cache_files_windows_paths.h"
#include "memory/lruv_cache_internal.h"
#include "cache/cache_files_windows_dependencies.h"
#include "cseries/async_block.h"
#include "cache/indirect_cache_file_reader_types.h"
#include "cache/cache_file_bulk_reader.h"
#include "cseries/async_file_requests.h"
#include "cseries/async_io_error.h"
#include "saved_games/game_state_procs_types.h"
#include "networking/logic/network_storage_cache_services.h"
#include "main/loading.h"
#include "main/levels.h"
#include "shell/shell.h"
#include "multithreading/registered_thread_types.h"

// @flags /TP /O2 /Oc
// @address 0x7fc254 g_last_io_error
// @address 0x8c3f05 g_utility_drive_mounted
// @address 0x94310 ?cache_file_block_until_not_busy@@YAXXZ
// @address 0x206030 ?cached_map_file_get_size@@YAKW4e_map_file_index@@@Z

enum e_map_file_index;


// 0x1b3790
struct tag_header;
struct s_cache_files_windows_load_status
{
    // Runtime manager prefix: nine interface vptrs, header, gestalt, and zone state.
    const void *interface_vtables[9];
    tag_header *header;
    long file_index;
    struct {
        unsigned char flags;
        unsigned long mask4;
        unsigned long mask8;
        unsigned long maskc;
        unsigned long mask10;
        unsigned long mask14;
        unsigned long mask18;
        unsigned long mask1c;
    } active_state;
    long zone_state_index;
    long zone_name_index;
    long map_name_index;
    c_static_string<256> map_name;
    long progress;
    c_static_string<256> displayed_name;
};
typedef char cache_load_status_file_offset[(sizeof(void *) != 4 || ((offsetof(s_cache_files_windows_load_status, file_index) == 0x28))) ? 1 : -1];
typedef char cache_load_status_name_offset[(sizeof(void *) != 4 || ((offsetof(s_cache_files_windows_load_status, map_name) == 0x58))) ? 1 : -1];
typedef char cache_load_status_progress_offset[(sizeof(void *) != 4 || ((offsetof(s_cache_files_windows_load_status, progress) == 0x158))) ? 1 : -1];
typedef char cache_load_status_display_offset[(sizeof(void *) != 4 || ((offsetof(s_cache_files_windows_load_status, displayed_name) == 0x15c))) ? 1 : -1];


// 0x1f39b8


typedef char cache_preferences_language_offset[
    (sizeof(void *) != 4 || ((offsetof(s_global_preferences_internals_type, current) +
        offsetof(s_global_preferences, data) + offsetof(s_global_preferences_data, last_language) == 0x24))) ? 1 : -1];
typedef char cache_preferences_build_offset[
    (sizeof(void *) != 4 || ((offsetof(s_global_preferences_internals_type, current) +
        offsetof(s_global_preferences, data) + offsetof(s_global_preferences_data, build_number) == 0x34))) ? 1 : -1];


struct s_async_close_file_task : s_async_task
{
    __forceinline s_async_close_file_task() {}
};

enum e_cache_file_shared_file_type
{
    _shared_file_mainmenu = 0,
    _shared_file_multiplayer = 1,
    _shared_file_campaign = 2
};

struct s_cache_files_windows_copy_task : s_async_task
{
    __forceinline s_cache_files_windows_copy_task() {}
};

struct s_cache_files_windows_write_header_task : s_async_task
{
    __forceinline s_cache_files_windows_write_header_task() {}
};

struct s_cache_files_windows_create_task : s_create_file_task
{
    __forceinline s_cache_files_windows_create_task() {}
};

static __forceinline s_file_handle cache_files_windows_handle_from_slot(void *handle)
{
    s_file_handle file;
    file.handle = handle;
    return file;
}

static __forceinline bool async_category_in_queue(long category)
{
bool result=false;
c_synchronization_handle *mutex=&g_synch_globals.mutex[k_mutex_async_work_list];
internal_mutex_take(k_mutex_async_work_list);
for(s_async_queue_element *task=async_globals.work_list;task;task=task->next) {
if(task->category==category) { result=true; break; }
}
_InterlockedDecrement(&mutex->lock_count.value);
ReleaseMutex(mutex->handle);
return result;
}

void cache_file_block_until_not_busy()
{
long categories[]={_async_category_cache_misc,_async_category_cache_file_texture,_async_category_cache_file_geometry,_async_category_cache_file_sound,_async_category_cache_file_animation};
for(unsigned long i=0;i<5;i++)
while(async_category_in_queue(categories[i])) SwitchToThread();
}


// @address 0x1c3770 cache_file_tag_resource_runtime_manager_start_prefetching_map
extern "C" void cache_file_tag_resource_runtime_manager_start_prefetching_map(s_cache_files_windows_load_status *status, short campaign_insertion_point_index, const char *map_name)
{
    if (status->file_index != -1) {
        c_static_string<256> name;
        name.m_string[0] = 0;
        canonicalize_map_path(map_name, &name);
        if (strncmp(status->map_name.m_string, name.m_string, 256) != 0 || status->progress != campaign_insertion_point_index) {
            status->progress = campaign_insertion_point_index;
            status->displayed_name = name;
        }
    }
}


// 0x1f31c0

// @address 0x203690 ?finish@c_cache_file_copy_fake_decompressor@@UAA_NPAV?$c_basic_buffer@X@@@Z
bool c_cache_file_copy_fake_decompressor::finish(c_basic_buffer<void> *out_decompressed_buffer)
{
  bool done = check_for_doneness();
  while (!done) {
    done = check_for_doneness();
  }
  out_decompressed_buffer->m_address = 0;
  out_decompressed_buffer->m_size = 0;
  return m_running_success;
}

// @address 0x2036f8 ?check_for_doneness@c_cache_file_copy_fake_decompressor@@QAA_NXZ
bool c_cache_file_copy_fake_decompressor::check_for_doneness()
{
  if (m_copy_in_progress.peek() != 0) {
    if (m_overlapped_result.done.peek() == 0)
      SleepEx(0,1);
    if (m_overlapped_result.done.peek() != 0) {
      m_copy_in_progress.set(0);
#if !defined(_XBOX) || defined(__clang__)
      // Resume offsets and the running checksum must cover the same complete writes.
      if (m_overlapped_result.error_code != 0 || m_overlapped_result.bytes_transferred != m_overlapped_result.bytes_requested)
        m_running_success = false;
      else {
        __lwsync();
        _InterlockedExchangeAdd(&m_copy_bytes_progress.value, m_overlapped_result.bytes_requested);
      }
#else
      if ((unsigned long)m_overlapped_result.error_code == 0) {
        long size=m_overlapped_result.bytes_transferred;
        m_running_success &= ((size - m_overlapped_result.bytes_requested) == 0);
        __lwsync();
        _InterlockedExchangeAdd(&m_copy_bytes_progress.value,size);
      }
#endif
    }
  }
  return m_copy_in_progress.peek() == 0;
}

// 0x1f36d8

static __forceinline bool cache_files_windows_valid_index(long index)
{
    return index >= 0 && index < 15;
}

// @address 0x203c00 cache_file_is_ready
extern "C" bool cache_file_is_ready(const char *dvd_path)
{
    bool result = false;
    long index = cached_map_files_find_map(dvd_path);
    if (index != -1 && cache_files_windows_valid_index(index))
    {
        result = true;
    }
    return result;
}


// @address 0x203d50 cache_file_read_ex
extern "C" long cache_file_read_ex(long index, long offset, long size, void *buffer,
#if !defined(_XBOX) || defined(__clang__)
    c_synchronized_long *bytes_read, c_synchronized_long *done, long category, long priority)
#else
    c_synchronized_long *bytes_read, c_synchronized_long *done)
#endif
{
    long file_offset = cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].header.map_file_offsets[index];
    void *file_handle = cache_file_table_of_contents.cached_map_files[cache_file_table_of_contents.open_map_file_index].handle;
    long result = -1;
    if (file_offset != -1) {
#if !defined(_XBOX) || defined(__clang__)
        result = async_read_position(file_handle, buffer, size, file_offset + offset, category, priority, bytes_read, done);
#else
        result = async_read_position(file_handle, buffer, size, file_offset + offset, 2, 9, bytes_read, done);
#endif
    }
    return result;
}



// @address 0x203de0 ?cached_map_files_delete@@YAXW4e_map_file_index@@0@Z
void cached_map_files_delete(enum e_map_file_index start_map_file_index, enum e_map_file_index final_map_file_index)
{
#if !defined(_XBOX) || defined(__clang__)
    // PC maps are read in place. Leave old slots alone even on a language change.
    (void)start_map_file_index;
    (void)final_map_file_index;
#else
bool deleted=false;
int index=((int)start_map_file_index);
if(index<((int)final_map_file_index)) {
const char *cache0="cache0:\\";
const char *cache1="cache1:\\";
const char *format="%scache%03d%s";
const char *extension=".map";
char path[256];
do {
csnzprintf(path,256,format,cache0,index,extension);
deleted=DeleteFileA(path)!=0||deleted;
csnzprintf(path,256,format,cache1,index,extension);
deleted=DeleteFileA(path)!=0||deleted;
++index;
} while(index<((int)final_map_file_index));
}
SetLastError(0);
if(deleted&&g_utility_drive_mounted!=0) {
XFlushUtilityDrive();
}
return;
#endif
}

// @address 0x8c3f07 g_cache_files_globals


#if !defined(_XBOX) || defined(__clang__)
unsigned char g_cache_files_enabled;
bool g_cache_file_should_read_from_maps_directory;
#endif

// @address 0x203ee0 cache_files_running_off_dvd
extern "C" bool cache_files_running_off_dvd()
{
    return CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
}


static __forceinline unsigned char cache_files_requests_blocked(void)
{
    return !(!((g_thread_system_initialized.value == 0)) && ((get_current_thread_index() != k_thread_async_io)));
}

static __forceinline int cache_files_thread_language_get(void)
{
    int language;
    unsigned char blocked;
    int result;
    result = -1;
    blocked = cache_files_requests_blocked();
    if (blocked == 0)
    {
        c_global_preferences_scope_lock lock;
        language = global_preferences_thread_storage()->current.data.last_language;
        result = language;
    }
    return result;
}

static __forceinline void cache_files_thread_language_set(long language)
{
    s_global_preferences_internals_type *prefs;
    unsigned char blocked;
    blocked = cache_files_requests_blocked();
    if (blocked == 0)
    {
        c_global_preferences_scope_lock lock;
        prefs = global_preferences_thread_storage();
        prefs->current.data.last_language = language;
        prefs->dirty = 1;
    }
    return;
}

// @address 0x203f28 cache_files_delete_if_language_has_changed
void cache_files_delete_if_language_has_changed(void)
{
    int language;
    if (g_current_language == -1) {
        g_current_language = ::get_e_language_from_xbox_language(XTLGetLanguage());
    }
    language = g_current_language;
    if (cache_files_thread_language_get() != language) {
        ::cached_map_files_delete(_first_ui_cached_map_file, k_cached_map_files_count);
        cache_files_thread_language_set(language);
    }
}

// @address 0x204028 cache_files_delete_if_build_number_has_changed
void cache_files_delete_if_build_number_has_changed(void)
{
    int build_number;
    unsigned char blocked = cache_files_requests_blocked();
    if ((((unsigned char)blocked) == 0)) {
        {
            c_global_preferences_scope_lock lock;
            build_number = global_preferences_thread_storage()->current.data.build_number;
        }
        if (build_number == 12070)
            return;
    }
    // TU2: the caches are kept when this build is in the compatible build list. It always is (entry 0),
    // so in practice TU2 never wipes the cached maps on a build change.
    bool compatible = false;
    for (unsigned long index = 0; index < NUMBEROF(k_compatible_builds.entries); index++) {
        if (k_compatible_builds.entries[index].build_number == 12070) {
            compatible = true;
            break;
        }
    }
    if (compatible)
        return;
    ::cached_map_files_delete(_first_ui_cached_map_file, k_cached_map_files_count);
    blocked = cache_files_requests_blocked();
    if ((((unsigned char)blocked) == 0)) {
        c_global_preferences_scope_lock lock;
        s_global_preferences_internals_type *prefs = global_preferences_thread_storage();
        prefs->current.data.build_number = 12070;
        prefs->dirty = 1;
    }
}


extern "C" {
s_cache_file_copy_globals cache_file_copy_globals;
}

#if !defined(_XBOX) || defined(__clang__)
static bool g_cache_files_stopping;
#endif

// @address 0x204930 cache_files_copy_stop
extern "C" void cache_files_copy_stop(const char *map_name)
{
    long status = cache_files_get_file_status(map_name);
    if (status == _cache_file_loading || status == _cache_file_pending)
    {
        if (map_names_are_equal(map_name, cache_file_copy_globals.current_request.map_name.m_string))
        {
            cache_files_copy_halt();
        }
        else if (map_names_are_equal(map_name, cache_file_copy_globals.pending_request.map_name.m_string))
        {
            cache_file_copy_globals.pending_request.action = _cache_file_load_action_precache_level;
        }
    }
}

// @address 0x2049c0 cache_files_get_current_load_action
extern "C" long cache_files_get_current_load_action(const char *map_name)
{
    long result = -1;
    c_static_string<256> path_name;
    path_name.m_string[0] = 0;
    canonicalize_map_path(map_name, &path_name);
    c_static_string<256> current_name;
    current_name.m_string[0] = 0;
    canonicalize_map_path(cache_file_copy_globals.copying_map_file_path.m_string, &current_name);
    if (::csstricmp((char const *)(path_name.m_string), (char const *)(current_name.m_string)) == 0)
        result = cache_file_copy_globals.current_request.action;
    return result;
}

// @address 0x204a28 cache_files_get_pending_load_action
extern "C" long cache_files_get_pending_load_action(const char *map_name)
{
    long result = -1;
    c_static_string<256> path_name;
    path_name.m_string[0] = 0;
    canonicalize_map_path(map_name, &path_name);
    c_static_string<256> cached_name;
    cached_name.m_string[0] = 0;
    canonicalize_map_path(cache_file_copy_globals.pending_request.map_name.m_string, &cached_name);
    if (::csstricmp((char const *)(path_name.m_string), (char const *)(cached_name.m_string)) == 0)
        result = cache_file_copy_globals.pending_request.action;
    return result;
}

// @address 0x204a90 ?get_memory_configuration@c_cache_file_copy_optional_cache_callback@@UAAXW4e_map_memory_configuration@@PAUs_optional_cache_user_memory_configuration@@@Z
void c_cache_file_copy_optional_cache_callback::get_memory_configuration(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *out_memory_configuration)
{
    if (map_configuration == _map_memory_configuration_main_menu) {
        out_memory_configuration->maximum_priority = _optional_cache_user_cant_fail_nonblocking;
        out_memory_configuration->maximum_size = 0x100000;
        return;
    }
    bool known = map_configuration == _map_memory_configuration_campaign || map_configuration == _map_memory_configuration_campaign_saved_film || map_configuration == _map_memory_configuration_campaign_epilogue;
    if (known) {
        out_memory_configuration->maximum_priority = _optional_cache_user_cant_fail_nonblocking;
        out_memory_configuration->maximum_size = 0x40000;
        return;
    }
    out_memory_configuration->maximum_priority = _optional_cache_user_can_fail;
    out_memory_configuration->maximum_size = 0;
}

// @address 0x77de98 g_cache_file_copy_optional_cache_callback
// PC build only: on Xbox update() is the shared empty body at 0x5bec98 and the image holds
// the object's vtable word (0x3d560).
#if !defined(_XBOX) || defined(__clang__)
void c_cache_file_copy_optional_cache_callback::idle(const void *)
{
}

c_cache_file_copy_optional_cache_callback g_cache_file_copy_optional_cache_callback;
#endif

// @address 0x204bf8 cache_file_copy_release_buffer
extern "C" void cache_file_copy_release_buffer()
{
    if (cache_file_copy_globals.buffer != 0) {
        ::_optional_cache_free(_optional_cache_user_cache_file_copying, cache_file_copy_globals.buffer);
        cache_file_copy_globals.buffer = 0;
        cache_file_copy_globals.buffer_size = 0;
    }
}

// @address 0x204c48 ?find_failed_map@@YAPAUs_failed_map@@PBD@Z

s_failed_map *find_failed_map(const char *map_name)
{
s_failed_map *result=0;
c_static_string<256> canonical_path;
canonicalize_map_path(map_name,&canonical_path);
for(unsigned long i=0;i<8;i++) {
s_failed_map *failed_map=&cache_file_table_of_contents.failed_maps[i];
if(strcmp(canonical_path.m_string,failed_map->map_name.m_string)==0) { result=failed_map; break; }
}
return result;
}


// @address 0x204cd8 ?cache_file_map_has_failed@@YAXPBDJ@Z
void cache_file_map_has_failed(const char *map_name, long load_action)
{
    c_static_string<256> canonical_path;
    canonical_path.m_string[0] = 0;
    canonicalize_map_path(map_name, &canonical_path);

    s_failed_map *failed_map = find_failed_map(canonical_path.m_string);
    if (!failed_map)
    {
        unsigned long offset = 0;
        s_failed_map *candidate = cache_file_table_of_contents.failed_maps;
        do
        {
            if (candidate->map_name.m_string[0] == 0)
            {
                failed_map = candidate;
                break;
            }
            if (!failed_map || candidate->time_in_milliseconds < failed_map->time_in_milliseconds)
            {
                failed_map = candidate;
            }
            offset += sizeof(s_failed_map);
            candidate++;
        } while (offset < sizeof(cache_file_table_of_contents.failed_maps));

        if (!failed_map)
            return;

        failed_map->map_name = canonical_path;
        failed_map->count = 0;
    }

    failed_map->time_in_milliseconds = GetTickCount();
    failed_map->count++;
    find_failed_map(map_name);
}

// @address 0x77de9c g_copy_decompressor
// PC build only: on Xbox begin() is the shared ICF body at 0x42d380 (li r3,1; blr: returns true) and game_state_procs
// constructs the object.
#if !defined(_XBOX) || defined(__clang__)
bool c_cache_file_copy_fake_decompressor::begin(c_basic_buffer<void> output_buffer)
{
    return true;
}

c_cache_file_copy_fake_decompressor g_copy_decompressor;
#endif


// @address 0x205810 cache_files_copy_in_progress_internal
extern "C" bool cache_files_copy_in_progress_internal(float *out_progress)
{
    bool result = false;
    float progress = 0.0f;
    if (cache_file_copy_globals.copy_state != _cache_copy_state_idle) {
        if (cache_file_copy_globals.copy_state < _cache_copy_state_finish_copy_from_thread) {
            progress = 0.0f;
        } else {
            if (g_copy_decompressor.m_overall_copy_in_progress) {
                unsigned long done = g_copy_decompressor.m_copy_bytes_progress.value;
                __lwsync();

                progress = (float)done / (float)cache_file_copy_globals.source_file_size;
            } else if (cache_file_copy_globals.copy_state > _cache_copy_state_verify_copy_map_data) {
                progress = 1.0f;
            } else if (cache_file_copy_globals.source_file_size != 0) {
                progress = (float)cache_file_copy_globals.total_copy_bytes_transferred / (float)cache_file_copy_globals.source_file_size;
            }
        }
        result = true;
    } else {
        if (cache_file_copy_globals.pending_request.map_name.m_string[0] != 0)
            result = true;
        progress = 0.0f;
    }
    progress = MIN(MAX(progress, 0.0f), 1.0f);
    if (out_progress)
        *out_progress = progress;
    return result;
}

// 0x1f5390
/* __real@3f800000 (a literal pool owned by another object): 1.0f at [0] */

// @address 0x205920 cache_files_individual_map_progress
extern "C" float cache_files_individual_map_progress(const char *map_name)
{
    float result = real_constant_pool_zero();
    float progress = real_constant_pool_zero();
    long status = cache_files_get_file_status(map_name);
    if (status == _cache_file_loaded) {
        result = real_constant_pool_one();
    } else if (status == _cache_file_loading && map_names_are_equal(cache_file_copy_globals.copying_map_file_path.m_string, map_name)) {
        cache_files_copy_in_progress_internal(&progress);
        result = progress;
    }
    return result;
}

// @address 0x205a58 cache_files_copy_halt
void cache_files_copy_halt(void)
{
    long countdown = cache_file_copy_globals.copy_state;
    if (countdown == _cache_copy_state_idle)
        return;
    unsigned char at_limit = (countdown >= _cache_copy_state_halt);
    if (at_limit != 0)
        return;
    __lwsync();
    _InterlockedExchange(&cache_file_copy_globals.copy_abort_signal.value, 1);
    cache_file_copy_globals.finish_reason = _cache_copy_finish_reason_canceled;
    cache_file_copy_globals.copy_state = _cache_copy_state_halt;
}


static __forceinline void cache_files_windows_current_file_time(s_file_last_modification_date *date)
{
FILETIME time;
GetSystemTimeAsFileTime(&time);
memcpy(date, &time, sizeof(*date));
}

static __forceinline s_cached_map_file *cached_map_file_get(long map_file_index)
{
s_cached_map_file *result=&cache_file_table_of_contents.cached_map_files[map_file_index];
return result;
}


// @address 0x205ce0 new_slot_is_better_fit
extern "C" bool new_slot_is_better_fit(long current_slot_index,long new_slot_index)
{
bool result=false;
s_file_last_modification_date current_date;
cache_files_windows_current_file_time(&current_date);
if(current_slot_index==-1) result=true;
else if(new_slot_index==-1) result=false;
else {
s_cached_map_file *best=cached_map_file_get(current_slot_index);
s_cached_map_file *next=cached_map_file_get(new_slot_index);
if(CompareFileTime((const FILETIME *)&best->header.slot_modification_date, (const FILETIME *)&current_date)>0) result=false;
else if(CompareFileTime((const FILETIME *)&next->header.slot_modification_date, (const FILETIME *)&current_date)>0) result=true;
else if ((unsigned long)::cached_map_file_get_size((e_map_file_index)current_slot_index) <
    (unsigned long)::cached_map_file_get_size((e_map_file_index)new_slot_index)) result = true;
else if(CompareFileTime((const FILETIME *)&next->header.slot_modification_date, (const FILETIME *)&best->header.slot_modification_date)<0) result=true;
}
return result;
}

// cache_files_running_off_dvd as inlined here: maps are read straight from the disc.
static __forceinline bool cache_files_windows_running_off_dvd()
{
    bool enabled = CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
    return enabled;
}

// @address 0x205db8 ?cached_map_files_find_free_map@@YA?AW4e_map_file_index@@JF@Z
enum e_map_file_index cached_map_files_find_free_map(long size, short scenario_type)
{
    long best = -1;
    long first, last;
    switch (scenario_type) {
    case _scenario_type_multiplayer_shared: first = 1; last = 1; break;
    case _scenario_type_single_player_shared: first = 2; last = 2; break;
    case _scenario_type_multiplayer: first = 3; last = 12; break;
    case _scenario_type_solo: first = 13; last = 14; break;
    case _scenario_type_main_menu: first = 0; last = 0; break;
    // match: 0x205db8: without it the type switch gains cmplwi r11,4 / bgt to a default that spills first and last to the stack
    default: __assume(0);
    }
    for (long index = first; index <= last; ++index) {
        if (cache_file_table_of_contents.open_map_file_index != index && cache_file_table_of_contents.locked_map_file_index != index) {
            if (::cached_map_file_get_size((e_map_file_index)index) >= (unsigned long)size && new_slot_is_better_fit(best,
        index)) best = index;
        }
    }
    if (cache_files_windows_running_off_dvd()) cached_map_file_close(best);
    return (e_map_file_index)best;
}


// @address 0x77dee0 g_cache_file_io_arena

// 0x1f3bf8


static __forceinline bool cache_files_windows_file_handle_valid(void *file_handle)
{
    return file_handle != 0 && file_handle != (void *)-1;
}

// @address 0x204160 cached_map_file_open
extern "C" bool cached_map_file_open(s_cached_map_file *map_file, const char *path)
{
#if !defined(_XBOX) || defined(__clang__)
    // A reused record can still contain the previous map's arena slot.
    map_file->bulk_read_handle = -1;
    map_file->overlapped_handle = (void *)-1;
#endif
    bool result = false;
    unsigned long access = cache_files_windows_running_off_dvd() ? 1 : 11;
    e_file_open_disposition disposition = (e_file_open_disposition)(cache_files_windows_running_off_dvd() ? _open_disposition_open_existing : _open_disposition_open_always);
    unsigned long attributes = cache_files_windows_running_off_dvd() ? 1 : 17;
    c_synchronized_long done(0);
    s_create_file_task task;
    async_create_file(path, access, disposition, attributes, _async_category_none,
            _async_priority_blocking_generic, (s_file_handle
        *)&map_file->handle, &task);
    while (async_create_file_callback((s_async_task *)&task) != _async_completion_done)
        ;
    if (cache_files_windows_file_handle_valid((void *)map_file->handle))
    {
        for (long file_index = 31; file_index >= 0; file_index--)
        {
            if (!g_cache_file_io_arena.valid_files.test(file_index))
            {
                if (asynchronous_io_arena_open_file(&g_cache_file_io_arena, file_index, 0, path))
                    map_file->bulk_read_handle = file_index;
                break;
            }
        }
#if !defined(_XBOX) || defined(__clang__)
        if (map_file->bulk_read_handle == -1)
        {
            CloseHandle(map_file->handle);
            map_file->handle = (void *)-1;
            return false;
        }
#endif
        async_create_file(path, access, _open_disposition_open_existing, attributes | 8, _async_category_none,
            _async_priority_blocking_generic,
            (s_file_handle *)&map_file->overlapped_handle, &task);
        while (async_create_file_callback((s_async_task *)&task) != _async_completion_done)
            ;
#if !defined(_XBOX) || defined(__clang__)
        // The create task is done even when the underlying open failed.
        if (!cache_files_windows_file_handle_valid(map_file->overlapped_handle))
        {
            g_cache_file_io_arena.close_file(map_file->bulk_read_handle);
            map_file->bulk_read_handle = -1;
            CloseHandle(map_file->handle);
            map_file->handle = (void *)-1;
            return false;
        }
#endif
        result = true;
    }
    return result;
}

// match: 0x205f00: out-of-line memset keeps the file handle in r30 across the call (also 0x1f4848); the intrinsic reloads it into r11 after the zeroing stores
#pragma function(memset)
static __forceinline long cache_files_windows_async_close_file(
    void *file_handle, e_async_category category, e_async_priority priority, c_synchronized_long *done)
{
    s_async_close_file_task task;
    memset(&task, 0, sizeof(task));
    task.flush_file.handle = file_handle;
    return async_task_add_ex(priority, &task, category, close_file_callback, done, true);
}

// @address 0x205f00 cached_map_file_close
extern "C" void cached_map_file_close(long map_file_index)
{
    s_cached_map_file *file = cached_map_file_get(map_file_index);
#if !defined(_XBOX) || defined(__clang__)
    // Closing can yield to idle callbacks. Detach first so a nested close
    // cannot retire this slot twice or clear a newly opened map's header.
    void *handle = file->handle;
    void *overlapped = file->overlapped_handle;
    long slot = file->bulk_read_handle;
    file->handle = file->overlapped_handle = (void *)-1;
    file->bulk_read_handle = -1;
    memset(&file->header, 0, sizeof(file->header));
    if (cache_files_windows_file_handle_valid(handle))
    {
        g_cache_file_io_arena.close_file(slot);
        c_synchronized_long done(0);
        cache_files_windows_async_close_file(handle, _async_category_none,
            _async_priority_blocking_generic, &done);
        internal_async_yield_until_done(&done, simple_yield_function, 0, 0, 0, 0);
    }
    if (cache_files_windows_file_handle_valid(overlapped) && overlapped != handle)
    {
        c_synchronized_long done(0);
        cache_files_windows_async_close_file(overlapped, _async_category_none,
            _async_priority_blocking_generic, &done);
        internal_async_yield_until_done(&done, simple_yield_function, 0, 0, 0, 0);
    }
#else
    if (cache_files_windows_file_handle_valid((void *)file->handle))
    {
        c_synchronized_long done(0);
        cache_files_windows_async_close_file(file->handle, _async_category_none,
            _async_priority_blocking_generic, &done);
        internal_async_yield_until_done(&done, simple_yield_function, 0, 0, 0, 0);
        file->handle = (void *)-1;
        g_cache_file_io_arena.close_file(file->bulk_read_handle);
        cache_files_windows_async_close_file(file->overlapped_handle, _async_category_none,
            _async_priority_blocking_generic, &done);
        internal_async_yield_until_done(&done, simple_yield_function, 0, 0, 0, 0);
        file->overlapped_handle = (void *)-1;
    }
    memset(&file->header, 0, sizeof(file->header));
#endif
}


static __forceinline const s_map_file_table *find_map_file_table_entry(long map_file_index)
{
  const s_map_file_table *result = 0;
  for (unsigned long i = 0; i < 5; i++) {
    const s_map_file_table *range = &g_map_file_table[i];
    if (map_file_index >= range->map_file_index_start && map_file_index <= range->map_file_index_end) {
      result = range;
      break;
    }
  }
  return result;
}

unsigned long cached_map_file_get_size(enum e_map_file_index map_file_index)
{
  long result = 0;
  const s_map_file_table *range = find_map_file_table_entry(((long)map_file_index));
  if (range)
    result = range->size;
  return (unsigned long)(result);
}

// @address 0x206080 ?cached_map_file_get_path@@YAXW4e_map_file_index@@PADI@Z

static __forceinline const char *cached_map_file_get_directory(e_map_file_index index)
{
    const char *directory = 0;
    if ((unsigned long)index <= 9)
        directory = "cache0:\\";
    else if ((unsigned long)(index - 10) <= 4)
        directory = "cache1:\\";
    return directory;
}

void cached_map_file_get_path(e_map_file_index map_file_index, char *path, unsigned int count)
{
    // match: 0x206080: strncpy gets li r5,256 and the terminator is stb 0xff(path); without it size stays in r29 and path+size-1 is computed
    __assume(count == 256);
    const s_map_file_table *range = find_map_file_table_entry(map_file_index);
    strncpy(path, "", count);
    path[count - 1] = 0;
    if (range)
        csnzprintf(path, count, "%scache%03d%s", cached_map_file_get_directory(map_file_index), map_file_index, ".map");
}

// 0x1f5c40


// @address 0x2061d0 copy_and_strip_suffix
extern "C" void copy_and_strip_suffix(const char *source, char *destination)
{
    int length = strcspn(source, ".");
    unsigned int count = length + 1;
    if (count < 256)
        count = length + 1;
    else
        count = 256;
    strncpy(destination, source, count);
    destination[count - 1] = 0;
    ::csstrnlwr((char *)(destination), 256);
}

// @address 0x91f88 levels_path_is_dlc
extern "C" bool levels_path_is_dlc(const char *path)
{
    return strstr(path, ":\\") != NULL && strstr(path, cache_files_map_directory()) == NULL;
}

// @address 0x206238 canonicalize_map_path
extern "C" void canonicalize_map_path(const char *source, c_static_string<256> *out_destination)
{
    char clean_path[256];
    char clean_name[256];
    const char *name;
    const char *last;

    if (levels_path_is_dlc(source)) {
        // TU2: a map redirected into a map pack keeps its own (map directory) name as its canonical path
        char unredirected_path[256];
        unredirected_path[0] = 0;
        levels_path_find_dlc_level_datum(source, unredirected_path);
        clean_path[0] = 0;
        copy_and_strip_suffix(unredirected_path, clean_path);
        out_destination->print("%s.map", clean_path);
    } else {
        last = strrchr(source, '\\');
        name = last ? last + 1 : source;
        clean_name[0] = 0;
        copy_and_strip_suffix(name, clean_name);
        out_destination->print("d:\\maps\\%s.map", clean_name);
    }
}

// @address 0x2062f8 map_names_are_equal
extern "C" bool map_names_are_equal(const char *name1, const char *name2)
{
    bool result = false;
    c_static_string<256> canonical_a;
    canonical_a.m_string[0] = 0;
    c_static_string<256> canonical_b;
    canonical_b.m_string[0] = 0;
    canonicalize_map_path(name1, &canonical_a);
    canonicalize_map_path(name2, &canonical_b);
    if (strcmp(canonical_a.m_string, canonical_b.m_string) == 0)
        result = true;
    return result;
}


// 0x1f3018


static __forceinline void cache_files_windows_report_io_error(bool success) { if (!success) g_last_io_error = GetLastError(); }

// @address 0x2034e8 ?decompress_buffer@c_cache_file_copy_fake_decompressor@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
bool c_cache_file_copy_fake_decompressor::decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer)
{
    bool done = check_for_doneness();
    while (!done) {
        done = check_for_doneness();
    }
    if (m_running_success != 0) {
        long offset = m_copy_bytes_progress.peek();
        s_async_read_context *context = &m_overlapped;
        s_simple_read_file_ex_overlapped_result *overlapped_result = &m_overlapped_result;
        long size = (long)input_buffer.m_size;
        context->offset = offset;
        context->completion = overlapped_result;
        context->offset_high = 0;
        overlapped_result->bytes_requested = size;
        overlapped_result->done.set(0);
        c_basic_buffer<void> destination = m_copy_buffer;
        memcpy((void *)destination.m_address, input_buffer.m_address, input_buffer.m_size);
        bool success = WriteFileEx(m_output_file, (const void *)destination.m_address, size, (OVERLAPPED *)context,
        (LPOVERLAPPED_COMPLETION_ROUTINE)simple_read_file_ex_completion_routine) != 0;
        if (success) {
            m_copy_in_progress.set(1);
        } else {
            cache_files_windows_report_io_error(success);
            m_running_success = 0;
        }
        done = check_for_doneness();
        while (!done) {
            done = check_for_doneness();
        }
        if (m_running_success != 0) {
            union { unsigned __int64 value; struct { unsigned long high, low; } words; } hash;
            hash.value = 0;
            *out_decompressed_buffer = input_buffer;
            unsigned long count = (unsigned long)size >> 3;
            for (unsigned long i = 0; i < count; i++) {
                hash.value ^= ((const unsigned __int64 *)input_buffer.m_address)[i];
            }
            m_running_checksum = m_running_checksum ^ hash.words.high ^ hash.words.low;
        }
    }
    return m_running_success;
}

// 0x1f33e8
// @address 0x2038b8 cache_files_initialize
extern "C" void cache_files_initialize(void)
{
#if !defined(_XBOX) || defined(__clang__)
    // The disc is already on disk. Use the engine's direct, read-only handles
    // instead of reserving 15 Xbox copy slots in each PC data directory.
    CACHE_FILES_OVERRIDE = true;
    g_cache_files_stopping = false;
#else
    CACHE_FILES_OVERRIDE = !CACHE_FILES_ENABLED || !g_utility_drive_mounted;
#endif
    memset(&cache_file_table_of_contents, 0, sizeof(cache_file_table_of_contents));
    memset(&cache_file_copy_globals, 0, sizeof(cache_file_copy_globals));
    cache_file_table_of_contents.open_map_file_index = -1;
    cache_file_table_of_contents.locked_map_file_index = -1;
    cache_file_table_of_contents.pending_map_file_index = -1;
    cache_file_copy_globals.copy_task_is_done.set(1);
    cache_file_copy_globals.copy_task_id = -1;
    cache_file_copy_globals.copying_to_map_file_index = -1;
    cache_files_delete_if_language_has_changed();
    cache_files_delete_if_build_number_has_changed();
    bool unused = false;
    cached_map_files_open_all(&unused);
    g_optional_cache_globals.cache_users[_optional_cache_user_cache_file_copying].callback = &g_cache_file_copy_optional_cache_callback;
}


// @address 0x2039d0 cache_file_open
extern "C" bool cache_file_open(const char *scenario_name, s_cache_file_header *header)
{
    bool result = false;
    // TU2: an external (storage device) map is always reopened, so a stale handle from an earlier mount
    // is closed first
    if (levels_path_is_dlc(scenario_name) && cache_files_running_off_dvd())
    {
        long stale_file_index = cached_map_files_find_map(scenario_name);
        if (stale_file_index != -1)
            cached_map_file_close(stale_file_index);
    }
    long file_index = cached_map_files_find_map(scenario_name);
    if (levels_path_is_dlc(scenario_name))
        content_catalogue_open_dlc(scenario_name, true);
    bool enabled = CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
    if (enabled)
    {
        if (file_index == -1)
        {
            file_index = 3;
#if !defined(_XBOX) || defined(__clang__)
            // Direct opens bypass the copy allocator. Respect its active and
            // pending owners before replacing the old map's three handles.
            while (file_index == cache_file_table_of_contents.open_map_file_index ||
                   file_index == cache_file_table_of_contents.locked_map_file_index)
                ++file_index;
            if (cache_file_table_of_contents.pending_map_file_index == file_index)
            {
                cache_file_table_of_contents.pending_map_file_index = NONE;
                cache_file_table_of_contents.pending_action = NONE;
            }
            cached_map_file_close(file_index);
#endif
            if (!cached_map_file_open_for_running_off_dvd(file_index, scenario_name))
                file_index = -1;
        }
    }
    if (file_index != -1)
    {
        cache_file_table_of_contents.open_map_file_index = file_index;
        *header = cache_file_table_of_contents.cached_map_files[file_index].header;
        result = true;
    }
    return result;
}

extern "C" {


}
static __forceinline e_map_file_index cached_map_file_get_shared_index(long shared_type)
{
    e_map_file_index index = k_no_cached_map_file_index;
    switch (shared_type)
    {
    case _shared_file_mainmenu: index = _first_ui_cached_map_file; break;
    case _shared_file_multiplayer: index = _first_multiplayer_shared_cached_map_file; break;
    case _shared_file_campaign: index = _first_single_player_shared_cached_map_file; break;
    }
    return index;
}
static __forceinline s_cached_map_file *cached_map_file_get_shared(long shared_type)
{
    s_cached_map_file *file = 0;
    e_map_file_index index = cached_map_file_get_shared_index(shared_type);
    if (index != k_no_cached_map_file_index)
        file = cached_map_file_get(index);
    return file;
}
static __forceinline bool cache_files_windows_read_header(const char *path, s_cache_file_header *header)
{
    bool result = false;
    // TU2: the cached header's source path is opened as stored (it may be a redirected map path),
    // no longer rewritten through canonicalize_map_path
    void *handle = CreateFileA(path, GENERIC_READ, 0, 0, OPEN_EXISTING, 0, 0);
    if (handle != (void *)-1)
    {
        unsigned long bytes_read;
        if (ReadFile(handle, header, sizeof(*header), &bytes_read, 0) != 0
            && bytes_read == sizeof(*header))
        {
            cache_file_header_to_host(header);
            if (cache_file_header_verify(header, path, true))
                result = true;
        }
        CloseHandle(handle);
    }
    return result;
}
// @address 0x204360 cached_map_files_open_all
extern "C" void cached_map_files_open_all(bool *out_all_files_valid)
{
    bool result = false;
    bool deleted_older = true;
    bool level_loaded[3];
    for (long level = 0; level < 3; level++)
        level_loaded[level] = true;

    if (!cache_files_windows_running_off_dvd())
    {
        cached_map_files_delete(k_cached_map_files_count, k_maximum_cached_map_files_count);
        for (long index = 0; index < 15; index++)
        {
            s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[index];
            bool found = false;
            bool valid = false;
            c_synchronized_long read_done(0);
            read_done.value = 0;
            char map_path[256];
            cached_map_file_get_path((e_map_file_index)index, map_path, 256);
            unsigned long size = cached_map_file_get_size((e_map_file_index)index);
            bool open_ok = cached_map_file_open(file, map_path);
            if (open_ok)
            {
                __int64 free_space = 0;
                bool read_ok = async_allocate_file_space(cached_map_file_get_directory((e_map_file_index)index),
                                            (void *)file->handle, size, &free_space);
                if (free_space == 0 && read_ok)
                {
                    valid = true;
                    found = true;
                }
                else
                {
                    if (deleted_older)
                    {
                        cached_map_files_delete((e_map_file_index)(index + 1), k_cached_map_files_count);
                        deleted_older = false;
                    }
                    if (!read_ok)
                        read_ok = async_allocate_file_space(cached_map_file_get_directory((e_map_file_index)index),
                                               (void *)file->handle, size, &free_space);
                    if (read_ok)
                    {
                        if (free_space != (__int64)size)
                        {
                            bool complete;
                            cache_map_file_nuke(index, _async_category_none, _async_priority_blocking_generic, (unsigned char *)&complete, &read_done);
                            internal_async_yield_until_done(&read_done, simple_yield_function, 0, 0, 0, 0);
                            if (complete)
                            {
                                valid = false;
                                found = true;
                            }
                        }
                        else
                        {
                            valid = false;
                            found = true;
                        }
                    }
                }
            }

            if (valid)
            {
                if (cached_map_file_read_header(index))
                {
                    c_synchronized_long size_done(0);
                    unsigned long async_size;
                    async_get_file_size(cache_files_windows_handle_from_slot((void *)file->handle), &async_size,
                                        _async_category_none,
            _async_priority_blocking_generic, &size_done);
                    internal_async_yield_until_done(&size_done, simple_yield_function, 0, 0, 0, 0);
                    if (async_size != cached_map_file_get_size((e_map_file_index)index))
                        valid = false;
                }
                else
                {
                    valid = false;
                }
            }

            if (valid)
            {
                bool verify_header = false;
                bool is_level_file = false;
                if ((unsigned long)index < 3)
                    is_level_file = true;
                if (is_level_file)
                    verify_header = true;
                if (verify_header)
                {
                    s_cache_file_header read_header;
                    cache_file_header_construct((&read_header));
                    valid = cache_files_windows_read_header((&file->header)->path, &read_header);
                    if (valid)
                        valid = memcmp((&file->header)->digest.hashes,
                                       (&read_header)->digest.hashes, sizeof(read_header.digest.hashes)) == 0;
                    if (valid)
                        valid = CompareFileTime((const FILETIME *)&(&read_header)->creation_date,
                                             (const FILETIME *)&(&file->header)->creation_date) == 0;
                }

                if (valid && index != _shared_file_mainmenu && index != _shared_file_multiplayer && index != _shared_file_campaign)
                {
                    for (long level = 0; valid && level < 3; level++)
                    {
                        if (((&file->header)->shared_map_usage & (1 << level)) != 0)
                        {
                            valid = level_loaded[level];
                            if (valid)
                            {
                                s_cached_map_file *level_file = cached_map_file_get_shared(level);
                                valid = CompareFileTime(
                                    (const FILETIME *)&(&level_file->header)->creation_date,
                                    (const FILETIME *)&file->header.shared_creation_date[level]) == 0;
                            }
                        }
                    }
                }
            }

            if (!found)
            {
                result = true;
                cached_map_file_close(index);
            }

            if (!valid)
            {
                memset(&file->header, 0, sizeof(file->header));
                switch (index)
                {
                case _shared_file_mainmenu: level_loaded[0] = false; break;
                case _shared_file_multiplayer: level_loaded[1] = false; break;
                case _shared_file_campaign: level_loaded[2] = false; break;
                }
            }
        }
    }
    else
    {
        for (long index = 0; index < 15; index++)
        {
            s_cached_map_file *file = &cache_file_table_of_contents.cached_map_files[index];
            file->handle = (void *)-1;
            file->overlapped_handle = (void *)-1;
        }

        const struct
        {
            const char *path;
            e_cache_file_shared_file_type level;
        } levels[] =
        {
            { "levels\\ui\\mainmenu\\mainmenu", _shared_file_mainmenu },
            { "levels\\shared\\shared\\shared", _shared_file_multiplayer },
            { "levels\\shared\\shared\\campaign", _shared_file_campaign },
        };
        const long level_count = NUMBEROF(levels);
        for (long index = 0; index < level_count; index++)
            level_loaded[index] = cached_map_file_open_for_running_off_dvd(levels[index].level, levels[index].path);
    }

    *out_all_files_valid = !result;
    if (g_utility_drive_mounted != 0)
        XFlushUtilityDrive();
}

// @rdata 0x820398d8..0x82039960
// @address 0x398d8 g_map_file_table
const s_map_file_table g_map_file_table[5] =
{
    { 0, 0, 0x4100000 },
    { 1, 1, 0xbe00000 },
    { 2, 2, 0x22600000 },
    { 3, 12, 0x9600000 },
    { 13, 14, 0x1f400000 }
};
static const long k_cache_copy_priorities[7] = { _async_priority_background_idle_loading, _async_priority_background_important_loading, _async_priority_background_important_loading, _async_priority_background_important_loading, _async_priority_background_important_loading, _async_priority_background_important_loading, _async_priority_background_important_loading };
static const long k_cache_copy_buffer_sizes[7] = { 0x40000, 0x100000, 0x100000, 0x100000, 0x100000, 0x100000, 0x100000 };
// @rdata-end



static __forceinline long cache_files_windows_async_create_file(
    const char *file_name, e_async_category category, e_async_priority priority, s_file_handle volatile *file, c_synchronized_long *done)
{
    s_cache_files_windows_create_task task;
    memset(&task, 0, sizeof(task));
    strncpy(task.file_name, file_name, 256);
    task.file_name[255] = 0;
    task.sharing_mode = FILE_SHARE_READ;
    task.create_directories = false;
    task.access_mode = GENERIC_READ;
    task.creation_flags = OPEN_EXISTING;
    task.file_attributes = FILE_FLAG_NO_BUFFERING | FILE_FLAG_OVERLAPPED;
    task.file = file;
    return async_task_add_ex(priority, (s_async_task *)&task, category, async_create_file_callback, done, true);
}

static __forceinline long cache_files_windows_async_flush_file(
    void *file_handle, e_async_category category, e_async_priority priority, c_synchronized_long *done)
{
    s_async_close_file_task task;
    memset(&task, 0, sizeof(task));
    task.flush_file.handle = file_handle;
    return async_task_add_ex(priority, &task, category, async_flush_file_callback, done, true);
}

static __forceinline long cache_files_windows_async_close_source(
    void *file_handle, e_async_category category, e_async_priority priority, c_synchronized_long *done)
{
    s_async_close_file_task task;
    memset(&task, 0, sizeof(task));
    task.flush_file.handle = file_handle;
    return async_task_add_ex(priority, &task, category, close_file_no_stfs_flush_callback, done, true);
}

static __forceinline long cache_files_windows_async_copy_position(void *source, void *destination, void *buffer, unsigned long size,
    unsigned long source_position, unsigned long destination_position, bool extra_flag, e_async_priority priority,
    c_synchronized_long *progress, c_synchronized_long *done)
{
    s_cache_files_windows_copy_task task;
    progress->set(0);
    memset(&task, 0, sizeof(task));
    task.copy_position.source = source;
    task.copy_position.destination = destination;
    task.copy_position.buffer = buffer;
    task.copy_position.size = size;
    task.copy_position.source_position = source_position;
    task.copy_position.destination_position = destination_position;
    task.copy_position.extra_flag = extra_flag;
    task.copy_position.progress = progress;
    return async_task_add_ex(priority, &task, _async_category_background_copy, async_copy_position_callback, done, true);
}

static __forceinline long cache_files_windows_async_write_header(void *handle, const void *buffer, unsigned long size,
    unsigned long file_size, bool flush, bool *success_out, e_async_priority priority, c_synchronized_long *done)
{
    s_cache_files_windows_write_header_task task;
    task.write_header.handle = handle;
    task.write_header.buffer = buffer;
    task.write_header.flush = flush;
    task.write_header.size = size;
    task.write_header.file_size = file_size;
    task.write_header.success_out = success_out;
    return async_task_add_ex(priority, &task, _async_category_background_copy, async_validify_file_callback, done, true);
}

static __forceinline long cache_file_get_failed_count(const char *map_name)
{
    s_failed_map *failed_map = find_failed_map(map_name);
    long failure_count = 0;
    if (failed_map != 0)
        failure_count = failed_map->count;
    return failure_count;
}

static __forceinline bool cache_files_has_map_terminal_failure(const char *map_name)
{
    long maximum_failures = 3;
    return cache_file_get_failed_count(map_name) >= maximum_failures;
}

static __forceinline void cache_file_map_clear_failure(const char *map_name)
{
    s_failed_map *failed_map = find_failed_map(map_name);
    if (failed_map != 0)
        memset(failed_map, 0, sizeof(*failed_map));
}

static __forceinline bool pending_cache_file_request()
{
    return cache_file_copy_globals.pending_request.map_name.m_string[0] != 0;
}

static __forceinline unsigned long cache_files_windows_realtime_checksum(const void *buffer, long length)
{
    union { unsigned __int64 value; struct { unsigned long high, low; } words; } checksum;
    checksum.value = 0;
    unsigned long count = ((unsigned long)length) >> 3;
    if (count != 0)
    {
        const unsigned __int64 *entries = (const unsigned __int64 *)buffer;
        do
        {
            checksum.value ^= *entries++;
        } while (--count != 0);
    }

    return checksum.words.high ^ checksum.words.low;
}

__forceinline void c_cache_file_copy_fake_decompressor::setup(s_file_handle handle, long initial_offset, long running_checksum,
    bool running_success, c_basic_buffer<void> copy_buffer)
{
    m_running_checksum = running_checksum;
    m_running_success = running_success;
    m_output_file = handle.handle;
    m_copy_bytes_progress.set(initial_offset);
    m_copy_buffer = copy_buffer;
    m_copy_in_progress.set(0);
}

__forceinline void c_cache_file_copy_fake_decompressor::teardown(volatile long *out_copy_progress, long *out_running_checksum)
{
    long unused_progress = m_copy_in_progress.value;
    __lwsync();
    m_copy_buffer.m_address = 0;
    m_copy_buffer.m_size = 0;
    m_overall_copy_in_progress = false;
    *out_copy_progress = m_copy_bytes_progress.peek();
    // match: 0x204da8: volatile completion read is required; setup's writes stay nonvolatile for scheduling.
    const volatile long &running_checksum = m_running_checksum;
    *out_running_checksum = running_checksum;
}


// @address 0x204da8 cache_file_copy_do_action
extern "C" bool cache_file_copy_do_action()
{
    bool success = true;
    long next_state = cache_file_copy_globals.copy_state;
    long priority = k_cache_copy_priorities[cache_file_copy_globals.current_request.action];
    switch (cache_file_copy_globals.copy_state)
    {
    case _cache_copy_state_idle:
        if (pending_cache_file_request())
        {
            if (!cache_files_has_map_terminal_failure(cache_file_copy_globals.pending_request.map_name.m_string)
                && cache_files_get_file_status(cache_file_copy_globals.pending_request.map_name.m_string) != _cache_file_loaded)
            {
                canonicalize_map_path(cache_file_copy_globals.pending_request.map_name.m_string,
                    &cache_file_copy_globals.copying_map_file_path);
                memcpy(&cache_file_copy_globals.current_request, &cache_file_copy_globals.pending_request,
                    sizeof(cache_file_copy_globals.current_request));
                // TU2: an external map's storage is made ready first
                next_state = levels_path_is_dlc(cache_file_copy_globals.copying_map_file_path.m_string)
                    ? _cache_copy_state_mount_dlc : _cache_copy_state_create_source_file;
            }
        }
        memset(&cache_file_copy_globals.pending_request, 0, sizeof(cache_file_copy_globals.pending_request));
        cache_file_copy_globals.finish_reason = _cache_copy_finish_reason_invalid;
        break;
    case _cache_copy_state_mount_dlc:
        content_catalogue_open_dlc(cache_file_copy_globals.copying_map_file_path.m_string, true);
        next_state = _cache_copy_state_create_source_file;
        break;
    case _cache_copy_state_create_source_file:
        cache_file_copy_globals.copy_task_id = cache_files_windows_async_create_file(
            cache_file_copy_globals.copying_map_file_path.m_string, _async_category_background_copy, (e_async_priority)priority,
            (s_file_handle *)&cache_file_copy_globals.source_file_handle,
            (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
        next_state = _cache_copy_state_verify_create_source_file;
        break;
    case _cache_copy_state_verify_create_source_file:
        success = cache_files_windows_file_handle_valid(cache_file_copy_globals.source_file_handle);
        next_state = _cache_copy_state_read_dvd_header;
        break;
    case _cache_copy_state_read_dvd_header:
        memset(&cache_file_copy_globals.copy_file_header, 0, sizeof(cache_file_copy_globals.copy_file_header));
        cache_file_copy_globals.copy_task_id = async_read_position_overlapped(cache_file_copy_globals.source_file_handle,
            &cache_file_copy_globals.copy_file_header, sizeof(cache_file_copy_globals.copy_file_header), 0, _async_category_background_copy, priority,
            (c_synchronized_long *)&cache_file_copy_globals.copy_bytes_transferred,
            (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done, false);
        next_state = cache_file_copy_globals.copy_task_id != -1
            ? _cache_copy_state_verify_read_dvd_header : _cache_copy_state_read_dvd_header;
        break;
    case _cache_copy_state_verify_read_dvd_header:
        cache_file_header_to_host(&cache_file_copy_globals.copy_file_header);
        cache_files_windows_current_file_time(&cache_file_copy_globals.copy_file_header.slot_modification_date);
        strncpy(cache_file_copy_globals.copy_file_header.path, cache_file_copy_globals.copying_map_file_path.m_string, 256);
        cache_file_copy_globals.copy_file_header.path[255] = 0;
        success = cache_file_copy_globals.copy_bytes_transferred.peek() == sizeof(cache_file_copy_globals.copy_file_header);
        success = success &&
            cache_file_header_verify(
                &cache_file_copy_globals.copy_file_header, cache_file_copy_globals.copying_map_file_path.m_string, false);
        if (success)
        {
            unsigned long mismatch_mask;
            if (!cached_map_file_dependencies_loaded(&cache_file_copy_globals.copy_file_header, &mismatch_mask))
                success = false;
        }
        next_state = _cache_copy_state_get_dvd_file_size;
        break;
    case _cache_copy_state_get_dvd_file_size:
        cache_file_copy_globals.copy_task_id = async_get_file_size(
            cache_files_windows_handle_from_slot(cache_file_copy_globals.source_file_handle),
            (unsigned long *)&cache_file_copy_globals.source_file_size, _async_category_background_copy, (e_async_priority)priority,
            (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
        next_state = _cache_copy_state_verify_get_dvd_file_size;
        break;
    case _cache_copy_state_verify_get_dvd_file_size:
        success = cache_file_copy_globals.source_file_size != (unsigned long)-1;
        success = success && cache_file_copy_globals.source_file_size > sizeof(cache_file_copy_globals.copy_file_header);
        cache_file_copy_globals.running_realtime_checksum = 0;
        next_state = _cache_copy_state_find_free_map_and_clear_header;
        break;
    case _cache_copy_state_find_free_map_and_clear_header:
        {
            s_cache_file_header *header = &cache_file_copy_globals.copy_file_header;
            long free_map = cached_map_files_find_free_map(header->size, header->scenario_type);
            if (free_map != -1)
            {
                cache_file_copy_globals.copying_to_map_file_index = free_map;
                cache_file_copy_globals.nuke_cache_file_success = 0;
                cache_file_copy_globals.copy_task_id = cache_map_file_nuke(free_map, _async_category_background_copy, priority,
                    &cache_file_copy_globals.nuke_cache_file_success, &cache_file_copy_globals.copy_task_is_done);
                next_state = _cache_copy_state_verify_find_free_map_and_clear_header;
            }
        }
        break;
    case _cache_copy_state_verify_find_free_map_and_clear_header:
#if !defined(_XBOX) || defined(__clang__)
        // transfer_size still describes the source header read.
        success = cache_file_copy_globals.nuke_cache_file_success != 0;
#else
        success = cache_file_copy_globals.copy_bytes_transferred.peek() == sizeof(cache_file_copy_globals.copy_file_header);
#endif
        next_state = _cache_copy_state_flush_clear_header;
        break;
    case _cache_copy_state_flush_clear_header:
        cache_file_copy_globals.copy_task_id = cache_files_windows_async_flush_file(
            cache_file_table_of_contents.cached_map_files[cache_file_copy_globals.copying_to_map_file_index].handle, _async_category_background_copy,
            (e_async_priority)priority, (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
        next_state = _cache_copy_state_prepare_copy_thread;
        break;
    case _cache_copy_state_prepare_copy_thread:
        cache_file_copy_globals.copy_bytes_transferred.set(0);
        cache_file_copy_globals.total_copy_bytes_transferred = sizeof(cache_file_copy_globals.copy_file_header);
        cache_file_copy_globals.copy_start_time_ms = GetTickCount();
        next_state = _cache_copy_state_kick_off_copy_thread;
        break;
    case _cache_copy_state_kick_off_copy_thread:
        {
            long buffer_size = k_cache_copy_buffer_sizes[cache_file_copy_globals.current_request.action];
            cache_file_copy_allocate_buffer(buffer_size);
        }
        if (cache_file_copy_globals.buffer != 0)
        {
            __lwsync();
            _InterlockedExchange(&cache_file_copy_globals.copy_abort_signal.value, 0);
            g_copy_decompressor.setup(
                cache_files_windows_handle_from_slot((void
        *)cache_file_table_of_contents.cached_map_files[cache_file_copy_globals.copying_to_map_file_index].handle),
                cache_file_copy_globals.total_copy_bytes_transferred, cache_file_copy_globals.running_realtime_checksum, success,
                c_basic_buffer<void>(cache_file_copy_globals.buffer,
                    cache_file_copy_globals.buffer_size / 2));
            g_copy_decompressor.m_overall_copy_in_progress = success;
            long second_half = cache_file_copy_globals.buffer_size / 2;
            cache_file_copy_globals.copy_task_id = async_decompress_file_section((e_async_priority)priority,
                cache_file_copy_globals.source_file_handle, (unsigned long)cache_file_copy_globals.total_copy_bytes_transferred,
                cache_file_copy_globals.source_file_size - (unsigned long)cache_file_copy_globals.total_copy_bytes_transferred,
                (const s_network_http_request_hash *)0,
                c_basic_buffer<void>(cache_file_copy_globals.buffer + second_half, second_half),
                &g_copy_decompressor, c_basic_buffer<void>(),
                &cache_file_copy_globals.copy_finished_success, &cache_file_copy_globals.copy_abort_signal,
                (c_synchronized_long *)0, &cache_file_copy_globals.copy_task_is_done);
            next_state = _cache_copy_state_finish_copy_from_thread;
        }
        else
        {
            next_state = _cache_copy_state_kick_off_copy_thread;
        }
        break;
    case _cache_copy_state_finish_copy_from_thread:
        {
            g_copy_decompressor.teardown(&cache_file_copy_globals.total_copy_bytes_transferred,
                &cache_file_copy_globals.running_realtime_checksum);
            if ((unsigned long)cache_file_copy_globals.total_copy_bytes_transferred >= cache_file_copy_globals.source_file_size)
            {
                success = cache_file_checksum_to_host(cache_file_copy_globals.running_realtime_checksum)
                    == cache_file_copy_globals.copy_file_header.realtime_checksum;
                next_state = _cache_copy_state_flush_after_copy;
            }
            else
            {
                long armed_value = cache_file_copy_globals.copy_abort_signal.value;
                __lwsync();
                success = armed_value != 0;
                next_state = _cache_copy_state_kick_off_copy_thread;
            }
        }
        break;
    case _cache_copy_state_start_copying_map_data:
        cache_file_copy_globals.copy_bytes_transferred.set(0);
        cache_file_copy_globals.total_copy_bytes_transferred = sizeof(cache_file_copy_globals.copy_file_header);
        cache_file_copy_globals.copy_start_time_ms = GetTickCount();
        next_state = _cache_copy_state_copy_map_data;
        break;
    case _cache_copy_state_copy_map_data:
        {
            long buffer_size = k_cache_copy_buffer_sizes[cache_file_copy_globals.current_request.action];
            cache_file_copy_allocate_buffer(buffer_size);
        }
        if (cache_file_copy_globals.buffer != 0)
        {
            long left = (long)(cache_file_copy_globals.source_file_size - (unsigned
        long)cache_file_copy_globals.total_copy_bytes_transferred);
            cache_file_copy_globals.intended_copy_bytes_transferred = cache_file_copy_globals.buffer_size > left
                ? left
                : cache_file_copy_globals.buffer_size;
            cache_file_copy_globals.copy_task_id = cache_files_windows_async_copy_position(
                cache_file_copy_globals.source_file_handle,
                (void *)cache_file_table_of_contents.cached_map_files[cache_file_copy_globals.copying_to_map_file_index].handle,
                cache_file_copy_globals.buffer, cache_file_copy_globals.intended_copy_bytes_transferred,
                cache_file_copy_globals.total_copy_bytes_transferred, cache_file_copy_globals.total_copy_bytes_transferred, true,
                (e_async_priority)priority, &cache_file_copy_globals.copy_bytes_transferred,
                (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
            next_state = _cache_copy_state_verify_copy_map_data;
        }
        else
        {
            next_state = _cache_copy_state_copy_map_data;
        }
        break;
    case _cache_copy_state_verify_copy_map_data:
        success = cache_file_copy_globals.intended_copy_bytes_transferred == cache_file_copy_globals.copy_bytes_transferred.peek();
        cache_file_copy_globals.running_realtime_checksum ^= cache_files_windows_realtime_checksum(
            cache_file_copy_globals.buffer, cache_file_copy_globals.copy_bytes_transferred.peek());
        if (success)
        {
            cache_file_copy_globals.total_copy_bytes_transferred += cache_file_copy_globals.copy_bytes_transferred.peek();
            if ((unsigned long)cache_file_copy_globals.total_copy_bytes_transferred >= cache_file_copy_globals.source_file_size)
            {
                success = cache_file_checksum_to_host(cache_file_copy_globals.running_realtime_checksum)
                    == cache_file_copy_globals.copy_file_header.realtime_checksum;
                next_state = _cache_copy_state_flush_after_copy;
            }
            else
            {
                next_state = _cache_copy_state_copy_map_data;
            }
        }
        break;
    case _cache_copy_state_flush_after_copy:
        cache_file_copy_globals.copy_task_id = cache_files_windows_async_flush_file(
            cache_file_table_of_contents.cached_map_files[cache_file_copy_globals.copying_to_map_file_index].handle, _async_category_background_copy,
            (e_async_priority)priority, (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
        next_state = _cache_copy_state_write_header;
        break;
    case _cache_copy_state_write_header:
        {
            s_cached_map_file *file = cached_map_file_get(cache_file_copy_globals.copying_to_map_file_index);
            cache_files_windows_current_file_time(&cache_file_copy_globals.copy_file_header.slot_modification_date);
            cache_file_copy_globals.validify_cache_file_success = 0;
            cache_file_header_to_disk(&cache_file_copy_globals.copy_file_header);
            cache_file_copy_globals.copy_task_id = cache_files_windows_async_write_header((void *)file->handle,
                &cache_file_copy_globals.copy_file_header, sizeof(cache_file_copy_globals.copy_file_header),
                cached_map_file_get_size((e_map_file_index)cache_file_copy_globals.copying_to_map_file_index), true,
                (bool *)&cache_file_copy_globals.validify_cache_file_success, (e_async_priority)priority,
                (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
            next_state = _cache_copy_state_verify_write_header;
        }
        break;
    case _cache_copy_state_verify_write_header:
        cache_file_header_to_host(&cache_file_copy_globals.copy_file_header);
        success = cache_file_copy_globals.validify_cache_file_success;
        next_state = _cache_copy_state_mark_file_as_loaded;
        break;
    case _cache_copy_state_mark_file_as_loaded:
        cache_file_copy_globals.finish_reason = success;
        next_state = _cache_copy_state_halt;
        break;
    case _cache_copy_state_halt:
#if !defined(_XBOX) || defined(__clang__)
        // Cancellation skips stream_finished. Idle has waited for the worker,
        // so detach its view before the copy buffer can return to the allocator.
        if (g_copy_decompressor.m_overall_copy_in_progress)
            g_copy_decompressor.teardown(&cache_file_copy_globals.total_copy_bytes_transferred,
                &cache_file_copy_globals.running_realtime_checksum);
#endif
        next_state = _cache_copy_state_close_source_file;
        break;
    case _cache_copy_state_close_source_file:
        if (cache_files_windows_file_handle_valid(cache_file_copy_globals.source_file_handle))
            cache_file_copy_globals.copy_task_id = cache_files_windows_async_close_source(
                cache_file_copy_globals.source_file_handle, _async_category_none,
            _async_priority_blocking_generic,
                (c_synchronized_long *)&cache_file_copy_globals.copy_task_is_done);
        next_state = _cache_copy_state_finish;
        break;
    case _cache_copy_state_finish:
        {
            s_cache_copy_request request;
            memcpy(&request, &cache_file_copy_globals.current_request, sizeof(request));
            switch (cache_file_copy_globals.finish_reason)
            {
            case _cache_copy_finish_reason_copied:
                memcpy(&cached_map_file_get(cache_file_copy_globals.copying_to_map_file_index)->header,
                    &cache_file_copy_globals.copy_file_header, sizeof(cache_file_copy_globals.copy_file_header));
                memset(&cache_file_copy_globals.copy_file_header, 0, sizeof(cache_file_copy_globals.copy_file_header));
                cache_file_map_clear_failure(request.map_name.m_string);
                break;
            case _cache_copy_finish_reason_failed:
#if !defined(_XBOX) || defined(__clang__)
                // Otherwise the status lookup treats the retry as a priority
                // change to the failed copy, which is about to be discarded.
                cache_file_copy_globals.copying_map_file_path.m_string[0] = 0;
#endif
                if (!cache_files_has_map_terminal_failure(request.map_name.m_string))
                    cache_files_copy_map(request.map_name.m_string, request.action);
                break;
            }
            cache_file_copy_release_buffer();
            cache_file_copy_globals.copying_to_map_file_index = -1;
            memset(&cache_file_copy_globals.copy_file_header, 0, sizeof(cache_file_copy_globals.copy_file_header));
            memset(&cache_file_copy_globals.current_request, 0, sizeof(cache_file_copy_globals.current_request));
            cache_file_copy_globals.copying_map_file_path.m_string[0] = 0;
            cache_file_copy_globals.source_file_handle = (void *)-1;
            next_state = _cache_copy_state_idle;
        }
        break;
    default:
        // match: 0x204da8: without it the state switch gains cmplwi r9,22 / bgt before the jump table
        __assume(0);
    }
    if (cache_file_copy_globals.release_buffer)
    {
        cache_file_copy_release_buffer();
        cache_file_copy_globals.release_buffer = false;
    }
    if (success)
    {
        cache_file_copy_globals.last_copy_state = cache_file_copy_globals.copy_state;
        cache_file_copy_globals.copy_state = next_state;
    }
    else
    {
        cache_file_copy_release_buffer();
        cache_file_map_has_failed(cache_file_copy_globals.copying_map_file_path.m_string,
        cache_file_copy_globals.current_request.action);
        cache_file_copy_globals.copy_state = _cache_copy_state_halt;
        cache_file_copy_globals.finish_reason = _cache_copy_finish_reason_failed;
    }
    return success;
}

#if !defined(_XBOX) || defined(__clang__)
// The copy worker borrows both halves of the physical resize buffer. Stop
// before unloading the map can call the resize listener or recycle the buffer.
void cache_files_windows_stop_copying()
{
    if (g_cache_files_stopping)
        return;
    g_cache_files_stopping = true;
    s_cache_file_copy_globals &load = cache_file_copy_globals;
    memset(&load.pending_request, 0, sizeof(load.pending_request));
    cache_files_copy_halt();
    // Run only the existing cancel, close and finish states. A source close
    // may already be in flight. Never submit another one or retry a failed map.
    while (load.copy_state != _cache_copy_state_idle)
    {
        if (!load.copy_task_is_done.peek())
        {
            async_task_change_priority(load.copy_task_id, _async_priority_blocking_generic);
            internal_async_yield_until_done(&load.copy_task_is_done, simple_yield_function, 0, 0, 0, 0);
        }
        load.finish_reason = _cache_copy_finish_reason_canceled;
        cache_file_copy_do_action();
    }
}

// Map unload intentionally keeps cached and shared files for the next map.
// At terminal shutdown their consumers are gone and async close is still alive.
void cache_files_windows_dispose_files()
{
    cache_file_table_of_contents.open_map_file_index = NONE;
    cache_file_table_of_contents.locked_map_file_index = NONE;
    cache_file_table_of_contents.pending_map_file_index = NONE;
    cache_file_table_of_contents.pending_action = NONE;
    for (long i = 0; i < k_cached_map_files_count; ++i)
        cached_map_file_close(i);
    asynchronous_io_arena_dispose();
    port_resource_dispose_page_history();
}
#endif

// @address 0x91c70 cache_files_copy_map
extern "C" long cache_files_copy_map(const char *map_name, long action)
{
#if !defined(_XBOX) || defined(__clang__)
    if (g_cache_files_stopping)
        return 0;
#endif
    long result = 0;
    long status = cache_files_get_file_status(map_name);
    c_static_string<256> canonical_path;
    canonicalize_map_path(map_name, &canonical_path);
    if (status == _cache_file_not_loaded)
    {
        bool request = false;
        if (!cache_files_running_off_dvd())
        {
            if (!pending_cache_file_request() || action >= cache_file_copy_globals.pending_request.action)
                request = true;
        }
        else
        {
            request = action <= _cache_file_load_action_console_command;
        }
        if (request)
        {
            memset(&cache_file_copy_globals.pending_request, 0, sizeof(cache_file_copy_globals.pending_request));
            cache_file_copy_globals.pending_request.map_name.set(canonical_path.get_string());
            cache_file_copy_globals.pending_request.action = action;
            result = 1;
        }
    }
    else if (status == _cache_file_loading)
    {
        if (map_names_are_equal(canonical_path.get_string(), cache_file_copy_globals.current_request.map_name.m_string))
            cache_file_copy_globals.current_request.action = action;
        result = 1;
    }
    else if (status == _cache_file_pending)
    {
        if (map_names_are_equal(canonical_path.get_string(), cache_file_copy_globals.pending_request.map_name.m_string))
            cache_file_copy_globals.pending_request.action = action;
        result = 1;
    }
    else if (status == _cache_file_loaded)
    {
        result = 1;
    }

    if (cache_file_copy_globals.current_request.map_name.m_string[0] != 0
        && pending_cache_file_request()
        && cache_file_copy_globals.pending_request.action >= cache_file_copy_globals.current_request.action)
    {
        cache_files_copy_halt();
    }
    return result;
}

// @address 0x91dc8 main_loading_idle
extern "C" void main_loading_idle(void)
{
    s_main_loading_action action;
    if (!main_loading_get_action(&action))
        return;

    if (action.kill_intro_and_campaign)
    {
        c_static_string<256> shared_path;
        canonicalize_map_path("levels\\shared\\shared\\campaign", &shared_path);
        cache_files_copy_stop(shared_path.get_string());
        c_static_string<256> intro_path;
        canonicalize_map_path("levels\\solo\\005_intro\\005_intro", &intro_path);
        cache_files_copy_stop(intro_path.get_string());
        return;
    }

    if (action.start_only)
    {
        e_cache_file_load_action load_action = action.action;
        if (cache_files_get_file_status(action.map_name) == _cache_file_not_loaded)
            cache_files_copy_map(action.map_name, load_action);
    }
    else
    {
        cache_files_copy_map(action.map_name, action.action);
    }
}

// @address 0x91e90 cache_files_get_file_status
extern "C" long cache_files_get_file_status(const char *map_name)
{
    c_static_string<256> canonical_path;
    canonicalize_map_path(map_name, &canonical_path);
    if (cached_map_files_find_map(canonical_path.get_string()) != NONE)
        return _cache_file_loaded;
    if (cache_files_has_map_terminal_failure(map_name))
        return _cache_file_failed_to_load;
    if (cache_files_get_current_load_action(map_name) != NONE)
        return _cache_file_loading;
    if (!cache_files_running_off_dvd() && cache_files_get_pending_load_action(map_name) != NONE)
        return _cache_file_pending;
    return _cache_file_not_loaded;
}

// @address 0x91ac8 cache_files_copy_do_work
extern "C" void cache_files_copy_do_work(void)
{
#if !defined(_XBOX) || defined(__clang__)
    if (g_cache_files_stopping)
        return;
#endif
    if (!cache_files_windows_running_off_dvd())
    {
        if (cache_file_copy_globals.copy_task_is_done.peek() != 0)
            cache_file_copy_do_action();
        return;
    }

    s_cache_copy_request *request = &cache_file_copy_globals.pending_request;
    if (request->map_name.m_string[0] == 0)
        return;

    s_failed_map *failed_map = find_failed_map(request->map_name.m_string);
    bool failed_too_often = failed_map && failed_map->count >= 3;
    if (!failed_too_often && cache_files_get_file_status(request->map_name.m_string) != _cache_file_loaded)
    {
        long action = request->action;
        if (cache_file_table_of_contents.open_map_file_index != cache_file_table_of_contents.pending_map_file_index)
        {
            if (cache_file_table_of_contents.pending_map_file_index != NONE)
            {
                if (cache_file_table_of_contents.pending_map_file_index == cache_file_table_of_contents.locked_map_file_index
                    || cache_file_table_of_contents.pending_action > action)
                {
                    memset(request, 0, sizeof(*request));
                    return;
                }
                cached_map_file_close(cache_file_table_of_contents.pending_map_file_index);
                cache_file_table_of_contents.pending_map_file_index = NONE;
                cache_file_table_of_contents.pending_action = NONE;
            }
        }
        else
        {
            cache_file_table_of_contents.pending_map_file_index = NONE;
            cache_file_table_of_contents.pending_action = NONE;
        }

        long index = cached_map_files_find_free_map(0, _scenario_type_multiplayer);
        if (cached_map_file_open_for_running_off_dvd(index, request->map_name.m_string))
        {
            cache_file_table_of_contents.pending_map_file_index = index;
            cache_file_table_of_contents.pending_action = action;
        }
        else
        {
            cache_file_map_has_failed(request->map_name.m_string, action);
        }
    }
    memset(request, 0, sizeof(*request));
}
