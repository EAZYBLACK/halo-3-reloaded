#include "multithreading/threads.h"
#include "cseries/async_block.h"
// blamlibxbox/font_group.obj: from the records 0x1a0390 0x1a0498 0x1a07c8 0x1a0890 0x1a0ae0 0x1a0be0 0x1a0c58 0x1efca8 0x1f26a0 0x1f28e8 0x1f2d58 0x7076b0 0x70b648
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/async_helpers.h"
#include "main/global_preferences_scope_lock.h"
#include "memory/static_arrays.h"
#include <string.h>
#include <xtl.h>
#include "multithreading/thread_tls.h"
#include "cseries/crt_xdk.h"
#include "main/game_preferences.h"
#include "tag_files/files.h"
#include "tag_files/files_windows.h"
#include "tag_files/files_windows_types.h"
#include "text/font_group.h"
#include "memory/byte_swapping.h"
#include "cseries/cseries.h"
#include "cseries/async.h"
#include "memory/byte_swapping_types.h"
#include <ppcintrinsics.h>
#include "multithreading/synchronized_value.h"
#include "text/font_cache_file_types.h"
#include "tag_files/file_reference.h"
#include "cseries/language.h"
#include "text/font_group_globals.h"
#include "shell/utility_drive.h"
#include "main/game_preferences_defaults.h"

struct s_file_last_modification_date;
enum e_language;


#include "text/font_package_types.h"

#include "text/font_cache_internal_types.h"

// match: 0x1b0bc8: adjacent swap definitions share the package-entry data anchor.
struct s_font_byte_swap_storage
{
    font_cache_swap_definition font_header;
    const char *sound_class_names[58];
    font_cache_swap_definition kerning_pair;
    font_cache_swap_definition package_entry;
    font_cache_swap_definition package_header;
};

#include "main/game_preferences_types.h"




struct named_object;


// @address 0x1b0300 ?get_font_modification_date@@YA_NPAUs_file_last_modification_date@@@Z
bool get_font_modification_date(struct s_file_last_modification_date * file_last_modification_date)
{
    bool result;
    char font_table_name[256];
    char full_path[256];
    s_file_reference base_reference;
    s_file_reference reference;
    WIN32_FILE_ATTRIBUTE_DATA file_attributes;

    memset(file_last_modification_date, 0, sizeof(file_attributes.ftLastWriteTime.dwLowDateTime));
    file_reference_create_from_path(&base_reference, "d:\\maps\\fonts\\", true);
    memcpy(&reference, &base_reference, offsetof(s_file_reference, handle));
    get_font_master_filename((e_language)g_font_globals.language, font_table_name, sizeof(font_table_name));
    file_reference_set_name(&reference, font_table_name);
    full_path[0] = '\0';
    memset(full_path + 1, 0, sizeof(full_path) - 1);
    result = false;
    memset(file_last_modification_date, 0, sizeof(*file_last_modification_date));
    file_location_get_full_path(reference.location, reference.path, full_path, 256);
    if (GetFileAttributesExA(full_path, GetFileExInfoStandard, &file_attributes) != 0)
    {
        result = true;
        memcpy(file_last_modification_date, &file_attributes.ftLastWriteTime, sizeof(*file_last_modification_date));
    }
    if (!result)
    {
        file_error("file_get_last_modification_date", (named_object *)&reference, 0, false);
    }
    return result;
}

// @address 0x1b0738 fonts_select_language
extern "C" void fonts_select_language(void)
{
    e_language language = get_current_language();
    if (language != _language_english)
    {
        char font_package_name[256];
        s_file_reference base_reference;
        s_file_reference reference;

        get_font_master_filename(language, font_package_name, sizeof(font_package_name));
        file_reference_create_from_path(&base_reference, "d:\\maps\\fonts\\", true);
        memcpy(&reference, &base_reference, offsetof(s_file_reference, handle));
        file_reference_set_name(&reference, font_package_name);
        if (!file_exists(&reference))
        {
            language = _language_english;
        }
    }
    g_font_globals.language = language;
}

