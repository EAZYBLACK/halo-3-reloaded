#include "main/levels_enumeration_task.h"
#if !defined(_XBOX) || defined(__clang__)
extern "C" void __cdecl levels_enumerate_local_mods();
#endif
// blamlibxbox/autosave_queue.obj: from the records 0x1e5bf0 0x1e5cd0 0x1e5e18 0x1e61c0 0x1e62f8 0x1e64c8 0x2219b8 0x221a38 0x221f68 0x222208 0x2222d8 0x222338 0x222538 0x2225e8 0x2226f8 0x222978 0x222a98 0x228288 0x2283f0 0x2284d0 0x2286f8 0x228790 0x228cc0 0x228f08 0x2290f8 0x4eeb68 0x4eebb0
// @address 0x980668 main_game_globals
// @flags /TP /O2 /Oc
// @address 0x1bed00 ?file_reference_get_name@@YAPADPBUs_file_reference@@KPADJ@Z
// @address 0x1f8698 ?saved_game_filename_extension_by_game_file_type@@YAPBDW4e_saved_game_file_type@@_N@Z
// @address 0x1bec20 ?file_reference_create_from_path@@YAPAUs_file_reference@@PAU1@PBD_N@Z
// @address 0x1c6f80 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x1bd6b0 ?file_delete@@YA_NPAUs_file_reference@@@Z
// @address 0x1be3f8 ?find_files_start@@YAXPAUs_find_file_data@@KPBUs_file_reference@@PBD@Z
// @address 0x1be480 ?find_files_end@@YAXPAUs_find_file_data@@@Z
// @address 0x1be4e0 ?find_files_next@@YA_NPAUs_find_file_data@@PAUs_file_reference@@PAUs_file_last_modification_date@@@Z
// @address 0x1f87b0 ?saved_game_read_metadata_from_file@@YA_NPAUs_file_reference@@PAUs_saved_game_item_metadata@@@Z

#include "saved_games/autosave_queue_types.h"
#include "main/main_game.h"
#include "saved_games/saved_game_collect_files.h"
#include "memory/data_types.h"
#include "cseries/async_helpers.h"
#include "game/game_types.h"
#include <ppcintrinsics.h>
#include <string.h>
#include "multithreading/synchronization.h"
#include "game/game.h"
#include "networking/tools/network_blf.h"
#include "saved_games/saved_game_files.h"
#include "tag_files/files.h"
#include "tag_files/files_windows.h"
#include "tag_files/files_windows_types.h"
#include "game/game_engine_sandbox.h"
#include "main/levels.h"
#include "cache/cache_files.h"
#include "saved_games/autosave_queue.h"
#include "saved_games/content_catalogue.h"
#include "saved_games/content_catalogue_iteration.h"
#include "memory/data.h"
#include "cseries/cseries.h"
#include "cseries/async.h"
#include "networking/logic/network_join.h"
#include "networking/logic/network_session_interface_globals.h"
#include "saved_games/buffered_file_writer_types.h"
#include "saved_games/iterator_types.h"
#include "networking/tools/blf_header_types.h"
#include "saved_games/saved_game_item_metadata.h"
#include "saved_games/saved_game_files_io.h"
#include "cseries/crt_xdk.h"
#include "cseries/async_completion.h"
#include "saved_games/game_state_procs.h"
#include "interface/gui_custom_bitmap_storage.h"
#include "interface/gui_selected_items_saved_film.h"
#include "shell/shell_types.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"
#include "main/levels_globals.h"
#include "tag_files/file_reference.h"
#include "interface/controller_types.h"
#include "multithreading/synchronized_value.h"
#include "main/levels_map.h"
#include "networking/tools/blf_authentication_types.h"
#include "saved_games/saved_film_recording_types.h"
#include "networking/tools/blf_end_of_file_types.h"
#include "saved_games/autosave_queue_dependencies.h"
#include "saved_games/content_catalogue_queries.h"
#include "saved_games/content_item_types.h"
#include "saved_games/content_catalogue_types.h"
#include "saved_games/content_synchronization_globals_types.h"
#include "saved_games/saved_game_file_types.h"
#include "tag_files/c_file_reference.h"
#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"
#include "saved_games/saved_game_variant_file_types.h"
#ifdef HALO3_64BIT
#include "saved_games/saved_game_files_blf_variant.h"
#endif
#include "saved_games/game_content_types.h"
#include "game/game_engine_base_variant.h"
#include "text/unicode.h"
#include "cache/critical_sections_types.h"

// match: 0x2392a8: the queue read calls the out-of-line CRT copy routine.
#pragma function(memcpy)

