#ifndef CACHE_CACHE_FILES_WINDOWS_H
#define CACHE_CACHE_FILES_WINDOWS_H

#include "saved_games/game_state_xenon_globals.h"
#include "cache/map_file_index_types.h"
#include "cache/cache_file_decompressor.h"
#include "cseries/async_file_overlapped_windows.h"
#include "memory/basic_buffer.h"
#include "memory/lruv_cache_internal.h"
#include "saved_games/game_state_procs_types.h"
#include <stddef.h>

enum e_cache_file_status
{
    _cache_file_not_loaded = 0,
    _cache_file_pending,
    _cache_file_loading,
    _cache_file_loaded,
    _cache_file_failed_to_load
};

// Functions defined in tu/blamlibxbox/cache_files_windows.cpp.

extern "C" long cache_files_get_file_status(const char *map_name);

void cache_file_block_until_not_busy();
extern "C" void cache_files_copy_do_work(void);

struct s_cache_file_header;
struct s_cache_files_windows_load_status;
struct s_file_handle;

extern "C" void cache_file_tag_resource_runtime_manager_start_prefetching_map(s_cache_files_windows_load_status *status, short campaign_insertion_point_index, const char *map_name);
extern "C" bool cache_file_is_ready(const char *dvd_path);
extern "C" long cache_files_get_current_load_action(const char *map_name);
extern "C" long cache_files_get_pending_load_action(const char *map_name);
extern "C" void cache_file_copy_release_buffer();
extern "C" bool cache_files_copy_in_progress_internal(float *out_progress);
extern "C" float cache_files_individual_map_progress(const char *map_name);
extern "C" void cached_map_file_close(long map_file_index);
extern "C" void cache_files_initialize(void);
extern "C" bool cache_file_open(const char *scenario_name, s_cache_file_header *header);

extern "C" void cache_files_delete_if_language_has_changed(void);
extern "C" void cache_files_delete_if_build_number_has_changed(void);
extern "C" void cache_files_copy_halt(void);
extern "C" bool map_names_are_equal(const char *name1, const char *name2);
extern "C" void cached_map_files_open_all(bool *out_all_files_valid);
void cached_map_files_delete(enum e_map_file_index start_map_file_index, enum e_map_file_index final_map_file_index);
enum e_map_file_index cached_map_files_find_free_map(long size, short scenario_type);
unsigned long cached_map_file_get_size(enum e_map_file_index map_file_index);
void cached_map_file_get_path(e_map_file_index map_file_index, char *path, unsigned int count);


// Shared declarations used by cache_files_windows.cpp.
struct s_cache_file_copy_globals;

// Stands in for a decompressor while a map is copied to the hard drive: each piece read from the disc is written
// to the copy as it is (vtable 0x3d56c).
class c_cache_file_copy_fake_decompressor : public c_cache_file_decompressor
{
public:
    virtual bool begin(c_basic_buffer<void> output_buffer);
    virtual bool decompress_buffer(c_basic_buffer<void> input_buffer, c_basic_buffer<void> *out_decompressed_buffer);
    virtual bool finish(c_basic_buffer<void> *out_decompressed_buffer);

    __forceinline void setup(s_file_handle handle, long initial_offset, long running_checksum, bool running_success,
        c_basic_buffer<void> copy_buffer);
    __forceinline void teardown(volatile long *out_copy_progress, long *out_running_checksum);
    bool check_for_doneness();

    void *m_output_file;
    c_synchronized_long m_copy_bytes_progress;
    c_synchronized_long m_copy_in_progress;
    long m_running_checksum;
    bool m_running_success;
    bool m_overall_copy_in_progress;
    s_simple_read_file_ex_overlapped_result m_overlapped_result;
    s_async_read_context m_overlapped;
    c_basic_buffer<void> m_copy_buffer;
};

typedef char cache_copy_overlapped_result_offset[(sizeof(void *) != 4 || ((offsetof(c_cache_file_copy_fake_decompressor, m_overlapped_result) == 0x18))) ? 1 : -1];
typedef char cache_copy_overlapped_offset[(sizeof(void *) != 4 || ((offsetof(c_cache_file_copy_fake_decompressor, m_overlapped) == 0x28))) ? 1 : -1];
typedef char cache_copy_bytes_progress_offset[(sizeof(void *) != 4 || ((offsetof(c_cache_file_copy_fake_decompressor, m_copy_bytes_progress) == 8))) ? 1 : -1];
typedef char cache_copy_buffer_offset[(sizeof(void *) != 4 || ((offsetof(c_cache_file_copy_fake_decompressor, m_copy_buffer) == 0x3c))) ? 1 : -1];
typedef char cache_copy_fake_decompressor_size[(sizeof(void *) != 4 || ((sizeof(c_cache_file_copy_fake_decompressor) == 0x44))) ? 1 : -1];

// Game-state proc listener of the map-copy buffer (slot 0, vtable 0x3d560).
class c_cache_file_copy_optional_cache_callback : public c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *out_memory_configuration);
    virtual void idle(const void *);
    virtual void terminate(const void *);
};

extern "C" s_cache_file_copy_globals cache_file_copy_globals;
extern "C" c_cache_file_copy_fake_decompressor g_copy_decompressor;
extern "C" c_cache_file_copy_optional_cache_callback g_cache_file_copy_optional_cache_callback;

// Shared storage read by the Windows cache implementation.
struct s_cache_file_table_of_contents;
extern "C" {
long cache_files_copy_map(const char *, long);
void main_loading_idle(void);
}

#endif // CACHE_CACHE_FILES_WINDOWS_H