// @address 0x1b0800 get_font_master_filename
extern "C" void get_font_master_filename(e_language language, char *buffer, unsigned int length)
{
    strncpy(buffer, "font_package", 256);
    buffer[255] = '\0';
    if (language != _language_english)
    {
        const char *suffix = get_language_suffix(language, true);
        if (*suffix != '\0')
        {
            csnzappendf(buffer, 256, "_");
            csnzappendf(buffer, 256, suffix);
        }
    }
    csnzappendf(buffer, 256, ".bin");
}

template<> const char *c_static_string<256>::append(const char *source)
{
    csstrnzcat(m_string, source);
    return m_string;
}



// @address 0x94f90 ?simple_yield_function@@YA_NPAVc_synchronized_long@@@Z


// @address 0x1b0b50 font_block_until_load_completes
extern "C" void font_block_until_load_completes(s_font_loading_state *loading_state)
{
    if (loading_state->started.peek() != 0 && loading_state->finished.peek() == 0)
    {
        async_task_change_priority(loading_state->task_id, _async_priority_blocking_generic);
        internal_async_yield_until_done(&loading_state->finished, simple_yield_function, 0, 0, 0, 4);
    }
}


// @address 0x1b0a50 font_load
extern "C" void font_load(s_font_loading_state *loading_state, long font_index, const char *filename, bool blocking)
{
    e_async_priority priority = (blocking ? _async_priority_blocking_generic : _async_priority_important_non_blocking);
    strncpy(loading_state->debug_filename, filename, sizeof(loading_state->debug_filename));
    loading_state->debug_filename[sizeof(loading_state->debug_filename) - 1] = '\0';
    loading_state->font_index = -1;
    if (g_font_globals.cached_to_hard_drive)
        file_reference_create_from_path(&loading_state->file_reference, "cache0:\\maps\\cached_fonts\\", true);
    else
        file_reference_create_from_path(&loading_state->file_reference, "d:\\maps\\fonts\\", true);
    file_reference_set_name(&loading_state->file_reference, filename);
    loading_state->started.set(1);
    s_async_task task;
    memset(&task, 0, sizeof(task));
    task.font_loading_task.loading_state = loading_state;
    loading_state->task_id = async_task_add_ex(priority, &task, _async_category_fonts,
        font_load_callback, &loading_state->finished, true);
    if (blocking)
        font_block_until_load_completes(loading_state);
}

static __forceinline bool font_group_in_range(long value, long minimum, long maximum)
{
    return value >= minimum ? value <= maximum : false;
}

// @address 0x202db8 font_header_validate
extern "C" bool font_header_validate(const s_font_header *header)
{
    bool valid = true;
    valid &= header->version == 0xF0000005;
    valid &= font_group_in_range(header->ascending_height, 0, 64);
    valid &= font_group_in_range(header->descending_height, 0, 64);
    valid &= font_group_in_range(header->leading_height, 0, 64);
    valid &= font_group_in_range(header->leading_width, 0, 256);
    valid &= (header->kerning_pairs_offset >= sizeof(s_font_header)) &
        (header->ascending_height + header->descending_height > 0);
    valid &= font_group_in_range(header->kerning_pair_count, 0, 255);
    long previous_index = 0;
    for (long index = 0; index < 256; ++index)
    {
        long kerning_index = header->character_first_kerning_pair_index[index];
        valid &= kerning_index >= 0 && kerning_index <= header->kerning_pair_count;
        valid &= kerning_index >= previous_index;
        previous_index = kerning_index;
    }
    valid &= header->location_table_offset >= header->kerning_pairs_offset + 2 * header->kerning_pair_count;
    valid &= font_group_in_range(header->location_table_count, 0, 65536);
    valid &= header->character_count > 0 && header->character_count <= 65536 &&
        header->character_count <= header->location_table_count;
    if (valid && header->no_such_character_data_location != 0xFFFFFFFF)
    {
        long count = header->no_such_character_data_location >> 21;
        long first = header->no_such_character_data_location & 0x1FFFFF;
        valid &= count >= 1 && count <= 1026;
        valid &= first >= 0 && first + count <= header->character_data_size_bytes / 8;
    }
    valid &= header->maximum_packed_pixel_size_bytes > 0 && header->maximum_packed_pixel_size_bytes <= 8192;
    valid &= header->maximum_unpacked_pixel_size_bytes > 0 && (unsigned long)header->maximum_unpacked_pixel_size_bytes <= 32768;
    valid &= header->total_packed_pixel_size_bytes > 0 && header->total_packed_pixel_size_bytes <= 0x8000000;
    return valid;
}

