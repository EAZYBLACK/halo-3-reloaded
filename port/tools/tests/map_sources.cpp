// CPU fixture for the real PC map scan, active-map selection and header read.
// The Xbox copy functions are traps. No filesystem operations are performed.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "Failed: %s\n", #test); std::exit(1); } } while (0)
#define NUMBEROF(a) (sizeof(a) / sizeof((a)[0]))
enum e_map_file_index { _first_ui_cached_map_file, k_cached_map_files_count = 15, k_maximum_cached_map_files_count = 16 };
enum e_cache_file_shared_file_type { _shared_file_mainmenu, _shared_file_multiplayer, _shared_file_campaign };
enum { NONE = -1, _async_category_none, _async_priority_blocking_generic, simple_yield_function };
enum { _cache_file_not_loaded, _cache_file_pending, _cache_file_loading, _cache_file_loaded, _cache_file_failed_to_load };
using FILETIME = int;
struct c_synchronized_long {
    long value;
    c_synchronized_long(long v = 0) : value(v) {}
    void set(long v) { value = v; }
    long peek() const { return value; }
};
struct s_file_handle { void *handle; };
struct s_cache_file_header {
    char path[128];
    unsigned long size;
    int creation_date, shared_map_usage, shared_creation_date[3], footer_signature;
    struct { int hashes[4]; } digest;
};
struct s_cached_map_file {
    void *handle, *overlapped_handle;
    s_cache_file_header header;
    char buffer[256];
};
struct {
    s_cached_map_file cached_map_files[15];
    long open_map_file_index, locked_map_file_index, pending_map_file_index, pending_action;
} cache_file_table_of_contents;
struct s_cache_copy_request { struct { char m_string[128]; } map_name; long action; };
struct {
    c_synchronized_long copy_task_is_done;
    long copy_task_id, copying_to_map_file_index;
    s_cache_copy_request current_request, pending_request;
} cache_file_copy_globals;
struct { struct { int *callback; } cache_users[1]; } g_optional_cache_globals;
enum { _optional_cache_user_cache_file_copying };
static int g_cache_file_copy_optional_cache_callback;
static bool g_cache_files_stopping, CACHE_FILES_OVERRIDE, offline;
static bool CACHE_FILES_ENABLED = true, g_utility_drive_mounted = true;
static int opens, deletes, checks, waits;
static bool valid = true, reject_read;
static unsigned long compressed_size = 4096;