#pragma pack(push, 4)
struct s_autosave_queue_file_header
{
    s_blf_chunk_start_of_file start;
    s_blf_chunk_content_header content;
    s_blf_chunk_end_of_file end_of_file;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct s_blf_chunk_end_of_file_with_rsa
{
    s_blf_header header;
    long total_file_size;
    unsigned char authentication_type;
    unsigned char signature[256];
};
#pragma pack(pop)


namespace {
class c_autosave_queue_scope_lock
{
public:
    __forceinline c_autosave_queue_scope_lock()
    {
        internal_critical_section_enter(k_crit_section_saved_game);
    }
    __forceinline ~c_autosave_queue_scope_lock()
    {
        s_content_synchronization_globals *globals = (s_content_synchronization_globals *)(&g_synch_globals);
        _InterlockedDecrement(&globals->critical_sections[21].reference_count);
        RtlLeaveCriticalSection((_RTL_CRITICAL_SECTION *)&globals->critical_sections[21].native_lock);
    }
};
}

struct s_autosave_queue_enumeration_task
{
    long controller_index;
    long stage;
    long content_item_index;
    s_find_file_data *enumeration_data;
};

struct s_autosave_queue_enumerator_task
{
    long game_file_type;
    c_autosave_queue_enumerator *enumerator;
    bool find_files_active;
};

struct s_autosave_queue_string
{
    c_static_string<256> text;
};

union s_autosave_queue_level_enumeration_task
{
    s_autosave_queue_enumeration_task enumeration;
    s_async_task async_task;
};

union s_autosave_queue_async_task
{
    s_autosave_queue_enumerator_task enumerator;
    s_async_task async_task;
    char storage[0x120];
};

struct s_autosave_queue_buffered_file_writer {
    c_aligned_buffered_file_writer writer;
    char buffer[0x1000];
    __forceinline s_autosave_queue_buffered_file_writer(s_file_reference *file)
    {
        writer.m_file = file;
        writer.m_write_buffer = buffer;
        writer.m_write_buffer_size = sizeof(buffer);
        writer.m_write_buffer_count = 0;
    }
    __forceinline void flush()
    {
        if (writer.m_write_buffer_count > 0)
        {
            file_write(writer.m_file, writer.m_write_buffer_size, writer.m_write_buffer);
            writer.m_write_buffer_count = 0;
        }
    }
};

typedef char autosave_queue_file_size_offset[
    (offsetof(s_autosave_queue_file_header, end_of_file) +
        offsetof(s_blf_chunk_end_of_file, total_file_size) == 0x144) ? 1 : -1];
typedef char autosave_queue_busy_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_handler, m_screenshots_handler_task) == 0x8cac))) ? 1 : -1];
typedef char autosave_queue_buffer_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_handler, m_screenshot_load_buffer) == 0x8cc8))) ? 1 : -1];
typedef char autosave_queue_buffer_size_offset[(sizeof(void *) != 4 || ((offsetof(c_screenshots_handler, m_screenshot_load_buffer_length) == 0x8ccc))) ? 1 : -1];
typedef c_gui_saved_film_subitem_datasource s_autosave_queue_owner;
typedef char saved_game_queue_owner_m_category_offset[(sizeof(void *) != 4 || ((offsetof(s_autosave_queue_owner, m_category) == 0x19b9c))) ? 1 : -1];
typedef char saved_game_queue_owner_queue_offset[(sizeof(void *) != 4 || ((offsetof(s_autosave_queue_owner, m_autosave_enumerator) == 0x19ba8))) ? 1 : -1];

// @address 0x1f65e0 levels_remove_dlc
extern "C" void levels_remove_dlc(void)
{
    c_data_iterator<s_level_datum> iterator;

    iterator.begin(g_level_globals.campaigns);
    while (iterator.next()) {
        if (iterator.get_datum()->flags & FLAG(_level_from_dlc_bit))
            ::datum_delete(g_level_globals.campaigns, iterator.get_index());
    }

    iterator.begin(g_level_globals.campaign_levels);
    while (iterator.next()) {
        if (iterator.get_datum()->flags & FLAG(_level_from_dlc_bit))
            ::datum_delete(g_level_globals.campaign_levels, iterator.get_index());
    }

    iterator.begin(g_level_globals.multiplayer_levels);
    while (iterator.next()) {
        if (iterator.get_datum()->flags & FLAG(_level_from_dlc_bit))
            ::datum_delete(g_level_globals.multiplayer_levels, iterator.get_index());
    }
}

// @address 0x1f6718 levels_process_campaign_configuration_file
extern "C" void levels_process_campaign_configuration_file(s_file_reference *file, const char *source_directory_path, bool dlc_content)
{
    bool valid = false;
    unsigned long error;
    if (file_open(file, FLAG(_permission_read_bit), &error))
    {
        unsigned long file_size;
        char buffer[0x18ac];
        if (file_get_size(file, &file_size) && file_size <= sizeof(buffer) && file_read(file, file_size, false, buffer))
        {
            const s_blf_chunk_campaign *campaign;
            bool byte_swap;
            const char *chunk_buffer = 0;
            long chunk_size = 0;
            bool eof_found = false;
            if (network_blf_verify_start_of_file(buffer, file_size, &byte_swap, &chunk_size) &&
                network_blf_find_chunk(buffer, file_size, byte_swap, 'cmpn', 1, &chunk_size, &chunk_buffer, 0, 0, &eof_found))
            {
                campaign = chunk_buffer ? (const s_blf_chunk_campaign *)(chunk_buffer - sizeof(s_blf_header)) : 0;
                if (campaign &&
                    network_blf_find_chunk(buffer, file_size, byte_swap, '_eof', 1, &chunk_size,
                        &chunk_buffer, 0, 0, &eof_found) &&
                    chunk_buffer && chunk_size == sizeof(s_blf_chunk_end_of_file_with_rsa) && eof_found &&
                    network_blf_verify_end_of_file(buffer, file_size, byte_swap, chunk_buffer - sizeof(s_blf_header),
                        _blf_file_authentication_type_rsa))
                {
                    valid = true;
                }
            }
            if (valid)
                levels_add_campaign_from_configuration_file(campaign, byte_swap, source_directory_path, dlc_content);
        }
        file_close(file);
    }
}

// @address 0x1f68e8 levels_process_level_configuration_file
extern "C" void levels_process_level_configuration_file(s_file_reference *file, const char *source_directory_path, bool dlc_content)
{
    bool valid = false;
    unsigned long error;
    if (file_open(file, FLAG(_permission_read_bit), &error))
    {
        unsigned long file_size;
        char buffer[0x52e4];
        if (file_get_size(file, &file_size) && file_size <= sizeof(buffer) && file_read(file, file_size, false, buffer))
        {
            const char *level;
            bool byte_swap;
            const char *chunk_buffer = 0;
            long chunk_size = 0;
            bool eof_found = false;
            if (network_blf_verify_start_of_file(buffer, file_size, &byte_swap, &chunk_size) &&
                network_blf_find_chunk(buffer, file_size, byte_swap, 'levl', 3, &chunk_size, &chunk_buffer, 0, 0, &eof_found))
            {
                level = chunk_buffer ? chunk_buffer - sizeof(s_blf_header) : 0;
                if (level &&
                    network_blf_find_chunk(buffer, file_size, byte_swap, '_eof', 1, &chunk_size,
                        &chunk_buffer, 0, 0, &eof_found) &&
                    chunk_buffer &&
                    chunk_size == sizeof(s_blf_chunk_end_of_file_with_rsa) &&
                    eof_found &&
                    network_blf_verify_end_of_file(buffer, file_size, byte_swap, chunk_buffer - sizeof(s_blf_header),
                        _blf_file_authentication_type_rsa))
                {
                    valid = true;
                }
            }
            if (valid)
                levels_add_level_from_configuration_file(level, byte_swap, source_directory_path, dlc_content);
        }
        file_close(file);
    }
}

