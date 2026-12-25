// blamlibxbox/cache_files_windows.obj: from the records 0x81ac8 0x81c70 0x81dc8 0x81e90 0x81f88 0x84310 0x1b3790 0x1f3018 0x1f31c0 0x1f3228 0x1f33e8 0x1f3500 0x1f36d8 0x1f3828 0x1f38b8 0x1f39b8 0x1f3a00 0x1f3b00 0x1f3bf8 0x1f3df8 0x1f43d0 0x1f4460 0x1f44c8 0x1f4530 0x1f4698 0x1f46e8 0x1f4778 0x1f5280 0x1f5390 0x1f54c8 0x1f5750 0x1f5828 0x1f5970 0x1f5aa0 0x1f5af0 0x1f5c40 0x1f5ca8 0x1f5d50 0x70b8c0 0x1f4848
#include "cache/cache_files_windows_async.h"
#include "cache/cache_file_byte_swap.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cache/cache_file_lifecycle.h"
#endif
#include "memory/basic_buffer.h"
#include "memory/tls_globals.h"
#include "main/thread_globals_lock.h"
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
#include "main/thread_globals_lock_inlines.h"
#include "main/game_preferences_inlines.h"
#include "cseries/async_globals.h"
#include "multithreading/synchronization_types.h"
#include "cseries/async_helpers.h"
#include "cseries/language_types.h"
#include "cseries/language.h"
#include "shell/utility_drive.h"
#include "math/real_constant_pool_access.h"
#include "saved_games/game_state_procs_externs.h"
#include "interface/gui_custom_bitmap_storage_hash_types.h"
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

// @flags /TP /O2 /Oc
// @address 0x7fc254 g_async_file_io_error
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
    (sizeof(void *) != 4 || ((offsetof(s_global_preferences, primary_file) +
        offsetof(s_game_preferences_file_image, data) + offsetof(s_global_preferences_data, last_language) == 0x24))) ? 1 : -1];
typedef char cache_preferences_build_offset[
    (sizeof(void *) != 4 || ((offsetof(s_global_preferences, primary_file) +
        offsetof(s_game_preferences_file_image, data) + offsetof(s_global_preferences_data, build_number) == 0x34))) ? 1 : -1];


struct s_async_close_file_task : s_async_task
{
    __forceinline s_async_close_file_task() {}
};

enum e_cache_file_level
{
    _cache_file_level_mainmenu = 0,
    _cache_file_level_multiplayer = 1,
    _cache_file_level_campaign = 2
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

struct s_cache_files_windows_copy_request : s_cache_files_windows_cached_map
{
    __forceinline s_cache_files_windows_copy_request() {}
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
c_synchronization_handle *mutex=&g_synch_globals.mutexes[1];
internal_mutex_take(1);
for(s_async_queue_element *task=g_async_globals.work_list;task;task=task->next) {
if(task->category==category) { result=true; break; }
}
_InterlockedDecrement(&mutex->lock_count.value);
ReleaseMutex(mutex->handle);
return result;
}

void cache_file_block_until_not_busy()
{
long categories[]={2,3,4,5,6};
for(unsigned long i=0;i<5;i++)
while(async_category_in_queue(categories[i])) SwitchToThread();
}


// @address 0x1c3770 cache_file_tag_resource_runtime_manager_start_prefetching_map
extern "C" void cache_file_tag_resource_runtime_manager_start_prefetching_map(s_cache_files_windows_load_status *status, short progress, const char *path)
{
    if (status->file_index != -1) {
        c_static_string<256> name;
        name.m_string[0] = 0;
        canonicalize_map_path(path, &name);
        if (strncmp(status->map_name.m_string, name.m_string, 256) != 0 || status->progress != progress) {
            status->progress = progress;
            status->displayed_name = name;
        }
    }
}


// 0x1f31c0

// @address 0x203690 ?finish@s_cache_files_windows_stream_state@@UAA_NPAV?$c_basic_buffer@X@@@Z
bool s_cache_files_windows_stream_state::finish(c_basic_buffer<void> *result)
{
  unsigned char done = cache_files_windows_test_wait_request(this);
  while (done == 0) {
    done = cache_files_windows_test_wait_request(this);
  }
  result->m_address = 0;
  result->m_size = 0;
  return valid;
}

// @address 0x2036f8 cache_files_windows_test_wait_request
extern "C" unsigned char cache_files_windows_test_wait_request(s_cache_files_windows_stream_state *request)
{
  if (request->io_pending.peek() != 0) {
    if (request->completion.result.done.peek() == 0)
      SleepEx(0,1);
    if (request->completion.result.done.peek() != 0) {
      request->io_pending.set(0);
#if !defined(_XBOX) || defined(__clang__)
      // Resume offsets and the running checksum must cover the same complete writes.
      if (request->completion.result.result_a != 0 || request->completion.result.result_b != request->completion.size)
        request->valid = false;
      else {
        __lwsync();
        _InterlockedExchangeAdd(&request->bytes_done.value, request->completion.size);
      }
#else
      if ((unsigned long)request->completion.result.result_a == 0) {
        long size=request->completion.result.result_b;
        request->valid &= ((size - request->completion.size) == 0);
        __lwsync();
        _InterlockedExchangeAdd(&request->bytes_done.value,size);
      }
#endif
    }
  }
  return request->io_pending.peek() == 0;
}

// 0x1f36d8

static __forceinline bool cache_files_windows_valid_index(long index)
{
    return index >= 0 && index < 15;
}

// @address 0x203c00 cache_file_is_ready
extern "C" bool cache_file_is_ready(const char *path)
{
    bool result = false;
    long index = cached_map_files_find_map(path);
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
    long file_offset = xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].header.map_file_offsets[index];
    void *file_handle = xenon_game_state_globals.files[xenon_game_state_globals.active_file_index].handle;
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
void cached_map_files_delete(enum e_map_file_index first_index, enum e_map_file_index last_index)
{
#if !defined(_XBOX) || defined(__clang__)
    // PC maps are read in place. Leave old slots alone even on a language change.
    (void)first_index;
    (void)last_index;
#else
bool deleted=false;
int index=((int)first_index);
if(index<((int)last_index)) {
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
} while(index<((int)last_index));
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
bool g_cache_files_override;
#endif

// @address 0x203ee0 cache_files_windows_is_caching_enabled
extern "C" bool cache_files_windows_is_caching_enabled()
{
    return CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
}


static __forceinline unsigned char cache_files_requests_blocked(void)
{
    return !(!((g_thread_system_initialized.value == 0)) && ((get_current_thread_index() != 3)));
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
        c_thread_globals_lock lock;
        language = global_preferences_thread_storage()->primary_file.data.last_language;
        result = language;
    }
    return result;
}

static __forceinline void cache_files_thread_language_set(long language)
{
    s_global_preferences *prefs;
    unsigned char blocked;
    blocked = cache_files_requests_blocked();
    if (blocked == 0)
    {
        c_thread_globals_lock lock;
        prefs = global_preferences_thread_storage();
        prefs->primary_file.data.last_language = language;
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
        ::cached_map_files_delete(_map_file_index_mainmenu, k_number_of_map_files);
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
            c_thread_globals_lock lock;
            build_number = global_preferences_thread_storage()->primary_file.data.build_number;
        }
        if (build_number == 12070)
            return;
    }
    // TU2: the caches are kept when this build is in the compatible build list. It always is (entry 0),
    // so in practice TU2 never wipes the cached maps on a build change.
    bool compatible = false;
    for (unsigned long index = 0; index < NUMBEROF(g_shell_compatible_builds.entries); index++) {
        if (g_shell_compatible_builds.entries[index].build_number == 12070) {
            compatible = true;
            break;
        }
    }
    if (compatible)
        return;
    ::cached_map_files_delete(_map_file_index_mainmenu, k_number_of_map_files);
    blocked = cache_files_requests_blocked();
    if ((((unsigned char)blocked) == 0)) {
        c_thread_globals_lock lock;
        s_global_preferences *prefs = global_preferences_thread_storage();
        prefs->primary_file.data.build_number = 12070;
        prefs->dirty = 1;
    }
}