bool port_config_modded_maps() { return offline; }
void cache_file_mod_log(const char *, const char *) {}
void cache_file_header_construct(s_cache_file_header *) {}
void cache_file_header_to_host(s_cache_file_header *) {}
bool cache_file_header_verify(const s_cache_file_header *, const char *, bool) { ++checks; return valid; }
long async_read_position(void *, char *, long size, int, int, int, c_synchronized_long *bytes, c_synchronized_long *)
{
    if (reject_read) return -1;
    bytes->set(size);
    return 0;
}
long async_get_file_size(s_file_handle, unsigned long *size, int, int, c_synchronized_long *)
{
    *size = compressed_size;
    return 0;
}
void internal_async_yield_until_done(c_synchronized_long *, int, int, int, int, int) { ++waits; }
void XFlushUtilityDrive() {}
void SetLastError(int) {}
int DeleteFileA(const char *) { ++deletes; return 1; }
#define csnzprintf std::snprintf
void cached_map_file_get_path(e_map_file_index, char *, unsigned int) {}
unsigned long cached_map_file_get_size(e_map_file_index) { return 1; }
const char *cached_map_file_get_directory(e_map_file_index) { return "cache0:"; }
bool cached_map_file_open(s_cached_map_file *, const char *)
{
    std::fputs("Tried to open a numbered Xbox map slot\n", stderr);
    std::exit(1);
}
bool async_allocate_file_space(const char *, void *, unsigned long, __int64 *) { std::exit(1); }
void cache_map_file_nuke(long, int, int, unsigned char *, c_synchronized_long *) { std::exit(1); }
s_file_handle cache_files_windows_handle_from_slot(void *slot) { return {slot}; }
bool cache_files_windows_read_header(const char *, s_cache_file_header *) { std::exit(1); }
int CompareFileTime(const FILETIME *, const FILETIME *) { return 0; }
s_cached_map_file *cached_map_file_get_shared(long i) { return &cache_file_table_of_contents.cached_map_files[i]; }
void cached_map_file_close(long i) { CHECK(i >= 3 && i < 15); }
struct s_failed_map { int count; };
s_failed_map *find_failed_map(const char *) { return nullptr; }
long cache_files_get_file_status(const char *) { return 0; }
long cached_map_files_find_free_map(long, short) { return 6; }
void cache_file_copy_do_action() { std::exit(1); }
void cache_file_map_has_failed(const char *, long) { std::exit(1); }
bool levels_path_is_dlc(const char *) { return false; }
void content_catalogue_open_dlc(const char *, bool) {}
long cached_map_files_find_map(const char *) { return NONE; }
void cached_map_files_delete(e_map_file_index, e_map_file_index);
void cache_files_delete_if_language_has_changed() { cached_map_files_delete(_first_ui_cached_map_file, k_cached_map_files_count); }
void cache_files_delete_if_build_number_has_changed() {}
bool cached_map_file_read_header(long);
bool cached_map_file_open_for_running_off_dvd(long i, const char *path)
{
    CHECK(i >= 0 && i < 15);
    ++opens;
    auto &header = cache_file_table_of_contents.cached_map_files[i].header;
    std::snprintf(header.path, sizeof(header.path), "%s", path);
    header.size = 4096;
    return cached_map_file_read_header(i);
}

#include "map_sources.inl"

int main()
{
    for (int mode = 0; mode < 2; ++mode) {
        offline = mode != 0;
        CACHE_FILES_OVERRIDE = false;
        g_cache_files_stopping = true;
        opens = deletes = checks = 0;
        cache_files_initialize();
        CHECK(!g_cache_files_stopping && deletes == 0);
        CHECK(opens == 3 && checks == 3);
        auto &state = cache_file_table_of_contents;
        CHECK(!std::strcmp(state.cached_map_files[0].header.path, "levels\\ui\\mainmenu\\mainmenu"));
        CHECK(!std::strcmp(state.cached_map_files[1].header.path, "levels\\shared\\shared\\shared"));
        CHECK(!std::strcmp(state.cached_map_files[2].header.path, "levels\\shared\\shared\\campaign"));
        CHECK(cache_file_get_maximum_size(1) == (offline ? 0x7fffffffUL : 0x9600000UL));
        state.open_map_file_index = 3;
        state.locked_map_file_index = 4;
        s_cache_file_header header;
        CHECK(cache_file_open("maps/test.map", &header));
        CHECK(state.open_map_file_index == 5 && !std::strcmp(header.path, "maps/test.map"));
        CHECK(opens == 4 && checks == 4);

        auto &request = cache_file_copy_globals.pending_request;
        std::snprintf(request.map_name.m_string, sizeof(request.map_name.m_string), "maps/next.map");
        request.action = 1;
        cache_files_copy_do_work();
        CHECK(!request.map_name.m_string[0] && state.pending_map_file_index == 6);
        CHECK(!std::strcmp(state.cached_map_files[6].header.path, "maps/next.map"));
        CHECK(opens == 5 && checks == 5);

        // A truncated file must fail before validation, even with no mods enabled.
        compressed_size = 4095;
        CHECK(!cached_map_file_read_header(5) && checks == 5);
        compressed_size = 4096;
        valid = false;
        CHECK(!cached_map_file_read_header(5) && checks == 6);
        valid = true;
        reject_read = true;
        waits = 0;
        CHECK(!cached_map_file_read_header(5) && !waits);
        reject_read = false;
    }
}
