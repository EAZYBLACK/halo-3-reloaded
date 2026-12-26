#include "text/font_cache_state.h"
#include "memory/runtime_state_allocation.h"
#include "cseries/atomic_intrinsics.h"
#include "cseries/async_block.h"
// blamlibxbox/font_cache.obj: from the records 0x847d0 0x189960 0x18aeb8 0x18e8c0 0x18ea38 0x1a01f0 0x1a0278 0x1a0320 0x1a0940 0x1a09a0 0x1a0a10 0x1f0ec0 0x1f0fd0 0x1f10e0 0x1f1260 0x1f1358 0x1f13c0 0x1f1428 0x1f14a0 0x1f14e0 0x1f15c0 0x1f16a0 0x1f16f0 0x1f16f8 0x1f1780 0x1f18c8 0x1f1960 0x1f19c8 0x1f19d8 0x1f19f0 0x1f1cb0 0x1f1e08 0x1f1f00 0x1f1fa8 0x1f2208 0x1f2428 0x1f2650 0x1f2678 0x1f2c60 0x70b8b0 0x70b8b8
// @flags /TP /O2 /Oc
// @address 0x1201ef4 g_font_cache_globals
// @address 0x947d0 ?internal_critical_section_leave@@YAXJ@Z
// @address 0x199788 ??0c_font_cache_base@@QAA@XZ
// @address 0x19e4d8 ??0c_font_cache_scope_lock@@QAA@XZ
// @address 0x19e650 ??1c_font_cache_scope_lock@@QAA@XZ
// @address 0x1b0160 font_initialize_emergency
// @address 0x2014a0 ?font_cache_delete@@YAXXZ
// @address 0x201390 font_cache_new
// @address 0x201828 ?character_data_get_hardware_block_index@c_font_cache_base@@UAAJW4e_character_data_index@@@Z
// @address 0x201890 ?character_data_set_hardware_block_index@c_font_cache_base@@UAAXW4e_character_data_index@@J@Z
// @address 0x201a90 ?tracking_data_initialize@@YAXXZ
// @address 0x201bc0 character_cache_locked_block_proc
// @address 0x201d98 ?character_data_detach@@YAXPAVc_font_cache_base@@W4e_character_data_index@@@Z
// @address 0x201bc8 character_data_find
// @address 0x201e30 font_cache_pixel_block_is_locked
// @address 0x201e98 font_character_hash_function
// @address 0x201ea8 font_character_compare_function
// @address 0x2022d8 font_package_cache_new
// @address 0x202b20 font_cache_compare_range
// @address 0x202b48 font_cache_compare_entry
// @address 0x203130 font_cache_is_metrics_valid
// @address 0x1fc750 ?data_dispose@@YAXPAUs_data_array@@@Z
// @address 0x1fc628 ?data_new@@YAPAUs_data_array@@PBDJJJPAVc_allocation_base@@@Z
// @address 0x1fca48 ?data_delete_all@@YAXPAUs_data_array@@@Z
// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z
// @address 0x297aa8 ?lruv_new@@YAPAUs_lruv_cache@@PBDJJJPAXP6AX1J_N@ZP6A_N1J@ZP6AE1J@ZPAVc_allocation_base@@J@Z
// @address 0x297c80 ?lruv_delete@@YAXPAUs_lruv_cache@@@Z
#include "text/font_id_types.h"
#include "rasterizer/rasterizer_text_glyph_cache_types.h"
#include <xtl.h>
#include <ppcintrinsics.h>
#include "memory/data.h"
#include "memory/datum_index.h"
#include <stdlib.h>
#include <string.h>
#include "multithreading/synchronization.h"
#include "cseries/runtime_state.h"
#include "cseries/sort.h"
#include "main/game_preferences.h"
#include "memory/hashtable.h"
#include "memory/hashtable_reset.h"
#include "memory/lruv_cache.h"
#include "memory/lruv_cache_inline.h"
#include "tag_files/files_windows.h"
#include "text/font_cache.h"
#include "text/font_group.h"
#include "memory/byte_swapping.h"
#include "cseries/async.h"
#include "cseries/async_helpers.h"
#include "multithreading/synchronized_value.h"
#include "tag_files/file_reference.h"
#include "rasterizer/rasterizer_text.h"
#include "memory/byte_swapping_types.h"
#include "text/font_cache_globals_types.h"
#include "interface/chud/utf32_types.h"
#include "main/main_halt.h"

enum e_character_data_index;
class c_font_cache_base;
enum e_font_index;
struct s_font_character;
struct s_hash_table_bucket;
struct s_hash_table;
#include "memory/hashtable_types.h"

#include "memory/lruv_cache_types.h"
#include "memory/lruv_block_types.h"
#include "multithreading/synchronization_types.h"
#include "text/font_cache_file_types.h"
#include "text/font_cache_internal_types.h"
#include "text/font_cache_types.h"
struct s_data_array;
struct s_lruv_cache;

// @address 0x95fe50 g_font_globals
struct s_synchronization_globals;



#include "text/font_character_types.h"

enum e_font_cache_flags
{
    _font_cache_block_bit = 0,
    _font_cache_load_bit,
    _font_cache_predicted_bit
};

struct s_font_cache_out { long *ptr; };

#include "text/font_cache_character_types.h"
#include "cache/critical_sections_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "../../port/sdk/input/keycap.h"
#endif