extern "C" {
s_cache_file_copy_globals g_cache_files_windows_pending_load;
}

#if !defined(_XBOX) || defined(__clang__)
static bool g_cache_files_windows_stopping;
#endif

// @address 0x204930 cache_files_copy_stop
extern "C" void cache_files_copy_stop(const char *path)
{
    long status = cache_files_get_file_status(path);
    if (status == 2 || status == 1)
    {
        if (map_names_are_equal(path, g_cache_files_windows_pending_load.m_cached_maps[0].name.m_string))
        {
            cache_files_windows_cancel_active_copy();
        }
        else if (map_names_are_equal(path, g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string))
        {
            g_cache_files_windows_pending_load.m_cached_maps[1].level = 0;
        }
    }
}

// @address 0x2049c0 cache_files_get_current_load_action
extern "C" long cache_files_get_current_load_action(const char *path)
{
    long result = -1;
    c_static_string<256> path_name;
    path_name.m_string[0] = 0;
    canonicalize_map_path(path, &path_name);
    c_static_string<256> current_name;
    current_name.m_string[0] = 0;
    canonicalize_map_path(g_cache_files_windows_pending_load.copying_map_file_path.m_string, &current_name);
    if (::csstricmp((char const *)(path_name.m_string), (char const *)(current_name.m_string)) == 0)
        result = g_cache_files_windows_pending_load.m_cached_maps[0].level;
    return result;
}

// @address 0x204a28 cache_files_get_pending_load_action
extern "C" long cache_files_get_pending_load_action(const char *path)
{
    long result = -1;
    c_static_string<256> path_name;
    path_name.m_string[0] = 0;
    canonicalize_map_path(path, &path_name);
    c_static_string<256> cached_name;
    cached_name.m_string[0] = 0;
    canonicalize_map_path(g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string, &cached_name);
    if (::csstricmp((char const *)(path_name.m_string), (char const *)(cached_name.m_string)) == 0)
        result = g_cache_files_windows_pending_load.m_cached_maps[1].level;
    return result;
}

// @address 0x204a90 ?get_memory_configuration@c_cache_file_copy_optional_cache_callback@@UAAXW4e_map_memory_configuration@@PAUs_optional_cache_user_memory_configuration@@@Z
void c_cache_file_copy_optional_cache_callback::get_memory_configuration(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *memory_configuration)
{
    if (configuration == _map_memory_configuration_main_menu) {
        memory_configuration->maximum_priority = _optional_cache_user_cant_fail_nonblocking;
        memory_configuration->maximum_size = 0x100000;
        return;
    }
    bool known = configuration == _map_memory_configuration_campaign || configuration == _map_memory_configuration_campaign_saved_film || configuration == _map_memory_configuration_campaign_epilogue;
    if (known) {
        memory_configuration->maximum_priority = _optional_cache_user_cant_fail_nonblocking;
        memory_configuration->maximum_size = 0x40000;
        return;
    }
    memory_configuration->maximum_priority = _optional_cache_user_can_fail;
    memory_configuration->maximum_size = 0;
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
    if (g_cache_files_windows_pending_load.buffer != 0) {
        ::_optional_cache_free(_optional_cache_user_cache_file_copying, g_cache_files_windows_pending_load.buffer);
        g_cache_files_windows_pending_load.buffer = 0;
        g_cache_files_windows_pending_load.buffer_size = 0;
    }
}

// @address 0x204c48 ?find_failed_map@@YAPAUs_failed_map@@PBD@Z

s_failed_map *find_failed_map(const char *path)
{
s_failed_map *result=0;
c_static_string<256> canonical_path;
canonicalize_map_path(path,&canonical_path);
for(unsigned long i=0;i<8;i++) {
s_failed_map *failed_map=&xenon_game_state_globals.failed_maps[i];
if(strcmp(canonical_path.m_string,failed_map->name.m_string)==0) { result=failed_map; break; }
}
return result;
}


// @address 0x204cd8 ?cache_file_map_has_failed@@YAXPBDJ@Z
void cache_file_map_has_failed(const char *path, long load_action)
{
    c_static_string<256> canonical_path;
    canonical_path.m_string[0] = 0;
    canonicalize_map_path(path, &canonical_path);

    s_failed_map *failed_map = find_failed_map(canonical_path.m_string);
    if (!failed_map)
    {
        unsigned long offset = 0;
        s_failed_map *candidate = xenon_game_state_globals.failed_maps;
        do
        {
            if (candidate->name.m_string[0] == 0)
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
        } while (offset < sizeof(xenon_game_state_globals.failed_maps));

        if (!failed_map)
            return;

        failed_map->name = canonical_path;
        failed_map->failure_count = 0;
    }

    failed_map->time_in_milliseconds = GetTickCount();
    failed_map->failure_count++;
    find_failed_map(path);
}

// @address 0x77de9c g_cache_files_windows_stream_state
// PC build only: on Xbox open() is the shared ICF body at 0x42d380 (li r3,1; blr: returns true) and game_state_procs
// constructs the object.
#if !defined(_XBOX) || defined(__clang__)
#ifdef HALO3_64BIT
bool s_cache_files_windows_stream_state::open(c_basic_buffer<void> source_position)
#else
bool s_cache_files_windows_stream_state::open(unsigned __int64 source_position)
#endif
{
    return true;
}

s_cache_files_windows_stream_state g_cache_files_windows_stream_state;
#endif


// @address 0x205810 cache_files_windows_get_active_copy_progress
extern "C" bool cache_files_windows_get_active_copy_progress(float *progress_out)
{
    bool result = false;
    float progress = 0.0f;
    if (g_cache_files_windows_pending_load.copy_state != 0) {
        if (g_cache_files_windows_pending_load.copy_state < _cache_file_copy_stream_finished) {
            progress = 0.0f;
        } else {
            if (g_cache_files_windows_stream_state.active) {
                unsigned long done = g_cache_files_windows_stream_state.bytes_done.value;
                __lwsync();

                progress = (float)done / (float)g_cache_files_windows_pending_load.source_file_size;
            } else if (g_cache_files_windows_pending_load.copy_state > _cache_file_copy_chunk_copied) {
                progress = 1.0f;
            } else if (g_cache_files_windows_pending_load.source_file_size != 0) {
                progress = (float)g_cache_files_windows_pending_load.total_copy_bytes_transferred / (float)g_cache_files_windows_pending_load.source_file_size;
            }
        }
        result = true;
    } else {
        if (g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string[0] != 0)
            result = true;
        progress = 0.0f;
    }
    progress = MIN(MAX(progress, 0.0f), 1.0f);
    if (progress_out)
        *progress_out = progress;
    return result;
}

// 0x1f5390
/* __real@3f800000 (a literal pool owned by another object): 1.0f at [0] */

// @address 0x205920 cache_files_individual_map_progress
extern "C" float cache_files_individual_map_progress(const char *path)
{
    float result = real_constant_pool_zero();
    float progress = real_constant_pool_zero();
    long status = cache_files_get_file_status(path);
    if (status == 3) {
        result = real_constant_pool_one();
    } else if (status == 2 && map_names_are_equal(g_cache_files_windows_pending_load.copying_map_file_path.m_string, path)) {
        cache_files_windows_get_active_copy_progress(&progress);
        result = progress;
    }
    return result;
}