static __forceinline bool font_group_above_and_at_most(long value, long minimum, long maximum)
{
    return value > minimum ? value <= maximum : false;
}
// @address 0x203228 font_package_file_header_validate
extern "C" bool font_package_file_header_validate(const s_font_package_file_header *package_header)
{
    long count = package_header->font_count;
    bool valid = true;
    valid &= package_header->version == 0xc0000003;
    valid &= font_group_above_and_at_most(count, 1, 16);
    unsigned long offset = package_header->header_data_offset;
    long data_end = offset + package_header->header_data_size;
    valid &= offset >= sizeof(s_font_package_file_header);
    valid &= data_end <= package_header->package_table_offset;
    long character_count = package_header->package_table_count;
    valid &= font_group_above_and_at_most(character_count, 0, 65536);
    valid &= package_header->package_table_offset >= data_end;
    for (long index = 0; valid && index < count; ++index)
    {
        const s_font_package_font *entry = &package_header->fonts[index];
        valid &= entry->header_size >= sizeof(s_font_header);
        valid &= entry->header_offset >= (long)offset && entry->header_offset + entry->header_size <= data_end;
        valid &= entry->package_table_index >= 0 && entry->package_table_index + entry->package_table_count <= character_count;
        for (long previous = 0; previous < index; ++previous)
        {
            const s_font_package_font *other = &package_header->fonts[previous];
            valid &= other->header_offset + other->header_size <= entry->header_offset;
            valid &= other->package_table_index + other->package_table_count - 1 <= entry->package_table_index;
        }
    }
    for (long index = 0; index < 16; ++index)
    {
        long font_index = package_header->font_mapping[index];
        valid &= font_index == -1 || (font_index >= 0 && font_index < count);
    }
    return valid;
}



// @address 0x39960 k_font_header_swap_codes
// @rdata 0x82039960..0x82039a68
static const long k_font_header_swap_codes[] =
{
    _byte_swap_array_start, 1,
        _byte_swap_4byte,
        _byte_swap_array_start, 32,
            1,
        _byte_swap_array_end,
        _byte_swap_2byte, _byte_swap_2byte, _byte_swap_2byte, _byte_swap_2byte,
        _byte_swap_4byte, _byte_swap_4byte,
        _byte_swap_array_start, 256,
            1,
        _byte_swap_array_end,
        _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte,
        _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte,
    _byte_swap_array_end
};

// @address 0x3994c k_kerning_pair_swap_codes
static const long k_kerning_pair_swap_codes[] =
{
    _byte_swap_array_start, 1,
        1, 1,
    _byte_swap_array_end
};

// @address 0x399d0 k_font_package_entry_swap_codes
static const long k_font_package_entry_swap_codes[] =
{
    _byte_swap_array_start, 1,
        _byte_swap_4byte, _byte_swap_4byte,
    _byte_swap_array_end
};

// @address 0x39a00 k_font_package_header_swap_codes
static const long k_font_package_header_swap_codes[] =
{
    _byte_swap_array_start, 1,
        _byte_swap_4byte, _byte_swap_4byte,
        _byte_swap_array_start, 16,
            _byte_swap_4byte, _byte_swap_4byte, _byte_swap_2byte, _byte_swap_2byte,
        _byte_swap_array_end,
        _byte_swap_array_start, 16,
            _byte_swap_4byte,
        _byte_swap_array_end,
        _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte, _byte_swap_4byte,
    _byte_swap_array_end
};
// @rdata-end