struct s_font_cache_swap_storage
{
    font_cache_swap_definition page;
    font_cache_swap_definition entry;
    font_cache_swap_definition metrics;
};

struct s_font_cache_predicted_datum
{
    s_datum_header identifier;
    unsigned short reserved;
    union
    {
        long character_id_key;
        struct
        {
            unsigned short font;
            unsigned short character;
        };
    };
};
struct s_font_cache_predict_state
{
    s_font_cache_predicted_datum *element;
    s_data_iterator iterator;
};

void internal_critical_section_leave(long critical_section_id)
{
    if (critical_section_id != -1) {
        _InterlockedDecrement(&g_synch_globals.critical_section[critical_section_id].lock_count.value);
        RtlLeaveCriticalSection(&g_synch_globals.critical_section[critical_section_id].critical_section);
    }
}

c_font_cache_scope_lock::c_font_cache_scope_lock()
{
    m_master_lock = false;
    if (g_font_cache_globals == 0) {
        internal_critical_section_enter(k_crit_section_font_cache);
        m_master_lock = true;
        g_font_cache_globals = &g_internal_font_cache_globals;
    }
}

c_font_cache_scope_lock::~c_font_cache_scope_lock()
{
    if (m_master_lock) {
        g_font_cache_globals = 0;
        _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_font_cache].lock_count.value);
        RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_font_cache].critical_section);
        m_master_lock = false;
    }
}


namespace {
static __forceinline void font_cache_pixels_delete()
{
    if (g_font_cache_globals->character_cache) {
        lruv_delete(g_font_cache_globals->character_cache);
        g_font_cache_globals->character_cache = 0;
    }
    if (g_font_cache_globals->character_base_address) {
        // On PC the pixels are a slice of the runtime state buffer. The shell
        // owns that buffer, so there is no individual heap allocation to free.
#if defined(_XBOX) && !defined(__clang__)
        RtlFreeHeap(GetProcessHeap(), 0, g_font_cache_globals->character_base_address);
#endif
        g_font_cache_globals->character_base_address = 0;
    }
}
static __forceinline void font_cache_characters_delete()
{
    if (g_font_cache_globals->hash_table.created())
        g_font_cache_globals->hash_table.dispose();
    if (g_font_cache_globals->predicted_data) {
        data_dispose(g_font_cache_globals->predicted_data);
        g_font_cache_globals->predicted_data = 0;
    }
}
}

__forceinline s_font_cache_globals::~s_font_cache_globals()
{
    hash_table_dispose(hash_table.m_hash_table);
}

// @address 0x76b844 g_runtime_state_allocation

extern "C" void font_cache_new(void)
{
    c_font_cache_scope_lock lock;

    if (!g_font_globals.emergency_mode)
    {
        tracking_data_initialize();
        g_font_cache_globals->character_base_address = (char *)::runtime_state_malloc((char const *)(""), (char const *)(""), 0x14000);
        g_font_cache_globals->character_cache = (s_lruv_cache *)lruv_new("font character data lruv", 0x2800, 3, 0x320, 0,
            (void (*)(void *, long, bool))character_cache_delete_block_proc, (bool (*)(void *, long))character_cache_locked_block_proc, 0,
            &g_runtime_state_allocation, k_crit_section_font_cache);
        g_font_cache_globals->character_cache->hole_algorithm = _lruv_hole_algorithm_age;
    }

    g_font_cache_initialized.set(1);
}

void font_cache_delete()
{
    c_font_cache_scope_lock lock;
    g_font_cache_initialized.set(0);
    font_cache_pixels_delete();
    font_cache_characters_delete();
}


// @address 0x19ace0 ?character_data_hardware_block_touched@c_font_cache_base@@UAAXW4e_character_data_index@@@Z
// @address 0x2018f8 ?get_pixels@c_font_cache_base@@UAA_NW4e_font_id@@Uutf32@@PBUs_font_character@@PAG@Z
// @address 0x201970 ?character_load@c_font_cache_base@@UAA_NW4e_font_id@@Uutf32@@_NPAKPAJPAPBUs_font_character@@@Z


c_font_cache_base::c_font_cache_base()
{
}

bool c_font_cache_base::get_pixels(e_font_id font, utf32 character, const s_font_character *font_character, unsigned short *pixels)
{
    bool result = false;
    const void *pixel_data = font_character + 1;
    if (pixel_data != 0)
    {
        long size = (long)font_character->bitmap_height * (long)font_character->bitmap_width;
        if (font_unpack_character_pixels(font_character->packed_size, pixel_data, 0x4000, pixels) == size)
            result = true;
    }
    return result;
}


extern "C" void font_initialize_emergency(void)
{
    if (g_font_globals.initialized == 0) {
        memset(&g_font_globals, 0, sizeof(g_font_globals));
        g_font_globals.language = -1;
        font_cache_new();
        font_package_cache_new();
        g_font_globals.initialized = 1;
    }
    c_font_cache_base cache;
    g_font_globals.emergency_mode = 1;
}


// @address 0x1b08b0 fonts_begin_loading
extern "C" bool fonts_begin_loading(bool block)
{
    char name[256];
    get_font_master_filename((e_language)g_font_globals.language, name, sizeof(name));
    font_load(&g_font_globals.package_loading_state, -1, name, block);
    return true;
}