// @address 0x1f6010 levels_begin_dlc_enumeration
extern "C" void levels_begin_dlc_enumeration(void)
{
    unsigned char idle;
    unsigned long query[4];
    s_autosave_queue_level_enumeration_task task;
    if ((signed char)g_level_globals.need_to_enumerate_dvd != 0 ||
        (signed char)g_level_globals.need_to_enumerate_dlc == 0)
        return;
    if (g_level_globals.enumeration_task == -1 || g_level_globals.finished.peek() != 0)
        idle = 0;
    else
        idle = 1;
    if (idle || content_catalogue_enumeration_active_on_controllers(query))
        return;
    levels_remove_dlc();
    task.enumeration.controller_index = 0;
    task.enumeration.stage = 0;
    task.enumeration.content_item_index = -1;
    task.enumeration.enumeration_data = &g_level_globals.find_files_data;
    g_level_globals.enumeration_task = async_task_add_ex(_async_priority_important_non_blocking,
        &task.async_task, _async_category_saved_games,
        reinterpret_cast<e_async_completion (*)(s_async_task *)>(levels_dlc_enumeration_callback),
        &g_level_globals.finished, true);
    g_level_globals.need_to_enumerate_dlc = 0;
}

// @address 0x1f60f0 levels_dvd_enumeration_callback
extern "C" e_async_completion levels_dvd_enumeration_callback(s_levels_enumeration_task *task)
{
    s_file_last_modification_date modification_date;
    s_file_reference file;
    char name[256];
    char extension[256];

    switch (task->stage)
    {
    case 0:
    {
        g_maps_directory = "d:\\maps\\";
        csnzprintf(name, sizeof(name), "%sinfo", g_maps_directory);
        s_file_reference *directory = file_reference_create_from_path(&file, name, true);
        find_files_start(task->enumeration_data, 0, directory, "*.*");
        task->stage++;
        break;
    }
    case 1:
        if (find_files_next(task->enumeration_data, &file, &modification_date))
        {
            file_reference_get_name(&file, FLAG(_name_directory_bit), name, sizeof(name));
            file_reference_get_name(&file, FLAG(_name_extension_bit), extension, sizeof(extension));
            if (csstricmp(extension, "campaign") == 0)
                levels_process_campaign_configuration_file(&file, name, false);
            else if (csstricmp(extension, "mapinfo") == 0)
                levels_process_level_configuration_file(&file, name, false);
        }
        else
        {
            find_files_end(task->enumeration_data);
#if !defined(_XBOX) || defined(__clang__)
            levels_enumerate_local_mods();
#endif
            task->stage++;
        }
        break;
    }

    return task->stage == 2 ? _async_completion_done : _async_completion_retry;
}

static __forceinline bool autosave_queue_catalogue_busy(const c_content_catalogue *catalogue)
{
    short state = (short)catalogue->m_enumeration_task.get_task_state();
    return state == _overlapped_task_state_starting || state == _overlapped_task_state_pending || state == _overlapped_task_state_completing;
}

static __forceinline long autosave_queue_next_controller_index(long controller_index)
{
    long next = -1;
    if (controller_index >= 0 && controller_index < 3)
        next = controller_index + 1;
    return next;
}

// @address 0x1f6238 ?levels_dlc_enumeration_callback@@YA_NPAUs_autosave_queue_enumeration_task@@@Z
#if defined(_XBOX) && !defined(__clang__)
// match: 0x1f6238: the Xbox symbol is mangled with a bool return (_N); the PC build returns e_async_completion so async_work_function reads a full-width result
bool levels_dlc_enumeration_callback(s_autosave_queue_enumeration_task *task)
#else
e_async_completion levels_dlc_enumeration_callback(s_autosave_queue_enumeration_task *task)
#endif
{
    s_file_last_modification_date modification_date;
    s_file_reference file;
    char name[256];
    char extension[256];
    s_file_reference directory;

    switch (task->stage)
    {
    case 0:
    {
        task->content_item_index = -1;
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[task->controller_index];
        if (content_catalogue_has_storage_device(catalogue))
        {
            if (!autosave_queue_catalogue_busy((const c_content_catalogue *)catalogue))
                task->stage = 1;
        }
        else
        {
            task->stage = 4;
        }
        break;
    }
    case 1:
    {
        task->stage = 4;
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[task->controller_index];
        long content_item_index;
        if (task->content_item_index == -1)
            content_item_index = content_catalogue_first_content_item_index(catalogue);
        else
            content_item_index = content_catalogue_next_content_item_index(catalogue, task->content_item_index);
        task->content_item_index = content_item_index;
        if (content_item_index != -1)
        {
            task->stage = 1;
            if (content_catalogue_content_item_get_game_content_type(catalogue,
                content_item_index) == _game_content_dlc && content_catalogue_content_item_mount(catalogue, task->content_item_index, true))
                task->stage = 2;
        }
        break;
    }
    case 2:
    {
        long content_item_index = task->content_item_index;
        task->stage = 1;
        bool found = false;
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[task->controller_index];
        {
            c_autosave_queue_scope_lock lock;
            if (content_catalogue_has_storage_device(catalogue))
            {
                s_content_item *content_item = content_catalogue_content_item_try_and_get_absolute(catalogue, content_item_index);
                if (content_item)
                    found = content_item->get_directory_reference(&directory);
            }
        }
        if (found)
        {
            find_files_start(task->enumeration_data, 0, &directory, "*.*");
            task->stage = 3;
        }
        else
        {
            content_catalogue_content_item_unmount(catalogue, task->content_item_index, true);
        }
        break;
    }
    case 3:
        if (find_files_next(task->enumeration_data, &file, &modification_date))
        {
            file_reference_get_name(&file, FLAG(_name_directory_bit), name, sizeof(name));
            file_reference_get_name(&file, FLAG(_name_extension_bit), extension, sizeof(extension));
            if (csstricmp(extension, "campaign") == 0)
                levels_process_campaign_configuration_file(&file, name, true);
            else if (csstricmp(extension, "mapinfo") == 0)
                levels_process_level_configuration_file(&file, name, true);
        }
        else
        {
            find_files_end(task->enumeration_data);
            content_catalogue_content_item_unmount((c_content_catalogue *)&content_catalogues().user_catalogues[task->controller_index],
                task->content_item_index, true);
            task->stage = 1;
        }
        break;
    case 4:
        task->controller_index = autosave_queue_next_controller_index(task->controller_index);
        while (task->controller_index != -1)
        {
            c_controller_interface *controller = (c_controller_interface *)&controller_globals().controller[task->controller_index];
            if (controller->in_use() && !controller->is_guest())
                break;
            task->controller_index = autosave_queue_next_controller_index(task->controller_index);
        }
        if (task->controller_index >= 0 && task->controller_index < 4)
            task->stage = 0;
        else
            task->stage = 5;
        break;
    }

    return task->stage == 5 ? _async_completion_done : _async_completion_retry;
}