#if defined(_XBOX) && !defined(__clang__)
// @address 0x76608c g_font_package_entry_swap_definition
static font_cache_swap_definition g_font_package_entry_swap_definition =
{
    { (void *)"s_font_package_font", 8, (void *)k_font_package_entry_swap_codes },
    0x62797377, 0
};
// @address 0x7660a0 g_font_package_header_swap_definition
static font_cache_swap_definition g_font_package_header_swap_definition =
{
    { (void *)"s_font_package_file_header", sizeof(s_font_package_file_header), (void *)k_font_package_header_swap_codes },
    0x62797377, 0
};
#endif

#if !defined(_XBOX) || defined(__clang__)
// PC: the font-header and kerning-pair swap definitions are retail data of this unit (0x745f44, 0x746040) that the
// Xbox build reaches at fixed offsets before g_font_package_entry_swap_definition (adjacency, GAME-CHANGES F137).
// On PC those bytes are whatever the linker put there, so one object holds them; the package entry and header are
// reached by their own names and stay zero here.
static s_font_byte_swap_storage g_font_byte_swap_storage =
{
    { { (void *)"s_font_header", sizeof(s_font_header), (void *)k_font_header_swap_codes }, 0x62797377, 0 },
    {},
    { { (void *)"s_kerning_pair", sizeof(s_kerning_pair), (void *)k_kerning_pair_swap_codes }, 0x62797377, 0 },
};
#endif

static __forceinline s_font_byte_swap_storage *font_group_get_swap_storage()
{
#if !defined(_XBOX) || defined(__clang__)
    static s_font_byte_swap_storage storage =
    {
        { { (void *)"s_font_header", sizeof(s_font_header), (void *)k_font_header_swap_codes }, 'bysw', 0 },
        { 0 },
        { { (void *)"s_kerning_pair", sizeof(s_kerning_pair), (void *)k_kerning_pair_swap_codes }, 'bysw', 0 },
        { { (void *)"s_font_package_font", 8, (void *)k_font_package_entry_swap_codes }, 'bysw', 0 },
        { { (void *)"s_font_package_file_header", sizeof(s_font_package_file_header), (void *)k_font_package_header_swap_codes }, 'bysw', 0 }
    };
    return &storage;
#else
    return CONTAINING_RECORD(&g_font_package_entry_swap_definition, s_font_byte_swap_storage, package_entry);
#endif
}

static __forceinline font_cache_swap_definition *font_group_kerning_swap_definition()
{
    return &font_group_get_swap_storage()->kerning_pair;
}

static __forceinline font_cache_swap_definition *font_group_entry_swap_definition()
{
#if !defined(_XBOX) || defined(__clang__)
    return &font_group_get_swap_storage()->package_entry;
#else
    return &g_font_package_entry_swap_definition;
#endif
}