// @address 0x1b0910 fonts_close
extern "C" void fonts_close(void)
{
    font_block_until_load_completes(&g_font_globals.package_loading_state);
    if (g_font_globals.package_loading_state.file_open)
        file_close(&g_font_globals.package_loading_state.file_reference);
    memset(&g_font_globals.package_loading_state, 0, sizeof(g_font_globals.package_loading_state));
    memset(&g_font_globals.package_loading_state, 0, sizeof(g_font_globals.package_loading_state));
    g_font_globals.package_file_header = 0;
}
// @address 0x1b0290 font_reload
extern "C" void font_reload(void)
{
    c_font_cache_base cache;
    if (global_preferences_get_last_font_language() != -1) {
        global_preferences_set_last_font_language(-1);
        global_preferences_flush();
    }
    font_cache_flush();
    font_package_cache_flush();
    fonts_close();
    fonts_select_language();
    cache_files_copy_fonts();
    fonts_begin_loading(true);
}

// @address 0x1b0980 font_loading_idle
extern "C" void font_loading_idle(void)
{
    bool failed = g_font_globals.fonts_unavailable;
    if (g_font_globals.package_loading_state.finished.peek() != 0 && g_font_globals.package_loading_state.failed.peek() != 0 && !failed)
        failed = true;
    if (failed) {
        if (g_font_globals.cached_to_hard_drive) {
            if (global_preferences_get_last_font_language() != -1) {
                global_preferences_set_last_font_language(-1);
                global_preferences_flush();
            }
            g_font_globals.cached_to_hard_drive = false;
        }
        if (g_font_globals.failure_retry_count >= 3) {
            if (!g_font_globals.fonts_unavailable)
                g_font_globals.fonts_unavailable = true;
            main_halt_and_display_errors();
        }
        g_font_globals.failure_retry_count++;
        font_reload();
    }
}


// @address 0x1b01e8 font_idle
extern "C" void font_idle(void)
{
    if (g_font_globals.initialized && !g_font_globals.emergency_mode) {
        font_loading_idle();
        font_cache_idle();
        if (g_font_package_cache.initialized.peek() != 0 && !g_font_globals.emergency_mode) {
            c_font_cache_scope_lock lock;
            g_font_package_cache.time++;
            unsigned int remaining = 8;
            s_font_package_cache_entry *channel = g_font_package_cache.entries;
            do {
                font_package_do_work(0, channel);
                --remaining;
                ++channel;
            } while (remaining != 0);
        }
    }
}

long c_font_cache_base::character_data_get_hardware_block_index(e_character_data_index character_data_index)
{
    long result = -1;
    if (character_data_index != -1 && !g_font_globals.emergency_mode) {
        s_lruv_cache *cache = g_font_cache_globals->character_cache;
        s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, character_data_index);
        result = ((s_character_datum *)(g_font_cache_globals->character_base_address + (block->first_page_index << cache->page_size_bits)))->hardware_block_index;
    }
    return result;
}

void c_font_cache_base::character_data_set_hardware_block_index(e_character_data_index character_data_index, long hardware_block_index)
{
    if (character_data_index != -1 && !g_font_globals.emergency_mode) {
        s_lruv_cache *cache = g_font_cache_globals->character_cache;
        s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, character_data_index);
        ((s_character_datum *)(g_font_cache_globals->character_base_address + (block->first_page_index << cache->page_size_bits)))->hardware_block_index =
            hardware_block_index;
    }
}

void c_font_cache_base::character_data_hardware_block_touched(e_character_data_index handle_enum)
{
    long handle = (long)handle_enum;
    if (handle != -1 && !g_font_globals.emergency_mode) {
        s_font_cache_globals *globals = g_font_cache_globals;
        s_lruv_cache *cache = globals->character_cache;
        s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, handle);
        ((s_character_datum *)(globals->character_base_address + (block->first_page_index << cache->page_size_bits)))->last_used_time = globals->time;
        lruv_block_touch(globals->character_cache, handle);
    }
}

// @address 0x201a90 ?tracking_data_initialize@@YAXXZ
void tracking_data_initialize(void)
{
    s_font_cache_globals *globals = g_font_cache_globals;
    globals->predicted_data = data_new("predicted data", 200, 8, 0, &g_runtime_state_allocation);
    s_hash_table *table = hash_table_new("font character hash table", sizeof(e_character_data_index), 0x640, 0x320,
        font_character_hash_function, font_character_compare_function, &g_runtime_state_allocation);
    s_font_cache_globals *current = g_font_cache_globals;
    globals->hash_table.m_hash_table = table;
    data_make_valid(current->predicted_data);
}


extern "C" unsigned char character_cache_locked_block_proc(long unused, unsigned long handle)
{
    return font_cache_pixel_block_is_locked(handle);
}

extern "C" unsigned char font_cache_pixel_block_is_locked(unsigned long handle)
{
    s_font_cache_globals *globals = g_font_cache_globals;
    s_lruv_cache *cache = globals->character_cache;
    s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, handle);
    long value = ((s_character_datum *)(globals->character_base_address + (block->first_page_index << cache->page_size_bits)))->last_used_time;
    return (unsigned char)((globals->time - value) > 1 ? 0 : 1);
}


extern "C" long character_data_find(long font_character)
{
    long local[2];
    local[0] = -1;
    long result = -1;
    s_font_cache_out out;
    out.ptr = &local[1];
    s_hash_table *table = g_font_cache_globals->hash_table.m_hash_table;
    s_hash_table_bucket *node = ::hash_table_find_internal(table, &font_character);
    if (node != 0 && out.ptr - 1 != 0) {
        memcpy(out.ptr - 1, node + 1, table->user_data_size);
        result = local[0];
    }
    return result;
}