// @address 0x205a58 cache_files_windows_cancel_active_copy
void cache_files_windows_cancel_active_copy(void)
{
    long countdown = g_cache_files_windows_pending_load.copy_state;
    if (countdown == 0)
        return;
    unsigned char at_limit = (countdown >= _cache_file_copy_cancel);
    if (at_limit != 0)
        return;
    __lwsync();
    _InterlockedExchange(&g_cache_files_windows_pending_load.copy_abort_signal.value, 1);
    g_cache_files_windows_pending_load.finish_reason = _cache_file_copy_cancelled;
    g_cache_files_windows_pending_load.copy_state = _cache_file_copy_cancel;
}


static __forceinline void cache_files_windows_current_file_time(s_file_last_modification_date *date)
{
FILETIME time;
GetSystemTimeAsFileTime(&time);
memcpy(date, &time, sizeof(*date));
}

static __forceinline s_cached_map_file *cache_files_windows_map_file_get(long index)
{
s_cached_map_file *result=&xenon_game_state_globals.files[index];
return result;
}


// @address 0x205ce0 new_slot_is_better_fit
extern "C" bool new_slot_is_better_fit(long best_index,long new_index)
{
bool result=false;
s_file_last_modification_date current_date;
cache_files_windows_current_file_time(&current_date);
if(best_index==-1) result=true;
else if(new_index==-1) result=false;
else {
s_cached_map_file *best=cache_files_windows_map_file_get(best_index);
s_cached_map_file *next=cache_files_windows_map_file_get(new_index);
if(CompareFileTime((const FILETIME *)&best->header.slot_modification_date, (const FILETIME *)&current_date)>0) result=false;
else if(CompareFileTime((const FILETIME *)&next->header.slot_modification_date, (const FILETIME *)&current_date)>0) result=true;
else if ((unsigned long)::cached_map_file_get_size((e_map_file_index)best_index) <
    (unsigned long)::cached_map_file_get_size((e_map_file_index)new_index)) result = true;
else if(CompareFileTime((const FILETIME *)&next->header.slot_modification_date, (const FILETIME *)&best->header.slot_modification_date)<0) result=true;
}
return result;
}

static __forceinline bool cache_files_windows_map_files_enabled()
{
    bool enabled = CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
    return enabled;
}

// @address 0x205db8 ?cached_map_files_find_free_map@@YA?AW4e_map_file_index@@JF@Z
enum e_map_file_index cached_map_files_find_free_map(long size, short type)
{
    long best = -1;
    long first, last;
    switch (type) {
    case _scenario_type_shared: first = 1; last = 1; break;
    case _scenario_type_single_player_shared: first = 2; last = 2; break;
    case _scenario_type_multiplayer: first = 3; last = 12; break;
    case _scenario_type_campaign: first = 13; last = 14; break;
    case _scenario_type_mainmenu: first = 0; last = 0; break;
    // match: 0x205db8: without it the type switch gains cmplwi r11,4 / bgt to a default that spills first and last to the stack
    default: __assume(0);
    }
    for (long index = first; index <= last; ++index) {
        if (xenon_game_state_globals.active_file_index != index && xenon_game_state_globals.pending_file_index != index) {
            if (::cached_map_file_get_size((e_map_file_index)index) >= (unsigned long)size && new_slot_is_better_fit(best,
        index)) best = index;
        }
    }
    if (cache_files_windows_map_files_enabled()) cached_map_file_close(best);
    return (e_map_file_index)best;
}


// @address 0x77dee0 g_asynchronous_io_arena

// 0x1f3bf8


static __forceinline bool cache_files_windows_override_enabled()
{
    return CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
}

static __forceinline bool cache_files_windows_file_handle_valid(void *file_handle)
{
    return file_handle != 0 && file_handle != (void *)-1;
}