// @address 0x232500 gui_simple_selected_item_set_title
extern "C" inline void gui_simple_selected_item_set_title(c_gui_saved_screenshot_selected_item *entry, const wchar_t *name)
{
    ustrnzcpy_inline(entry->m_metadata.display_name, name, 16);
}

// @address 0x232580 gui_simple_selected_item_set_description
extern "C" inline void gui_simple_selected_item_set_description(c_gui_saved_screenshot_selected_item *entry, const wchar_t *description)
{
    ustrnzcpy_inline(entry->m_metadata.description, description, 128);
}

// @address 0x5083e8 ?get_file_path@c_gui_saved_screenshot_selected_item@@UBA_NPADJ@Z
bool c_gui_saved_screenshot_selected_item::get_file_path(char *path, long maximum_characters) const
{
    const s_file_reference *reference = &m_file_reference;
    file_location_get_full_path(reference->location, reference->path, path, maximum_characters);
    return true;
}

// @address 0x232d50 ??4c_gui_saved_screenshot_selected_item@@QAAAAV0@ABV0@@Z
c_gui_saved_screenshot_selected_item &c_gui_saved_screenshot_selected_item::operator=(const c_gui_saved_screenshot_selected_item &other)
{
    c_gui_simple_selected_item::operator=(other);
    m_controller_index = other.m_controller_index;
    m_file_reference = other.m_file_reference;
    for (long index = 0; index < sizeof(m_author); index++)
        m_author[index] = other.m_author[index];
    m_date = other.m_date;
    m_size_in_bytes = other.m_size_in_bytes;
    m_list_item_index = other.m_list_item_index;
    return *this;
}

// @address 0x232e20 screenshots_handler_reset_screenshot_enumeration
extern "C" long screenshots_handler_reset_screenshot_enumeration(c_screenshots_handler *queue)
{
    long result = 0;
    if (!queue->m_screenshots_handler_task) {
        queue->m_enumeration_complete = 0;
        queue->m_saved_screenshot_count = 0;
        queue->m_loaded_screenshot_index = -1;
        queue->m_loaded_screenshot_valid = 0;
        result = 1;
    }
    return result;
}