// @address 0x7dc538 hardware_character_cache_globals
// Zeroed except handle, which starts at -1.
s_hardware_character_cache_globals hardware_character_cache_globals =
{
    false, 0, 0, 0, 0, 0, 0, -1
};

void character_data_detach(c_font_cache_base *font_cache, e_character_data_index character_data_index)
{
    s_lruv_cache *cache = g_font_cache_globals->character_cache;
    s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, character_data_index);
    char *pixel = g_font_cache_globals->character_base_address + (block->first_page_index << cache->page_size_bits);
    long handle = ((s_character_datum *)pixel)->hardware_block_index;
    if (handle != -1 && hardware_character_cache_globals.hardware_character_data[handle].character_key != 0xffffffff)
        hardware_cache_free_character(font_cache, handle);
    ::hash_table_remove(g_font_cache_globals->hash_table.m_hash_table, (void const *)(pixel));
}

// @address 0x201b70 character_cache_delete_block_proc
extern "C" void character_cache_delete_block_proc(void *client_data, long character_data_index)
{
    c_font_cache_base cache;
    character_data_detach(&cache, (e_character_data_index)character_data_index);
}


// @address 0x201c50 ?character_data_allocate@@YA?AW4e_character_data_index@@PAVc_font_cache_base@@W4e_font_index@@PAUs_font_character@@JPBX@Z
enum e_character_data_index character_data_allocate(class c_font_cache_base *font_cache, enum e_font_index character_key,
    struct s_font_character *character, long pixel_data_size, void const *pixel_data)
{
    long result = character_data_find(((long)character_key));
    if (result == -1) {
        long allocated = lruv_block_new((s_lruv_cache *)g_font_cache_globals->character_cache, -1,
            pixel_data_size + sizeof(s_character_datum), 1);
        result = allocated;
        if (allocated != -1) {
            s_lruv_cache *cache = g_font_cache_globals->character_cache;
            s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, allocated);
            char *pixel = g_font_cache_globals->character_base_address + (block->first_page_index << cache->page_size_bits);
            long flags = g_font_cache_globals->time;
            memset(pixel + sizeof(short), 0, sizeof(s_character_datum) - sizeof(short));
            ((s_character_datum *)pixel)->key = ((long)character_key);
            ((s_character_datum *)pixel)->last_used_time = flags;
            ((s_character_datum *)pixel)->hardware_block_index = -1;
            if (character) {
                ((s_character_datum *)pixel)->character = *character;
                memcpy(pixel + sizeof(s_character_datum), pixel_data, pixel_data_size);
            }
            if (!hash_table_insert(g_font_cache_globals->hash_table.m_hash_table, pixel, &allocated)) {
                long failed = allocated;
                character_data_detach(font_cache, (e_character_data_index)failed);
                lruv_block_delete((s_lruv_cache *)g_font_cache_globals->character_cache, failed, false);
                return _character_data_index_none;
            }
            result = allocated;
        }
    }
    return (e_character_data_index)result;
}

static __forceinline bool font_cache_pixel_block_current(long block_index)
{
    s_font_cache_globals *globals = g_font_cache_globals;
    s_lruv_cache *cache = globals->character_cache;
    s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, block_index);
    long age = ((s_character_datum *)(globals->character_base_address + (block->first_page_index << cache->page_size_bits)))->last_used_time;
    return (globals->time - age) > 1 ? false : true;
}

// @address 0x2015b0 font_cache_flush
extern "C" void font_cache_flush(void)
{
    if (g_font_cache_initialized.peek() != 0 && !g_font_globals.emergency_mode) {
        c_font_cache_base font_cache;
        c_data_iterator<void> iterator;
        data_iterator_begin(&iterator.m_iterator, g_font_cache_globals->predicted_data);
        while (iterator.next())
            datum_delete(g_font_cache_globals->predicted_data, iterator.get_index());
        font_cache_idle();
        font_cache_idle();
        s_data_iterator block_iterator;
        long block_index;
        data_iterator_begin(&block_iterator, (s_data_array *)g_font_cache_globals->character_cache->blocks.block_data);
        data_iterator_next(&block_iterator);
        block_index = block_iterator.index;
        while (block_index != -1) {
            if (!font_cache_pixel_block_current(block_index)) {
                character_data_detach(&font_cache, (e_character_data_index)block_index);
                lruv_block_delete((s_lruv_cache *)g_font_cache_globals->character_cache, block_index, false);
            }
            data_iterator_next(&block_iterator);
            block_index = block_iterator.index;
        }
        font_package_cache_flush();
        rasterizer_text_cache_flush();
    }
}

extern "C" unsigned long font_character_hash_function(void *character_key)
{
    return _rotl(*(unsigned short *)(character_key), 2);
}

extern "C" unsigned char font_character_compare_function(void *first_key, void *second_key)
{
    return *(int *)first_key == *(int *)second_key;
}

extern "C" void font_package_cache_new(void)
{
    c_font_cache_scope_lock lock;
    g_font_package_cache.time = 0;
    unsigned int remaining = 8;
    s_font_package_cache_entry *channel = g_font_package_cache.entries;
    do {
        channel->package_index = -1;
        channel->package_last_used_time = 0;
        channel->async_task = -1;
        channel->async_task_bytes_read.set(0);
        channel->async_task_complete.set(0);
        --remaining;
        channel->status = _font_package_unavailable;
        ++channel;
    } while (remaining != 0);
    g_font_package_cache.initialized.set(1);
}