// @address 0x1b0bc8 font_load_callback
extern "C" e_async_completion font_load_callback(s_async_task *in_task)
{
    s_font_loading_state *file = in_task->font_loading_task.loading_state;
    bool finished = false;
    if (!file->file_open)
    {
        unsigned long error;
        if (file_open(&file->file_reference, 1, &error))
            file->file_open = true;
        else
        {
            file->failed.set(1);
            finished = true;
        }
    }
    else
    {
        s_font_globals *font_globals = &g_font_globals;
        bool success = false;
        if (file_read(&file->file_reference, sizeof(font_globals->header_storage), false, font_globals->header_storage))
        {
            s_font_package_file_header &package = font_globals->package_header;
#if !defined(_XBOX) || defined(__clang__)
            element_type_t *type = &font_group_get_swap_storage()->package_header.type;
            byte_swap_element(type, (char *)&package, type->definition, 0, 0);
#else
            byte_swap_element(&g_font_package_header_swap_definition.type, (char *)&package,
                g_font_package_header_swap_definition.type.definition, 0, 0);
#endif
            if (font_package_file_header_validate(&package))
            {
                bool invalid = false;
                for (long index = 0; index < package.font_count && !invalid; ++index)
                {
                    unsigned long offset = package.fonts[index].header_offset;
                    if (offset >= sizeof(s_font_package_file_header) &&
                        offset + sizeof(s_font_header) <= package.header_data_offset + package.header_data_size)
                    {
                        s_font_header *header = (s_font_header *)(font_globals->header_storage + offset);
                        if (header)
                        {
                            element_type_t *const &header_type = &font_group_get_swap_storage()->font_header.type;
                            byte_swap_element(header_type, (char *)header,
                                font_group_get_swap_storage()->font_header.type.definition, 0, 0);
                        }
                        if (font_header_validate(header))
                        {
                            if (header->kerning_pair_count > 0)
                                byte_swap_array(&font_group_kerning_swap_definition()->type, (char *)header + header->kerning_pairs_offset,
                                    header->kerning_pair_count);
                        }
                        else
                            invalid = true;
                    }
                    else
                        invalid = true;
                }
                byte_swap_array(&font_group_entry_swap_definition()->type,
                    font_globals->header_storage + package.package_table_offset, package.package_table_count);
                if (!invalid)
                {
                    success = true;
                    font_globals->package_file_header = &package;
                }
            }
        }
        if (!success)
            file->failed.set(1);
        finished = true;
    }
    return (e_async_completion)(finished != false);
}

static __forceinline unsigned short font_make_pixel(unsigned short color, unsigned char alpha)
{
    unsigned long alpha_bits = alpha;
    return (unsigned short)((alpha_bits << 13) | ((alpha_bits & 1) << 12) | color);
}

// @address 0x202b70 ?font_unpack_character_pixels@@YAJJPBXJPAG@Z
long font_unpack_character_pixels(long source_packed_size, const void *source_packed, long maximum_destination_pixel_count, unsigned short *destination_pixels)
{
    long remaining = source_packed_size;
    long unpacked_size = 0;
    const unsigned char *src = (const unsigned char *)source_packed;
    unsigned short *dest = destination_pixels;
    unsigned short color = 0xfff;
    while (remaining > 0)
    {
        long count = 0;
        unsigned short pixel = 0;
        long consumed = 0;
        long type = (*src >> 6) & 3;
        switch (type)
        {
        case 0:
        case 1:
            count = *src & 0x3f;
            if (count == 0 && type == 0)
            {
                unsigned short high = (unsigned short)(src[1] << 8);
                unsigned short low = src[2];
                color = (unsigned short)((high | low) & 0xfff);
                unpacked_size++;
                if (dest)
                    *dest++ = high | low;
                consumed = 3;
            }
            else
            {
                unpacked_size += count;
                if (dest)
                {
                    pixel = font_make_pixel(color, 0 == type ? 0 : 7);
                    for (long index = 0; index < count; index++)
                        dest[index] = pixel;
                    dest += count;
                }
                consumed = 1;
            }
            break;
        case 2:
            unpacked_size++;
            if (dest)
                *dest++ = font_make_pixel(color, (*src >> 3) & 7);
            switch (*src & 7)
            {
            case 0:
                count = 0;
                break;
            case 4:
                count = 5;
                pixel = font_make_pixel(color, 0);
                break;
            case 1:
                count = 4;
                pixel = font_make_pixel(color, 7);
                break;
            case 7:
                count = 2;
                pixel = font_make_pixel(color, 0);
                break;
            case 3:
                count = 2;
                pixel = font_make_pixel(color, 7);
                break;
            case 6:
                count = 3;
                pixel = font_make_pixel(color, 0);
                break;
            case 2:
                count = 3;
                pixel = font_make_pixel(color, 7);
                break;
            case 5:
                count = 4;
                pixel = font_make_pixel(color, 0);
                break;
            default:
                // match: 0x202b70: unreachable hint omits dead branch check
                __assume(0);
            }
            unpacked_size += count;
            if (count != 0 && dest)
            {
                for (long index = 0; index < count; index++)
                    dest[index] = pixel;
                dest += count;
            }
            consumed = 1;
            break;
        case 3:
            unpacked_size += 2;
            if (dest)
            {
                *dest++ = font_make_pixel(color, (*src >> 3) & 7);
                *dest++ = font_make_pixel(color, *src & 7);
            }
            consumed = 1;
            break;
        default:
            // match: 0x202b70: unreachable hint omits dead branch check
            __assume(0);
        }
        remaining -= consumed;
        src += consumed;
    }
    return unpacked_size;
}