// @address 0x204160 cached_map_file_open
extern "C" bool cached_map_file_open(s_cached_map_file *file, const char *path)
{
#if !defined(_XBOX) || defined(__clang__)
    // A reused record can still contain the previous map's arena slot.
    file->bulk_read_handle = -1;
    file->overlapped_handle = (void *)-1;
#endif
    bool result = false;
    unsigned long access = cache_files_windows_override_enabled() ? 1 : 11;
    e_file_open_disposition disposition = (e_file_open_disposition)(cache_files_windows_override_enabled() ? 0 : 3);
    unsigned long attributes = cache_files_windows_override_enabled() ? 1 : 17;
    c_synchronized_long done(0);
    s_create_file_task task;
    async_create_file(path, access, disposition, attributes, _async_category_none,
            _async_priority_blocking_generic, (s_file_handle
        *)&file->handle, &task);
    while (async_create_file_callback((s_async_task *)&task) != _async_completion_done)
        ;
    if (cache_files_windows_file_handle_valid((void *)file->handle))
    {
        for (long file_index = 31; file_index >= 0; file_index--)
        {
            if (!g_asynchronous_io_arena.valid_files.test(file_index))
            {
                if (asynchronous_io_arena_open_file(&g_asynchronous_io_arena, file_index, 0, path))
                    file->bulk_read_handle = file_index;
                break;
            }
        }
#if !defined(_XBOX) || defined(__clang__)
        if (file->bulk_read_handle == -1)
        {
            CloseHandle(file->handle);
            file->handle = (void *)-1;
            return false;
        }
#endif
        async_create_file(path, access, _file_open_disposition_open_existing, attributes | 8, _async_category_none,
            _async_priority_blocking_generic,
            (s_file_handle *)&file->overlapped_handle, &task);
        while (async_create_file_callback((s_async_task *)&task) != _async_completion_done)
            ;
#if !defined(_XBOX) || defined(__clang__)
        // The create task is done even when the underlying open failed.
        if (!cache_files_windows_file_handle_valid(file->overlapped_handle))
        {
            g_asynchronous_io_arena.close_file(file->bulk_read_handle);
            file->bulk_read_handle = -1;
            CloseHandle(file->handle);
            file->handle = (void *)-1;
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
extern "C" void cached_map_file_close(long index)
{
    s_cached_map_file *file = cache_files_windows_map_file_get(index);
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
        g_asynchronous_io_arena.close_file(slot);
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
        g_asynchronous_io_arena.close_file(file->bulk_read_handle);
        cache_files_windows_async_close_file(file->overlapped_handle, _async_category_none,
            _async_priority_blocking_generic, &done);
        internal_async_yield_until_done(&done, simple_yield_function, 0, 0, 0, 0);
        file->overlapped_handle = (void *)-1;
    }
    memset(&file->header, 0, sizeof(file->header));
#endif
}


static __forceinline const cache_files_windows_range *cache_files_windows_range_find(long x)
{
  const cache_files_windows_range *result = 0;
  for (unsigned long i = 0; i < 5; i++) {
    const cache_files_windows_range *range = &k_cache_file_ranges[i];
    if (x >= range->minimum && x <= range->maximum) {
      result = range;
      break;
    }
  }
  return result;
}

unsigned long cached_map_file_get_size(enum e_map_file_index index)
{
  long result = 0;
  const cache_files_windows_range *range = cache_files_windows_range_find(((long)index));
  if (range)
    result = range->value;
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

void cached_map_file_get_path(e_map_file_index index, char *path, unsigned int size)
{
    // match: 0x206080: strncpy gets li r5,256 and the terminator is stb 0xff(path); without it size stays in r29 and path+size-1 is computed
    __assume(size == 256);
    const cache_files_windows_range *range = cache_files_windows_range_find(index);
    strncpy(path, "", size);
    path[size - 1] = 0;
    if (range)
        csnzprintf(path, size, "%scache%03d%s", cached_map_file_get_directory(index), index, ".map");
}

// 0x1f5c40


// @address 0x2061d0 copy_and_strip_suffix
extern "C" void copy_and_strip_suffix(const char *src, char *dst)
{
    int length = strcspn(src, ".");
    unsigned int count = length + 1;
    if (count < 256)
        count = length + 1;
    else
        count = 256;
    strncpy(dst, src, count);
    dst[count - 1] = 0;
    ::csstrnlwr((char *)(dst), 256);
}

// @address 0x91f88 cache_files_windows_is_external_map_path
extern "C" bool cache_files_windows_is_external_map_path(const char *path)
{
    return strstr(path, ":\\") != NULL && strstr(path, cache_files_map_directory()) == NULL;
}

// @address 0x206238 canonicalize_map_path
extern "C" void canonicalize_map_path(const char *path, c_static_string<256> *buffer)
{
    char clean_path[256];
    char clean_name[256];
    const char *name;
    const char *last;

    if (cache_files_windows_is_external_map_path(path)) {
        // TU2: a map redirected into a map pack keeps its own (map directory) name as its canonical path
        char unredirected_path[256];
        unredirected_path[0] = 0;
        levels_path_find_dlc_level_datum(path, unredirected_path);
        clean_path[0] = 0;
        copy_and_strip_suffix(unredirected_path, clean_path);
        buffer->print("%s.map", clean_path);
    } else {
        last = strrchr(path, '\\');
        name = last ? last + 1 : path;
        clean_name[0] = 0;
        copy_and_strip_suffix(name, clean_name);
        buffer->print("d:\\maps\\%s.map", clean_name);
    }
}

// @address 0x2062f8 map_names_are_equal
extern "C" bool map_names_are_equal(const char *path_a, const char *path_b)
{
    bool result = false;
    c_static_string<256> canonical_a;
    canonical_a.m_string[0] = 0;
    c_static_string<256> canonical_b;
    canonical_b.m_string[0] = 0;
    canonicalize_map_path(path_a, &canonical_a);
    canonicalize_map_path(path_b, &canonical_b);
    if (strcmp(canonical_a.m_string, canonical_b.m_string) == 0)
        result = true;
    return result;
}


// 0x1f3018


static __forceinline void cache_files_windows_report_io_error(bool success) { if (!success) g_async_file_io_error = GetLastError(); }

// @address 0x2034e8 ?read@s_cache_files_windows_stream_state@@UAA_NV?$c_basic_buffer@X@@PAV2@@Z
bool s_cache_files_windows_stream_state::read(c_basic_buffer<void> source, c_basic_buffer<void> *out)
{
    unsigned char done = cache_files_windows_test_wait_request(this);
    while (done == 0) {
        done = cache_files_windows_test_wait_request(this);
    }
    if (valid != 0) {
        long offset = bytes_done.peek();
        s_lruv_completion_context *context = &overlapped;
        s_cache_files_windows_completion *write_completion = &completion;
        long size = (long)source.m_size;
        context->offset = offset;
        context->completion = &write_completion->result;
        context->offset_high = 0;
        write_completion->size = size;
        write_completion->result.done.set(0);
        c_basic_buffer<void> destination = buffer;
        memcpy((void *)destination.m_address, source.m_address, source.m_size);
        bool success = WriteFileEx(file_handle, (const void *)destination.m_address, size, (OVERLAPPED *)context,
        (LPOVERLAPPED_COMPLETION_ROUTINE)lruv_complete_request) != 0;
        if (success) {
            io_pending.set(1);
        } else {
            cache_files_windows_report_io_error(success);
            valid = 0;
        }
        done = cache_files_windows_test_wait_request(this);
        while (done == 0) {
            done = cache_files_windows_test_wait_request(this);
        }
        if (valid != 0) {
            union { unsigned __int64 value; struct { unsigned long high, low; } words; } hash;
            hash.value = 0;
            *out = source;
            unsigned long count = (unsigned long)size >> 3;
            for (unsigned long i = 0; i < count; i++) {
                hash.value ^= ((const unsigned __int64 *)source.m_address)[i];
            }
            checksum = checksum ^ hash.words.high ^ hash.words.low;
        }
    }
    return valid;
}

// 0x1f33e8
// @address 0x2038b8 cache_files_initialize
extern "C" void cache_files_initialize(void)
{
#if !defined(_XBOX) || defined(__clang__)
    // The disc is already on disk. Use the engine's direct, read-only handles
    // instead of reserving 15 Xbox copy slots in each PC data directory.
    CACHE_FILES_OVERRIDE = true;
    g_cache_files_windows_stopping = false;
#else
    CACHE_FILES_OVERRIDE = !CACHE_FILES_ENABLED || !g_utility_drive_mounted;
#endif
    memset(&xenon_game_state_globals, 0, sizeof(xenon_game_state_globals));
    memset(&g_cache_files_windows_pending_load, 0, sizeof(g_cache_files_windows_pending_load));
    xenon_game_state_globals.active_file_index = -1;
    xenon_game_state_globals.pending_file_index = -1;
    xenon_game_state_globals.cached_map_file_index = -1;
    g_cache_files_windows_pending_load.copy_task_is_done.set(1);
    g_cache_files_windows_pending_load.copy_task_id = -1;
    g_cache_files_windows_pending_load.copying_to_map_file_index = -1;
    cache_files_delete_if_language_has_changed();
    cache_files_delete_if_build_number_has_changed();
    bool unused = false;
    cached_map_files_open_all(&unused);
    g_optional_cache_globals.cache_users[_optional_cache_user_cache_file_copying].callback = &g_cache_file_copy_optional_cache_callback;
}


// @address 0x2039d0 cache_file_open
extern "C" bool cache_file_open(const char *path, s_cache_file_header *header)
{
    bool result = false;
    // TU2: an external (storage device) map is always reopened, so a stale handle from an earlier mount
    // is closed first
    if (cache_files_windows_is_external_map_path(path) && cache_files_windows_is_caching_enabled())
    {
        long stale_file_index = cached_map_files_find_map(path);
        if (stale_file_index != -1)
            cached_map_file_close(stale_file_index);
    }
    long file_index = cached_map_files_find_map(path);
    if (cache_files_windows_is_external_map_path(path))
        content_catalogue_open_dlc(path, true);
    bool enabled = CACHE_FILES_OVERRIDE || (CACHE_FILES_ENABLED && !g_utility_drive_mounted);
    if (enabled)
    {
        if (file_index == -1)
        {
            file_index = 3;
#if !defined(_XBOX) || defined(__clang__)
            // Direct opens bypass the copy allocator. Respect its active and
            // pending owners before replacing the old map's three handles.
            while (file_index == xenon_game_state_globals.active_file_index ||
                   file_index == xenon_game_state_globals.pending_file_index)
                ++file_index;
            if (xenon_game_state_globals.cached_map_file_index == file_index)
            {
                xenon_game_state_globals.cached_map_file_index = NONE;
                xenon_game_state_globals.cached_map_level = NONE;
            }
            cached_map_file_close(file_index);
#endif
            if (!cached_map_file_open_for_running_off_dvd(file_index, path))
                file_index = -1;
        }
    }
    if (file_index != -1)
    {
        xenon_game_state_globals.active_file_index = file_index;
        *header = xenon_game_state_globals.files[file_index].header;
        result = true;
    }
    return result;
}

extern "C" {


}
static __forceinline void cache_files_windows_header_construct(s_cache_file_header *header)
{
    header->source_path[0] = 0;
    header->build[0] = 0;
    header->name[0] = 0;
    header->tag_path[0] = 0;
    header->creator_name[0] = 0;
    header->ranges[0].start = 0;
    header->ranges[0].size = 0;
    header->ranges[1].start = 0;
    header->ranges[1].size = 0;
    header->ranges[2].start = 0;
    header->ranges[2].size = 0;
    header->ranges[3].start = 0;
    header->ranges[3].size = 0;
    header->ranges[4].start = 0;
    header->ranges[4].size = 0;
    header->ranges[5].start = 0;
    header->ranges[5].size = 0;
}
static __forceinline e_map_file_index cached_map_file_index_from_level(long level)
{
    e_map_file_index index = _map_file_index_none;
    switch (level)
    {
    case _cache_file_level_mainmenu: index = _map_file_index_mainmenu; break;
    case _cache_file_level_multiplayer: index = _map_file_index_shared; break;
    case _cache_file_level_campaign: index = _map_file_index_single_player_shared; break;
    }
    return index;
}
static __forceinline s_cached_map_file *cached_map_file_get_for_level(long level)
{
    s_cached_map_file *file = 0;
    e_map_file_index index = cached_map_file_index_from_level(level);
    if (index != _map_file_index_none)
        file = cache_files_windows_map_file_get(index);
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
extern "C" void cached_map_files_open_all(bool *success_out)
{
    bool result = false;
    bool deleted_older = true;
    bool level_loaded[3];
    for (long level = 0; level < 3; level++)
        level_loaded[level] = true;

    if (!cache_files_windows_override_enabled())
    {
        cached_map_files_delete(k_number_of_map_files, k_number_of_legacy_map_files);
        for (long index = 0; index < 15; index++)
        {
            s_cached_map_file *file = &xenon_game_state_globals.files[index];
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
                        cached_map_files_delete((e_map_file_index)(index + 1), k_number_of_map_files);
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
                            cache_map_file_nuke(index, 0, 9, (unsigned char *)&complete, &read_done);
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
                    cache_files_windows_header_construct((&read_header));
                    valid = cache_files_windows_read_header((&file->header)->source_path, &read_header);
                    if (valid)
                        valid = memcmp((&file->header)->digest.hashes,
                                       (&read_header)->digest.hashes, sizeof(read_header.digest.hashes)) == 0;
                    if (valid)
                        valid = CompareFileTime((const FILETIME *)&(&read_header)->creation_date,
                                             (const FILETIME *)&(&file->header)->creation_date) == 0;
                }

                if (valid && index != 0 && index != 1 && index != 2)
                {
                    for (long level = 0; valid && level < 3; level++)
                    {
                        if (((&file->header)->shared_map_usage & (1 << level)) != 0)
                        {
                            valid = level_loaded[level];
                            if (valid)
                            {
                                s_cached_map_file *level_file = cached_map_file_get_for_level(level);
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
                case _cache_file_level_mainmenu: level_loaded[0] = false; break;
                case _cache_file_level_multiplayer: level_loaded[1] = false; break;
                case _cache_file_level_campaign: level_loaded[2] = false; break;
                }
            }
        }
    }
    else
    {
        for (long index = 0; index < 15; index++)
        {
            s_cached_map_file *file = &xenon_game_state_globals.files[index];
            file->handle = (void *)-1;
            file->overlapped_handle = (void *)-1;
        }

        const struct
        {
            const char *path;
            e_cache_file_level level;
        } levels[] =
        {
            { "levels\\ui\\mainmenu\\mainmenu", _cache_file_level_mainmenu },
            { "levels\\shared\\shared\\shared", _cache_file_level_multiplayer },
            { "levels\\shared\\shared\\campaign", _cache_file_level_campaign },
        };
        const long level_count = NUMBEROF(levels);
        for (long index = 0; index < level_count; index++)
            level_loaded[index] = cached_map_file_open_for_running_off_dvd(levels[index].level, levels[index].path);
    }

    *success_out = !result;
    if (g_utility_drive_mounted != 0)
        XFlushUtilityDrive();
}

// @rdata 0x820398d8..0x82039960
// @address 0x398d8 k_cache_file_ranges
const cache_files_windows_range k_cache_file_ranges[5] =
{
    { 0, 0, 0x4100000 },
    { 1, 1, 0xbe00000 },
    { 2, 2, 0x22600000 },
    { 3, 12, 0x9600000 },
    { 13, 14, 0x1f400000 }
};
static const long k_cache_copy_priorities[7] = { 0, 2, 2, 2, 2, 2, 2 };
static const long k_cache_copy_buffer_sizes[7] = { 0x40000, 0x100000, 0x100000, 0x100000, 0x100000, 0x100000, 0x100000 };
// @rdata-end





class c_sound_cache_hash_source;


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
    return async_task_add_ex(priority, &task, _async_category_cache_files, async_copy_position_callback, done, true);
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
    return async_task_add_ex(priority, &task, _async_category_cache_files, async_validify_file_callback, done, true);
}

static __forceinline long cache_files_windows_failure_count(const char *path)
{
    s_failed_map *failed_map = find_failed_map(path);
    long failure_count = 0;
    if (failed_map != 0)
        failure_count = failed_map->failure_count;
    return failure_count;
}

static __forceinline bool cache_files_windows_map_failed_too_often(const char *path)
{
    long maximum_failures = 3;
    return cache_files_windows_failure_count(path) >= maximum_failures;
}

static __forceinline void cache_files_windows_clear_failed_map(const char *path)
{
    s_failed_map *failed_map = find_failed_map(path);
    if (failed_map != 0)
        memset(failed_map, 0, sizeof(*failed_map));
}

static __forceinline bool cache_files_windows_request_pending()
{
    return g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string[0] != 0;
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

static __forceinline void cache_files_windows_stream_begin(
    s_cache_files_windows_stream_state *source, s_file_handle file_handle, long offset, long checksum, bool flag,
        c_basic_buffer<void> buffer)
{
    source->checksum = checksum;
    source->valid = flag;
    source->file_handle = file_handle.handle;
    __lwsync();
    _InterlockedExchange(&source->bytes_done.value, offset);
    source->buffer = buffer;
    __lwsync();
    _InterlockedExchange(&source->io_pending.value, 0);
}

static __forceinline void cache_files_windows_stream_end(s_cache_files_windows_stream_state *source, volatile long *offset, long *checksum)
{
    long unused_progress = source->io_pending.value;
    __lwsync();
    source->buffer.m_address = 0;
    source->buffer.m_size = 0;
    source->active = false;
    long streamed = source->bytes_done.value;
    __lwsync();
    *offset = streamed;
    // match: 0x204da8: volatile completion read is required; stream-begin writes stay nonvolatile for scheduling.
    const volatile long &completed_checksum = source->checksum;
    *checksum = completed_checksum;
}


// @address 0x204da8 cache_file_copy_do_action
extern "C" bool cache_file_copy_do_action()
{
    bool success = true;
    long next_state = g_cache_files_windows_pending_load.copy_state;
    long priority = k_cache_copy_priorities[g_cache_files_windows_pending_load.m_cached_maps[0].level];
    switch (g_cache_files_windows_pending_load.copy_state)
    {
    case _cache_file_copy_idle:
        if (cache_files_windows_request_pending())
        {
            if (!cache_files_windows_map_failed_too_often(g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string)
                && cache_files_get_file_status(g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string) != 3)
            {
                canonicalize_map_path(g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string,
                    &g_cache_files_windows_pending_load.copying_map_file_path);
                memcpy(&g_cache_files_windows_pending_load.m_cached_maps[0], &g_cache_files_windows_pending_load.m_cached_maps[1],
                    sizeof(g_cache_files_windows_pending_load.m_cached_maps[0]));
                // TU2: an external map's storage is made ready first
                next_state = cache_files_windows_is_external_map_path(g_cache_files_windows_pending_load.copying_map_file_path.m_string)
                    ? _cache_file_copy_make_source_ready : _cache_file_copy_open_source;
            }
        }
        memset(&g_cache_files_windows_pending_load.m_cached_maps[1], 0, sizeof(g_cache_files_windows_pending_load.m_cached_maps[1]));
        g_cache_files_windows_pending_load.finish_reason = _cache_file_copy_pending;
        break;
    case _cache_file_copy_make_source_ready:
        content_catalogue_open_dlc(g_cache_files_windows_pending_load.copying_map_file_path.m_string, true);
        next_state = _cache_file_copy_open_source;
        break;
    case _cache_file_copy_open_source:
        g_cache_files_windows_pending_load.copy_task_id = cache_files_windows_async_create_file(
            g_cache_files_windows_pending_load.copying_map_file_path.m_string, _async_category_cache_files, (e_async_priority)priority,
            (s_file_handle *)&g_cache_files_windows_pending_load.source_file_handle,
            (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
        next_state = _cache_file_copy_source_opened;
        break;
    case _cache_file_copy_source_opened:
        success = cache_files_windows_file_handle_valid(g_cache_files_windows_pending_load.source_file_handle);
        next_state = _cache_file_copy_read_header;
        break;
    case _cache_file_copy_read_header:
        memset(&g_cache_files_windows_pending_load.copy_file_header, 0, sizeof(g_cache_files_windows_pending_load.copy_file_header));
        g_cache_files_windows_pending_load.copy_task_id = async_read_header(g_cache_files_windows_pending_load.source_file_handle,
            &g_cache_files_windows_pending_load.copy_file_header, sizeof(g_cache_files_windows_pending_load.copy_file_header), 0, 1, priority,
            (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_bytes_transferred,
            (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done, false);
        next_state = g_cache_files_windows_pending_load.copy_task_id != -1
            ? _cache_file_copy_verify_header : _cache_file_copy_read_header;
        break;
    case _cache_file_copy_verify_header:
        cache_file_header_to_host(&g_cache_files_windows_pending_load.copy_file_header);
        cache_files_windows_current_file_time(&g_cache_files_windows_pending_load.copy_file_header.slot_modification_date);
        strncpy(g_cache_files_windows_pending_load.copy_file_header.source_path, g_cache_files_windows_pending_load.copying_map_file_path.m_string, 256);
        g_cache_files_windows_pending_load.copy_file_header.source_path[255] = 0;
        success = g_cache_files_windows_pending_load.copy_bytes_transferred.peek() == sizeof(g_cache_files_windows_pending_load.copy_file_header);
        success = success &&
            cache_file_header_verify(
                &g_cache_files_windows_pending_load.copy_file_header, g_cache_files_windows_pending_load.copying_map_file_path.m_string, false);
        if (success)
        {
            unsigned long mismatch_mask;
            if (!file_compare_last_modification_dates(&g_cache_files_windows_pending_load.copy_file_header, &mismatch_mask))
                success = false;
        }
        next_state = _cache_file_copy_get_size;
        break;
    case _cache_file_copy_get_size:
        g_cache_files_windows_pending_load.copy_task_id = async_get_file_size(
            cache_files_windows_handle_from_slot(g_cache_files_windows_pending_load.source_file_handle),
            (unsigned long *)&g_cache_files_windows_pending_load.source_file_size, _async_category_cache_files, (e_async_priority)priority,
            (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
        next_state = _cache_file_copy_verify_size;
        break;
    case _cache_file_copy_verify_size:
        success = g_cache_files_windows_pending_load.source_file_size != (unsigned long)-1;
        success = success && g_cache_files_windows_pending_load.source_file_size > sizeof(g_cache_files_windows_pending_load.copy_file_header);
        g_cache_files_windows_pending_load.running_realtime_checksum = 0;
        next_state = _cache_file_copy_create_destination;
        break;
    case _cache_file_copy_create_destination:
        {
            s_cache_file_header *header = &g_cache_files_windows_pending_load.copy_file_header;
            long free_map = cached_map_files_find_free_map(header->size, header->scenario_type);
            if (free_map != -1)
            {
                g_cache_files_windows_pending_load.copying_to_map_file_index = free_map;
                g_cache_files_windows_pending_load.nuke_cache_file_success = 0;
                g_cache_files_windows_pending_load.copy_task_id = cache_map_file_nuke(free_map, 1, priority,
                    &g_cache_files_windows_pending_load.nuke_cache_file_success, &g_cache_files_windows_pending_load.copy_task_is_done);
                next_state = _cache_file_copy_destination_created;
            }
        }
        break;
    case _cache_file_copy_destination_created:
#if !defined(_XBOX) || defined(__clang__)
        // transfer_size still describes the source header read.
        success = g_cache_files_windows_pending_load.nuke_cache_file_success != 0;
#else
        success = g_cache_files_windows_pending_load.copy_bytes_transferred.peek() == sizeof(g_cache_files_windows_pending_load.copy_file_header);
#endif
        next_state = _cache_file_copy_flush_destination;
        break;
    case _cache_file_copy_flush_destination:
        g_cache_files_windows_pending_load.copy_task_id = cache_files_windows_async_flush_file(
            xenon_game_state_globals.files[g_cache_files_windows_pending_load.copying_to_map_file_index].handle, _async_category_cache_files,
            (e_async_priority)priority, (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
        next_state = _cache_file_copy_begin_stream;
        break;
    case _cache_file_copy_begin_stream:
        g_cache_files_windows_pending_load.copy_bytes_transferred.set(0);
        g_cache_files_windows_pending_load.total_copy_bytes_transferred = sizeof(g_cache_files_windows_pending_load.copy_file_header);
        g_cache_files_windows_pending_load.copy_start_time_ms = GetTickCount();
        next_state = _cache_file_copy_stream;
        break;
    case _cache_file_copy_stream:
        {
            long buffer_size = k_cache_copy_buffer_sizes[g_cache_files_windows_pending_load.m_cached_maps[0].level];
            cache_file_copy_allocate_buffer(buffer_size);
        }
        if (g_cache_files_windows_pending_load.buffer != 0)
        {
            __lwsync();
            _InterlockedExchange(&g_cache_files_windows_pending_load.copy_abort_signal.value, 0);
            cache_files_windows_stream_begin(&g_cache_files_windows_stream_state,
                cache_files_windows_handle_from_slot((void
        *)xenon_game_state_globals.files[g_cache_files_windows_pending_load.copying_to_map_file_index].handle),
                g_cache_files_windows_pending_load.total_copy_bytes_transferred, g_cache_files_windows_pending_load.running_realtime_checksum, success,
                c_basic_buffer<void>(g_cache_files_windows_pending_load.buffer,
                    g_cache_files_windows_pending_load.buffer_size / 2));
            g_cache_files_windows_stream_state.active = success;
            long second_half = g_cache_files_windows_pending_load.buffer_size / 2;
            g_cache_files_windows_pending_load.copy_task_id = gui_custom_bitmap_storage_queue_async_read((e_async_priority)priority,
                g_cache_files_windows_pending_load.source_file_handle, (unsigned long)g_cache_files_windows_pending_load.total_copy_bytes_transferred,
                g_cache_files_windows_pending_load.source_file_size - (unsigned long)g_cache_files_windows_pending_load.total_copy_bytes_transferred,
                (const s_gui_custom_bitmap_storage_hash *)0,
                c_basic_buffer<void>(g_cache_files_windows_pending_load.buffer + second_half, second_half),
                &g_cache_files_windows_stream_state, c_basic_buffer<void>(),
                &g_cache_files_windows_pending_load.copy_finished_success, &g_cache_files_windows_pending_load.copy_abort_signal,
                (c_synchronized_long *)0, &g_cache_files_windows_pending_load.copy_task_is_done);
            next_state = _cache_file_copy_stream_finished;
        }
        else
        {
            next_state = _cache_file_copy_stream;
        }
        break;
    case _cache_file_copy_stream_finished:
        {
            cache_files_windows_stream_end(&g_cache_files_windows_stream_state, &g_cache_files_windows_pending_load.total_copy_bytes_transferred,
                &g_cache_files_windows_pending_load.running_realtime_checksum);
            if ((unsigned long)g_cache_files_windows_pending_load.total_copy_bytes_transferred >= g_cache_files_windows_pending_load.source_file_size)
            {
                success = cache_file_checksum_to_host(g_cache_files_windows_pending_load.running_realtime_checksum)
                    == g_cache_files_windows_pending_load.copy_file_header.realtime_checksum;
                next_state = _cache_file_copy_flush_complete;
            }
            else
            {
                long armed_value = g_cache_files_windows_pending_load.copy_abort_signal.value;
                __lwsync();
                success = armed_value != 0;
                next_state = _cache_file_copy_stream;
            }
        }
        break;
    case _cache_file_copy_begin_copy:
        g_cache_files_windows_pending_load.copy_bytes_transferred.set(0);
        g_cache_files_windows_pending_load.total_copy_bytes_transferred = sizeof(g_cache_files_windows_pending_load.copy_file_header);
        g_cache_files_windows_pending_load.copy_start_time_ms = GetTickCount();
        next_state = _cache_file_copy_copy_chunk;
        break;
    case _cache_file_copy_copy_chunk:
        {
            long buffer_size = k_cache_copy_buffer_sizes[g_cache_files_windows_pending_load.m_cached_maps[0].level];
            cache_file_copy_allocate_buffer(buffer_size);
        }
        if (g_cache_files_windows_pending_load.buffer != 0)
        {
            long left = (long)(g_cache_files_windows_pending_load.source_file_size - (unsigned
        long)g_cache_files_windows_pending_load.total_copy_bytes_transferred);
            g_cache_files_windows_pending_load.intended_copy_bytes_transferred = g_cache_files_windows_pending_load.buffer_size > left
                ? left
                : g_cache_files_windows_pending_load.buffer_size;
            g_cache_files_windows_pending_load.copy_task_id = cache_files_windows_async_copy_position(
                g_cache_files_windows_pending_load.source_file_handle,
                (void *)xenon_game_state_globals.files[g_cache_files_windows_pending_load.copying_to_map_file_index].handle,
                g_cache_files_windows_pending_load.buffer, g_cache_files_windows_pending_load.intended_copy_bytes_transferred,
                g_cache_files_windows_pending_load.total_copy_bytes_transferred, g_cache_files_windows_pending_load.total_copy_bytes_transferred, true,
                (e_async_priority)priority, &g_cache_files_windows_pending_load.copy_bytes_transferred,
                (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
            next_state = _cache_file_copy_chunk_copied;
        }
        else
        {
            next_state = _cache_file_copy_copy_chunk;
        }
        break;
    case _cache_file_copy_chunk_copied:
        success = g_cache_files_windows_pending_load.intended_copy_bytes_transferred == g_cache_files_windows_pending_load.copy_bytes_transferred.peek();
        g_cache_files_windows_pending_load.running_realtime_checksum ^= cache_files_windows_realtime_checksum(
            g_cache_files_windows_pending_load.buffer, g_cache_files_windows_pending_load.copy_bytes_transferred.peek());
        if (success)
        {
            g_cache_files_windows_pending_load.total_copy_bytes_transferred += g_cache_files_windows_pending_load.copy_bytes_transferred.peek();
            if ((unsigned long)g_cache_files_windows_pending_load.total_copy_bytes_transferred >= g_cache_files_windows_pending_load.source_file_size)
            {
                success = cache_file_checksum_to_host(g_cache_files_windows_pending_load.running_realtime_checksum)
                    == g_cache_files_windows_pending_load.copy_file_header.realtime_checksum;
                next_state = _cache_file_copy_flush_complete;
            }
            else
            {
                next_state = _cache_file_copy_copy_chunk;
            }
        }
        break;
    case _cache_file_copy_flush_complete:
        g_cache_files_windows_pending_load.copy_task_id = cache_files_windows_async_flush_file(
            xenon_game_state_globals.files[g_cache_files_windows_pending_load.copying_to_map_file_index].handle, _async_category_cache_files,
            (e_async_priority)priority, (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
        next_state = _cache_file_copy_write_header;
        break;
    case _cache_file_copy_write_header:
        {
            s_cached_map_file *file = cache_files_windows_map_file_get(g_cache_files_windows_pending_load.copying_to_map_file_index);
            cache_files_windows_current_file_time(&g_cache_files_windows_pending_load.copy_file_header.slot_modification_date);
            g_cache_files_windows_pending_load.validify_cache_file_success = 0;
            cache_file_header_to_disk(&g_cache_files_windows_pending_load.copy_file_header);
            g_cache_files_windows_pending_load.copy_task_id = cache_files_windows_async_write_header((void *)file->handle,
                &g_cache_files_windows_pending_load.copy_file_header, sizeof(g_cache_files_windows_pending_load.copy_file_header),
                cached_map_file_get_size((e_map_file_index)g_cache_files_windows_pending_load.copying_to_map_file_index), true,
                (bool *)&g_cache_files_windows_pending_load.validify_cache_file_success, (e_async_priority)priority,
                (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
            next_state = _cache_file_copy_header_written;
        }
        break;
    case _cache_file_copy_header_written:
        cache_file_header_to_host(&g_cache_files_windows_pending_load.copy_file_header);
        success = g_cache_files_windows_pending_load.validify_cache_file_success;
        next_state = _cache_file_copy_complete;
        break;
    case _cache_file_copy_complete:
        g_cache_files_windows_pending_load.finish_reason = success;
        next_state = _cache_file_copy_cancel;
        break;
    case _cache_file_copy_cancel:
#if !defined(_XBOX) || defined(__clang__)
        // Cancellation skips stream_finished. Idle has waited for the worker,
        // so detach its view before the copy buffer can return to the allocator.
        if (g_cache_files_windows_stream_state.active)
            cache_files_windows_stream_end(&g_cache_files_windows_stream_state, &g_cache_files_windows_pending_load.total_copy_bytes_transferred,
                &g_cache_files_windows_pending_load.running_realtime_checksum);
#endif
        next_state = _cache_file_copy_close_source;
        break;
    case _cache_file_copy_close_source:
        if (cache_files_windows_file_handle_valid(g_cache_files_windows_pending_load.source_file_handle))
            g_cache_files_windows_pending_load.copy_task_id = cache_files_windows_async_close_source(
                g_cache_files_windows_pending_load.source_file_handle, _async_category_none,
            _async_priority_blocking_generic,
                (c_synchronized_long *)&g_cache_files_windows_pending_load.copy_task_is_done);
        next_state = _cache_file_copy_finish;
        break;
    case _cache_file_copy_finish:
        {
            s_cache_files_windows_copy_request request;
            memcpy(&request, &g_cache_files_windows_pending_load.m_cached_maps[0], sizeof(request));
            switch (g_cache_files_windows_pending_load.finish_reason)
            {
            case _cache_file_copy_succeeded:
                memcpy(&cache_files_windows_map_file_get(g_cache_files_windows_pending_load.copying_to_map_file_index)->header,
                    &g_cache_files_windows_pending_load.copy_file_header, sizeof(g_cache_files_windows_pending_load.copy_file_header));
                memset(&g_cache_files_windows_pending_load.copy_file_header, 0, sizeof(g_cache_files_windows_pending_load.copy_file_header));
                cache_files_windows_clear_failed_map(request.name.m_string);
                break;
            case _cache_file_copy_failed:
#if !defined(_XBOX) || defined(__clang__)
                // Otherwise the status lookup treats the retry as a priority
                // change to the failed copy, which is about to be discarded.
                g_cache_files_windows_pending_load.copying_map_file_path.m_string[0] = 0;
#endif
                if (!cache_files_windows_map_failed_too_often(request.name.m_string))
                    cache_files_copy_map(request.name.m_string, request.level);
                break;
            }
            cache_file_copy_release_buffer();
            g_cache_files_windows_pending_load.copying_to_map_file_index = -1;
            memset(&g_cache_files_windows_pending_load.copy_file_header, 0, sizeof(g_cache_files_windows_pending_load.copy_file_header));
            memset(&g_cache_files_windows_pending_load.m_cached_maps[0], 0, sizeof(g_cache_files_windows_pending_load.m_cached_maps[0]));
            g_cache_files_windows_pending_load.copying_map_file_path.m_string[0] = 0;
            g_cache_files_windows_pending_load.source_file_handle = (void *)-1;
            next_state = _cache_file_copy_idle;
        }
        break;
    default:
        // match: 0x204da8: without it the state switch gains cmplwi r9,22 / bgt before the jump table
        __assume(0);
    }
    if (g_cache_files_windows_pending_load.release_buffer)
    {
        cache_file_copy_release_buffer();
        g_cache_files_windows_pending_load.release_buffer = false;
    }
    if (success)
    {
        g_cache_files_windows_pending_load.last_copy_state = g_cache_files_windows_pending_load.copy_state;
        g_cache_files_windows_pending_load.copy_state = next_state;
    }
    else
    {
        cache_file_copy_release_buffer();
        cache_file_map_has_failed(g_cache_files_windows_pending_load.copying_map_file_path.m_string,
        g_cache_files_windows_pending_load.m_cached_maps[0].level);
        g_cache_files_windows_pending_load.copy_state = _cache_file_copy_cancel;
        g_cache_files_windows_pending_load.finish_reason = _cache_file_copy_failed;
    }
    return success;
}

#if !defined(_XBOX) || defined(__clang__)
// The copy worker borrows both halves of the physical resize buffer. Stop
// before unloading the map can call the resize listener or recycle the buffer.
void cache_files_windows_stop_copying()
{
    if (g_cache_files_windows_stopping)
        return;
    g_cache_files_windows_stopping = true;
    s_cache_file_copy_globals &load = g_cache_files_windows_pending_load;
    memset(&load.m_cached_maps[1], 0, sizeof(load.m_cached_maps[1]));
    cache_files_windows_cancel_active_copy();
    // Run only the existing cancel, close and finish states. A source close
    // may already be in flight. Never submit another one or retry a failed map.
    while (load.copy_state != _cache_file_copy_idle)
    {
        if (!load.copy_task_is_done.peek())
        {
            async_task_change_priority(load.copy_task_id, _async_priority_blocking_generic);
            internal_async_yield_until_done(&load.copy_task_is_done, simple_yield_function, 0, 0, 0, 0);
        }
        load.finish_reason = _cache_file_copy_cancelled;
        cache_file_copy_do_action();
    }
}

// Map unload intentionally keeps cached and shared files for the next map.
// At terminal shutdown their consumers are gone and async close is still alive.
void cache_files_windows_dispose_files()
{
    xenon_game_state_globals.active_file_index = NONE;
    xenon_game_state_globals.pending_file_index = NONE;
    xenon_game_state_globals.cached_map_file_index = NONE;
    xenon_game_state_globals.cached_map_level = NONE;
    for (long i = 0; i < k_number_of_map_files; ++i)
        cached_map_file_close(i);
    asynchronous_io_arena_dispose();
    port_resource_dispose_page_history();
}
#endif

// @address 0x91c70 cache_files_copy_map
extern "C" long cache_files_copy_map(const char *path, long level)
{
#if !defined(_XBOX) || defined(__clang__)
    if (g_cache_files_windows_stopping)
        return 0;
#endif
    long result = 0;
    long status = cache_files_get_file_status(path);
    c_static_string<256> canonical_path;
    canonicalize_map_path(path, &canonical_path);
    if (status == 0)
    {
        bool request = false;
        if (!cache_files_windows_is_caching_enabled())
        {
            if (!cache_files_windows_request_pending() || level >= g_cache_files_windows_pending_load.m_cached_maps[1].level)
                request = true;
        }
        else
        {
            request = level <= 2;
        }
        if (request)
        {
            memset(&g_cache_files_windows_pending_load.m_cached_maps[1], 0, sizeof(g_cache_files_windows_pending_load.m_cached_maps[1]));
            g_cache_files_windows_pending_load.m_cached_maps[1].name.set(canonical_path.get_string());
            g_cache_files_windows_pending_load.m_cached_maps[1].level = level;
            result = 1;
        }
    }
    else if (status == 2)
    {
        if (map_names_are_equal(canonical_path.get_string(), g_cache_files_windows_pending_load.m_cached_maps[0].name.m_string))
            g_cache_files_windows_pending_load.m_cached_maps[0].level = level;
        result = 1;
    }
    else if (status == 1)
    {
        if (map_names_are_equal(canonical_path.get_string(), g_cache_files_windows_pending_load.m_cached_maps[1].name.m_string))
            g_cache_files_windows_pending_load.m_cached_maps[1].level = level;
        result = 1;
    }
    else if (status == 3)
    {
        result = 1;
    }

    if (g_cache_files_windows_pending_load.m_cached_maps[0].name.m_string[0] != 0
        && cache_files_windows_request_pending()
        && g_cache_files_windows_pending_load.m_cached_maps[1].level >= g_cache_files_windows_pending_load.m_cached_maps[0].level)
    {
        cache_files_windows_cancel_active_copy();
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
        if (cache_files_get_file_status(action.map_name) == 0)
            cache_files_copy_map(action.map_name, load_action);
    }
    else
    {
        cache_files_copy_map(action.map_name, action.action);
    }
}

// @address 0x91e90 cache_files_get_file_status
extern "C" long cache_files_get_file_status(const char *path)
{
    c_static_string<256> canonical_path;
    canonicalize_map_path(path, &canonical_path);
    if (cached_map_files_find_map(canonical_path.get_string()) != NONE)
        return 3;
    if (cache_files_windows_map_failed_too_often(path))
        return 4;
    if (cache_files_get_current_load_action(path) != NONE)
        return 2;
    if (!cache_files_windows_is_caching_enabled() && cache_files_get_pending_load_action(path) != NONE)
        return 1;
    return 0;
}

// @address 0x91ac8 cache_files_copy_do_work
extern "C" void cache_files_copy_do_work(void)
{
#if !defined(_XBOX) || defined(__clang__)
    if (g_cache_files_windows_stopping)
        return;
#endif
    if (!cache_files_windows_override_enabled())
    {
        if (g_cache_files_windows_pending_load.copy_task_is_done.peek() != 0)
            cache_file_copy_do_action();
        return;
    }

    s_cache_files_windows_cached_map *request = &g_cache_files_windows_pending_load.m_cached_maps[1];
    if (request->name.m_string[0] == 0)
        return;

    s_failed_map *failed_map = find_failed_map(request->name.m_string);
    bool failed_too_often = failed_map && failed_map->failure_count >= 3;
    if (!failed_too_often && cache_files_get_file_status(request->name.m_string) != 3)
    {
        long level = request->level;
        if (xenon_game_state_globals.active_file_index != xenon_game_state_globals.cached_map_file_index)
        {
            if (xenon_game_state_globals.cached_map_file_index != NONE)
            {
                if (xenon_game_state_globals.cached_map_file_index == xenon_game_state_globals.pending_file_index
                    || xenon_game_state_globals.cached_map_level > level)
                {
                    memset(request, 0, sizeof(*request));
                    return;
                }
                cached_map_file_close(xenon_game_state_globals.cached_map_file_index);
                xenon_game_state_globals.cached_map_file_index = NONE;
                xenon_game_state_globals.cached_map_level = NONE;
            }
        }
        else
        {
            xenon_game_state_globals.cached_map_file_index = NONE;
            xenon_game_state_globals.cached_map_level = NONE;
        }

        long index = cached_map_files_find_free_map(0, 1);
        if (cached_map_file_open_for_running_off_dvd(index, request->name.m_string))
        {
            xenon_game_state_globals.cached_map_file_index = index;
            xenon_game_state_globals.cached_map_level = level;
        }
        else
        {
            cache_file_map_has_failed(request->name.m_string, level);
        }
    }
    memset(request, 0, sizeof(*request));
}