static __forceinline bool font_cache_get_file_handle(void **file)
{
    bool result = false;
    if (g_font_globals.package_loading_state.file_open != 0) {
        void *handle = g_font_globals.package_loading_state.file_reference.handle;
        *file = handle;
        result = handle != 0;
    }
    return result;
}

// @address 0x2026d8 font_package_do_work
extern "C" void font_package_do_work(unsigned char flag, s_font_package_cache_entry *channel)
{
    c_synchronized_long *done = &channel->async_task_complete;
    bool finished = done->peek() != 0;
    if (channel->package_index != -1) {
        if (channel->async_task == -1 && !finished) {
            unsigned long offset = (channel->package_index + 1) * 0x8000;
            long priority = flag ? _async_priority_blocking_generic : _async_priority_important_non_blocking;
            void *file;
            if (font_cache_get_file_handle(&file)) {
                channel->async_task = async_read_position(
                    file, channel->package, 0x8000, offset, _async_category_text, priority, &channel->async_task_bytes_read, done);
                if (channel->async_task != -1) {
                    channel->status = _font_package_loading;
                }
                else {
                    done->set(1);
                    finished = true;
                }
            }
            else {
                done->set(1);
                finished = true;
            }
        }
        if (flag && channel->async_task != -1) {
            async_task_change_priority(channel->async_task, _async_priority_blocking_generic);
            internal_async_yield_until_done(done, simple_yield_function, 0, 0, 0, 4);
            finished = true;
        }
        if (channel->async_task != -1 && finished) {
            long bytes_read = channel->async_task_bytes_read.peek();
            channel->async_task = -1;
            if (bytes_read == 0x8000) {
                if (font_package_make_ready(channel->package)) {
                    channel->status = _font_package_ready;
                    channel->package_loaded_time = g_font_package_cache.time;
                }
                else {
                    channel->status = _font_package_unavailable;
                    done->set(1);
                }
            }
            else {
                channel->status = _font_package_unavailable;
                done->set(1);
            }
        }
    }
}

// @address 0x2023d0 font_package_cache_flush
extern "C" void font_package_cache_flush(void)
{
    c_font_cache_scope_lock lock;
    unsigned int remaining = 8;
    s_font_package_cache_entry *channel = g_font_package_cache.entries;
    do {
        if (channel->async_task != -1)
            font_package_do_work(FLAG(_font_cache_block_bit), channel);
        channel->package_index = -1;
        --remaining;
        channel->status = _font_package_unavailable;
        ++channel;
    } while (remaining != 0);
}

extern "C" int font_cache_compare_range(unsigned int value, s_font_cache_range *range)
{
    if (value < range->begin) {
        return -1;
    }
    return value > range->end;
}

extern "C" int font_cache_compare_entry(unsigned int value, unsigned int *other)
{
    unsigned int reference = *other;
    if (value < reference) {
        return -1;
    }
    return value > reference;
}


static __forceinline int font_cache_abs(int x) { return x < 0 ? -x : x; }

extern "C" int font_cache_is_metrics_valid(s_font_character *metrics)
{
    bool valid = true;
    valid &= font_cache_abs(metrics->character_width) <= 0x100;
    valid &= metrics->packed_size != 0 && metrics->packed_size <= 0x2000;
    valid &= metrics->bitmap_width > 0 && metrics->bitmap_width <= 0x100;
    valid &= metrics->bitmap_height > 0 && metrics->bitmap_height <= 64;
    valid &= font_cache_abs(metrics->initial_offset) < 0x100;
    return valid & (font_cache_abs(metrics->bitmap_origin_y) < 64);
}

// @address 0x202478 font_package_get
extern "C" long font_package_get(long package_index, unsigned long flags, long requesting_key, const void **out_package)
{
    c_font_cache_scope_lock lock;
    *out_package = 0;
    s_font_package_cache_entry *selected = 0;
    unsigned char block = flags & (1 << _font_cache_block_bit);
    long result;
    if (g_font_globals.package_file_header && package_index >= 0 && package_index < g_font_globals.package_file_header->package_table_count) {
        for (unsigned long i = 0; i < 8; i++) {
            s_font_package_cache_entry *channel = &g_font_package_cache.entries[i];
            if (channel->package_index == package_index) {
                selected = channel;
                break;
            }
            bool replace_allowed = ((flags >> _font_cache_load_bit) & 1) != 0;
            if (replace_allowed) {
                bool available = true;
                if (!block && channel->package_index != -1) {
                    if (channel->async_task != -1 || (channel->package_loaded_time != -1 && g_font_package_cache.time - channel->package_loaded_time < 2))
                        available = false;
                }
                if (available) {
                    if (!selected || (channel->async_task == -1 && selected->async_task != -1) || channel->package_last_used_time < selected->package_last_used_time)
                        selected = channel;
                }
            }
        }
        if (selected) {
            if (selected->package_index != package_index) {
                if (selected->async_task != -1)
                    font_package_do_work(block, selected);
                selected->package_last_used_time = 0;
                selected->package_index = -1;
                selected->async_task = -1;
                selected->async_task_bytes_read.set(0);
                selected->async_task_complete.set(0);
                selected->status = _font_package_unavailable;
                selected->package_index = package_index;
                long frame = g_font_package_cache.time;
                selected->package_loaded_time = -1;
                selected->status = _font_package_unavailable;
                selected->package_allocation_time = frame;
            }
            font_package_do_work(block, selected);
            result = selected->status;
            selected->package_last_used_time = g_font_package_cache.time;
            if (result == _font_package_ready) {
                *out_package = selected->package;
            }
        } else {
            result = _font_package_delayed_loading;
        }
    } else {
        result = _font_package_unavailable;
    }
    return result;
}