// 0x222338
// @address 0x232e80 ?screenshots_handler_begin_screenshot_load@@YAJPAUc_screenshots_handler@@W4e_controller_index@@@Z
long screenshots_handler_begin_screenshot_load(struct c_screenshots_handler * queue, enum e_controller_index screenshot_index)
{
    long result = 0;
    if (!queue->m_screenshots_handler_task) {
        if (queue->m_screenshot_async_task == -1) {
            s_controller *controller = &controller_globals().controller[queue->m_controller_index];
            if (((c_controller_interface *)controller)->in_use()) {
                c_content_catalogue *catalogue =
                    (c_content_catalogue *)&content_catalogues().user_catalogues[controller - controller_globals().controller];
                if (content_catalogue_has_storage_device(catalogue)) {
                    c_gui_saved_screenshot_selected_item *entry = &queue->m_saved_screenshots[((long)screenshot_index)];
                    if (!entry->get_corrupt()) {
                        char path[256];
                        s_file_reference reference;
                        entry->get_file_path(path, 256);
                        long content_item = content_catalogue_content_item_try_and_get_from_file_reference(catalogue,
                            file_reference_create_from_path(&reference, path, false));
                        queue->m_screenshot_load_content_item_index = content_item;
                        if (content_item != -1 && content_catalogue_content_item_mount(catalogue, content_item, true)) {
                            long task = async_read_entire_file(path, queue->m_screenshot_load_buffer, queue->m_screenshot_load_buffer_length, &queue->m_screenshot_load_file_size,
                                                     _async_category_saved_games, _async_priority_important_non_blocking, &queue->m_task_success,
                                                     &queue->m_task_done);
                            queue->m_screenshot_async_task = task;
                            if (task != -1) {
                                queue->m_screenshots_handler_task = _screenshots_handler_task_load;
                                queue->m_screenshot_load_index = ((long)screenshot_index);
                                queue->m_loaded_screenshot_index = -1;
                                result = 1;
                                queue->m_loaded_screenshot_valid = 0;
                            }
                        }
                    } else {
                        result = 1;
                        queue->m_loaded_screenshot_index = ((long)screenshot_index);
                        queue->m_loaded_screenshot_valid = 0;
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x233180 screenshots_handler_end_screenshot_load
extern "C" void screenshots_handler_end_screenshot_load(c_screenshots_handler *queue)
{
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[queue->m_controller_index];
    queue->m_screenshot_async_task = -1;
    queue->m_screenshots_handler_task = _screenshots_handler_task_none;
    __lwsync();
    _InterlockedExchange(&queue->m_task_success.value, 0);
    content_catalogue_content_item_unmount(catalogue, queue->m_screenshot_load_content_item_index, true);
    queue->m_screenshot_load_content_item_index = -1;
}

// @address 0x233230 screenshots_handler_begin_screenshot_delete
// 0x2225e8
extern "C" bool screenshots_handler_begin_screenshot_delete(c_screenshots_handler *queue, long screenshot_index)
{
    bool result = false;
    if (!queue->m_screenshots_handler_task) {
        s_controller *controller = &controller_globals().controller[queue->m_controller_index];
        if (((c_controller_interface *)controller)->in_use()) {
            c_content_catalogue *catalogue =
                (c_content_catalogue *)&content_catalogues().user_catalogues[controller - controller_globals().controller];
            if (content_catalogue_has_storage_device(catalogue)) {
                long content_item = content_catalogue_content_item_try_and_get_from_file_reference(
                    catalogue, (const s_file_reference *)&queue->m_saved_screenshots[screenshot_index].m_file_reference);
                if (content_item != -1) {
                    queue->m_screenshot_async_task = saved_game_files_delete(queue->m_controller_index, content_item,
                                                     &queue->m_task_success,
                                                     &queue->m_task_done);
                }
                if (queue->m_screenshot_async_task != -1) {
                    queue->m_screenshots_handler_task = _screenshots_handler_task_delete;
                    result = true;
                }
            }
        }
    }
    return result;
}

// @address 0x233340 screenshots_handler_begin_screenshot_change_title_description
// 0x2226f8
extern "C" bool screenshots_handler_begin_screenshot_change_title_description(c_screenshots_handler *queue, long screenshot_index, const wchar_t *screenshot_title, const wchar_t *screenshot_description)
{
    bool result = false;
    if (queue->m_screenshots_handler_task == _screenshots_handler_task_none) {
        long controller_index = queue->m_controller_index;
        queue->m_screenshot_name_renamed = false;
        queue->m_screenshot_description_renamed = false;
        s_controller *controller = &controller_globals().controller[controller_index];
        if (((c_controller_interface *)controller)->in_use()) {
            c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller - controller_globals().controller];
            if (content_catalogue_has_storage_device(catalogue)) {
                const wchar_t *name_arg = 0;
                const wchar_t *description_arg = 0;
                if (screenshot_title != 0) {
                    ustrnzcpy_inline(queue->m_screenshot_name, screenshot_title, 16);
                    name_arg = queue->m_screenshot_name;
                    queue->m_screenshot_name_renamed = true;
                }
                if (screenshot_description != 0) {
                    ustrnzcpy_inline(queue->m_screenshot_description, screenshot_description, 128);
                    description_arg = queue->m_screenshot_description;
                    queue->m_screenshot_description_renamed = true;
                }
                char path[256];
                queue->m_saved_screenshots[screenshot_index].get_file_path(path, 256);
                long content_item = content_catalogue_content_item_try_and_get_from_file_reference(
                    catalogue, (const s_file_reference *)&queue->m_saved_screenshots[screenshot_index].m_file_reference);
                if (content_item != -1)
                    queue->m_screenshot_async_task = saved_game_files_update_metadata(queue->m_controller_index, content_item,
                        name_arg, description_arg,
                                                       &queue->m_task_success, &queue->m_task_done);
                if (queue->m_screenshot_async_task != -1) {
                    queue->m_screenshots_handler_task = _screenshots_handler_task_change_title_description;
                    queue->m_renamed_screenshot_index = screenshot_index;
                    result = true;
                }
            }
        }
    }
    return result;
}

// 0x222978
// @address 0x2335c0 screenshots_handler_update_screenshot_change_title_description
extern "C" void screenshots_handler_update_screenshot_change_title_description(c_screenshots_handler *queue)
{
    if (queue->m_screenshots_handler_task != _screenshots_handler_task_change_title_description)
        return;
    if (queue->m_screenshot_async_task == -1)
        return;
    c_synchronized_long *state = &queue->m_task_done;
    if (state->peek() != 1)
        return;
    c_synchronized_long *lock = &queue->m_task_success;
    if (lock->peek() == 1) {
        long index = queue->m_renamed_screenshot_index;
        if (index >= 0 && index < queue->m_saved_screenshot_count) {
            c_gui_saved_screenshot_selected_item *entry = &queue->m_saved_screenshots[index];
            if (entry != 0) {
                if (queue->m_screenshot_name_renamed)
                    gui_simple_selected_item_set_title(entry, queue->m_screenshot_name);
                if (queue->m_screenshot_description_renamed)
                    gui_simple_selected_item_set_description(entry, queue->m_screenshot_description);
            }
        }
    }
    queue->m_screenshot_async_task = -1;
    queue->m_screenshots_handler_task = _screenshots_handler_task_none;
    lock->set(0);
}

// @address 0x781594 ?g_screenshots_optional_cache_callback@@3Vc_screenshots_loader_optional_cache_callback@@A
// Xbox uses the preinitialized listener at this address. Its vtable points to
// the buffer-sizing routine, the shared empty body, and bitmap-storage reset.
#if !defined(_XBOX) || defined(__clang__)
void c_screenshots_loader_optional_cache_callback::get_memory_configuration(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *memory_configuration)
{
    if (configuration == _map_memory_configuration_main_menu)
    {
        memory_configuration->maximum_priority = _optional_cache_user_cant_fail_nonblocking;
        memory_configuration->maximum_size = 0x96000;
        return;
    }
    memory_configuration->maximum_size = 0;
    memory_configuration->maximum_priority = _optional_cache_user_can_fail;
}

void c_screenshots_loader_optional_cache_callback::idle(const void *)
{
}

void c_screenshots_loader_optional_cache_callback::terminate(const void *)
{
    screenshots_handler_terminate_with_extreme_prejudice();
}

c_screenshots_loader_optional_cache_callback g_screenshots_optional_cache_callback;
#endif

// @address 0x233080 screenshots_handler_update_screenshot_load
// guessed name: TU2 split the finished-load check out of screenshots_handler_update
static void screenshots_handler_update_screenshot_load(c_screenshots_handler *queue)
{
    if (queue->m_screenshots_handler_task == _screenshots_handler_task_load) {
        if (queue->m_screenshot_async_task != -1) {
            if (queue->m_task_done.peek() == 1) {
                if (queue->m_task_success.peek() == 1) {
                    // TU2 looks the screenshot chunk up and requires a fixed minimum file size
                    // instead of trusting the header's total_file_size
                    network_blf_buffer_reader_find_chunk((const char *)queue->m_screenshot_load_buffer, queue->m_screenshot_load_buffer_length, 'scnd', 1,
                        _blf_file_authentication_type_none, NULL);
                    if (queue->m_screenshot_load_file_size >= 0x2c9) {
                        queue->m_loaded_screenshot_index = queue->m_screenshot_load_index;
                        queue->m_loaded_screenshot_valid = 1;
                    }
                } else {
                    queue->m_loaded_screenshot_index = queue->m_screenshot_load_index;
                    queue->m_loaded_screenshot_valid = 0;
                }
                screenshots_handler_end_screenshot_load(queue);
            }
        }
    }
}

// @address 0x2336e0 screenshots_handler_update
extern "C" void screenshots_handler_update(c_screenshots_handler *queue)
{
    if (!queue->m_initialized) {
        bool started = true;
        volatile c_screenshots_handler *manager = g_screenshots_handler;
        manager->m_screenshot_load_buffer_length = 0x962c9;
        void *result = _optional_cache_try_to_allocate(_optional_cache_user_screenshots, _optional_cache_user_can_fail, 0x962c9,
            &g_screenshots_optional_cache_callback);
        manager->m_screenshot_load_buffer = static_cast<s_autosave_queue_file_header *>(result);
        if (result != 0)
            manager->m_screenshots_handler_task = _screenshots_handler_task_enumerate;
        else
            started = false;
        if (started) {
            volatile c_screenshots_handler *storage_manager = g_screenshots_handler;
            storage_manager->m_initialized = true;
        }
    }
    if (!queue->m_initialized)
        return;
    screenshots_handler_update_screenshot_enumeration(queue);
    screenshots_handler_update_screenshot_load(queue);
    if (queue->m_screenshots_handler_task == _screenshots_handler_task_delete && queue->m_screenshot_async_task != -1 && queue->m_task_done.peek() == 1) {
        c_synchronized_long *lock = &queue->m_task_success;
        lock->peek();
        queue->m_screenshots_handler_task = _screenshots_handler_task_none;
        queue->m_screenshot_async_task = -1;
        lock->set(0);
        screenshots_handler_reset_screenshot_enumeration(queue);
    }
    screenshots_handler_update_screenshot_change_title_description(queue);
}

// @address 0x239080 ?async_do_enumerate@c_autosave_queue_enumerator@@CA?AW4e_async_completion@@PAUs_async_task@@@Z
e_async_completion c_autosave_queue_enumerator::async_do_enumerate(s_async_task *work)
{
    s_autosave_queue_enumerator_task *task = (s_autosave_queue_enumerator_task *)work;
    c_autosave_queue_enumerator *enumerator = task->enumerator;
    s_file_reference directory;

    if (enumerator->m_state.peek() == _enumeration_state_starting)
    {
        if (enumerator->m_async_cancelled.peek() == 0)
        {
            file_reference_create_from_path(&directory, k_saved_game_autosave_directory, true);
            find_files_start(&enumerator->m_find_file_data, 0, &directory, "*.*");
            enumerator->m_state.set(_enumeration_state_running);
            task->find_files_active = true;
        }
        else
        {
            enumerator->m_state.set(_enumeration_state_done);
        }
    }
    else if (enumerator->m_state.peek() == _enumeration_state_running)
    {
        if (enumerator->m_async_cancelled.peek() == 0)
        {
            s_saved_game_item_enumeration_data item;

            if (find_files_next(&enumerator->m_find_file_data, &item.file, &item.modification_date))
            {
                if (saved_game_files_filename_match(enumerator->m_game_file_type, &item.file))
                {
                    if (saved_game_read_metadata_from_file(&item.file, &item.metadata))
                    {
                        item.state = s_saved_game_item_enumeration_data::_item_state_ready;
                        enumerator->m_enumerated_files[enumerator->m_enumerated_file_count.peek()] = item;
                        enumerator->m_enumerated_file_count.increment();
                    }
                    else
                    {
                        file_delete(&item.file);
                    }
                }
            }
            else
            {
                enumerator->m_state.set(_enumeration_state_done);
            }
        }
        else
        {
            enumerator->m_state.set(_enumeration_state_done);
        }
    }

    if ((unsigned long)enumerator->m_enumerated_file_count.peek() == 26)
        enumerator->m_state.set(_enumeration_state_done);

    long done = enumerator->m_state.peek() != _enumeration_state_running;
    if (done == _async_completion_done && task->find_files_active)
        find_files_end(&enumerator->m_find_file_data);

    return (e_async_completion)done;
}

// @address 0x2392a8 ?dequeue_item@c_autosave_queue_enumerator@@QAA_NPAUs_saved_game_item_enumeration_data@@@Z
bool c_autosave_queue_enumerator::dequeue_item(s_saved_game_item_enumeration_data *item)
{
    bool result = false;
    if (are_items_available())
    {
        long index = m_dequeued_item_count.increment() - 1;
        memcpy(item, &m_enumerated_files[index], sizeof(s_saved_game_item_enumeration_data));
        result = true;
    }
    return result;
}


// @address 0x239340 saved_game_files_filename_match
extern "C" bool saved_game_files_filename_match(long game_file_type, const s_file_reference *file)
{
    s_autosave_queue_string filename;
    s_autosave_queue_string extension;
    bool extension_matches = false;
    char filename_buffer[256];
    char extension_buffer[256];

    file_reference_get_name(file, FLAG(_name_filename_bit), filename_buffer, 256);
    file_reference_get_name(file, FLAG(_name_extension_bit), extension_buffer, 256);
    filename.text.set(filename_buffer);
    extension.text.set(extension_buffer);
    bool filename_matches = filename.text.starts_with("asq");

    if ((unsigned long)game_file_type <= _saved_game_screen_shot)
    {
        extension_matches = strncmp(extension.text.get_string(),
            saved_game_filename_extension_by_game_file_type((e_saved_game_file_type)game_file_type, true), 256) == 0;
    }
    else if (game_file_type == k_saved_game_file_type_any)
    {
        for (long file_type = 0; file_type < k_saved_game_file_type_count; file_type++)
        {
            extension_matches = strncmp(extension.text.get_string(),
                saved_game_filename_extension_by_game_file_type((e_saved_game_file_type)file_type, true), 256) == 0;
            if (extension_matches)
                break;
        }
    }
    else if (game_file_type == k_saved_game_file_type_any_game_variant)
    {
        for (long file_type = 1; file_type <= _saved_game_variant_vip; file_type++)
        {
            extension_matches = strncmp(extension.text.get_string(),
                saved_game_filename_extension_by_game_file_type((e_saved_game_file_type)file_type, true), 256) == 0;
            if (extension_matches)
                break;
        }
    }
    return filename_matches && extension_matches;
}

// @address 0x238fa0 ?start@c_autosave_queue_enumerator@@QAAXW4e_saved_game_file_type@@@Z
void c_autosave_queue_enumerator::start(e_saved_game_file_type game_file_type)
{
    internal_async_yield_until_done(&m_async_signal, simple_yield_function, 1, 0, 0, 0);
    if (network_session_interface_has_gamestate_bonus())
    {
        s_autosave_queue_async_task task;
        memset(&task, 0, sizeof(task));
        task.enumerator.game_file_type = m_game_file_type;
        task.enumerator.enumerator = this;
        m_game_file_type = game_file_type;
        m_async_cancelled.set(0);
        m_state.set(_enumeration_state_starting);
        m_async_task_id = async_task_add_ex(_async_priority_important_non_blocking,
            &task.async_task, _async_category_saved_games, async_do_enumerate, &m_async_signal, true);
    }
}

// @address 0x508970 ?initialize@c_gui_saved_film_subitem_datasource@@UAA_NJ@Z
bool c_gui_saved_film_subitem_datasource::initialize(long name)
{
    m_name = name;
    if (m_category == _saved_film_category_recent_films)
        m_autosave_enumerator.start(_saved_game_film);
    return true;
}

// @address 0x5089b8 ?dispose@c_gui_saved_film_subitem_datasource@@UAAXXZ
void c_gui_saved_film_subitem_datasource::dispose()
{
    m_autosave_enumerator.stop();
}

static __forceinline bool autosave_queue_find_saved_game_variants(s_saved_game_item_enumeration_data *items, long maximum_count, long *out_count)
{
    long count = 0;
    bool result = enumerate_synchronously(_autosave_queue_type_game_variant, items, 0, maximum_count, &count, 0);
    *out_count = count;
    return result;
}

// @address 0x239870 autosave_queue_save_current_game_variant_to_queue
extern "C" void autosave_queue_save_current_game_variant_to_queue(void)
{
    long count;
    game_options *options = &tls_game_globals()->options;
    c_game_variant *variant = &options->multiplayer_variant;
    s_saved_game_item_enumeration_data items[25];
    if (!autosave_queue_find_saved_game_variants(items, 25, &count))
        return;

    long newest_index = -1;

    for (long index = 0; index < count; index++)
    {
        if (newest_index == -1 || CompareFileTime((const FILETIME *)&items[newest_index].modification_date,
                (const FILETIME *)&items[index].modification_date) < 0)
            newest_index = index;
    }
    if (newest_index != -1 && items[newest_index].metadata.unique_id == game_variant_get_unique_id(variant))
        return;

    s_blffile_game_variant file_data;
    s_autosave_queue_string path;
    long engine_type = variant->m_game_engine_index;
    file_data.get_metadata() = options->multiplayer_variant.get_active_variant()->m_metadata;
    file_data.get_metadata().unique_id = game_variant_get_unique_id(variant);
#ifdef HALO3_64BIT
    game_variant_encode_blf(&file_data.variant.game_variant, (const c_game_variant *)variant);
#else
    game_variant_copy_from_unsafe((c_game_variant *)&file_data.variant.game_variant, (const c_game_variant *)variant);
#endif
    file_data.end_of_file.total_file_size = 0x3a8;
    autosave_queue_generate_new_filename(game_engine_index_to_saved_game_file_type((e_game_engine_type)engine_type), &path);

    c_file_reference file(path.text.get_string(), 2);
    s_autosave_queue_buffered_file_writer writer(&file);
    aligned_buffered_file_writer_write(&writer.writer, &file_data, sizeof(file_data));
    writer.flush();
    if (file.m_is_open)
        file_close(&file);
}

// @address 0x765d1c g_maximum_film_autosave_bytes
extern "C" { long g_maximum_film_autosave_bytes[] = { 0x19000, 0x177000, 0x1f400000 }; }

// @address 0x239ca8 free_up_autosave_space
extern "C" bool free_up_autosave_space(long autosave_queue_type)
{
    bool result;
    bool keep_deleting = true;
    long count = 0;
    long total_size = 0;
    long file_sizes[26];
    s_saved_game_item_enumeration_data items[26];

    do
    {
        long used_size = 0;
        long oldest_index = -1;
        result = enumerate_synchronously(autosave_queue_type, items, file_sizes, 26, &count, &total_size);
        if (!result)
            break;

        long item_count = count;
        for (long index = 0; index < item_count; index++)
        {
            used_size += file_sizes[index];
            if (oldest_index == -1 || CompareFileTime((const FILETIME *)&items[oldest_index].modification_date,
                (const FILETIME *)&items[index].modification_date) > 0)
                oldest_index = index;
        }

        if (total_size > g_maximum_film_autosave_bytes[autosave_queue_type])
            break;

        if (used_size + total_size > g_maximum_film_autosave_bytes[autosave_queue_type] || item_count > 25)
        {
            if (!file_delete(&items[oldest_index].file))
                break;

            long move_count = item_count - oldest_index - 1;
            memmove(&items[oldest_index], &items[oldest_index + 1], move_count * sizeof(s_saved_game_item_enumeration_data));
            memmove(&file_sizes[oldest_index], &file_sizes[oldest_index + 1], move_count * sizeof(long));
            count = item_count - 1;
        }
        else
        {
            keep_deleting = false;
        }
    }
    while (keep_deleting);

    return result;
}

static __forceinline bool autosave_queue_catalogue_enumeration_complete(const c_content_catalogue *catalogue)
{
    return (catalogue->m_flags.value >> c_content_catalogue::_enumeration_completed_bit) & 1;
}

// @address 0x232ab0 screenshots_handler_update_screenshot_enumeration
extern "C" void screenshots_handler_update_screenshot_enumeration(c_screenshots_handler *queue)
{
    bool complete = true;
    if (!queue->m_enumeration_complete)
    {
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[queue->m_controller_index];
        if (catalogue != 0 && content_catalogue_has_storage_device(catalogue))
        {
            if (!autosave_queue_catalogue_enumeration_complete(catalogue))
            {
                complete = false;
            }
            else
            {
                long index = content_catalogue_first_content_item_index(catalogue);
                while (index != -1)
                {
                    if (queue->m_saved_screenshot_count >= 50)
                        break;
                    if (content_catalogue_content_item_get_game_content_type(catalogue, index) == _game_content_saved_screen_shot)
                    {
                        bool corrupt = content_catalogue_content_item_is_corrupt(catalogue, index);
                        s_file_reference reference;
                        s_saved_game_item_metadata metadata;
                        if (content_catalogue_content_item_get_game_file_reference(catalogue,
                                index, &reference) &&
                            content_catalogue_content_item_get_saved_game_metadata(catalogue, index, &metadata))
                        {
                            long item_index = queue->m_saved_screenshot_count++;
                            queue->m_saved_screenshots[item_index] = c_gui_saved_screenshot_selected_item(&metadata, metadata.author,
                                metadata.date, metadata.size_in_bytes, _gui_stored_item_location_saved_game_file,
                                queue->m_controller_index, &reference, corrupt);
                        }
                    }
                    index = content_catalogue_next_content_item_index(catalogue, index);
                }

                for (long i = 0; i < queue->m_saved_screenshot_count / 2; i++)
                {
                    c_gui_saved_screenshot_selected_item temporary(queue->m_saved_screenshots[i]);
                    long swap_index = queue->m_saved_screenshot_count - i - 1;
                    queue->m_saved_screenshots[i] = queue->m_saved_screenshots[swap_index];
                    queue->m_saved_screenshots[swap_index] = temporary;
                }
            }
        }
        if (complete)
        {
            queue->m_screenshots_handler_task = _screenshots_handler_task_none;
            queue->m_enumeration_complete = 1;
        }
    }
}

// @address 0x238e38 autosave_queue_initialize_for_new_map
extern "C" void autosave_queue_initialize_for_new_map()
{
    s_file_reference file;
    s_file_reference directory;
    s_find_file_data find_file_data;

    game_globals_storage *game = tls_game_globals();
    bool game_active = game != 0 && (game->initializing != 0 || game->map_active != 0);
    if (!game_active || game->options.game_mode == _game_mode_ui_shell || main_game_globals.map_reset_in_progress != 0)
    {
        return;
    }

    file_reference_create_from_path(&directory, k_saved_game_autosave_directory, true);
    find_files_start(&find_file_data, 0, &directory, "*.temp");
    if (find_files_next(&find_file_data, &file, 0))
    {
        do
        {
#ifdef HALO3_64BIT
            // The recorder can already have opened its temporary file during map setup.
            if (saved_film_is_recording_to_file(&file))
                continue;
#endif
            file_delete(&file);
        } while (find_files_next(&find_file_data, &file, 0));
    }
    find_files_end(&find_file_data);

    if (!((unsigned char)game_is_playback() != 0 && (unsigned char)saved_film_manager_snippets_available() == 0))
    {
        free_up_autosave_space(_autosave_queue_type_film);
    }

    game = tls_game_globals();
    if (game->options.game_mode == _game_mode_multiplayer && (unsigned char)game_engine_is_sandbox() == 0)
    {
        free_up_autosave_space(_autosave_queue_type_game_variant);
        autosave_queue_save_current_game_variant_to_queue();
        autosave_queue_save_current_map_to_queue(free_up_autosave_space(_autosave_queue_type_map_variant));
    }
}

// @address 0x239ab8 enumerate_synchronously
extern "C" bool enumerate_synchronously(
    long autosave_queue_type, s_saved_game_item_enumeration_data *autosave_items, long *autosave_items_size, long autosave_items_length, long *out_autosave_items_count, long *out_maximum_slot_size)
{
    c_autosave_queue_enumerator enumerator;
    *out_autosave_items_count = 0;

    long total;
    if ((unsigned long)autosave_queue_type >= _autosave_queue_type_map_variant)
    {
        if (autosave_queue_type != _autosave_queue_type_map_variant)
        {
            enumerator.start(_saved_game_film);
            total = 0x6400000;
        }
        else
        {
            enumerator.start(_saved_game_map_variant);
            total = 0xe1f0;
        }
    }
    else
    {
        enumerator.start(k_saved_game_file_type_any_game_variant);
        total = 0x3bc;
    }
    if (out_maximum_slot_size != 0)
        *out_maximum_slot_size = total;

    while (true)
    {
        if (!enumerator.is_busy())
        {
            if (!enumerator.are_items_available())
                break;
        }

        long index = *out_autosave_items_count;
        if (index < autosave_items_length)
        {
            if (enumerator.are_items_available() && enumerator.dequeue_item(&autosave_items[index]))
            {
                if (autosave_items_size != 0 && !file_get_size(&autosave_items[*out_autosave_items_count].file, (unsigned long *)&autosave_items_size[*out_autosave_items_count]))
                    continue;
                (*out_autosave_items_count)++;
                continue;
            }
            Sleep(0);
            continue;
        }
        break;
    }

    return true;
}