// @address 0x8c3f05 g_utility_drive_mounted
class c_interlocked_long;
// @address 0x1b0408 ?cache_files_copy_fonts@@YAXXZ
void cache_files_copy_fonts()
{
    s_font_globals *font_globals = &g_font_globals;
    font_globals->cached_to_hard_drive = 0;
    if (!g_utility_drive_mounted)
        return;
    s_file_reference source_directory, destination_directory;
    s_file_reference found, source, destination;
    s_find_file_data search, next_search;
    char name[256];
    s_file_last_modification_date previous_date;
    file_reference_create_from_path(&source_directory, "d:\\maps\\fonts\\", true);
    file_reference_create_from_path(&destination_directory, "cache0:\\maps\\cached_fonts\\", true);
    if (!global_preferences_should_use_defaults()) {
        c_global_preferences_scope_lock lock;
        previous_date = thread_global_preferences->current.data.fonts_modification_date;
    }
    s_file_last_modification_date source_date;
    long previous_language = global_preferences_get_last_font_language();
    bool changed = !file_exists(&destination_directory);
    changed |= !get_font_modification_date(&source_date);
    changed |= CompareFileTime((const FILETIME *)&previous_date, (const FILETIME *)&source_date) != 0;
    changed |= previous_language != font_globals->language;
    if (changed) {
        if (global_preferences_get_last_font_language() != -1) {
            global_preferences_set_last_font_language(-1);
            global_preferences_flush();
        }
        global_preferences_flush();
        bool success = file_create_parent_directories_if_not_present(&destination_directory);
        if (success) {
            if (file_exists(&destination_directory)) {
                long count = 0;
                find_files_start(&search, 0, &destination_directory, "*.*");
                s_file_reference *found_file = &found;
                do {
                    if (!find_files_next(&search, found_file, 0))
                        break;
                    ++count;
                    ++found_file;
                } while (count < 1);
                find_files_end(&search);
                if (count == 1) {
                    do {
                        file_delete(&found);
                        count = 0;
                        find_files_start(&next_search, 0, &destination_directory, "*.*");
                        found_file = &found;
                        do {
                            if (!find_files_next(&next_search, found_file, 0))
                                break;
                            ++count;
                            ++found_file;
                        } while (count < 1);
                        find_files_end(&next_search);
                    } while (count == 1);
                }
            } else {
                success = file_create(&destination_directory);
            }
        }
        if (success) {
            get_font_master_filename((e_language)font_globals->language, name, sizeof(name));
            memcpy(&source, &source_directory, offsetof(s_file_reference, handle));
            file_reference_set_name(&source, name);
            memcpy(&destination, &destination_directory, offsetof(s_file_reference, handle));
            file_reference_set_name(&destination, name);
            success = file_copy_to(&source, &destination, true);
        }
        if (!success)
            return;
        global_preferences_set_last_font_language(font_globals->language);
        if (!global_preferences_should_use_defaults()) {
            c_global_preferences_scope_lock lock;
            // match: 0x1b0408: retain one preferences pointer for both stores after TLS unification.
            s_global_preferences_internals_type *preferences = thread_global_preferences;
            preferences->current.data.fonts_modification_date = source_date;
            preferences->dirty = true;
        }
    }
    font_globals->cached_to_hard_drive = 1;
}

s_font_globals g_font_globals;