// @address 0x39a68 k_font_character_swap_codes
// @rdata 0x82039a68..0x82039a8c
static const long k_font_character_swap_codes[] =
{
    _begin_bs_array, 1,
        _2byte, _2byte, _2byte, _2byte, _2byte, _2byte,
    _end_bs_array
};
// @rdata-end

// @address 0x7660dc k_font_cache_metrics_swap_definition
font_cache_swap_definition k_font_cache_metrics_swap_definition =
{
    { (void *)"s_font_character", sizeof(s_font_character), (void *)k_font_character_swap_codes },
    'bysw', 0
};

#if !defined(_XBOX) || defined(__clang__)
// PC: the page-header and page-entry swap definitions are retail data of this unit (0x74607c, 0x746090, codes at
// 0x82039438 and 0x82039454) that the Xbox build reaches at fixed offsets before k_font_cache_metrics_swap_definition
// (adjacency, GAME-CHANGES F137). On PC those bytes are whatever the linker put there, so one object holds all three
// (its metrics row is k_font_cache_metrics_swap_definition's value).
static const long k_font_cache_page_header_swap_codes[] =
{
    _begin_bs_array, 1,
        _2byte, _2byte, _2byte, _2byte,
    _end_bs_array
};
static const long k_font_cache_page_entry_swap_codes[] =
{
    _begin_bs_array, 1,
        _4byte, _2byte, _2byte,
    _end_bs_array
};
static s_font_cache_swap_storage g_font_cache_swap_storage =
{
    { { (void *)"s_font_package", sizeof(s_font_package), (void *)k_font_cache_page_header_swap_codes },
      'bysw', 0 },
    { { (void *)"s_font_package_character", sizeof(s_font_package_character), (void *)k_font_cache_page_entry_swap_codes },
      'bysw', 0 },
    { { (void *)"s_font_character", sizeof(s_font_character), (void *)k_font_character_swap_codes },
      'bysw', 0 },
};
#endif

static __forceinline s_font_cache_swap_storage *font_cache_get_swap_storage()
{
#if !defined(_XBOX) || defined(__clang__)
    static const int k_font_cache_page_swap_codes[] =
    {
        _begin_bs_array, 1,
            _2byte, _2byte, _2byte, _2byte,
        _end_bs_array
    };
    static const int k_font_cache_page_entry_swap_codes[] =
    {
        _begin_bs_array, 1,
            _4byte, _2byte, _2byte,
        _end_bs_array
    };
    static s_font_cache_swap_storage storage =
    {
        { { (void *)"s_font_package", sizeof(s_font_package), (void *)k_font_cache_page_swap_codes }, 'bysw', 0 },
        { { (void *)"s_font_package_character", sizeof(s_font_package_character), (void *)k_font_cache_page_entry_swap_codes }, 'bysw', 0 },
        { { (void *)"s_font_character", sizeof(s_font_character), (void *)k_font_character_swap_codes }, 'bysw', 0 }
    };
    return &storage;
#else
    return CONTAINING_RECORD(&k_font_cache_metrics_swap_definition, s_font_cache_swap_storage, metrics);
#endif
}

static __forceinline void font_cache_swap(byte_swap_definition *type, void *data)
{
    if (data)
        _byte_swap_data(type, (char *)data, type->codes, 0, 0);
}

static __forceinline unsigned char font_cache_validate_page(s_font_package *page);

// @address 0x2028f8 font_package_make_ready
extern "C" unsigned char font_package_make_ready(void *package)
{
    return font_cache_validate_page((s_font_package *)package);
}


static __forceinline long font_cache_read_page(
    long page_index, unsigned long key, unsigned long flags, const s_font_character **out_character, const void **out_pixels)
{
    const void *data = 0;
    long state = font_package_get(page_index, flags, key, &data);
    if (state == _font_package_ready) {
        const s_font_package *page = (const s_font_package *)data;
        const s_font_package_character *entries = (const s_font_package_character *)((const char *)page + page->table_offset);
        long index = bsearch_elements((const void *)(uintptr_t)key, entries, page->table_count, 8,
            (long (*)(const void *, const void *, const void *))font_cache_compare_entry, 0);
        if (index != -1) {
            unsigned long offset = entries[index].offset;
            if (offset >= page->data_offset) {
                unsigned long end = page->data_offset + page->data_size;
                if (offset + sizeof(s_font_character) <= end) {
                    const s_font_character *character = (const s_font_character *)((const char *)page + offset);
                    if ((unsigned char)font_cache_is_metrics_valid((s_font_character *)character) &&
                        offset + sizeof(s_font_character) + character->packed_size <= end)
                    {
                        *out_character = character;
                        *out_pixels = character + 1;
                        return _character_status_ready;
                    }
                }
            }
        }
        return _character_status_invalid;
    }
    return state != _font_package_unavailable;
}

// @address 0x202180 font_cache_retrieve_character
extern "C" long font_cache_retrieve_character(
    unsigned long key, unsigned long flags, const s_font_character **out_character, const void **out_pixels)
{
    long result = _character_status_invalid;
    if (!g_font_globals.emergency_mode) {
        s_font_package_file_header *table = g_font_globals.package_file_header;
        if (table) {
#if !defined(_XBOX) || defined(__clang__)
            // A keyboard and mouse prompt (keycap.h): the baked strike nearest the font's line height, its key's
            // middle on the cap height's middle where the line has room.
            unsigned int code = key & 0xffff;
            if (code >= k_keycap_first && code < k_keycap_first + k_keycap_color_count * k_keycap_stride &&
                (key >> 16) < (unsigned long)table->font_count) {
                const s_font_header *header = (const s_font_header *)((const char *)table + table->fonts[key >> 16].header_offset);
                const s_font_character *metrics = (const s_font_character *)
                    port_keycap_record(code, header->ascending_height + header->descending_height);
                if (metrics) {
                    static __declspec(thread) s_font_character adjusted;
                    adjusted = *metrics;
                    int asc = header->ascending_height;
                    int desc = header->descending_height;
                    int top = (5 * adjusted.bitmap_height + 4 * asc + 5) / 10;
                    if (top < adjusted.bitmap_height - desc)
                        top = adjusted.bitmap_height - desc;
                    if (top > asc)
                        top = asc;
                    adjusted.bitmap_origin_y = (short)top;
                    *out_character = &adjusted;
                    *out_pixels = metrics + 1;
                    return _character_status_ready;
                }
            }
#endif
            const void *ranges = (const char *)table + table->package_table_offset;
            long page_index = bsearch_elements((const void *)(uintptr_t)key, ranges, table->package_table_count, 8,
                (long (*)(const void *, const void *, const void *))font_cache_compare_range, 0);
            if (page_index != -1) {
                result = font_cache_read_page(page_index, key, flags, out_character, out_pixels);
            }
        }
    }
    return result;
}

// @address 0x2019b0 ?character_predict@c_font_cache_base@@UAA_NW4e_font_id@@Uutf32@@@Z
bool c_font_cache_base::character_predict(enum e_font_id font_id, struct utf32 character)
{
    c_flags<long, unsigned long, 2> flags;
    flags.set(_font_cache_load_bit, true);
    int result = (int)font_cache_load_internal(this, (long)font_id, (long)character.character, flags, 0, 0, 0);
    if (result == _character_status_loading)
    {
        unsigned int key = (unsigned int)(character.character & 0xffff) | ((unsigned int)(font_id & 0xffff) << 16);
        s_font_cache_globals *globals = g_font_cache_globals;
        s_font_cache_predict_state state;
        state.iterator.data = globals->predicted_data;
        state.iterator.absolute_index = -1;
        state.iterator.index = -1;
        bool found = false;
        state.element = (s_font_cache_predicted_datum *)data_iterator_next(&state.iterator);
        if (state.element != 0)
        {
            do
            {
                if ((unsigned int)state.element->character_id_key == key)
                {
                    found = true;
                    break;
                }
                state.element = (s_font_cache_predicted_datum *)data_iterator_next(&state.iterator);
            } while (state.element != 0);
        }
        if (found == 0)
        {
            long datum = datum_new(globals->predicted_data);
            if (datum != -1)
            {
                s_data_array *array = globals->predicted_data;
                s_font_cache_predicted_datum *entry = datum_get<s_font_cache_predicted_datum>(array, datum);
                entry->character_id_key = (long)key;
            }
        }
    }
    return result != _character_status_loading;
}

// @address 0x201970 ?character_load@c_font_cache_base@@UAA_NW4e_font_id@@Uutf32@@_NPAKPAJPAPBUs_font_character@@@Z
bool c_font_cache_base::character_load(
    e_font_id font, utf32 character, bool precache, unsigned long *out_key, long *out_index, const s_font_character **out_character)
{
    c_flags<long, unsigned long, 2> flags;
    flags.set(_font_cache_block_bit, precache);
    flags.set(_font_cache_load_bit, true);
    return font_cache_load_internal(this, (long)font, character.character, flags,
        (void *)out_key, (void *)out_index, (void *)out_character) == _character_status_ready;
}


// @address 0x201730 ?font_cache_idle@@YAXXZ
void font_cache_idle()
{
    if (g_font_cache_initialized.peek() != 0 && !g_font_globals.emergency_mode)
    {
        c_font_cache_base cache;
        lruv_idle((s_lruv_cache *)g_font_cache_globals->character_cache);
        ++g_font_cache_globals->time;
        c_data_iterator<s_font_cache_predicted_datum> iterator;
        c_flags<long, unsigned long, 2> flags(6);
        iterator.m_iterator.absolute_index = -1;
        iterator.m_iterator.index = -1;
        iterator.m_iterator.data = g_font_cache_globals->predicted_data;
        while (iterator.next())
        {
            utf32 character = { iterator.get_datum()->character_id_key & 0xffff };
            if (font_cache_load_internal(&cache, iterator.get_datum()->font, character.character, flags, 0, 0, 0) != _character_status_loading)
                datum_delete(g_font_cache_globals->predicted_data, iterator.get_index());
        }
    }
}

static __forceinline unsigned char font_cache_validate_page(s_font_package *page)
{
    bool valid = true;
    if (page)
    {
        byte_swap_definition *const &type = &font_cache_get_swap_storage()->page.type;
        _byte_swap_data(type, (char *)page, font_cache_get_swap_storage()->page.type.codes, 0, 0);
    }
    bool header_valid = true;
    header_valid &= page->table_count > 0;
    header_valid &= page->table_offset >= sizeof(*page) && page->table_offset + page->table_count * sizeof(s_font_package_character) <= 0x8000;
    header_valid &= page->data_size > 0;
    header_valid &= page->data_offset >= sizeof(*page) && page->data_offset + page->data_size <= 0x8000;
    header_valid &= page->data_offset >= page->table_offset + page->table_count * sizeof(s_font_package_character);
    if (header_valid)
    {
        for (long index = 0; index < page->table_count && valid; ++index)
        {
            s_font_package_character *entry = (s_font_package_character *)((char *)page + page->table_offset) + index;
            if (entry)
            {
                byte_swap_definition *const &type = &font_cache_get_swap_storage()->entry.type;
                _byte_swap_data(type, (char *)entry, font_cache_get_swap_storage()->entry.type.codes, 0, 0);
            }
            long font_index = entry->font_index;
            bool entry_valid = true;
            entry_valid &= font_index >= 0 && font_index <= 15;
            utf32 character = { entry->character_key & 0xffff };
            entry_valid &= character.character >= 0 && character.character <= 0xffff;
            unsigned long offset = entry->offset;
            entry_valid &= offset >= page->data_offset &&
                offset + sizeof(s_font_character) <= (unsigned long)(page->data_offset + page->data_size);
            if (entry_valid)
            {
                s_font_character *metrics = (s_font_character *)((char *)page + offset);
                font_cache_swap(&font_cache_get_swap_storage()->metrics.type, metrics);
                if (!(unsigned char)font_cache_is_metrics_valid(metrics) || metrics->packed_size == 0 ||
                    (long)offset + metrics->packed_size > page->data_offset + page->data_size)
                    valid = false;
            }
            else
                valid = false;
        }
    }
    else
        valid = false;
    return valid;
}

static __forceinline s_character_datum *font_cache_character_data_get(long index)
{
    s_lruv_cache *cache = g_font_cache_globals->character_cache;
    s_lruv_cache_block *block = datum_get<s_lruv_cache_block>((s_data_array *)cache->blocks.block_data, index);
    return (s_character_datum *)(g_font_cache_globals->character_base_address + (block->first_page_index << cache->page_size_bits));
}

// @address 0x201ec0 font_cache_load_internal
extern "C" long font_cache_load_internal(void *font_cache, long font_id, long utf_character, c_flags<long, unsigned long, 2> flags,
    void *out_character_key, void *out_character_data_index, void *out_character)
{
    long font_index = -1;
    if (g_font_globals.package_file_header && font_id >= 0 && (unsigned long)font_id < 16)
        font_index = g_font_globals.package_file_header->font_mapping[font_id];

    const s_font_character *cached_character = 0;
    const void *pixels;
    long index = -1;
    long result = _character_status_invalid;
    if (font_index != -1)
    {
        unsigned long key = ((unsigned long)font_index << 16) | (utf_character & 0xffff);
        if (g_font_globals.emergency_mode)
        {
            result = font_cache_retrieve_character(key, flags.get_unsafe(), &cached_character, &pixels);
        }
        else
        {
            index = character_data_find(key);
            if (index != -1)
            {
                s_character_datum *data = font_cache_character_data_get(index);
                if (data->character.packed_size)
                {
                    result = _character_status_ready;
                    cached_character = &data->character;
                }
                else
                    result = _character_status_invalid;
            }
            else if (flags.test(_font_cache_load_bit))
            {
                const s_font_character *metrics;
                result = font_cache_retrieve_character(key, flags.get_unsafe(), &metrics, &pixels);
                if (result == _character_status_invalid)
                {
                    result = font_cache_retrieve_character(((unsigned long)font_index << 16) | 0x25a1, flags.get_unsafe(), &metrics, &pixels);
                    if (result == _character_status_invalid)
                        result = font_cache_retrieve_character((unsigned long)font_index << 16, flags.get_unsafe(), &metrics, &pixels);
                }
                if (result == _character_status_ready)
                {
                    index = character_data_allocate((c_font_cache_base *)font_cache, (e_font_index)key,
                        (s_font_character *)metrics, metrics->packed_size, pixels);
                    if (index != -1)
                        cached_character = &font_cache_character_data_get(index)->character;
                    else
                        result = _character_status_invalid;
                }
                else if (result == _character_status_invalid)
                    index = character_data_allocate((c_font_cache_base *)font_cache, (e_font_index)key, 0, 0, 0);
            }
            if (index != -1) {
                font_cache_character_data_get(index)->last_used_time = g_font_cache_globals->time;
                lruv_block_touch(g_font_cache_globals->character_cache, index);
            }
        }
        if (result == _character_status_ready)
        {
            if (out_character_key)
                *(long *)out_character_key = key;
            if (out_character_data_index)
                *(long *)out_character_data_index = index;
            if (out_character)
                *(const s_font_character **)out_character = cached_character;
        }
    }
    return result;
}

s_font_cache_globals g_internal_font_cache_globals;
extern "C" {
__declspec(thread) s_font_cache_globals *g_font_cache_globals;
}
c_synchronized_long g_font_cache_initialized;
s_font_package_cache g_font_package_cache;
