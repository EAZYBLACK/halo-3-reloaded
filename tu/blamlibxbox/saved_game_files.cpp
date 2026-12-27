// blamlibxbox/saved_game_files.obj: from the records 0x8ad68 0x1a80d8 0x1ceba0 0x1d6a58 0x1e0b68 0x1e14f0 0x1e72f8 0x1e73f8 0x1e7490 0x1e74f0 0x1e75c8 0x1e76f8 0x1e7820 0x1e7b48 0x1e7be8 0x1e7ca8 0x1e7d88 0x1e7e70 0x1e7f08 0x1e7fc0 0x1e8170 0x1e81d0 0x1e82e8 0x1e8370 0x1e83e0 0x1e84a8 0x1e8578 0x1e8618 0x1e86b8 0x1e8750 0x1e88a8 0x1e8980 0x1e8a58 0x1e8ce0 0x1e8d88 0x1e9240 0x1e9350 0x1e94a8 0x1e9518 0x1e97e0 0x1e9c20 0x1e9ca8 0x1e9d80 0x1e9e28 0x1e9f60 0x1ea1c0 0x1ea230 0x1ea3f8 0x1ea490 0x1ea650 0x1ea8e8 0x1ea9f0 0x1eab50 0x1eada8 0x1eae38 0x1eaea0 0x1eaef8 0x1eaf50 0x1eafa8 0x1eb020 0x1eb290 0x1eb338 0x1eba38 0x1eba98 0x1ebb00 0x1ed3e0 0x205db8 0x228138 0x228908 0x228998 0x228ba0 0x228e68 0x229270 0x265a38 0x284bf0 0x284e08 0x4a4390 0x4a47d0 0x4a48e8 0x4e0d30
#include "saved_games/saved_game_collect_files.h"
#include "text/text_group.h"
#include "saved_games/saved_film_work_types.h"
#include "interface/user_interface_time.h"
#include "saved_games/content_catalogue_types.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"
#include "saved_games/game_content.h"
#include "tag_files/files_windows_types.h"
#include "memory/static_arrays.h"
#include "saved_games/game_content_types.h"
#include "multithreading/thread_tls.h"
#include "interface/c_player_profile.h"
#include "interface/controller_types.h"
#include "cseries/async_helpers.h"
#include "tag_files/tag_types.h"
#include "shell/shell.h"
#include "game/game_variant.h"
#include "game/game_globals_storage.h"
#include "saved_games/saved_game_item_metadata.h"
#include "interface/gui_selected_item_metadata.h"
#include "interface/game_tag_parser.h"
#include "cseries/async.h"
#include "networking/online/online_file_string_specializations.h"
#include "interface/user_interface_error_manager.h"
#include "game/player_types.h"
#include "game/game_types.h"
#include <string.h>
#include <ppcintrinsics.h>
#include <wctype.h>
#include "multithreading/synchronization.h"
#include "game/game.h"
#include "interface/user_interface.h"
#include "text/unicode.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "cseries/async_xoverlapped.h"
#include "cseries/async_xoverlapped_memory.h"
#include "interface/user_interface_text_parser.h"
#include "main/main.h"
#include "networking/tools/network_blf.h"
#include "saved_games/saved_game_files.h"
#include "saved_games/saved_game_files_operations.h"
#include "tag_files/files.h"
#include "tag_files/files_windows.h"
#include "cache/cache_files.h"
#include "game/game_engine_sandbox.h"
#include "interface/user_interface_utilities.h"
#include "saved_games/content_catalogue.h"
#include "saved_games/saved_film.h"
#include "bink/bink_sdk.h"
#include "interface/user_interface_shared_globals.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "tag_files/file_reference.h"
#include "saved_games/metadata_file_type.h"
#include "saved_games/marketplace_asset_types.h"
#include "networking/online/online_marketplace.h"
#include "saved_games/content_synchronization_globals_types.h"
#include "saved_games/text_stream_types.h"
#include "saved_games/saved_game_files_context_types.h"
#include "saved_games/buffered_file_writer_types.h"
#include "interface/parser_entry_types.h"
#include "saved_games/content_critical_section_types.h"
#include "multithreading/threads.h"
#include "saved_games/saved_game_file_types.h"
#include "networking/tools/blf_header_types.h"
#include "memory/gameplay_tls_globals.h"
#include "memory/physical_memory_allocation.h"
#include "saved_games/saved_film_storage.h"
#include "saved_games/saved_film_runtime.h"
#include "memory/tls_globals.h"
#include "saved_games/content_catalogue_queries.h"
#include "saved_games/content_catalogue_iteration.h"
#include "main/main_game.h"
#include "saved_games/saved_film_globals.h"
#include "memory/bitstream_wide_strings.h"
#include "main/global_preferences_scope_lock.h"
#include "main/game_preferences_types.h"
#include "main/game_preferences_inlines.h"
#include "saved_games/saved_game_files_globals.h"
#include "saved_games/saved_film_recording_types.h"
#include "multithreading/synchronized_value.h"
#include "saved_games/game_state_after_load.h"
#include "main/main_time.h"
#include "objects/object_broadphase.h"
#include "camera/director.h"
#include "physics/havok.h"
#include "sound/sound_manager.h"
#include "sound/game_sound.h"
#include "camera/observer.h"
#include "game/players.h"
#include "simulation/simulation.h"
#include "render/render_objects.h"
#include "saved_games/game_state.h"
#include "ai/ai.h"
#include "effects/decals.h"
#include "effects/decal_system_types.h"
#include "render/water_renderer.h"
#include "game/campaign_metagame.h"
#include "saved_games/content_catalogue_operations.h"
#include "cseries/async_file_write.h"
#include <time.h>
#include "text/utf8_conversion.h"
#include "cseries/xenon_platform_api.h"
#include "saved_games/game_content_conversion.h"
#include "memory/bitstream.h"
#include "networking/session/network_session_interface_types.h"
#include "text/ascii_wchar_conversion.h"
#include "tag_files/c_file_reference.h"
#include "saved_games/saved_game_variant_file_types.h"
#ifdef HALO3_64BIT
#include "saved_games/saved_game_files_blf_variant.h"
#endif
#include "game/game_engine_base_variant.h"
#include "networking/tools/blf_authentication_types.h"
#include "game/game_options.h"
#include "cseries/crt_xdk.h"
#include "cseries/cseries.h"
#include "saved_games/saved_game_scope_lock.h"
#include "saved_games/content_item_types.h"
#include "saved_games/game_state_header_types.h"
#include "saved_games/game_state_saved_header.h"
#include "interface/c_player_marketplace.h"
#include "networking/online/online_file_game_api_parser.h"
#include "game/game_engine_scoring_globals.h"
#include <wchar.h>
#include "game/map_variant_files.h"
#if !defined(_XBOX) || defined(__clang__)
#include "saved_games/console_saved_content.h"
#include "saved_games/forge_files.h"
#endif
#include "sound/sound_cache_inline.h"
#include "tag_files/string_ids.h"
#include "game/game_state_accessors.h"
#include "interface/user_interface_session.h"
#include "saved_games/campaign_autosave.h"
#include "interface/user_interface_timespan_format_types.h"
#include "interface/c_player_profile_storage.h"
#include "multithreading/registered_thread_types.h"

// @flags /TP /O2 /Oc
// @address 0x1c6f80 ?in_use@c_controller_interface@@QBA_NXZ
// @address 0x9af20 ?is_signed_in_to_live@c_controller_interface@@QBA_NXZ
// @address 0x1f88a8 ?saved_game_file_type_to_game_content_type@@YA?AW4e_game_content_type@@W4e_saved_game_file_type@@@Z
// @address 0x1f8a40 ?game_engine_index_to_saved_game_file_type@@YA?AW4e_saved_game_file_type@@W4e_game_engine_type@@@Z
// @address 0x9a698 ?is_guest@c_controller_interface@@QBA_NXZ
// @address 0x239e20 autosave_queue_copy_to_content_item_callback

struct s_file_reference;
struct s_user_interface_shared_globals;
struct s_file_reference;
struct s_file_reference;


// ---- saved game files: pending thread-global values ----
// @address 0x1af320 ??0c_global_preferences_scope_lock@@QAA@XZ
// @address 0x1af378 ??1c_global_preferences_scope_lock@@QAA@XZ
extern "C" {
// @address 0x8c3fcd g_saved_games_uniqify_seed_dirty
signed char g_saved_games_uniqify_seed_dirty;
// @address 0x8e49d4 g_saved_games_uniqify_seed
long g_saved_games_uniqify_seed[14];


// @address 0x905e38 g_global_preferences_storage

}
extern "C" {
// @address 0x8046b4 xbox_sound_cache_globals
s_xbox_sound_cache_globals xbox_sound_cache_globals;
}
class c_interlocked_long;

struct s_catalogue_async_task
{
    long catalogue_index;
    c_synchronized_long *completion;
    c_synchronized_long *done;
    long content_item_index;
#ifdef HALO3_64BIT
    char payload[512];
#else
    char payload[280];
#endif
};

struct s_bitmap_load_task
{
    long catalogue_index;
    long content_item_index;
    const wchar_t *name;
    const wchar_t *description;
    c_synchronized_long *completion;
    c_synchronized_long *done;
#ifdef HALO3_64BIT
    char payload[512];
#else
    char payload[264];
#endif
};

struct s_saved_game_delete_task
{
    long controller_index;
    long file_type;
    c_synchronized_long *success;
    c_synchronized_long *done;
    c_synchronized_long *status;
    unsigned short space_for_filepath[128];
#ifdef HALO3_64BIT
    char task_payload_storage[256];
#endif
};

#pragma pack(push, 4)
struct s_saved_game_content_header {
    unsigned short build_number;
    unsigned short scenario_slot;
    s_saved_game_item_metadata metadata;
};
#pragma pack(pop)

struct s_saved_game_files_copy_task
{
    long state;
    void *source_handle;
    void *destination_handle;
    unsigned long file_size;
    unsigned long count;
    unsigned long copied;
    char *buffer;
    unsigned long buffer_size;
    bool flush;
    c_synchronized_long *done;
    long last_state;
    long catalogue_index;
    long content_item_index;
    long validate;
#ifdef HALO3_64BIT
    char payload[512];
#else
    char payload[288 - 0x38];
#endif
};

struct s_saved_game_files_write_buffer_task
{
    long state;
    long controller_index;
    wchar_t *display_name;
    const void *buffer;
    unsigned long buffer_size;
    s_file_reference *file;
    long *content_item_index;
    c_synchronized_long *success;
};

struct s_saved_game_files_buffered_file_writer {
    c_aligned_buffered_file_writer writer;
    char buffer[0x1000];
    __forceinline s_saved_game_files_buffered_file_writer(s_file_reference *file)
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

typedef char saved_game_files_copy_task_size[(sizeof(void *) != 4 || ((sizeof(s_saved_game_files_copy_task) == 288))) ? 1 : -1];

typedef char saved_game_files_copy_done_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_files_copy_task, done) == 0x24))) ? 1 : -1];

typedef char saved_game_files_copy_last_state_offset[(sizeof(void *) != 4 || ((offsetof(s_saved_game_files_copy_task, last_state) == 0x28))) ? 1 : -1];


static __forceinline bool saved_game_files_requests_blocked()
{
    return g_thread_system_initialized.peek() == 0 || get_current_thread_index() == k_thread_async_io;
}

__forceinline void c_saved_film::dispose()
{
    close();
    m_async_double_buffer.release_storage(&g_saved_film_storage_allocator);
}


namespace {
static __forceinline void autosave_queue_dispose()
{
}

static __forceinline s_saved_film_manager_globals &saved_films_get_globals()
{
    return saved_film_manager_globals;
}

static __forceinline void saved_films_dispose()
{
    saved_films_get_globals().saved_film.dispose();
    saved_films_get_globals().has_saved_film_name = false;
    saved_films_get_globals().initialized = false;
}
}

// The image's 27 after-load procs in slot order (0x74b150..0x74b1bc). Eight steps are compiled empty in
// release (the shared empty body at 0x5bec98). The void(void) and unsigned-int callees sit in
// the (long) table as converted function pointers, with no adapter between.
// @address 0x76b188 after_load_procs
#if !defined(_XBOX) || defined(__clang__)
static void game_state_after_load_proc_empty(long)
{
}

void (*after_load_procs[27])(long) =
{
    main_time_restore,
    object_broaphase_load_from_game_state,
    game_state_after_load_proc_empty,   // game_state_restore_internal
    (void (*)(long))game_options_validate_for_saved_game,
    (void (*)(long))director_fix_vtables_for_saved_game,
    havok_load_from_game_state,
    game_state_after_load_proc_empty,   // object_placement_restore
    sound_stop_all,
    game_sound_restore,
    observer_initialize_for_saved_game,
    players_initialize_for_saved_game,
    simulation_initialize_for_saved_game,
    render_objects_reset_render_state,
    game_state_after_load_proc_empty,   // recorded_animations_clear_debug_storage
    game_state_after_load_proc_empty,   // ai_debug_initialize_for_new_map
    game_state_after_load_proc_empty,   // structure_detail_objects_flush
    game_state_set_revert_time,
    (void (*)(long))director_initialize_for_saved_game,
    ai_initialize_for_saved_game,
    c_decal_system::initialize_after_load_saved_game,
    observer_initialize_after_load_saved_game,
    game_state_after_load_proc_empty,   // data_mine_usability_restore_from_gamestate
    game_state_after_load_proc_empty,   // hs_restore_from_saved_game
    game_state_after_load_proc_empty,   // determinism_debug_manager_initialize_for_saved_game
    (void (*)(long))c_water_renderer::initialize_for_new_map,
    (void (*)(long))campaign_metagame_initialize_for_saved_game,
    main_clear_global_pending_zone_activation
};
#endif

extern "C" {

// @address 0x96c55c g_game_state_proc_globals

}
// @address 0x1a2178 ?unlock_resources_and_resume_render_thread@@YAXK@Z

// @address 0x1e68b0 game_state_call_after_load_procs
extern "C" void game_state_call_after_load_procs(long game_state_proc_flags)
{
    _InterlockedExchange(&g_game_state_locked.value, 0);
    int token = ::tag_resources_lock_game();
    for (short i = 0; (unsigned short)i < 27; ++i) {
        after_load_procs[i](game_state_proc_flags);
    }
    ::tag_resources_unlock_game((*(long *)(&token)));
    __lwsync();
    _InterlockedExchange(&g_game_state_proc_globals.state.value, 0);
    unlock_resources_and_resume_render_thread(g_game_state_proc_globals.thread_inlock_token);
}

// @address 0x1f1468 saved_film_manager_get_last_recorded_film
bool saved_film_manager_get_last_recorded_film(char *path)
{
    s_file_reference directory;
    s_find_file_data find_data;
    s_file_reference file;
    s_file_reference latest_file;
    s_file_last_modification_date file_time;
    s_file_last_modification_date latest_time;
    bool result = false;

    file_reference_create_from_path(&directory, k_saved_game_autosave_directory, true);
    find_files_start(&find_data, 0, &directory, "*.film");

    bool found = false;
    bool first = true;
    while (find_files_next(&find_data, &file, &file_time)) {
        if (!first && CompareFileTime((const FILETIME *)&file_time, (const FILETIME *)&latest_time) <= 0) {
            continue;
        }
        latest_time = file_time;
        latest_file = file;
        found = true;
        first = false;
    }

    find_files_end(&find_data);

    if (found) {
        file_location_get_full_path(latest_file.location, latest_file.path, path, 256);
        result = true;
    }
    return result;
}

// ---- saved game file i/o completion, text parsers ----
// @address 0x77de1c g_saved_game_files_globals
s_saved_game_files_globals g_saved_game_files_globals =
{
    0,
    { -1, NULL, NULL, NULL, -1 },
    {
        c_magic_string_game_tag_parser(L"<map_variant_name", &g_saved_game_files_globals.saved_game_file_text_parse_data, saved_game_files_parse_map_variant_name),
        c_magic_string_game_tag_parser(L"<game_variant_name", &g_saved_game_files_globals.saved_game_file_text_parse_data, saved_game_files_parse_game_variant_name),
        c_magic_string_game_tag_parser(L"<campaign_map_name", &g_saved_game_files_globals.saved_game_file_text_parse_data, saved_game_files_parse_campaign_map_name),
        c_magic_string_game_tag_parser(L"<difficulty", &g_saved_game_files_globals.saved_game_file_text_parse_data, saved_game_files_parse_campaign_difficulty),
    },
};

// @address 0x1f77c0 saved_game_files_initialize
void saved_game_files_initialize(void)
{
    long index = 0;
    g_saved_game_files_globals.flags = 0;
    memset(&g_saved_game_files_globals.saved_game_file_text_parse_data, 0, sizeof(g_saved_game_files_globals.saved_game_file_text_parse_data));
    for (; index < 14; index++) {
        long value = 0;
        if (!saved_game_files_requests_blocked()) {
            c_global_preferences_scope_lock lock(_inline_global_preferences_scope_lock);
            if ((unsigned long)index <= 13) {
                s_global_preferences_internals_type *globals = global_preferences_thread_storage();
                value = globals->current.data.saved_game_unique_name_numeral_seed[index];
            }
        }
        g_saved_games_uniqify_seed[index] = value;
    }
    saved_film_manager_initialize();
}


// @address 0x1f78c0 saved_game_files_initialize_for_new_map
void saved_game_files_initialize_for_new_map(void)
{
    g_saved_game_files_globals.flags = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.user_index = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.map_variant_name = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.game_variant_name = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.campaign_map_name = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.difficulty = _campaign_difficulty_level_easy;
    saved_film_manager_initialize_for_new_map();
}


extern "C" {

}


// @address 0x1f0ae0 saved_film_manager_initialize_for_new_map
void saved_film_manager_initialize_for_new_map(void)
{
    int digests_match;
    int map_digest_valid;
    int compare_full_digest;
    unsigned long map_digest_size;
    const void *map_digest_data;
    int map_digest_unused[2];
    if (tls_game_globals()->options.game_mode == _game_mode_ui_shell)
        return;
    if (main_game_reset_in_progress() != 0)
        return;
    saved_film_manager_clear_playback_state();
    if (((unsigned char)game_is_playback()) == 0)
        return;
    if (((unsigned char)game_is_authoritative_playback()) != 0) {
        map_digest_size = 0;
        map_digest_data = 0;
        map_digest_valid = 0;
        if (((unsigned char)cache_file_get_content_signature(&map_digest_size, &map_digest_data)) != 0) {
            if (game_in_startup_phase() && tls_game_globals()->options.game_mode == _game_mode_campaign)
                compare_full_digest = 0;
            else
                compare_full_digest = 1;
            if (map_digest_size == 60) {
                digests_match = cache_file_compare_digests((const unsigned char *)map_digest_data,
                    saved_film_manager_globals.saved_film.get_map_signature_size(),
                    saved_film_manager_globals.saved_film.get_map_signature_bytes(), ((unsigned char)compare_full_digest));
            }
            else {
                digests_match = 0;
            }
            if (((unsigned char)digests_match) != 0) {
                map_digest_valid = 1;
            }
        }
        if (((unsigned char)map_digest_valid) == 0) {
            if (((unsigned int)(signed char)saved_films_get_globals().playback_aborted == 0)) {
                saved_films_get_globals().playback_aborted = 1;
                saved_films_get_globals().playback_abort_reason = _saved_film_playback_map_signature_failed;
            }
        }
    }
    saved_films_get_globals().snippet_start_tick = tls_game_globals()->options.playback_start_tick;
    saved_film_history_initialize_internal();
    saved_film_history_globals.estimated_length_in_ticks = tls_game_globals()->options.playback_length_in_ticks;
    saved_film_snippet_initialize_state();
    XEnableScreenSaver(0);
    saved_films_get_globals().screensaver_enabled = 0;
}

// @address 0x1f78e8 saved_game_files_dispose_from_old_map
extern "C" void saved_game_files_dispose_from_old_map(void)
{
    if (tls_game_globals()->options.game_mode != _game_mode_ui_shell && main_game_globals.map_reset_in_progress == 0)
    {
        saved_film_manager_close();
        saved_film_history_initialize_internal();
        XEnableScreenSaver(1);
        saved_film_manager_globals.screensaver_enabled = true;
    }
}

// @address 0x1f7958 ?saved_game_files_dispose@@YAXXZ
void saved_game_files_dispose()
{
    autosave_queue_dispose();
    saved_films_dispose();
}

#if !defined(_XBOX) || defined(__clang__)
#include "saved_games/content_catalogue_enumeration.h"
#include "main/levels.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "platform/variant_layout.h"
extern "C" unsigned char *__cdecl port_blam_take(unsigned *user, unsigned *size);
extern "C" void __cdecl port_blam_complete(int result);
static int saved_game_install_blam(unsigned user, unsigned char *data, unsigned size);
#endif

// @address 0x1f79b8 saved_game_files_update
void saved_game_files_update(void)
{
#if !defined(_XBOX) || defined(__clang__)
    unsigned user, size;
    if (unsigned char *data = port_blam_take(&user, &size))
        port_blam_complete(saved_game_install_blam(user, data, size));
#endif
    if (g_saved_games_uniqify_seed_dirty) {
        for (long index = 0; index < 14; index++) {
            long value = g_saved_games_uniqify_seed[index];
            if (!saved_game_files_requests_blocked()) {
                if ((unsigned long)index <= 13) {
                    c_global_preferences_scope_lock lock;
                    s_global_preferences_internals_type *globals = global_preferences_thread_storage();
                    globals->dirty = value != globals->current.data.saved_game_unique_name_numeral_seed[index];
                    globals->current.data.saved_game_unique_name_numeral_seed[index] = value;
                }
            }
        }
        g_saved_games_uniqify_seed_dirty = 0;
    }
}


class c_content_catalogue;


// ---- saved game files: personal storage content item, saved game file reads ----

struct game_state_header;


extern "C" {

}

// 0x1e75c8


extern "C" long saved_game_files_get_max_coop_players(void)
{
    return port_coop_4p_enabled() ? 4 : 2;
}

extern "C" bool saved_game_files_controller_can_persist(long controller_index)
{
    if ((unsigned long)controller_index >= k_number_of_controllers)
        return false;
    c_controller_interface *controller = (c_controller_interface *)&controller_globals().controller[controller_index];
    return controller->is_signed_in_to_machine()
        && !controller->is_unsigned_in_user()
        && !controller->is_guest()
        && port_profile_user_is_guest((unsigned int)controller_index) == 0;
}

static long saved_game_files_get_active_player_count(void);
unsigned long g_saved_game_personal_storage_generation = 1;

// @address 0x1f8010 saved_game_files_delete_saved_game_state_blocking
extern "C" void saved_game_files_delete_saved_game_state_blocking(long controller_index)
{
    long player_count = saved_game_files_get_active_player_count();
    if (player_count >= 1)
        saved_game_files_delete_personal_storage_for_player_count(controller_index, player_count);
}

// @address 0x1fbf00 saved_game_files_remove_corrupt_content_item
void saved_game_files_remove_corrupt_content_item(long controller_index, long content_item_index)
{
    saved_game_files_wait_for_async_autosave(controller_index);
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    content_catalogue_content_item_unmount(catalogue, content_item_index, true);
    content_catalogue_content_item_delete(catalogue, content_item_index, true);
    ++g_saved_game_personal_storage_generation;
}

// 0x1e7be8


// 0x1e7ca8


// 0x1e7e70


// @address 0x1f8338 saved_game_files_delete
extern "C" long saved_game_files_delete(
    long controller_index, long content_item_index, c_synchronized_long *success, c_synchronized_long *done)
{
    s_catalogue_async_task task;
    success->set(0);
    done->set(0);
    task.catalogue_index = controller_index;
    task.completion = success;
    task.done = done;
    task.content_item_index = content_item_index;
    return ::async_task_add_ex(_async_priority_important_non_blocking, (s_async_task *)&task, _async_category_saved_games,
        saved_game_files_delete_callback, done, true);
}


// @address 0x1f83d0 saved_game_files_update_metadata
extern "C" long saved_game_files_update_metadata(long controller_index, long content_item_index, const wchar_t *display_name,
    const wchar_t *description, c_synchronized_long *success, c_synchronized_long *done)
{
    s_bitmap_load_task task;
    if (display_name == 0 && description == 0)
        return -1;
    success->set(0);
    done->set(0);
    task.catalogue_index = controller_index;
    task.content_item_index = content_item_index;
    task.name = display_name;
    task.description = description;
    task.completion = success;
    task.done = done;
    return ::async_task_add_ex(_async_priority_important_non_blocking, (s_async_task *)&task, _async_category_saved_games,
        saved_game_files_update_metadata_callback, done, true);
}


// @address 0x1fa8c0 saved_game_files_delete_callback
extern "C" e_async_completion saved_game_files_delete_callback(s_async_task *task)
{
    s_catalogue_async_task *delete_task = (s_catalogue_async_task *)task;
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[delete_task->catalogue_index];
    bool success;
    if (content_catalogue_has_storage_device(catalogue)) {
        content_catalogue_content_item_unmount(catalogue, delete_task->content_item_index, true);
        content_catalogue_content_item_delete(catalogue, delete_task->content_item_index, true);
        success = true;
    } else {
        success = false;
    }
    return (e_async_completion)saved_games_async_work_slice_finish(success, 1, &delete_task->completion->value, &delete_task->done->value);
}


static __forceinline void saved_game_files_delete_ustrnzcpy(unsigned short *destination, const unsigned short *source, int size)
{
    const unsigned short *s = source;
    for (int i = 0; i <= size - 1; ++i) {
        unsigned short value = *s;
        destination[i] = value;
        if (value == 0)
            break;
        ++s;
    }
    destination[size - 1] = 0;
}


static __forceinline e_game_content_type saved_game_files_file_type_to_content_type(e_saved_game_file_type file_type)
{
    switch (file_type) {
    case _saved_game_variant_ctf: return _game_content_game_variant_ctf;
    case _saved_game_variant_slayer: return _game_content_game_variant_slayer;
    case _saved_game_variant_oddball: return _game_content_game_variant_oddball;
    case _saved_game_variant_king: return _game_content_game_variant_king;
    case _saved_game_variant_juggernaut: return _game_content_game_variant_juggernaut;
    case _saved_game_variant_territories: return _game_content_game_variant_territories;
    case _saved_game_variant_assault: return _game_content_game_variant_assault;
    case _saved_game_variant_infection: return _game_content_game_variant_infection;
    case _saved_game_variant_vip: return _game_content_game_variant_vip;
    case _saved_game_map_variant: return _game_content_map_variant;
    case _saved_game_film: return _game_content_saved_film;
    case _saved_game_film_clip: return _game_content_saved_film_clip;
    case _saved_game_screen_shot: return _game_content_saved_screen_shot;
    default: return _game_content_type_unknown;
    }
}


// @address 0x1f8250 saved_game_files_create
extern "C" long saved_game_files_create(
    int controller_index, const unsigned short *display_name, int game_file_type, c_synchronized_long *success, c_synchronized_long *p4, c_synchronized_long *new_content_item_index)
{
    const unsigned short *source = display_name;
    success->set(0);
    p4->set(0);
    new_content_item_index->set(-1);
    s_saved_game_delete_task task;
    task.controller_index = controller_index;
    task.file_type = game_file_type;
    unsigned short *destination = task.space_for_filepath;
    task.success = success;
    task.done = p4;
    task.status = new_content_item_index;
    saved_game_files_delete_ustrnzcpy(destination, source, 128);
    return ::async_task_add_ex(_async_priority_important_non_blocking, (s_async_task *)&task, _async_category_saved_games,
        saved_game_files_create_callback, p4, true);
}

// @address 0x1f8638 saved_game_files_get_content_item_file_path
extern "C" bool saved_game_files_get_content_item_file_path(long controller_index, long content_item_index, char *filename, long maximum_characters = 256)
{
    bool result = false;
    filename[0] = 0;
    if (content_catalogue_content_item_get_game_file_path((const c_content_catalogue *)&content_catalogues().user_catalogues[controller_index], content_item_index,
        filename, 256)) {
        result = true;
    }
    return result;
}

const char *saved_game_filename_extension_by_game_file_type(e_saved_game_file_type game_file_type, bool exclude_dot_character)
{
    const char *extension;
    switch (game_file_type) {
    case _saved_game_campaign: extension = ".bmf"; break;
    case _saved_game_variant_ctf: extension = ".ctf"; break;
    case _saved_game_variant_slayer: extension = ".slayer"; break;
    case _saved_game_variant_oddball: extension = ".oddball"; break;
    case _saved_game_variant_king: extension = ".koth"; break;
    case _saved_game_variant_juggernaut: extension = ".jugg"; break;
    case _saved_game_variant_territories: extension = ".terries"; break;
    case _saved_game_variant_assault: extension = ".assault"; break;
    case _saved_game_variant_infection: extension = ".zombiez"; break;
    case _saved_game_variant_vip: extension = ".vip"; break;
    case _saved_game_map_variant: extension = ".map"; break;
    case _saved_game_film: extension = ".film"; break;
    case _saved_game_film_clip: extension = ".clip"; break;
    case _saved_game_screen_shot: extension = ".shot"; break;
    default: extension = 0; break;
    }
    if (extension && exclude_dot_character) extension++;
    return extension;
}

struct s_file_reference;
#if defined(HALO3_64BIT) && (!defined(_XBOX) || defined(__clang__))
// The Forge catalogue reads console maps directly. Only a verified game variant or screenshot
// needs a native copy. Never rewrite the source STFS package, a replay or an unrecognised file.
static bool saved_game_files_decode_console_content(unsigned char *bytes, unsigned long &size)
{
    port_console_blf layout;
    if (!port_console_blf_inspect(bytes, size, &layout))
        return false;
    char *buffer = (char *)bytes;
    const e_blf_file_authentication_type auth = (e_blf_file_authentication_type)bytes[layout.footer + 16];
    if (!network_blf_verify_end_of_file(buffer, layout.end, true, buffer + layout.footer, auth))
        return false;
    port_console_blf_convert(bytes, &layout);
    s_saved_game_item_metadata metadata;
    memcpy(&metadata, buffer + layout.content + 16, sizeof(metadata));
    if (!saved_game_metadata_is_valid(&metadata))
        return false;
    if (layout.screenshot)
        return metadata.file_type == _saved_game_screen_shot;

    // Decode the exact mpvr payload, not the size (including tail padding) of the surrounding C++ struct.
    char *payload = buffer + layout.payload + sizeof(s_blf_header);
    c_game_variant decoded, checked;
    if (!game_variant_decode_blf(payload, sizeof(s_blf_game_variant_payload), true, &decoded) ||
        decoded.get_game_engine_index() != metadata.game_engine_index ||
        game_engine_index_to_saved_game_file_type((e_game_engine_type)metadata.game_engine_index) != metadata.file_type)
        return false;
    checked.copy_from_and_validate(&decoded);
    game_variant_encode_blf(payload, &checked);
    // The caller reserved a whole game variant for the native metadata editor.
    if (size < sizeof(s_blffile_game_variant)) {
        memset(buffer + size, 0, sizeof(s_blffile_game_variant) - size);
        size = sizeof(s_blffile_game_variant);
    }
    return true;
}

static bool saved_game_files_convert_console_file(s_file_reference *file)
{
    unsigned long error, size;
    if (!file_open(file, FLAG(_permission_read_bit), &error))
        return false;
    unsigned char *buffer = 0;
    bool converted = false;
    // Unsupported saves such as films can be several megabytes. Check the start, optional author
    // and content header first, before allocating or reading a payload on a failed catalogue lookup.
    unsigned char prefix[0x30 + 0x50 + 0x108];
    if (file_get_size(file, &size) && size >= sizeof(prefix) && size <= 8ul * 1024 * 1024 &&
        file_set_position(file, 0, false) && file_read(file, sizeof(prefix), true, prefix) &&
        port_console_blf_candidate(prefix, sizeof(prefix))) {
        const unsigned long capacity = size < sizeof(s_blffile_game_variant) ? sizeof(s_blffile_game_variant) : size;
        buffer = (unsigned char *)::overlapped_malloc_tracked(capacity, (char const *)0, 0);
        if (buffer && size > sizeof(prefix) && file_read(file, size - sizeof(prefix), true, buffer + sizeof(prefix))) {
            memcpy(buffer, prefix, sizeof(prefix));
            converted = saved_game_files_decode_console_content(buffer, size);
        }
    }
    file_close(file);
    if (converted) {
        char path[256];
        file_location_get_full_path(file->location, file->path, path, sizeof(path));
        converted = port_storage_write_file_atomic(path, buffer, size) == 0;
    }
    if (buffer)
        overlapped_free(buffer);
    return converted;
}
#endif

// @address 0x1f87b0 ?saved_game_read_metadata_from_file@@YA_NPAUs_file_reference@@PAUs_saved_game_item_metadata@@@Z
bool saved_game_read_metadata_from_file(s_file_reference *file, s_saved_game_item_metadata *out_metadata)
{
    bool success = false;
    unsigned long error;
    if (file_open(file, FLAG(_permission_read_bit), &error)) {
        success = saved_game_read_metadata_from_open_file_internal(file, out_metadata) && saved_game_metadata_is_valid(out_metadata);
        file_close(file);
    }
#if defined(HALO3_64BIT) && (!defined(_XBOX) || defined(__clang__))
    if (!success && saved_game_files_convert_console_file(file) && file_open(file, FLAG(_permission_read_bit), &error)) {
        success = saved_game_read_metadata_from_open_file_internal(file, out_metadata) && saved_game_metadata_is_valid(out_metadata);
        file_close(file);
    }
#endif
    return success;
}


// 0x1e8370
// @address 0x1f8838 saved_game_write_metadata_to_file
extern "C" int saved_game_write_metadata_to_file(s_file_reference *reference, const s_saved_game_item_metadata *metadata, int file_type)
{
#if !defined(_XBOX) || defined(__clang__)
    if (file_type == _game_content_map_variant && metadata->file_type == _saved_game_map_variant) {
        char path[256];
        file_location_get_full_path(reference->location, reference->path, path, sizeof(path));
        return saved_game_metadata_is_valid(metadata) && port_forge_rewrite(path, path, metadata);
    }
#endif
    int result = 0;
    unsigned long error;
    if (file_open(reference, FLAG(_permission_read_bit) | FLAG(_permission_write_bit), &error)) {
        result = ((int (*)(s_file_reference *, const s_saved_game_item_metadata *, int, int))saved_game_write_metadata_to_open_file_internal)(
            reference, metadata, file_type, 1);
        file_close(reference);
    }
    return result;
}


// 0x1e83e0
e_game_content_type saved_game_file_type_to_game_content_type(e_saved_game_file_type saved_game_file_type)
{
    switch (saved_game_file_type) {
    case _saved_game_variant_ctf: return _game_content_game_variant_ctf;
    case _saved_game_variant_slayer: return _game_content_game_variant_slayer;
    case _saved_game_variant_oddball: return _game_content_game_variant_oddball;
    case _saved_game_variant_king: return _game_content_game_variant_king;
    case _saved_game_variant_juggernaut: return _game_content_game_variant_juggernaut;
    case _saved_game_variant_territories: return _game_content_game_variant_territories;
    case _saved_game_variant_assault: return _game_content_game_variant_assault;
    case _saved_game_variant_infection: return _game_content_game_variant_infection;
    case _saved_game_variant_vip: return _game_content_game_variant_vip;
    case _saved_game_map_variant: return _game_content_map_variant;
    case _saved_game_film: return _game_content_saved_film;
    case _saved_game_film_clip: return _game_content_saved_film_clip;
    case _saved_game_screen_shot: return _game_content_saved_screen_shot;
    default: return _game_content_type_unknown;
    }
}

e_saved_game_file_type game_content_type_to_saved_game_file_type(e_game_content_type game_content_type)
{
    switch (game_content_type) {
    case _game_content_map_variant:
        return _saved_game_map_variant;
    case _game_content_saved_film:
        return _saved_game_film;
    case _game_content_saved_film_clip:
        return _saved_game_film_clip;
    case _game_content_saved_screen_shot:
        return _saved_game_screen_shot;
    case _game_content_game_variant_ctf:
        return _saved_game_variant_ctf;
    case _game_content_game_variant_slayer:
        return _saved_game_variant_slayer;
    case _game_content_game_variant_oddball:
        return _saved_game_variant_oddball;
    case _game_content_game_variant_king:
        return _saved_game_variant_king;
    case _game_content_game_variant_juggernaut:
        return _saved_game_variant_juggernaut;
    case _game_content_game_variant_territories:
        return _saved_game_variant_territories;
    case _game_content_game_variant_assault:
        return _saved_game_variant_assault;
    case _game_content_game_variant_vip:
        return _saved_game_variant_vip;
    case _game_content_game_variant_infection:
        return _saved_game_variant_infection;
    default:
        return k_saved_game_file_type_none;
    }
}

// 0x1e8578
e_saved_game_file_type game_engine_index_to_saved_game_file_type(e_game_engine_type game_engine_type)
{
    switch (game_engine_type) {
    case _game_engine_type_ctf: return _saved_game_variant_ctf;
    case _game_engine_type_slayer: return _saved_game_variant_slayer;
    case _game_engine_type_oddball: return _saved_game_variant_oddball;
    case _game_engine_type_king: return _saved_game_variant_king;
    case _game_engine_type_vip: return _saved_game_variant_vip;
    case _game_engine_type_juggernaut: return _saved_game_variant_juggernaut;
    case _game_engine_type_territories: return _saved_game_variant_territories;
    case _game_engine_type_assault: return _saved_game_variant_assault;
    case _game_engine_type_infection: return _saved_game_variant_infection;
    default: return k_saved_game_file_type_none;
    }
}

// 0x1e8618

// @address 0x1f8ae0 game_engine_index_to_game_content_type
e_game_content_type game_engine_index_to_game_content_type(e_game_engine_type engine_type)
{
    switch (engine_type) {
    case _game_engine_type_ctf: return _game_content_game_variant_ctf;
    case _game_engine_type_slayer: return _game_content_game_variant_slayer;
    case _game_engine_type_oddball: return _game_content_game_variant_oddball;
    case _game_engine_type_king: return _game_content_game_variant_king;
    case _game_engine_type_vip: return _game_content_game_variant_vip;
    case _game_engine_type_juggernaut: return _game_content_game_variant_juggernaut;
    case _game_engine_type_territories: return _game_content_game_variant_territories;
    case _game_engine_type_assault: return _game_content_game_variant_assault;
    case _game_engine_type_infection: return _game_content_game_variant_infection;
    default: return _game_content_type_unknown;
    }
}

// 0x1e86b8
// @address 0x1f8b80 game_content_type_to_game_engine_index
e_game_engine_type game_content_type_to_game_engine_index(e_game_content_type content_type)
{
    switch (content_type) {
    case _game_content_game_variant_ctf: return _game_engine_type_ctf;
    case _game_content_game_variant_slayer: return _game_engine_type_slayer;
    case _game_content_game_variant_oddball: return _game_engine_type_oddball;
    case _game_content_game_variant_king: return _game_engine_type_king;
    case _game_content_game_variant_vip: return _game_engine_type_vip;
    case _game_content_game_variant_juggernaut: return _game_engine_type_juggernaut;
    case _game_content_game_variant_territories: return _game_engine_type_territories;
    case _game_content_game_variant_assault: return _game_engine_type_assault;
    case _game_content_game_variant_infection: return _game_engine_type_infection;
    default: return _game_engine_type_none;
    }
}

// 0x1e8750
// @address 0x1f8c18 saved_game_files_get_extra_metadata_display_name_string
void saved_game_files_get_extra_metadata_display_name_string(e_saved_game_file_type saved_game_file_type, wchar_t *buffer, long maximum_characters)
{
    buffer[0] = 0;
    long string_id;
    switch (saved_game_file_type) {
    case _saved_game_campaign: string_id = _string_id_gui__dash_metadata_saved_game_campaign; break;
    case _saved_game_variant_ctf: string_id = _string_id_gui__dash_metadata_saved_game_variant_ctf; break;
    case _saved_game_variant_slayer: string_id = _string_id_gui__dash_metadata_saved_game_variant_slayer; break;
    case _saved_game_variant_oddball: string_id = _string_id_gui__dash_metadata_saved_game_variant_oddball; break;
    case _saved_game_variant_king: string_id = _string_id_gui__dash_metadata_saved_game_variant_king; break;
    case _saved_game_variant_juggernaut: string_id = _string_id_gui__dash_metadata_saved_game_variant_juggernaut; break;
    case _saved_game_variant_territories: string_id = _string_id_gui__dash_metadata_saved_game_variant_territories; break;
    case _saved_game_variant_assault: string_id = _string_id_gui__dash_metadata_saved_game_variant_assault; break;
    case _saved_game_variant_infection: string_id = _string_id_gui__dash_metadata_saved_game_variant_infection; break;
    case _saved_game_variant_vip: string_id = _string_id_gui__dash_metadata_saved_game_variant_vip; break;
    case _saved_game_map_variant: string_id = _string_id_gui__dash_metadata_saved_game_map_variant; break;
    case _saved_game_film: string_id = _string_id_gui__dash_metadata_saved_game_film; break;
    case _saved_game_film_clip: string_id = _string_id_gui__dash_metadata_saved_game_film_clip; break;
    case _saved_game_screen_shot: string_id = _string_id_gui__dash_metadata_saved_game_screen_shot; break;
    default: return;
    }
    c_static_wchar_string<1024> name;
    if (user_interface_global_string_get(string_id, (unsigned short *)name.m_string))
        ustrnzcpy(buffer, name.get_string(), 128);
}


static __forceinline unsigned int saved_game_files_ustrnlen(const wchar_t *string, unsigned int size)
{
    unsigned int length;
    for (length = 0; length < size; length++) {
        if (string[length] == 0)
            break;
    }
    return length;
}


static __forceinline e_metadata_file_type saved_game_files_file_type_category(e_saved_game_file_type file_type)
{
    e_metadata_file_type category = _metadata_file_type_none;
    if (file_type >= _saved_game_variant_ctf && file_type <= _saved_game_variant_vip) {
        category = _metadata_file_type_game_variant;
    } else {
        switch (file_type) {
        case _saved_game_film:
            category = _metadata_file_type_film;
            break;
        case _saved_game_film_clip:
            category = _metadata_file_type_film_clip;
            break;
        case _saved_game_map_variant:
            category = _metadata_file_type_map_variant;
            break;
        case _saved_game_screen_shot:
            category = _metadata_file_type_screenshot;
            break;
        }
    }
    return category;
}

// @address 0x1f8d70 saved_game_files_get_default_film_save_name
bool saved_game_files_get_default_film_save_name(long controller_index, unsigned long type, const wchar_t *first_string, const wchar_t *second_string,
    long campaign_difficulty, long unused, wchar_t *output)
{
    s_saved_game_file_text_parser_input context;
    context.map_variant_name = first_string;
    context.game_variant_name = second_string;
    context.campaign_map_name = first_string;
    context.difficulty = campaign_difficulty;
    short user_index = controller_globals().controller[controller_index].m_user_index;
    context.user_index = user_index;
    saved_game_files_register_text_parsers(&context);

    long string_id;
    switch (type) {
    case _gui_game_setup_mode_multiplayer:
        string_id = _string_id_saved_game__default_film_save_name_format_custom_game;
        break;
    case _gui_game_setup_mode_matchmaking:
        string_id = _string_id_saved_game__default_film_save_name_format_matchmaking;
        break;
    case _gui_game_setup_mode_campaign:
        string_id = _string_id_saved_game__default_film_save_name_format_campaign;
        break;
    case _gui_game_setup_mode_mapeditor:
        string_id = _string_id_saved_game__default_film_save_name_format_editor;
        break;
    default:
        string_id = _string_id_empty_string;
        break;
    }

    bool result = user_interface_global_string_get_and_parse_xml(user_index, 'save', string_id, output, 16);
    saved_game_files_unregister_text_parsers();
    return result;
}

// @address 0x1f8e48 saved_game_files_get_default_film_save_description
bool saved_game_files_get_default_film_save_description(long controller_index, unsigned long game_mode, const wchar_t *map_name, const wchar_t *game_variant_name,
    long campaign_difficulty, wchar_t *description, long maximum_characters)
{
    s_saved_game_file_text_parser_input context;
    context.map_variant_name = map_name;
    context.game_variant_name = game_variant_name;
    context.campaign_map_name = map_name;
    context.difficulty = campaign_difficulty;
    short user_index = controller_globals().controller[controller_index].m_user_index;
    context.user_index = user_index;
    saved_game_files_register_text_parsers(&context);

    long string_id;
    switch (game_mode) {
    case _gui_game_setup_mode_multiplayer:
        string_id = _string_id_saved_game__default_film_save_description_format_custom_game;
        break;
    case _gui_game_setup_mode_matchmaking:
        string_id = _string_id_saved_game__default_film_save_description_format_matchmaking;
        break;
    case _gui_game_setup_mode_campaign:
        string_id = _string_id_saved_game__default_film_save_description_format_campaign;
        break;
    case _gui_game_setup_mode_mapeditor:
        string_id = _string_id_saved_game__default_film_save_description_format_editor;
        break;
    default:
        string_id = _string_id_empty_string;
        break;
    }

    bool result = user_interface_global_string_get_and_parse_xml(user_index, 'save', string_id, description, 128);
    saved_game_files_unregister_text_parsers();
    return result;
}

// 0x1e8a58


struct c_static_wchar_string_1024;

extern "C" {


}

static __forceinline void saved_game_files_metadata_ustrnzcpy(wchar_t *destination, const wchar_t *source, int count)
{
    for (int i = 0; i <= count - 1; i++, source++) {
        if ((destination[i] = *source) == 0)
            break;
    }
    destination[count - 1] = 0;
}

// @address 0x1f8f20 saved_game_item_metadata_initialize
void saved_game_item_metadata_initialize(s_saved_game_item_metadata *out, unsigned int controller_index, int file_type, const wchar_t *in_name,
    const wchar_t *in_description, unsigned __int64 unique_id, unsigned __int64 size_in_bytes)
{
    wchar_t buffer[1024];

    memset(out, 0, sizeof(*out));
    c_controller_interface *player = controller_index <= _controller3 ? &controller_globals().controller[controller_index] : 0;
    buffer[0] = 0;
    const wchar_t *short_name = (const wchar_t *)L"";
    unsigned __int64 author_id = 0;
    bool author_is_online = false;
    if (unique_id == 0) {
        bool ok = false;
        buffer[0] = 0;
        const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
        if (globals) {
            int handle = globals->ui_string_list.index;
            if (handle != -1)
                ok = string_list_get_interface_string(handle, _string_id_gui__bungie, (c_static_wchar_string<1024> *)buffer);
        }
        if (ok)
            short_name = buffer;
    } else if (player) {
        if (((c_controller_interface *)player)->in_use()) {
            if (((c_controller_interface *)player)->is_signed_in_to_live())
                short_name = player->m_display_name;
            unsigned __int64 xuid = 0;
            short slot = player->m_user_index;
            if (slot >= 0 && slot < 4)
                xuid = g_network_session_interface_local_users[slot].xuid;
            author_id = xuid;
            author_is_online = ((c_controller_interface *)player)->is_signed_in_to_live();
        }
    }

    out->unique_id = unique_id;
    saved_game_files_metadata_ustrnzcpy(out->display_name, in_name, 16);
    wchar_string_to_utf8_string(in_description, out->description, 128, 0);
    {
        const wchar_t *s = short_name;
        char *d = out->author;
        int n = 16;
        wchar_t c;
        do {
            c = *s;
            if (n == 1)
                *d = 0;
            else if (c <= 127)
                *d = (char)c;
            else
                *d = 63;
            s++;
            d++;
            n--;
        } while (c != 0 && n > 0);
    }
    out->file_type = file_type;
    out->author_is_xuid_online = author_is_online;
    out->author_xuid = author_id;
    out->size_in_bytes = size_in_bytes;
    out->date = _time64(0);
    out->length_seconds = 0;
    out->game_engine_index = _game_engine_type_none;
    out->pad = 0;
    out->game_id = 0;
    out->campaign_id = -1;
    out->map_id = -1;
    out->campaign_difficulty = -1;
    out->hopper_id = static_cast<unsigned short>(NONE);
    if (s_saved_game_item_metadata::get_file_type_from_saved_game_type((e_saved_game_file_type)file_type) == _metadata_file_type_game_variant)
        out->game_engine_index = game_content_type_to_game_engine_index(saved_game_file_type_to_game_content_type((e_saved_game_file_type)file_type));
}


// @address 0x1f91a8 saved_game_item_metadata_initialize_from_current_game_settings
extern "C" void saved_game_item_metadata_initialize_from_current_game_settings(s_saved_game_item_metadata *out, unsigned int controller_index,
    int file_type, const wchar_t *in_name, const wchar_t *in_description, unsigned __int64 size_in_bytes)
{
    game_globals_storage *globals = tls_game_globals();
    unsigned __int64 identifier;
    XNetRandom((unsigned char *)&identifier, sizeof(identifier));
    saved_game_item_metadata_initialize(out, controller_index, file_type, in_name, in_description, identifier, size_in_bytes);
    out->campaign_id = globals->options.campaign_id;
    out->map_id = globals->options.map_id;
    out->game_engine_index = globals->options.multiplayer_variant.m_game_engine_index;
    out->game_id = globals->options.game_instance;
    out->campaign_difficulty = globals->options.campaign_difficulty;
    if (globals->options.matchmade_game != 0) {
        out->hopper_id = globals->options.matchmaking_options.hopper_identifier;
    }
}

// @address 0x1f9250 saved_game_metadata_is_valid
bool saved_game_metadata_is_valid(const s_saved_game_item_metadata *metadata)
{
    const char zero[sizeof(metadata->pad0)] = { 0 };
    bool valid = true;
    for (unsigned int index = saved_game_files_ustrnlen(metadata->display_name, 16); index < 16; index++)
        valid = valid && metadata->display_name[index] == 0;
    for (unsigned int index = csstrnlen(metadata->description, 128); index < 128; index++)
        valid = valid && metadata->description[index] == 0;
    for (unsigned int index = csstrnlen(metadata->author, 16); index < 16; index++)
        valid = valid && metadata->author[index] == 0;
    valid = valid && memcmp(metadata->pad0, zero, sizeof(zero)) == 0;
    valid = valid && metadata->pad == 0;
    valid = valid && metadata->game_engine_index >= 0 && metadata->game_engine_index < k_number_of_game_engine_types;
    valid = valid && metadata->file_type >= 0 && metadata->file_type < k_saved_game_file_type_count;
    valid = valid && metadata->campaign_difficulty >= 0 && metadata->campaign_difficulty < k_campaign_difficulty_levels_count || metadata->campaign_difficulty == -1;
    switch (saved_game_files_file_type_category((e_saved_game_file_type)metadata->file_type)) {
    case _metadata_file_type_film:
    case _metadata_file_type_film_clip:
        if (metadata->campaign_id != -1) {
            valid = valid && metadata->game_engine_index == _game_engine_type_none;
            valid = valid && metadata->campaign_difficulty != -1;
        }
        break;
    case _metadata_file_type_map_variant:
        valid = valid && metadata->campaign_difficulty == -1;
        valid = valid && metadata->hopper_id == static_cast<unsigned short>(NONE);
        break;
    case _metadata_file_type_screenshot:
        if (metadata->campaign_id != -1) {
            valid = valid && metadata->game_engine_index == _game_engine_type_none;
            valid = valid && metadata->campaign_difficulty != -1;
        }
        break;
    case _metadata_file_type_game_variant:
        valid = valid && metadata->game_engine_index != _game_engine_type_none;
        valid = valid && metadata->campaign_difficulty == -1;
        valid = valid && metadata->hopper_id == static_cast<unsigned short>(NONE);
        break;
    }
    return valid;
}

// @address 0x1f9708 ?get_file_type_from_saved_game_type@s_saved_game_item_metadata@@SA?AW4e_metadata_file_type@@W4e_saved_game_file_type@@@Z
e_metadata_file_type s_saved_game_item_metadata::get_file_type_from_saved_game_type(e_saved_game_file_type saved_game_type)
{
    return (e_metadata_file_type)saved_game_files_file_type_category(saved_game_type);
}

// 0x1e9350
// @address 0x1f9818 saved_game_item_metadata_get_metadata_integer
bool saved_game_item_metadata_get_metadata_integer(const s_saved_game_item_metadata *metadata, long column_name, long *out_value)
{
    bool result = false;
    *out_value = -1;

    switch (column_name) {
    case _string_id_gui__game_engine_index:
        if ((metadata->file_type >= _saved_game_variant_ctf && metadata->file_type <= _saved_game_variant_vip) ||
            ((metadata->file_type == _saved_game_film || metadata->file_type == _saved_game_film_clip) && metadata->campaign_id == -1))
        {
            *out_value = metadata->game_engine_index;
        }
        result = true;
        break;

    case _string_id_global__difficulty:
        if ((metadata->file_type == _saved_game_film || metadata->file_type == _saved_game_film_clip) && metadata->campaign_id != -1) {
            *out_value = metadata->campaign_difficulty;
        }
        result = true;
        break;

    case _string_id_gui__map_id:
        if (metadata->file_type == _saved_game_map_variant || metadata->file_type == _saved_game_film ||
            metadata->file_type == _saved_game_film_clip)
        {
            *out_value = metadata->map_id;
        }
        result = true;
        break;

    case _string_id_gui__type: {
        e_metadata_file_type category = s_saved_game_item_metadata::get_file_type_from_saved_game_type((e_saved_game_file_type)metadata->file_type);
        if (category != _metadata_file_type_none) {
            *out_value = category;
            result = true;
        }
        break;
    }
    }

    return result;
}

// 0x1e94a8
// @address 0x1f9970 saved_game_files_compute_film_type
long saved_game_files_compute_film_type(const s_saved_game_item_metadata *metadata)
{
    long result = -1;
    if (metadata->campaign_id != -1) {
        if (metadata->campaign_difficulty >= 0 && metadata->campaign_difficulty < k_campaign_difficulty_levels_count) {
            return _gui_game_setup_mode_campaign;
        }
    }
    if (metadata->game_engine_index >= _game_engine_type_ctf && metadata->game_engine_index <= _game_engine_type_infection) {
        result = _gui_game_setup_mode_multiplayer;
        if (metadata->hopper_id != static_cast<unsigned short>(NONE)) {
            return _gui_game_setup_mode_matchmaking;
        }
        if (metadata->game_engine_index == _game_engine_type_sandbox) {
            return _gui_game_setup_mode_mapeditor;
        }
    }
    return result;
}

// ---- saved game files: bitstream reader for the packed metadata (c_bitstream as read here) ----
class c_bitstream;


// 0x1e9518
// @address 0x1f99e0 saved_game_item_metadata_encode
void saved_game_item_metadata_encode(const s_saved_game_item_metadata *metadata, c_bitstream *packet)
{
    packet->write_value_internal(metadata->unique_id, 64);
    packet->write_string_wchar("name", (const unsigned short *)metadata->display_name, 16);
    {
        unsigned long length = csstrnlen(metadata->description, 128);
        packet->m_potential_bit_position += ((length ? 128 - 1 : 0) + 1) * 8;
        for (long index = 0; index < 128; index++) {
            unsigned char character = (unsigned char)metadata->description[index];
            packet->write_integer("description", character, 8);
            if (!character)
                break;
        }
    }
    packet->write_string("author", metadata->author, 16);
    packet->write_integer("file_type", metadata->file_type + 1, 5);
    packet->write_bool("author_is_online", metadata->author_is_xuid_online);
    packet->write_value_internal(metadata->author_xuid, 64);
    packet->write_value_internal(metadata->size_in_bytes, 64);
    packet->write_value_internal(metadata->date, 64);
    packet->write_integer("length_seconds", metadata->length_seconds, 32);
    packet->write_integer("campaign_id", metadata->campaign_id, 32);
    packet->write_integer("map_id", metadata->map_id, 32);
    packet->write_integer("game_engine_index", metadata->game_engine_index, 4);
    packet->write_integer("campaign_difficulty", metadata->campaign_difficulty + 1, 3);
    packet->write_integer("hopper_id", metadata->hopper_id, 16);
    packet->write_value_internal(metadata->game_id, 64);
}

// 0x1e97e0
// @address 0x1f9ca8 saved_game_item_metadata_decode
void saved_game_item_metadata_decode(s_saved_game_item_metadata *metadata, c_bitstream *packet)
{
    metadata->unique_id = bitstream_read_accumulator_from_memory(packet, 64);
    packet->read_string_wchar("name", (unsigned short *)metadata->display_name, 16);
    packet->read_string("description", metadata->description, 128);
    packet->read_string("author", metadata->author, 16);
    metadata->file_type = packet->read_integer("file_type", 5) - 1;
    metadata->author_is_xuid_online = packet->read_bool("author_is_online");
    metadata->author_xuid = bitstream_read_accumulator_from_memory(packet, 64);
    metadata->size_in_bytes = bitstream_read_accumulator_from_memory(packet, 64);
    metadata->date = bitstream_read_accumulator_from_memory(packet, 64);
    metadata->length_seconds = packet->read_integer("length_seconds", 32);
    metadata->campaign_id = packet->read_integer("campaign_id", 32);
    metadata->map_id = packet->read_integer("map_id", 32);
    metadata->game_engine_index = (e_game_engine_type)packet->read_integer("game_engine_index", 4);
    metadata->campaign_difficulty = packet->read_integer("campaign_difficulty", 3) - 1;
    metadata->hopper_id = static_cast<unsigned short>(packet->read_integer("hopper_id", 16));
    metadata->game_id = bitstream_read_accumulator_from_memory(packet, 64);
}

// @address 0x1fa0e8 ui_saved_game_item_metadata_get_metadata_text
extern "C" bool ui_saved_game_item_metadata_get_metadata_text(const s_ui_saved_game_item_metadata *metadata, long line_name, c_static_wchar_string<1024> *text)
{
    return get_saved_game_metadata_text(metadata->unique_id, metadata->display_name, metadata->description, metadata->author,
        metadata->file_type, metadata->author_is_xuid_online, metadata->author_xuid, metadata->size_in_bytes,
        metadata->date, metadata->length_seconds, metadata->campaign_id, metadata->map_id,
        metadata->game_engine_index, metadata->campaign_difficulty, metadata->hopper_id,
        metadata->game_id, line_name, text);
}

// @address 0x1fa170 ?saved_game_files_get_saved_game_file_name@@YAPBDW4e_saved_game_file_type@@@Z
char const * saved_game_files_get_saved_game_file_name(enum e_saved_game_file_type file_type)
{
    const char *table[14] = {
        "mmiof.bmf", "variant.ctf", "variant.slayer", "variant.oddball",
        "variant.koth", "variant.jugg", "variant.terries", "variant.assault",
        "variant.zombiez", "variant.vip", "sandbox.map", "feature.film",
        "snippet.clip", "screen.shot"
    };
    if ((unsigned long)file_type <= _saved_game_screen_shot)
        return table[(unsigned long)file_type];
    return "<unknown>";
}


// @address 0x1fa248 ?saved_game_files_get_personal_storage_content_item@@YAJW4e_controller_index@@_N@Z
long saved_game_files_get_personal_storage_content_item(e_controller_index controller_index, bool create_if_not_found)
{
    long result = -1;

    if (saved_game_files_controller_can_persist((long)controller_index)) {
        c_controller_interface *controller = (c_controller_interface *)&controller_globals().controller[controller_index];
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
        const wchar_t *display_name = controller->get_display_name();
        result = catalogue->content_item_try_and_get_personal_storage_item(display_name);
        if (result == -1 && create_if_not_found)
            result = content_catalogue_content_item_create(catalogue, display_name, 0, _game_content_personal_files, 1, 0xa00000, true);
    }
    return result;
}

// 0x1ea1c0
// @address 0x1fa688 saved_games_async_work_slice_finish
long saved_games_async_work_slice_finish(unsigned char success, long unused, volatile long *result, volatile long *complete)
{
    if (success == 0) {
        __lwsync();
        _InterlockedExchange(result, 0);
    } else {
        __lwsync();
        _InterlockedExchange(result, success);
    }
    __lwsync();
    _InterlockedExchange(complete, 1);
    return _async_completion_done;
}


struct s_file_reference;

// @address 0x1fadb0 ?saved_game_read_metadata_from_open_file_internal@@YA_NPAUs_file_reference@@PAUs_saved_game_item_metadata@@@Z

bool saved_game_read_metadata_from_open_file_internal(s_file_reference *file, s_saved_game_item_metadata *out_metadata)
{
    bool result = false;
    char buffer[0x240];
    if (file_set_position(file, 0, false) && file_read(file, sizeof(buffer), false, buffer)) {
#if !defined(_XBOX) || defined(__clang__)
        // A loose Xbox map's content header is big endian too. Decode just the
        // prefix for catalogue queries, before the native-only path below.
        if (port_forge_metadata(buffer, sizeof(buffer), out_metadata))
            return saved_game_metadata_is_valid(out_metadata);
#endif
        const char *current = buffer;
        long chunk_size = 0;
        bool byte_swap;
        if (network_blf_verify_start_of_file(current, sizeof(buffer) - (current - buffer), &byte_swap, &chunk_size)) {
            const char *chunk_buffer = 0;
            current += chunk_size;
            if (network_blf_read_for_known_chunk(
                    current, sizeof(buffer) - (current - buffer), byte_swap, 'chdr', 9, &chunk_size, &chunk_buffer, 0, 0, 0) &&
                chunk_buffer && !byte_swap)
            {
                const s_saved_game_content_header *content_header = (const s_saved_game_content_header *)chunk_buffer;
                *out_metadata = content_header->metadata;
                result = saved_game_metadata_is_valid(out_metadata);
            }
        }
    }
    return result;
}


// @address 0x1faeb8 saved_game_write_metadata_to_open_file_internal
extern "C" int saved_game_write_metadata_to_open_file_internal(s_file_reference *reference, const s_saved_game_item_metadata *metadata, int file_type)
{
    int result = 0;
    char buffer[0x240];
    if (saved_game_metadata_is_valid(metadata) && file_set_position(reference, 0, false) && file_read(reference, sizeof(buffer), false, buffer)) {
        const char *current = buffer;
        long chunk_size = 0;
        bool byte_swap;
        if (network_blf_verify_start_of_file(current, sizeof(buffer) - (current - buffer), &byte_swap, &chunk_size)) {
            const char *chunk_buffer = 0;
            current += chunk_size;
            if (network_blf_read_for_known_chunk(
                    current, sizeof(buffer) - (current - buffer), byte_swap, 'chdr', 9, &chunk_size, &chunk_buffer, 0, 0, 0) &&
                chunk_buffer && !byte_swap)
            {
                s_saved_game_content_header *content_header = (s_saved_game_content_header *)chunk_buffer;
                content_header->metadata = *metadata;
                if (file_set_position(reference, 0, false) && file_write(reference, sizeof(buffer), buffer)) {
                    result = saved_game_synchronize_contents_from_metadata(reference, metadata, file_type);
                }
            }
        }
    }
    return result;
}

// 0x1eada8
// @address 0x1fb270 saved_game_files_register_text_parsers
void saved_game_files_register_text_parsers(const s_saved_game_file_text_parser_input *text_parser_input)
{
    g_saved_game_files_globals.saved_game_file_text_parse_data = *text_parser_input;
    g_parse_manager.register_parser(&g_saved_game_files_globals.parsers[0], 'save');
    g_parse_manager.register_parser(&g_saved_game_files_globals.parsers[1], 'save');
    g_parse_manager.register_parser(&g_saved_game_files_globals.parsers[2], 'save');
    g_parse_manager.register_parser(&g_saved_game_files_globals.parsers[3], 'save');
}

// 0x1eae38
// @address 0x1fb300 saved_game_files_unregister_text_parsers
void saved_game_files_unregister_text_parsers(void)
{
    user_interface_text_parser_unregister(&g_saved_game_files_globals.parsers[0], 'save');
    user_interface_text_parser_unregister(&g_saved_game_files_globals.parsers[1], 'save');
    user_interface_text_parser_unregister(&g_saved_game_files_globals.parsers[2], 'save');
    user_interface_text_parser_unregister(&g_saved_game_files_globals.parsers[3], 'save');
    g_saved_game_files_globals.saved_game_file_text_parse_data.user_index = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.map_variant_name = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.game_variant_name = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.campaign_map_name = 0;
    g_saved_game_files_globals.saved_game_file_text_parse_data.difficulty = _campaign_difficulty_level_easy;
}
// 0x1eaea0
// @address 0x1fb368 saved_game_files_parse_map_variant_name
bool saved_game_files_parse_map_variant_name(void *text_parser_input, wchar_t *buffer, long buffer_length)
{
    const s_saved_game_file_text_parser_input *files_context = static_cast<const s_saved_game_file_text_parser_input *>(text_parser_input);
    if (files_context->map_variant_name) {
        ustrnzcpy(buffer, files_context->map_variant_name, buffer_length);
        return true;
    }
    buffer[0] = 0;
    return true;
}

// 0x1eaef8
// @address 0x1fb3c0 saved_game_files_parse_game_variant_name
bool saved_game_files_parse_game_variant_name(void *text_parser_input, wchar_t *buffer, long buffer_length)
{
    const s_saved_game_file_text_parser_input *files_context = static_cast<const s_saved_game_file_text_parser_input *>(text_parser_input);
    if (files_context->game_variant_name) {
        ustrnzcpy(buffer, files_context->game_variant_name, buffer_length);
        return true;
    }
    buffer[0] = 0;
    return true;
}

// 0x1eaf50
// @address 0x1fb418 saved_game_files_parse_campaign_map_name
bool saved_game_files_parse_campaign_map_name(void *text_parser_input, wchar_t *buffer, long buffer_length)
{
    const s_saved_game_file_text_parser_input *files_context = static_cast<const s_saved_game_file_text_parser_input *>(text_parser_input);
    if (files_context->campaign_map_name) {
        ustrnzcpy(buffer, files_context->campaign_map_name, buffer_length);
        return true;
    }
    buffer[0] = 0;
    return true;
}

// 0x1eafa8
// @address 0x1fb470 saved_game_files_parse_campaign_difficulty
bool saved_game_files_parse_campaign_difficulty(void *text_parser_input, wchar_t *buffer, long buffer_length)
{
    const s_saved_game_file_text_parser_input *files_context = static_cast<const s_saved_game_file_text_parser_input *>(text_parser_input);
    long string_id;
    switch (files_context->difficulty) {
    case _campaign_difficulty_level_easy:
        string_id = _string_id_global__easy;
        break;
    case _campaign_difficulty_level_normal:
        string_id = _string_id_global__normal;
        break;
    case _campaign_difficulty_level_hard:
        string_id = _string_id_global__heroic;
        break;
    case _campaign_difficulty_level_impossible:
        string_id = _string_id_global__legendary;
        break;
    default:
        string_id = _string_id_empty_string;
        break;
    }
    return user_interface_global_string_get_and_parse_xml(files_context->user_index, 'save', string_id, buffer, buffer_length);
}

// 0x1eb290

// @address 0x1fb758 saved_game_files_does_file_exist
bool saved_game_files_does_file_exist(long controller_index, unsigned __int64 unique_id)
{
    bool result = false;
    s_saved_game_item_metadata metadata;
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    if (content_catalogue_has_storage_device(catalogue)) {
        long index = content_catalogue_first_content_item_index(catalogue);
        while (index != -1) {
            if (content_catalogue_content_item_get_saved_game_metadata(catalogue, index, &metadata) && metadata.unique_id == unique_id) {
                result = true;
                break;
            }
            index = content_catalogue_next_content_item_index(catalogue, index);
        }
    }
    return result;
}

// 0x1eb338
extern "C" {


}
static __forceinline bool saved_game_files_global_string_get(long string_id, c_static_wchar_string<1024> *string)
{
    bool result = false;
    string->m_string[0] = 0;
    if (string_id != -1) {
        const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
        if (globals && globals->ui_string_list.index != -1)
            result = string_list_get_interface_string(globals->ui_string_list.index, string_id, string);
    }
    return result;
}

// @address 0x1fb800 get_saved_game_metadata_text
bool get_saved_game_metadata_text(unsigned __int64 unique_id, const wchar_t *display_name, const wchar_t *description, const char *author,
    long file_type, bool author_is_xuid_online, unsigned __int64 author_xuid, unsigned __int64 size_in_bytes,
    unsigned __int64 date, long length_seconds, long campaign_id, long map_id, long game_engine_index,
    long campaign_difficulty, short hopper_id, unsigned __int64 game_id,
    long line_name, c_static_wchar_string<1024> *text)
{
    bool result = false;
    switch (line_name) {
    case _string_id_global__name:
    case _string_id_global__title:
        text->set(display_name);
        result = true;
        break;
    case _string_id_global__description:
        text->set(description);
        result = true;
        break;
    }
    if (!result) {
        if (line_name == _string_id_gui__metadata_line_1_label) {
            result = saved_game_files_global_string_get(_string_id_gui__metadata_author, text);
        } else if (line_name == _string_id_gui__metadata_line_1) {
            text->set_char(author);
        } else if (size_in_bytes == 0) {
            text->set(L" ");
            result = true;
        } else {
            switch (line_name) {
            case _string_id_gui__size:
                result = user_interface_get_bytes_size_string((long)size_in_bytes, text);
                break;
            case _string_id_gui__metadata_line_1_label:
            case _string_id_gui__metadata_line_2_label:
            case _string_id_gui__metadata_line_3_label:
            case _string_id_gui__metadata_line_4_label: {
                long global_string_id = -1;
                if (file_type >= _saved_game_variant_ctf && file_type <= _saved_game_variant_vip) {
                    if (line_name == _string_id_gui__metadata_line_2_label)
                        global_string_id = _string_id_gui__metadata_date;
                    else if (line_name == _string_id_gui__metadata_line_3_label)
                        global_string_id = _string_id_gui__metadata_size;
                } else if (file_type == _saved_game_map_variant) {
                    if (line_name == _string_id_gui__metadata_line_2_label)
                        global_string_id = _string_id_gui__metadata_date;
                    else if (line_name == _string_id_gui__metadata_line_3_label)
                        global_string_id = _string_id_gui__metadata_size;
                } else if (file_type == _saved_game_film) {
                    if (line_name == _string_id_gui__metadata_line_2_label)
                        global_string_id = _string_id_gui__metadata_date;
                    else if (line_name == _string_id_gui__metadata_line_3_label)
                        global_string_id = _string_id_gui__metadata_length;
                    else if (line_name == _string_id_gui__metadata_line_4_label)
                        global_string_id = _string_id_gui__metadata_size;
                } else if (file_type == _saved_game_film_clip) {
                    if (line_name == _string_id_gui__metadata_line_2_label)
                        global_string_id = _string_id_gui__metadata_date;
                    else if (line_name == _string_id_gui__metadata_line_3_label)
                        global_string_id = _string_id_gui__metadata_length;
                    else if (line_name == _string_id_gui__metadata_line_4_label)
                        global_string_id = _string_id_gui__metadata_size;
                } else if (file_type == _saved_game_screen_shot) {
                    if (line_name == _string_id_gui__metadata_line_2_label)
                        global_string_id = _string_id_gui__metadata_date;
                    else if (line_name == _string_id_gui__metadata_line_3_label)
                        global_string_id = _string_id_gui__metadata_size;
                }
                if (global_string_id != -1)
                    result = user_interface_global_string_get(global_string_id, (unsigned short *)text->m_string);
                break;
            }
            case _string_id_gui__metadata_line_1:
            case _string_id_gui__metadata_line_2:
            case _string_id_gui__metadata_line_3:
            case _string_id_gui__metadata_line_4:
                text->m_string[0] = 0;
                if (file_type >= _saved_game_variant_ctf && file_type <= _saved_game_variant_vip) {
                    if (line_name == _string_id_gui__metadata_line_2)
                        result = user_interface_get_date_string(date, text);
                    else if (line_name == _string_id_gui__metadata_line_3)
                        result = user_interface_get_bytes_size_string((long)size_in_bytes, text);
                } else if (file_type == _saved_game_map_variant) {
                    if (line_name == _string_id_gui__metadata_line_2)
                        result = user_interface_get_date_string(date, text);
                    else if (line_name == _string_id_gui__metadata_line_3)
                        result = user_interface_get_bytes_size_string((long)size_in_bytes, text);
                } else if (file_type == _saved_game_film) {
                    if (line_name == _string_id_gui__metadata_line_2)
                        result = user_interface_get_date_string(date, text);
                    else if (line_name == _string_id_gui__metadata_line_3)
                        result = user_interface_get_timespan_string(length_seconds, _user_interface_timespan_format_days_hours_minutes_seconds, false, text);
                    else if (line_name == _string_id_gui__metadata_line_4)
                        result = user_interface_get_bytes_size_string((long)size_in_bytes, text);
                } else if (file_type == _saved_game_film_clip) {
                    if (line_name == _string_id_gui__metadata_line_2)
                        result = user_interface_get_date_string(date, text);
                    else if (line_name == _string_id_gui__metadata_line_3)
                        result = user_interface_get_timespan_string(length_seconds, _user_interface_timespan_format_days_hours_minutes_seconds, false, text);
                    else if (line_name == _string_id_gui__metadata_line_4)
                        result = user_interface_get_bytes_size_string((long)size_in_bytes, text);
                } else if (file_type == _saved_game_screen_shot) {
                    if (line_name == _string_id_gui__metadata_line_2)
                        result = user_interface_get_date_string(date, text);
                    else if (line_name == _string_id_gui__metadata_line_3)
                        result = user_interface_get_bytes_size_string((long)size_in_bytes, text);
                }
                if (text->length() > 0)
                    result = true;
                break;
            }
        }
    }
    return result;
}


// @address 0x1fbf60 ?set_char@?$c_static_wchar_string@$0EAA@@@QAAXPBD@Z
template<>
void c_static_wchar_string<1024>::set_char(const char *string)
{
    ascii_string_to_wchar_string(string, m_string, 1024, 0);
}

// @address 0x1fbfc8 ?length@?$c_static_wchar_string@$0EAA@@@QBAJXZ
// Length of a wide string, capped at 1024 characters.
template<long k_maximum_count>
long c_static_wchar_string<k_maximum_count>::length() const
{
  unsigned int length;
  for (length = 0; length < k_maximum_count; length++) {
    if (m_string[length] == 0) {
      break;
    }
  }
  return length;
}
template long c_static_wchar_string<1024>::length() const;

// @address 0x216500 aligned_buffered_file_writer_read_current_block_into_buffer
extern "C" bool aligned_buffered_file_writer_read_current_block_into_buffer(c_aligned_buffered_file_writer *writer)
{
    bool success = true;
    unsigned long read_size = 0;
    unsigned long position = writer->m_file->position;
    if (position != file_get_eof(writer->m_file))
    {
        position = writer->m_file->position;
        unsigned long eof = file_get_eof(writer->m_file);
        if (eof > writer->m_write_buffer_size)
            read_size = writer->m_write_buffer_size;
        else
            read_size = file_get_eof(writer->m_file);
        if (!file_read(writer->m_file, read_size, true, writer->m_write_buffer) || !file_set_position(writer->m_file, position, true))
            success = false;
    }
    memset(writer->m_write_buffer, 0, writer->m_write_buffer_size - read_size);
    return success;
}
// @address 0x1b8088 aligned_buffered_file_writer_write
extern "C" bool aligned_buffered_file_writer_write(c_aligned_buffered_file_writer *writer, const void *data, long count)
{
    const char *source = (const char *)data;
    bool success = true;
    while (success && count > 0) {
        long write_size = writer->m_write_buffer_size - writer->m_write_buffer_count;
        if (count <= write_size)
            write_size = count;
        if (writer->m_write_buffer_count == 0 && !aligned_buffered_file_writer_read_current_block_into_buffer(writer)) {
            success = false;
            break;
        }
        memcpy(writer->m_write_buffer + writer->m_write_buffer_count, source, write_size);
        writer->m_write_buffer_count += write_size;
        if (writer->m_write_buffer_count == writer->m_write_buffer_size) {
            success = file_write(writer->m_file, writer->m_write_buffer_size, writer->m_write_buffer);
            writer->m_write_buffer_count = 0;
        }
        count -= write_size;
        source += write_size;
    }
    return success;
}

static __forceinline wchar_t *saved_game_files_ustrncpy(wchar_t *dest, const wchar_t *source, long count)
{
    for (long index = 0; index <= count; ++index) {
        if (!(dest[index] = *source))
            break;
        ++source;
    }
    return dest;
}
// @address 0x1de9d0 map_variant_set_metadata
extern "C" void map_variant_set_metadata(c_map_variant *variant, const s_saved_game_item_metadata *metadata)
{
    variant->m_metadata = *(const s_saved_game_item_metadata *)metadata;
    wchar_t name[16];
    ustrnzcpy_inline(name, variant->m_metadata.display_name, 16);
    memset(variant->m_metadata.display_name, 0, sizeof(variant->m_metadata.display_name));
    ustrnzcpy_inline(variant->m_metadata.display_name, name, 16);
    char description[128];
    csstrnzcpy(description, variant->m_metadata.description, 128);
    memset(variant->m_metadata.description, 0, sizeof(variant->m_metadata.description));
    csstrnzcpy(variant->m_metadata.description, description, 128);
    char author[16];
    csstrnzcpy(author, variant->m_metadata.author, 16);
    memset(variant->m_metadata.author, 0, sizeof(variant->m_metadata.author));
    csstrnzcpy(variant->m_metadata.author, author, 16);
    variant->m_metadata.unique_id = 0;
    variant->m_built_in = false;
}

__forceinline bool c_file_reference::find_or_create(unsigned long flags)
    {
        bool result = false;
        if (file_exists(this)) {
            result = true;
        } else if (flags & 2) {
            file_create_parent_directories_if_not_present(this);
            result = ::file_create(this);
        }
        return result;
    }
// @address 0x238ce8 ??0c_file_reference@@QAA@PBDK@Z
c_file_reference::c_file_reference(const char *path, unsigned long flags)
{
    // match: 0x238ce8: value range assumption guides branch lowering
    __assume(flags == 2);
    file_reference_create_from_path(this, path, false);
    unsigned long error;
    m_is_open = find_or_create(flags) && file_open(this, flags, &error);
}


// @address 0xa47f8 ?append_print@?$c_static_string@$0BAA@@@QAAPADPBDZZ


// @address 0x2394b8 autosave_queue_generate_new_filename
extern "C" void autosave_queue_generate_new_filename(e_saved_game_file_type file_type, c_static_string<256> *filename)
{
    strncpy(filename->m_string, k_saved_game_autosave_directory, 256);
    filename->m_string[255] = 0;
    filename->append("\\");
    __int64 timestamp = _time64(0);
    const char *extension = saved_game_filename_extension_by_game_file_type(file_type, false);
    filename->append_print("asq%016lX%s", timestamp, extension);
}

// @address 0x239a18 ??0s_blffile_game_variant@@QAA@XZ
s_blffile_game_variant::s_blffile_game_variant()
{
}

s_blf_chunk_map_variant::s_blf_chunk_map_variant()
{
    header.setup('mapv', sizeof(*this), 12, 1);
}
// @address 0x239750 ??0s_blffile_map_variant@@QAA@XZ
s_blffile_map_variant::s_blffile_map_variant()
{
}


static __forceinline void saved_game_files_apply_variant_metadata(
    c_game_engine_base_variant *variant, const s_saved_game_item_metadata *metadata)
{
    variant->set_built_in(false);
    game_engine_base_variant_set_metadata((s_game_engine_base_variant_metadata_view *)variant, metadata);
}

#ifdef HALO3_64BIT
// The outer content header writer accepts little-endian files only.
static bool saved_game_files_update_blf_rules(char *payload, unsigned long bytes,
    const s_saved_game_item_metadata *metadata)
{
    c_game_variant decoded;
    if (!game_variant_decode_blf(payload, bytes, false, &decoded)
        || decoded.get_game_engine_index() != metadata->game_engine_index)
        return false;
    saved_game_files_apply_variant_metadata(decoded.get_active_variant_writeable(), metadata);
    game_variant_encode_blf(payload, &decoded);
    return true;
}
#endif

#if !defined(_XBOX) || defined(__clang__)
// The Guide worker has already expanded the chunks and checked the file ID.
// Create a fresh package through the same catalogue used by Save As. Never
// open an existing save for writing, even when two authors used the same name.
static int saved_game_install_blam(unsigned user, unsigned char *data, unsigned size)
{
    if (user >= k_number_of_controllers || !saved_game_files_controller_can_persist(user) || saved_game_files_requests_blocked())
        return 0;
    s_saved_game_item_metadata metadata;
    memcpy(&metadata, data + 0x40, sizeof(metadata));
    if (!metadata.display_name[0] || !saved_game_metadata_is_valid(&metadata))
        return 0;
    e_saved_game_file_type type = (e_saved_game_file_type)metadata.file_type;
    e_game_content_type content = saved_game_file_type_to_game_content_type(type);
    if (type >= _saved_game_variant_ctf && type <= _saved_game_variant_vip) {
#ifdef HALO3_64BIT
        c_game_variant decoded;
        char *payload = (char *)data + 324;
        if (size != 956 || metadata.game_engine_index != game_content_type_to_game_engine_index(content) ||
            !game_variant_decode_blf(payload, sizeof(s_blf_game_variant_payload), true, &decoded))
            return 0;
        saved_game_files_apply_variant_metadata(decoded.get_active_variant_writeable(), &metadata);
        game_variant_encode_blf(payload, &decoded);
#else
        return 0;
#endif
    } else if (type == _saved_game_film || type == _saved_game_film_clip) {
#ifdef HALO3_64BIT
        if (size < 0x10000)
            return 0;
        s_blf_chunk_saved_film_header *header = (s_blf_chunk_saved_film_header *)(data + 392);
        game_options &options = header->options;
        if (options.determinism_version < g_network_configuration.determinism_compatible_version ||
            options.determinism_version > g_network_configuration.determinism_version)
            return 4;
        c_game_variant decoded;
        if (!game_variant_decode_blf((const char *)&options.multiplayer_variant, sizeof(s_blf_game_variant_payload), true, &decoded) ||
            decoded.get_game_engine_index() != metadata.game_engine_index || options.campaign_id != -1 ||
            options.game_tick_rate != 30 || options.map_id != metadata.map_id)
            return 0;
        // Resolve DLC using this installation. Never pass the recorded console
        // drive or any path from a shared file to the host filesystem.
        memset(options.scenario_path, 0, sizeof(options.scenario_path));
        levels_get_path(-1, options.map_id, options.scenario_path, sizeof(options.scenario_path));
        if (!options.scenario_path[0])
            return 3;
        memcpy(&options.multiplayer_variant, &decoded, sizeof(decoded));
        if (!game_options_verify(&options, 0, 0))
            return 0;
        // The normal film reader reconstructs this process-local dispatch slot.
        memset(options.multiplayer_variant.m_variant_storage, 0, variant_layout::k_live_slot);
#else
        return 0;
#endif
    } else if (type != _saved_game_map_variant && type != _saved_game_screen_shot) {
        return 0;
    }

    c_content_catalogue *catalogue = &content_catalogues().user_catalogues[user];
    if (!content_catalogue_has_storage_device(catalogue) || !content_catalogue_enumeration_is_complete(catalogue))
        return 0;
    wchar_t label[128] = {};
    saved_game_files_get_extra_metadata_display_name_string(type, label, 128);
    long index;
    {
        c_saved_game_scope_lock lock;
        if (catalogue->find_content_item_index_from_name_and_type(metadata.display_name, content) != -1)
            return 2;
        index = content_catalogue_content_item_create(catalogue, metadata.display_name, label, content, false, 0, true);
    }
    if (index == -1)
        return 0;
    char path[256];
    bool ok = saved_game_files_get_content_item_file_path(user, index, path, sizeof(path)) &&
        content_catalogue_content_item_set_saved_game_metadata(catalogue, index, &metadata) &&
        (type == _saved_game_map_variant ? port_forge_write(path, data, size) != 0 :
            port_storage_write_file_atomic(path, data, size) == 0);
    content_catalogue_content_item_unmount(catalogue, index, true);
    if (!ok)
        content_catalogue_content_item_delete(catalogue, index, true);
    return ok ? 1 : 0;
}
#endif

static __forceinline int saved_game_files_file_type_is_special(int x)
{
    if ((x <= 2)) return 1;
    if ((x > 11)) return 1;
    return 0;
}


// @address 0x1fb018 saved_game_synchronize_contents_from_metadata
extern "C" int saved_game_synchronize_contents_from_metadata(s_file_reference *file, const s_saved_game_item_metadata *metadata, int content_type)
{
    void *buffer;
    int size = 0;
    int result = size;
    unsigned long file_size;
    if (content_type != _game_content_map_variant) {
        if (!saved_game_files_file_type_is_special(content_type)) {
            if (file_set_position(file, 0, false)) {
                buffer = ::overlapped_malloc_tracked(0x3bc, (char const *)(0), 0);
                if (buffer) {
                    file_size = 0;
                    memset((void *)buffer, 0, sizeof(s_blffile_game_variant));
                    if (file_get_size(file, &file_size)) {
                        size = (int)file_size;
                        if ((unsigned long)size >= 0x3bc) size = 0x3bc;
#ifdef HALO3_64BIT
                        if (size == sizeof(s_blffile_game_variant) && file_read(file, size, false, buffer)) {
                            unsigned long bytes = 0;
                            char *payload = (char *)network_blf_buffer_reader_find_chunk(
                                (const char *)buffer, size, 'mpvr', 3, _blf_file_authentication_type_none, &bytes);
                            if (payload && saved_game_files_update_blf_rules(payload, bytes, metadata)
                                && file_set_position(file, 0, false) && file_write(file, size, buffer))
                                result = 1;
                        }
#else
                        if (file_read(file, size, false, (void *)buffer)
                            && network_blf_buffer_reader_find_chunk((const char *)buffer, size, 'mpvr', 3, _blf_file_authentication_type_none, 0)) {
                            (&((s_blffile_game_variant *)buffer)->variant.game_variant)->recreate_variant_vtable_for_game_engine_index(
                                (e_game_engine_type)metadata->game_engine_index);
                            saved_game_files_apply_variant_metadata(
                                (c_game_engine_base_variant *)
                                    ((s_blffile_game_variant *)buffer)->variant.game_variant.m_variant_storage, metadata);
                            if (file_set_position(file, 0, false) && file_write(file, 0x3bc, (void *)buffer))
                                result = 1;
                        }
#endif
                    }
                    overlapped_free(buffer);
                }
            }
            return result;
        }
        return 1;
    }
    if (file_set_position(file, 0, false)) {
        buffer = ::overlapped_malloc_tracked(0xe1f0, (char const *)(0), 0);
        if (buffer) {
            file_size = 0;
            memset((void *)buffer, 0, sizeof(s_blffile_map_variant));
            if (file_get_size(file, &file_size)) {
                size = (int)file_size;
                if ((unsigned long)size >= 0xe1f0) size = 0xe1f0;
                if (file_read(file, size, false, (void *)buffer)
                    && network_blf_buffer_reader_find_chunk((const char *)buffer, size, 'mapv', 12, _blf_file_authentication_type_none, 0)) {
                    map_variant_set_metadata(&((s_blffile_map_variant *)buffer)->variant.map_variant, metadata);
                    if (file_set_position(file, 0, false) && file_write(file, 0xe1f0, (void *)buffer))
                        result = 1;
                }
            }
            overlapped_free(buffer);
        }
    }
    return result;
}

// @address 0x276e88 game_engine_base_variant_set_description
extern "C" void game_engine_base_variant_set_description(s_game_engine_base_variant_metadata_view *variant, const char *description)
{
    memset(((c_game_engine_base_variant *)variant)->m_metadata.description, 0,
        sizeof(((c_game_engine_base_variant *)variant)->m_metadata.description));
    csstrnzcpy(((c_game_engine_base_variant *)variant)->m_metadata.description, description,
        sizeof(((c_game_engine_base_variant *)variant)->m_metadata.description));
}

// ---- content catalogue: saved game file paths ----

struct s_synchronization_globals;


class c_content_catalogue;

static void saved_game_files_get_slot_file_names(
    long player_count,
    const char **out_header_name,
    const char **out_state_name,
    const char **out_tmp_header_name,
    const char **out_tmp_state_name,
    const char **out_legacy_tmp_header_name,
    const char **out_legacy_tmp_state_name)
{
    const char *header_name = "gamestate.hdr";
    const char *state_name = "mmiof.bmf";
    const char *tmp_header_name = "gamestate.hdr.tmp";
    const char *tmp_state_name = "mmiof.bmf.tmp";
    const char *legacy_tmp_header_name = "gamestate.tmp";
    const char *legacy_tmp_state_name = "mmiof.tmp";
    switch (player_count) {
    case 2:
        header_name = "gamestate_2p.hdr";
        state_name = "mmiof_2p.bmf";
        tmp_header_name = "gamestate_2p.hdr.tmp";
        tmp_state_name = "mmiof_2p.bmf.tmp";
        legacy_tmp_header_name = "gamestate_2p.tmp";
        legacy_tmp_state_name = "mmiof_2p.tmp";
        break;
    case 3:
        header_name = "gamestate_3p.hdr";
        state_name = "mmiof_3p.bmf";
        tmp_header_name = "gamestate_3p.hdr.tmp";
        tmp_state_name = "mmiof_3p.bmf.tmp";
        legacy_tmp_header_name = "gamestate_3p.tmp";
        legacy_tmp_state_name = "mmiof_3p.tmp";
        break;
    case 4:
        header_name = "gamestate_4p.hdr";
        state_name = "mmiof_4p.bmf";
        tmp_header_name = "gamestate_4p.hdr.tmp";
        tmp_state_name = "mmiof_4p.bmf.tmp";
        legacy_tmp_header_name = "gamestate_4p.tmp";
        legacy_tmp_state_name = "mmiof_4p.tmp";
        break;
    default:
        break;
    }
    if (out_header_name)
        *out_header_name = header_name;
    if (out_state_name)
        *out_state_name = state_name;
    if (out_tmp_header_name)
        *out_tmp_header_name = tmp_header_name;
    if (out_tmp_state_name)
        *out_tmp_state_name = tmp_state_name;
    if (out_legacy_tmp_header_name)
        *out_legacy_tmp_header_name = legacy_tmp_header_name;
    if (out_legacy_tmp_state_name)
        *out_legacy_tmp_state_name = legacy_tmp_state_name;
}

static bool saved_game_files_build_xbox_path(
    const char *container_root,
    const char *file_name,
    char out_path[256])
{
    if (!container_root || !file_name || !out_path)
        return false;
    csstrnzcpy(out_path, container_root, 256);
    csstrnzcat(out_path, file_name, 256);
    return strlen(out_path) < 255;
}

static void saved_game_files_delete_xbox_path_if_exists(const char *xbox_path)
{
    if (!xbox_path || xbox_path[0] == 0)
        return;
    s_file_reference ref;
    file_reference_create_from_path(&ref, xbox_path, false);
    if (file_exists(&ref))
        file_delete(&ref);
}

static bool saved_game_files_xbox_path_exists(const char *xbox_path)
{
    if (!xbox_path || xbox_path[0] == 0)
        return false;
    s_file_reference ref;
    file_reference_create_from_path(&ref, xbox_path, false);
    return file_exists(&ref);
}

static long saved_game_files_count_game_options_players(const game_options *options)
{
    if (!options)
        return 0;
    long count = 0;
    for (long player_index = 0; player_index < 16; ++player_index) {
        if (options->players[player_index].valid)
            ++count;
    }
    return count;
}

static long saved_game_files_get_active_player_count(void)
{
    const long max_coop_players = saved_game_files_get_max_coop_players();
    if (game_in_progress_inline() && tls_game_globals() && tls_game_globals()->options.game_mode == _game_mode_campaign) {
        long active_players = saved_game_files_count_game_options_players(&tls_game_globals()->options);
        if (active_players >= 1 && active_players <= max_coop_players)
            return active_players;
        return 0;
    }
    if (user_interface_squad_exists()) {
        long squad_players = user_interface_squad_get_player_count();
        long local_players = user_interface_squad_get_local_player_count();
        if (squad_players > 0) {
            if (squad_players <= max_coop_players && local_players == squad_players)
                return squad_players;
            return 0;
        }
    }
    long active_controllers = 0;
    for (long controller_index = 0; controller_index < 4; ++controller_index) {
        c_controller_interface *controller = (c_controller_interface *)&controller_globals().controller[controller_index];
        if (controller->is_signed_in_to_machine() || controller->is_unsigned_in_user())
            ++active_controllers;
    }
    if (active_controllers >= 1 && active_controllers <= max_coop_players)
        return active_controllers;
    return 0;
}

#if !defined(_XBOX) || defined(__clang__)
// Publish the header last. While its temporary file exists, the old
// header still names the previous state. A failed rollback must leave
// both the marker and the previous state available for the next open.
static bool saved_game_files_recover_pair(const char *state, const char *tmp_header, char previous[256])
{
    if (!saved_game_files_build_xbox_path(state, ".previous", previous))
        return false;
    if (!saved_game_files_xbox_path_exists(previous))
        return true;
    if (saved_game_files_xbox_path_exists(tmp_header) || !saved_game_files_xbox_path_exists(state))
        return port_storage_rename_replace(previous, state) == 0;
    // The header was published before the interruption. Keep the new pair.
    saved_game_files_delete_xbox_path_if_exists(previous);
    return !saved_game_files_xbox_path_exists(previous);
}

static bool saved_game_files_recover_slot(const char *root, long player_count)
{
    const char *state = 0;
    const char *tmp_header = 0;
    saved_game_files_get_slot_file_names(player_count, 0, &state, &tmp_header, 0, 0, 0);
    char state_path[256], marker_path[256], previous[256];
    return saved_game_files_build_xbox_path(root, state, state_path)
        && saved_game_files_build_xbox_path(root, tmp_header, marker_path)
        && saved_game_files_recover_pair(state_path, marker_path, previous);
}
#endif

static bool saved_game_files_container_has_any_save(
    e_controller_index controller_index,
    const char *container_root)
{
    if ((unsigned long)controller_index >= k_number_of_controllers || !container_root)
        return false;
    for (long slot = 1; slot <= 4; ++slot) {
        const char *header_name = 0;
        const char *state_name = 0;
        saved_game_files_get_slot_file_names(slot, &header_name, &state_name, 0, 0, 0, 0);
        char header_path[256];
        char state_path[256];
#if !defined(_XBOX) || defined(__clang__)
        // Another player count in this container may still need recovery.
        char previous[256];
        if (saved_game_files_build_xbox_path(container_root, state_name, state_path) &&
            saved_game_files_build_xbox_path(state_path, ".previous", previous) &&
            saved_game_files_xbox_path_exists(previous))
            return true;
#endif
        if (saved_game_files_build_xbox_path(container_root, header_name, header_path) &&
            saved_game_files_build_xbox_path(container_root, state_name, state_path) &&
            saved_game_files_xbox_path_exists(header_path) &&
            saved_game_files_xbox_path_exists(state_path))
        {
            return true;
        }
    }
    return false;
}

static void saved_game_files_cleanup_slot_temps(
    const char *container_root,
    long player_count)
{
    if (!container_root || player_count < 1 || player_count > 4)
        return;
    const char *names[4] = { 0, 0, 0, 0 };
    saved_game_files_get_slot_file_names(player_count, 0, 0, &names[0], &names[1], &names[2], &names[3]);
    for (long i = 0; i < 4; ++i) {
        char path[256];
        if (names[i] && saved_game_files_build_xbox_path(container_root, names[i], path))
            saved_game_files_delete_xbox_path_if_exists(path);
    }
}

struct s_saved_game_async_autosave_target
{
    long controller_index;
    long content_item;
    long player_count;
    char tmp_header_xbox_path[256];
    char tmp_state_xbox_path[256];
    char header_xbox_path[256];
    char state_xbox_path[256];
    char legacy_tmp_header_xbox_path[256];
    char legacy_tmp_state_xbox_path[256];
    bool succeeded;
};

struct s_saved_game_async_autosave_state
{
    long target_count;
    long valid_players;
    const void *buffer;
    c_synchronized_long in_flight;
    c_synchronized_long done;
    c_synchronized_long finalized;
    s_saved_game_async_autosave_target targets[4];
};

static s_saved_game_async_autosave_state g_saved_game_async_autosave_state;

static bool saved_game_files_is_async_autosave_busy_for_controller(long controller_index)
{
    long target_count = g_saved_game_async_autosave_state.target_count;
    bool in_flight = g_saved_game_async_autosave_state.in_flight.peek() != 0;
    if (!in_flight && target_count <= 0)
        return false;
    if (controller_index < 0)
        return true;
    for (long i = 0; i < target_count && i < 4; ++i) {
        if (g_saved_game_async_autosave_state.targets[i].controller_index == controller_index)
            return true;
    }
    return false;
}

static bool saved_game_files_write_atomic_target(
    const s_saved_game_async_autosave_target *target,
    const game_state_header *header,
    const void *buffer)
{
    if (!target || !header || !buffer)
        return false;

#if !defined(_XBOX) || defined(__clang__)
    char previous[256];
    if (!saved_game_files_recover_pair(target->state_xbox_path, target->tmp_header_xbox_path, previous))
        return false;
#endif
    saved_game_files_delete_xbox_path_if_exists(target->tmp_header_xbox_path);
    saved_game_files_delete_xbox_path_if_exists(target->tmp_state_xbox_path);
    saved_game_files_delete_xbox_path_if_exists(target->legacy_tmp_header_xbox_path);
    saved_game_files_delete_xbox_path_if_exists(target->legacy_tmp_state_xbox_path);

    if (port_storage_write_file_durable(target->tmp_state_xbox_path, buffer, 0x7e0000u) != 0) {
        saved_game_files_delete_xbox_path_if_exists(target->tmp_state_xbox_path);
        return false;
    }
    if (port_storage_write_file_durable(target->tmp_header_xbox_path, header, (unsigned int)sizeof(game_state_header)) != 0) {
        saved_game_files_delete_xbox_path_if_exists(target->tmp_header_xbox_path);
        saved_game_files_delete_xbox_path_if_exists(target->tmp_state_xbox_path);
        return false;
    }

#if !defined(_XBOX) || defined(__clang__)
    const bool preserve = saved_game_files_xbox_path_exists(target->state_xbox_path)
        && saved_game_files_xbox_path_exists(target->header_xbox_path);
    if (preserve && port_storage_rename_replace(target->state_xbox_path, previous) != 0)
        return false;
    if (port_storage_rename_replace(target->tmp_state_xbox_path, target->state_xbox_path) != 0 ||
        port_storage_rename_replace(target->tmp_header_xbox_path, target->header_xbox_path) != 0) {
        if (preserve && port_storage_rename_replace(previous, target->state_xbox_path) != 0)
            return false;
        saved_game_files_delete_xbox_path_if_exists(target->tmp_header_xbox_path);
        saved_game_files_delete_xbox_path_if_exists(target->tmp_state_xbox_path);
        return false;
    }
    if (preserve)
        saved_game_files_delete_xbox_path_if_exists(previous);
#else
    if (port_storage_rename_replace(target->tmp_state_xbox_path, target->state_xbox_path) != 0) {
        saved_game_files_delete_xbox_path_if_exists(target->tmp_header_xbox_path);
        saved_game_files_delete_xbox_path_if_exists(target->tmp_state_xbox_path);
        return false;
    }
    if (port_storage_rename_replace(target->tmp_header_xbox_path, target->header_xbox_path) != 0) {
        saved_game_files_delete_xbox_path_if_exists(target->tmp_header_xbox_path);
        return false;
    }
#endif
    return true;
}

static long saved_game_files_collect_autosave_targets(
    const game_state_header *header,
    s_saved_game_async_autosave_target (&targets)[4],
    long *out_valid_players)
{
    if (out_valid_players)
        *out_valid_players = 0;
    if (!header || !game_state_header_valid_for_saving(header))
        return 0;

    const long max_coop_players = saved_game_files_get_max_coop_players();
    const long valid_players = saved_game_files_count_game_options_players(&header->options);
    if (valid_players < 1 || valid_players > max_coop_players)
        return 0;
    if (out_valid_players)
        *out_valid_players = valid_players;

    const char *header_name = 0;
    const char *state_name = 0;
    const char *tmp_header_name = 0;
    const char *tmp_state_name = 0;
    const char *legacy_tmp_header_name = 0;
    const char *legacy_tmp_state_name = 0;
    saved_game_files_get_slot_file_names(
        valid_players, &header_name, &state_name,
        &tmp_header_name, &tmp_state_name,
        &legacy_tmp_header_name, &legacy_tmp_state_name);

    long target_count = 0;
    for (long controller_index = 0; controller_index < k_number_of_controllers; ++controller_index) {
        if (!saved_game_files_controller_can_persist(controller_index))
            continue;

        c_controller_interface *controller = &controller_globals().controller[controller_index];
        s_player_identifier identifier_storage;
        const s_player_identifier *identifier = ((c_controller_interface *)controller)->get_player_identifier(&identifier_storage);
        bool matches = false;
        for (unsigned long player_index = 0; player_index < 16; ++player_index) {
            const game_player_options *player = &header->options.players[player_index];
            if (player->valid && memcmp(&player->player_identifier, identifier, sizeof(s_player_identifier)) == 0) {
                matches = true;
                break;
            }
        }
        if (!matches)
            continue;

        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
        long content_item = saved_game_files_get_personal_storage_content_item((e_controller_index)controller_index, true);
        if (content_item != -1 && content_catalogue_content_item_mount(catalogue, content_item, true)) {
            char container_root[256];
            if (content_catalogue_content_item_get_directory_file_path(catalogue, content_item, container_root, sizeof(container_root), 1)) {
                s_saved_game_async_autosave_target &target = targets[target_count];
                target.controller_index = controller_index;
                target.content_item = content_item;
                target.player_count = valid_players;
                target.succeeded = false;
                if (saved_game_files_build_xbox_path(container_root, tmp_header_name, target.tmp_header_xbox_path) &&
                    saved_game_files_build_xbox_path(container_root, tmp_state_name, target.tmp_state_xbox_path) &&
                    saved_game_files_build_xbox_path(container_root, header_name, target.header_xbox_path) &&
                    saved_game_files_build_xbox_path(container_root, state_name, target.state_xbox_path) &&
                    saved_game_files_build_xbox_path(container_root, legacy_tmp_header_name, target.legacy_tmp_header_xbox_path) &&
                    saved_game_files_build_xbox_path(container_root, legacy_tmp_state_name, target.legacy_tmp_state_xbox_path))
                {
                    ++target_count;
                }
            }
        }
    }
    return target_count;
}

static void saved_game_files_finalize_autosave_targets(
    const s_saved_game_async_autosave_target *targets,
    long target_count,
    long valid_players)
{
    const __int64 played_time = _time64(0);
    const long cooperative = valid_players > 1 ? _campaign_game_mode_coop : _campaign_game_mode_solo;
    for (long index = 0; index < target_count; ++index) {
        const s_saved_game_async_autosave_target &target = targets[index];
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[target.controller_index];
        if (target.succeeded) {
            content_catalogue_content_item_flush(catalogue, target.content_item, true);
            if (saved_game_files_controller_can_persist(target.controller_index)) {
                c_controller_interface *controller = &controller_globals().controller[target.controller_index];
                c_player_profile_interface *profile = controller->get_player_profile_interface();
                if (profile) {
                    profile->set_last_campaign_played_time((e_campaign_game_mode)cooperative, played_time, false);
                }
            }
        } else {
            char container_root[256];
            if (!saved_game_files_xbox_path_exists(target.header_xbox_path) &&
                (!content_catalogue_content_item_get_directory_file_path(catalogue, target.content_item, container_root, sizeof(container_root), 1) ||
                 !saved_game_files_container_has_any_save((e_controller_index)target.controller_index, container_root)))
            {
                content_catalogue_content_item_unmount(catalogue, target.content_item, true);
                content_catalogue_content_item_delete(catalogue, target.content_item, true);
            }
        }
    }
    if (target_count > 0)
        ++g_saved_game_personal_storage_generation;
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" void game_state_drain_prepared_checkpoint();
#endif

static e_async_completion saved_game_files_commit_async_autosave_callback(s_async_task *)
{
    const void *buffer = g_saved_game_async_autosave_state.buffer;
    const game_state_header *header = (const game_state_header *)buffer;
    if (buffer != 0) {
        for (long index = 0; index < g_saved_game_async_autosave_state.target_count; ++index) {
            s_saved_game_async_autosave_target &target = g_saved_game_async_autosave_state.targets[index];
            target.succeeded = saved_game_files_write_atomic_target(&target, header, buffer);
        }
    }
    // The async worker publishes completion after this callback returns.
    // Publishing here too could signal a later save using the same flag.
#if defined(_XBOX) && !defined(__clang__)
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.done.value, 1);
#endif
    return _async_completion_done;
}

extern "C" void saved_game_files_wait_for_async_autosave(long controller_index)
{
    if (!saved_game_files_is_async_autosave_busy_for_controller(controller_index))
        return;

#if !defined(_XBOX) || defined(__clang__)
    if (!g_saved_game_async_autosave_state.in_flight.peek()) {
        game_state_drain_prepared_checkpoint();
        if (!saved_game_files_is_async_autosave_busy_for_controller(controller_index))
            return;
    }
#endif
    if (g_saved_game_async_autosave_state.in_flight.peek() != 0) {
        while (g_saved_game_async_autosave_state.done.peek() == 0)
            SwitchToThread();
        saved_game_files_finish_async_autosave();
    } else {
        saved_game_files_cancel_async_autosave();
    }
}

extern "C" void saved_game_files_prepare_async_autosave(const game_state_header *header)
{
    saved_game_files_wait_for_async_autosave(-1);
    g_saved_game_async_autosave_state.buffer = 0;
    g_saved_game_async_autosave_state.valid_players = 0;
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.in_flight.value, 0);
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.done.value, 0);
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.finalized.value, 0);

    long valid_players = 0;
    long target_count = saved_game_files_collect_autosave_targets(
        header, g_saved_game_async_autosave_state.targets, &valid_players);
    g_saved_game_async_autosave_state.valid_players = valid_players;
    g_saved_game_async_autosave_state.target_count = target_count;
}

extern "C" bool saved_game_files_has_prepared_async_autosave(void)
{
    return g_saved_game_async_autosave_state.target_count > 0 ||
        g_saved_game_async_autosave_state.in_flight.peek() != 0;
}

extern "C" void saved_game_files_cancel_async_autosave(void)
{
    if (g_saved_game_async_autosave_state.in_flight.peek() != 0) {
        saved_game_files_wait_for_async_autosave(-1);
        return;
    }
    g_saved_game_async_autosave_state.target_count = 0;
    g_saved_game_async_autosave_state.valid_players = 0;
    g_saved_game_async_autosave_state.buffer = 0;
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.done.value, 0);
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.finalized.value, 0);
}

extern "C" bool saved_game_files_start_async_autosave_commit(const void *hashed_buffer)
{
    if (g_saved_game_async_autosave_state.target_count <= 0 || hashed_buffer == 0) {
        saved_game_files_cancel_async_autosave();
        return false;
    }
    g_saved_game_async_autosave_state.buffer = hashed_buffer;
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.done.value, 0);
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.finalized.value, 0);
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.in_flight.value, 1);

    s_async_task task;
    memset(&task, 0, sizeof(task));
    long task_id = ::async_task_add_ex(_async_priority_important_non_blocking, &task, _async_category_saved_games,
        saved_game_files_commit_async_autosave_callback, &g_saved_game_async_autosave_state.done, true);
    if (task_id == -1) {
        saved_game_files_commit_async_autosave_callback(&task);
#if !defined(_XBOX) || defined(__clang__)
        _InterlockedExchange(&g_saved_game_async_autosave_state.done.value, 1);
#endif
        saved_game_files_finish_async_autosave();
        return false;
    }
    return true;
}

extern "C" bool saved_game_files_is_async_autosave_commit_done(void)
{
    long done = g_saved_game_async_autosave_state.done.value;
    __lwsync();
    return done != 0;
}

extern "C" void saved_game_files_finish_async_autosave(void)
{
    if (_InterlockedCompareExchange(&g_saved_game_async_autosave_state.finalized.value, 1, 0) == 0) {
        if (g_saved_game_async_autosave_state.target_count > 0) {
            saved_game_files_finalize_autosave_targets(
                g_saved_game_async_autosave_state.targets,
                g_saved_game_async_autosave_state.target_count,
                g_saved_game_async_autosave_state.valid_players);
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    else {
        return;
    }
#endif
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.in_flight.value, 0);
    g_saved_game_async_autosave_state.target_count = 0;
    g_saved_game_async_autosave_state.valid_players = 0;
    g_saved_game_async_autosave_state.buffer = 0;
    // Catalogue disposal may get here before the state-5 poll. Keep done
    // and finalized latched until prepare starts a new checkpoint.
#if defined(_XBOX) && !defined(__clang__)
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.done.value, 0);
    __lwsync();
    _InterlockedExchange(&g_saved_game_async_autosave_state.finalized.value, 0);
#endif
}

extern "C" void saved_game_files_delete_personal_storage_for_player_count(long controller_index, long player_count)
{
    const long max_coop_players = saved_game_files_get_max_coop_players();
    if ((unsigned long)controller_index >= k_number_of_controllers || player_count < 1 || player_count > max_coop_players)
        return;
    saved_game_files_wait_for_async_autosave(controller_index);
    if (!saved_game_files_controller_can_persist(controller_index))
        return;

    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    long content_item = saved_game_files_get_personal_storage_content_item((e_controller_index)controller_index, false);
    if (content_item != -1 && content_catalogue_content_item_mount(catalogue, content_item, true)) {
        char container_root[256];
        if (content_catalogue_content_item_get_directory_file_path(catalogue, content_item, container_root, sizeof(container_root), 1)) {
            const char *header_name = 0;
            const char *state_name = 0;
            saved_game_files_get_slot_file_names(player_count, &header_name, &state_name, 0, 0, 0, 0);
            char header_path[256];
            char state_path[256];
            if (saved_game_files_build_xbox_path(container_root, header_name, header_path))
                saved_game_files_delete_xbox_path_if_exists(header_path);
            if (saved_game_files_build_xbox_path(container_root, state_name, state_path)) {
#if !defined(_XBOX) || defined(__clang__)
                char previous[256];
                if (saved_game_files_build_xbox_path(state_path, ".previous", previous))
                    saved_game_files_delete_xbox_path_if_exists(previous);
#endif
                saved_game_files_delete_xbox_path_if_exists(state_path);
            }
            saved_game_files_cleanup_slot_temps(container_root, player_count);

            if (!saved_game_files_container_has_any_save((e_controller_index)controller_index, container_root)) {
                saved_game_files_remove_corrupt_content_item(controller_index, content_item);
            } else {
                content_catalogue_content_item_flush(catalogue, content_item, true);
                ++g_saved_game_personal_storage_generation;
            }
        }
    }
}

extern "C" void saved_game_files_delete_campaign_session_saved_game_state(const game_options *options)
{
    if (!options || options->game_mode != _game_mode_campaign || options->game_playback)
        return;
    const long max_coop_players = saved_game_files_get_max_coop_players();
    const long session_player_count = saved_game_files_count_game_options_players(options);
    if (session_player_count < 1 || session_player_count > max_coop_players)
        return;

    for (long controller_index = 0; controller_index < k_number_of_controllers; ++controller_index) {
        if (!saved_game_files_controller_can_persist(controller_index))
            continue;
        c_controller_interface *controller = &controller_globals().controller[controller_index];
        s_player_identifier identifier_storage;
        const s_player_identifier *identifier = ((c_controller_interface *)controller)->get_player_identifier(&identifier_storage);
        bool matches = false;
        for (long player_index = 0; player_index < 16; ++player_index) {
            const game_player_options *player = &options->players[player_index];
            if (player->valid && memcmp(&player->player_identifier, identifier, sizeof(s_player_identifier)) == 0) {
                matches = true;
                break;
            }
        }
        if (matches)
            saved_game_files_delete_personal_storage_for_player_count(controller_index, session_player_count);
    }
}

static bool saved_game_files_get_game_state_options_for_player_count(
    e_controller_index controller_index,
    long player_count,
    void *buffer,
    long buffer_size)
{
    const long max_coop_players = saved_game_files_get_max_coop_players();
    if ((unsigned long)controller_index >= k_number_of_controllers || player_count < 1 || player_count > max_coop_players ||
        !buffer || buffer_size < (long)sizeof(game_state_header))
    {
        return false;
    }
    if (!saved_game_files_controller_can_persist((long)controller_index))
        return false;

    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    long content_item = saved_game_files_get_personal_storage_content_item(controller_index, false);
    if (content_item == -1 || !content_catalogue_content_item_mount(catalogue, content_item, true))
        return false;

    char container_root[256];
    if (!content_catalogue_content_item_get_directory_file_path(catalogue, content_item, container_root, sizeof(container_root), 1))
        return false;

    if (!saved_game_files_is_async_autosave_busy_for_controller((long)controller_index)) {
#if !defined(_XBOX) || defined(__clang__)
        if (!saved_game_files_recover_slot(container_root, player_count))
            return false;
#endif
        saved_game_files_cleanup_slot_temps(container_root, player_count);
    }

    const char *header_name = 0;
    const char *state_name = 0;
    saved_game_files_get_slot_file_names(player_count, &header_name, &state_name, 0, 0, 0, 0);

    char header_path[256];
    char state_path[256];
    if (!saved_game_files_build_xbox_path(container_root, header_name, header_path) ||
        !saved_game_files_build_xbox_path(container_root, state_name, state_path))
    {
        return false;
    }

    s_file_reference header_file;
    s_file_reference state_file;
    file_reference_create_from_path(&header_file, header_path, false);
    file_reference_create_from_path(&state_file, state_path, false);
    if (!file_exists(&header_file) || !file_exists(&state_file))
        return false;

    bool result = false;
    unsigned long open_error = 0;
    if (file_open(&header_file, FLAG(_permission_read_bit), &open_error)) {
        result = file_read(&header_file, sizeof(game_state_header), false, buffer);
        file_close(&header_file);
        if (result && !game_state_header_valid_for_saving((const game_state_header *)buffer))
            result = false;
#if !defined(_XBOX) || defined(__clang__)
        // PC: the load refuses a save from an incompatible version, so do not offer it either.
        if (result && !game_state_header_valid((game_state_header *)buffer))
            result = false;
#endif
    }
    return result;
}

extern "C" bool saved_game_files_read_game_options_for_player_count(
    e_controller_index controller_index,
    long player_count,
    game_options *options)
{
    const long max_coop_players = saved_game_files_get_max_coop_players();
    if (!options || player_count < 1 || player_count > max_coop_players)
        return false;
    game_state_header header;
    if (!saved_game_files_get_game_state_options_for_player_count(
            controller_index, player_count, &header, (long)sizeof(header)))
    {
        return false;
    }
    if (header.options.game_mode != _game_mode_campaign || header.options.game_playback)
        return false;
    if (saved_game_files_count_game_options_players(&header.options) != player_count)
        return false;
    memcpy(options, &header.options, sizeof(*options));
    return true;
}

// @address 0x1f7a90 saved_game_files_get_saved_game_state_header_blocking
bool saved_game_files_get_saved_game_state_header_blocking(e_controller_index controller_index, void *header, long game_state_header_size)
{
    long player_count = saved_game_files_get_active_player_count();
    if (player_count < 1)
        return false;
    return saved_game_files_get_game_state_options_for_player_count(
        controller_index, player_count, header, game_state_header_size);
}
// @address 0x1f7bc0 ?saved_game_files_get_saved_game_state_header@@YA_NW4e_controller_index@@PAUgame_state_header@@J@Z
bool saved_game_files_get_saved_game_state_header(e_controller_index controller_index, game_state_header *header, long header_size)
{
    const long max_coop_players = saved_game_files_get_max_coop_players();
    if ((unsigned long)controller_index >= k_number_of_controllers || !header || header_size < 0x7e0000)
        return false;
    saved_game_files_wait_for_async_autosave((long)controller_index);
    long player_count = saved_game_files_get_active_player_count();
    if (player_count < 1 || player_count > max_coop_players)
        return false;
    if (!saved_game_files_controller_can_persist((long)controller_index))
        return false;

    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    long content_item = saved_game_files_get_personal_storage_content_item(controller_index, false);
    if (content_item == -1 || !content_catalogue_content_item_mount(catalogue, content_item, true))
        return false;

    char container_root[256];
    if (!content_catalogue_content_item_get_directory_file_path(catalogue, content_item, container_root, sizeof(container_root), 1))
        return false;

#if !defined(_XBOX) || defined(__clang__)
    if (!saved_game_files_recover_slot(container_root, player_count))
        return false;
#endif
    saved_game_files_cleanup_slot_temps(container_root, player_count);

    const char *header_name = 0;
    const char *state_name = 0;
    saved_game_files_get_slot_file_names(player_count, &header_name, &state_name, 0, 0, 0, 0);

    char header_path[256];
    char state_path[256];
    if (!saved_game_files_build_xbox_path(container_root, header_name, header_path) ||
        !saved_game_files_build_xbox_path(container_root, state_name, state_path))
    {
        return false;
    }

    s_file_reference header_file;
    s_file_reference state_file;
    file_reference_create_from_path(&header_file, header_path, false);
    file_reference_create_from_path(&state_file, state_path, false);
    if (!file_exists(&header_file) || !file_exists(&state_file))
        return false;

    bool result = false;
    unsigned long open_error = 0;
    if (file_open(&state_file, FLAG(_permission_read_bit), &open_error)) {
        result = file_read(&state_file, 0x7e0000, false, header);
        file_close(&state_file);
    }
    return result;
}


// @address 0x1f7ce8 ?saved_game_files_write_saved_game_state@@YAXPBUgame_state_header@@JPBXJ@Z
void saved_game_files_write_saved_game_state(const game_state_header *header, long header_size, const void *buffer, long buffer_size)
{
    (void)header_size;
#if !defined(_XBOX) || defined(__clang__)
    saved_game_files_try_write_checkpoint(header, buffer, buffer_size);
}

extern "C" bool saved_game_files_try_write_checkpoint(const game_state_header *header, const void *buffer, long buffer_size)
{
    if (!header || !buffer || buffer_size < 0x7e0000)
        return false;
#else
    if (!header || !buffer || buffer_size < 0x7e0000)
        return;
#endif
    saved_game_files_wait_for_async_autosave(-1);
    s_saved_game_async_autosave_target local_targets[4];
    long valid_players = 0;
    long target_count = saved_game_files_collect_autosave_targets(header, local_targets, &valid_players);
    for (long index = 0; index < target_count; ++index)
        local_targets[index].succeeded = saved_game_files_write_atomic_target(&local_targets[index], header, buffer);
    saved_game_files_finalize_autosave_targets(local_targets, target_count, valid_players);
#if !defined(_XBOX) || defined(__clang__)
    for (long index = 0; index < target_count; ++index)
        if (!local_targets[index].succeeded)
            return false;
    return target_count > 0;
#endif
}
#if !defined(_XBOX) || defined(__clang__)
static_assert(offsetof(s_blffile_map_variant, end_of_file) == 0xe1d8, "Forge BLF footer");
static_assert(offsetof(c_map_variant, m_variant_scenario_bounds) == 0x104, "Forge world bounds");
static_assert(offsetof(s_variant_object_datum, multiplayer_game_object_properties) == 0x3c, "Forge object properties");
static_assert(offsetof(c_map_variant, m_object_type_start_index) == 0xd330, "Forge object type indices");
static_assert(offsetof(c_map_variant, quotas) == 0xd34c, "Forge quotas");
static_assert(offsetof(c_map_variant, m_gamestate_indices) == 0xdf4c, "Forge simulation indices");

// Use the normal async lifetime and completion signals. Only saved maps need
// exact-length reads and unpadded, atomic writes through _eof.
struct s_forge_map_io {
    char path[256];
    void *buffer;
    unsigned long size;
    bool writing;
    c_synchronized_long *completion;
};
static_assert(sizeof(s_forge_map_io) <= sizeof(s_async_task), "Forge async task");

static e_async_completion saved_game_forge_io_callback(s_async_task *task)
{
    const s_forge_map_io *io = (const s_forge_map_io *)task;
    int success = io->writing ? port_forge_write(io->path, io->buffer, io->size)
                              : port_forge_read(io->path, io->buffer, io->size);
    if (io->completion)
        io->completion->set(success);
    return _async_completion_done;
}

static long saved_game_forge_io(const char *path, void *buffer, unsigned long size, bool writing,
    c_synchronized_long *completion, c_synchronized_long *done)
{
    if (completion)
        completion->set(0);
    if (size != sizeof(s_blffile_map_variant))
        return -1;
    s_async_task task;
    memset(&task, 0, sizeof(task));
    s_forge_map_io *io = (s_forge_map_io *)&task;
    csstrnzcpy(io->path, path, sizeof(io->path));
    io->buffer = buffer;
    io->size = size;
    io->writing = writing;
    io->completion = completion;
    return async_task_add_ex(_async_priority_important_non_blocking, &task, _async_category_saved_games,
        saved_game_forge_io_callback, done, true);
}
#endif

// @address 0x1f80b0 saved_game_files_read
extern "C" long saved_game_files_read(long controller_index, long content_item_index, void *buffer, unsigned long buffer_size,
    c_synchronized_long *success, c_synchronized_long *done)
{
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    long result = -1;
    char path[264];
    if (content_catalogue_content_item_mount(catalogue, content_item_index, true)) {
        if (saved_game_files_get_content_item_file_path(controller_index, content_item_index, path, 256)) {
#if !defined(_XBOX) || defined(__clang__)
            if (content_catalogue_content_item_get_game_content_type(catalogue, content_item_index) == _game_content_map_variant)
                return saved_game_forge_io(path, buffer, buffer_size, false, success, done);
#endif
            result = async_read_entire_file(path, buffer, buffer_size, 0, _async_category_saved_games, _async_priority_important_non_blocking, success, done);
        } else {
            content_catalogue_content_item_unmount(catalogue, content_item_index, true);
        }
    }
    return result;
}
// @address 0x1f8170 saved_game_files_write
extern "C" long saved_game_files_write(long controller_index, long content_item_index, long game_file_type, const void *buffer,
    unsigned long buffer_size, c_synchronized_long *success, void *done)
{
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    long result = -1;
    char path[264];
    if (content_catalogue_content_item_mount(catalogue, content_item_index, true)) {
        if (!saved_game_files_get_content_item_file_path(controller_index, content_item_index, path, 256) ||
            !content_catalogue_content_item_set_saved_game_metadata(catalogue, content_item_index, &((const s_blffile_saved_game_file *)buffer)->get_metadata()) ||
            (result =
#if !defined(_XBOX) || defined(__clang__)
                game_file_type == _saved_game_map_variant ?
                saved_game_forge_io(path, (void *)buffer, buffer_size, true, success, (c_synchronized_long *)done) :
#endif
                async_write_buffer_to_file(path, buffer, buffer_size, _async_category_none, _async_priority_very_important_non_blocking, (void *)5, success, done)) == -1) {
            content_catalogue_content_item_unmount(catalogue, content_item_index, true);
        }
    }
    return result;
}
// @address 0x1fa958 saved_game_files_update_metadata_callback
extern "C" e_async_completion saved_game_files_update_metadata_callback(s_async_task *task)
{
    s_bitmap_load_task *bitmap_task = (s_bitmap_load_task *)task;
    int result = 0;
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[bitmap_task->catalogue_index];
    if (content_catalogue_has_storage_device(catalogue)) {
        e_game_content_type content_type = content_catalogue_content_item_get_game_content_type(catalogue, bitmap_task->content_item_index);
        if ((unsigned int)game_content_type_to_saved_game_file_type(content_type) <= _saved_game_screen_shot) {
            s_file_reference file;
            if (content_catalogue_content_item_get_game_file_reference(catalogue,
                    bitmap_task->content_item_index, (s_file_reference *)&file))
            {
                if (content_catalogue_content_item_mount(catalogue, bitmap_task->content_item_index, true)) {
                    s_saved_game_item_metadata metadata;
                    unsigned __int64 identifier;
                    memset(&metadata, 0, sizeof(metadata));
                    if (saved_game_read_metadata_from_file(&file, &metadata)) {
                        const wchar_t *name = bitmap_task->name;
                        if (name != 0) {
                            memset(metadata.display_name, 0, sizeof(metadata.display_name));
                            saved_game_files_delete_ustrnzcpy((unsigned short *)metadata.display_name, (const unsigned short *)name, 16);
                        }
                        const wchar_t *author = bitmap_task->description;
                        if (author != 0) {
                            memset(metadata.description, 0, sizeof(metadata.description));
                            wchar_string_to_utf8_string(author, metadata.description, sizeof(metadata.description), 0);
                        }
                        XNetRandom((unsigned char *)&identifier, sizeof(identifier));
                        metadata.unique_id = identifier;
                        metadata.date = _time64(0);
                        if (content_catalogue_content_item_set_saved_game_metadata(catalogue, bitmap_task->content_item_index, &metadata))
                            result = ((int (*)(s_file_reference *, const s_saved_game_item_metadata *, int,
                                int))saved_game_write_metadata_to_file)(&file, &metadata, content_type, 1);
                    }
                    content_catalogue_content_item_unmount(catalogue, bitmap_task->content_item_index, true);
                }
            }
        }
    }
    return (e_async_completion)((long (*)(int, long, volatile long *, volatile long *))saved_games_async_work_slice_finish)(
        result, 1, &bitmap_task->completion->value, &bitmap_task->done->value);
}
// @address 0x1fa6f8 saved_game_files_create_callback
extern "C" e_async_completion saved_game_files_create_callback(s_async_task *task)
{
    s_saved_game_delete_task *create_task = (s_saved_game_delete_task *)task;
    bool success = false;
    e_game_content_type content_type = saved_game_files_file_type_to_content_type((e_saved_game_file_type)create_task->file_type);
    if (content_type != _game_content_type_unknown) {
        const char *file_name = (const char *)::saved_game_files_get_saved_game_file_name((e_saved_game_file_type)create_task->file_type);
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[create_task->controller_index];
        s_file_reference file;
        long content_item_index;
        if (saved_game_files_create_saved_game_file_reference(create_task->controller_index, content_type, (const wchar_t *)create_task->space_for_filepath, file_name,
            &file, &content_item_index) &&
            content_item_index != -1 && content_catalogue_content_item_mount(catalogue, content_item_index, true)) {
            if (::file_create(&file))
                success = true;
            content_catalogue_content_item_unmount(catalogue, content_item_index, true);
            if (success)
                create_task->status->set(content_item_index);
            else
                content_catalogue_content_item_delete(catalogue, content_item_index, true);
        }
    }
    return (e_async_completion)saved_games_async_work_slice_finish(success, 1, &create_task->success->value, &create_task->done->value);
}
// @address 0x239e20 autosave_queue_copy_to_content_item_callback
extern "C" e_async_completion autosave_queue_copy_to_content_item_callback(s_saved_game_file_copy_task *task)
{
    bool success = false;
    long controller_index = task->controller_index;
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    bool footer_written = false;
    if (content_catalogue_has_storage_device(catalogue)) {
        if (content_catalogue_has_pending_tasks(catalogue)) {
            success = true;
        } else {
            if (task->state == _copy_file_task_state_create_src) {
                s_saved_game_item_metadata *metadata = task->metadata;
                long file_type = metadata->file_type;
                e_game_content_type content_type = saved_game_file_type_to_game_content_type((e_saved_game_file_type)file_type);
                if ((unsigned long)content_type <= (unsigned long)_game_content_saved_screen_shot) {
                    const char *file_name = (const char *)::saved_game_files_get_saved_game_file_name((e_saved_game_file_type)metadata->file_type);
                    saved_game_files_uniquify_name(controller_index, file_type, metadata->display_name, 16);
                    if (saved_game_files_create_saved_game_file_reference(task->controller_index, content_type, task->metadata->display_name, file_name,
                        task->destination, &task->content_item_index) &&
                        task->content_item_index != -1) {
                        success = true;
                        task->state = _copy_file_task_state_create_dst;
                    }
                }
            } else if (task->state == _copy_file_task_state_create_dst) {
                if (content_catalogue_content_item_mount(catalogue, task->content_item_index, false)) {
                    success = true;
                    task->state = _copy_file_task_state_read;
                }
#if !defined(_XBOX) || defined(__clang__)
            } else if (task->state == _copy_file_task_state_read && task->metadata->file_type == _saved_game_map_variant) {
                // My Files can copy a native recent map or a loose Xbox map.
                // The generic chunk copier reads and writes native headers.
                char source[256], destination[256];
                file_location_get_full_path(task->source->location, task->source->path, source, sizeof(source));
                file_location_get_full_path(task->destination->location, task->destination->path, destination, sizeof(destination));
                success = saved_game_metadata_is_valid(task->metadata) &&
                    port_forge_rewrite(source, destination, task->metadata) &&
                    content_catalogue_content_item_set_saved_game_metadata(catalogue, task->content_item_index, task->metadata);
                footer_written = success;
#endif
            } else if (task->state == _copy_file_task_state_read) {
                unsigned long open_error;
                if (::file_create(task->destination) &&
                    file_open(task->destination, FLAG(_permission_write_bit), &open_error) &&
                    file_open(task->source, FLAG(_permission_read_bit), &open_error) &&
                    file_get_size(task->source, &task->file_size)) {
                    success = true;
                    task->state = _copy_file_task_state_write;
                }
            } else if (task->state == _copy_file_task_state_write) {
                s_blf_header file_header;
                if ((unsigned long)(task->file_size - task->source->position) >= 12 &&
                    file_read(task->source, sizeof(file_header), true, &file_header)) {
                    if (file_header.chunk_type == '_eof' && file_header.version_major == 1) {
                        success = true;
                        task->state = _copy_file_task_close;
                    } else if (file_header.chunk_type == 'chdr' && file_header.version_major == 9) {
                        s_blf_chunk_content_header content_header;
                        memset(&content_header, 0, sizeof(content_header));
                        memcpy(&content_header, &file_header, sizeof(file_header));
                        if ((unsigned long)file_header.chunk_size >= sizeof(content_header) &&
                            file_read(task->source, sizeof(content_header) - sizeof(file_header), true,
                                (char *)&content_header + sizeof(file_header))) {
                            memset(content_header.metadata.display_name, 0, sizeof(content_header.metadata.display_name));
                            saved_game_files_ustrncpy(content_header.metadata.display_name, task->metadata->display_name, 16);
                            content_catalogue_content_item_set_saved_game_metadata(catalogue, task->content_item_index, &content_header.metadata);
                            if (file_write(task->destination, sizeof(content_header), &content_header))
                                success = true;
                        }
                    } else {
                        if (file_write(task->destination, sizeof(file_header), &file_header)) {
                            success = true;
                            long remaining = file_header.chunk_size - sizeof(file_header);
                            if (remaining > 0) {
                                char copy_buffer[0x2000];
                                while (remaining > 0) {
                                    long chunk_size = remaining < sizeof(copy_buffer) ? remaining : sizeof(copy_buffer);
                                    if ((unsigned long)(task->file_size - task->source->position) < (unsigned long)chunk_size ||
                                        !file_read(task->source, chunk_size, true, copy_buffer) ||
                                        !file_write(task->destination, chunk_size, copy_buffer)) {
                                        success = false;
                                        break;
                                    }
                                    remaining -= chunk_size;
                                }
                            }
                        }
                    }
                }
            } else if (task->state == _copy_file_task_close) {
                s_blf_chunk_end_of_file footer;
                footer.initialize();
                footer.total_file_size = file_get_eof(task->destination);
                if (file_write(task->destination, sizeof(footer), &footer)) {
                    success = true;
                    footer_written = true;
                }
                if (!file_close(task->destination))
                    success = false;
                if (!file_close(task->source))
                    success = false;
            }
            if (footer_written || !success) {
                if (task->content_item_index != -1) {
                    content_catalogue_content_item_unmount(catalogue, task->content_item_index, true);
                    if (!success)
                        content_catalogue_content_item_delete(catalogue, task->content_item_index, true);
                }
            }
        }
    }
    task->completion->set(success && footer_written);
    return (e_async_completion)(footer_written || !success);
}

// @address 0x296040 ?content_catalogue_content_item_set_saved_game_metadata@@YA_NPBVc_content_catalogue@@JPBUs_saved_game_item_metadata@@@Z
bool content_catalogue_content_item_set_saved_game_metadata(const c_content_catalogue *catalogue, long content_item_index,
    const s_saved_game_item_metadata *metadata)
{
    bool result = false;
    if (saved_game_metadata_is_valid(metadata)) {
        c_saved_game_scope_lock lock;
        if (content_catalogue_has_storage_device(catalogue)) {
            s_content_item *item = content_catalogue_content_item_try_and_get_absolute(catalogue, content_item_index);
            if (item) {
                s_saved_game_item_metadata *item_metadata = &item->metadata;
                memcpy(item_metadata, metadata, sizeof(*metadata));
                item->flags.set_bit(s_content_item::_metadata_valid_bit, saved_game_metadata_is_valid(item_metadata));
                result = true;
            }
        }
    }
    return result;
}

// @address 0x296258 content_catalogue_content_item_get_game_file_path
extern "C" bool content_catalogue_content_item_get_game_file_path(const c_content_catalogue *catalogue, long content_item_index, char *out_file_path, long maximum_characters)
{
    bool result = false;
    out_file_path[0] = 0;
    c_saved_game_scope_lock lock;
    if (content_catalogue_has_storage_device(catalogue)) {
        s_content_item *item = content_catalogue_content_item_try_and_get_absolute(catalogue, content_item_index);
        if (item) {
            e_saved_game_file_type file_type = game_content_type_to_saved_game_file_type(item->game_content_type);
            if (file_type >= _saved_game_campaign && file_type <= _saved_game_screen_shot) {
                item->get_container_full_path(out_file_path, 256, true);
                csstrnzcat(out_file_path, (const char *)::saved_game_files_get_saved_game_file_name(file_type), 256);
            }
            result = out_file_path[0] != 0;
        }
    }
    return result;
}

// @address 0x7e3e50 c_player_marketplace::m_purchase_task
c_online_marketplace_purchase_task c_player_marketplace::m_purchase_task;

// ---- marketplace subscription status ----

// @address 0x4bb850 c_player_marketplace::update_subscription_get_details
long c_player_marketplace::update_subscription_get_details(c_controller_interface *controller, bool signed_in, long state)
{
    int completion_result = state;
    if (signed_in) {
        c_online_file_game_api_parser parser;
        do {
            {
                const char *data = 0;
                long size = 0;
                long data_result = m_downloader.get_data(&data, &size);
                if (data_result == _http_download_status_succeeded) {
                    if (data == 0) {
                        completion_result = _marketplace_state_none;
                        break;
                    }
                    parser.begin = (char *)data;
                    parser.next = (char *)data;
                    parser.size = size;
                } else if (data_result == _http_download_status_pending) {
                    completion_result = state;
                    break;
                } else {
                    completion_result = _marketplace_state_none;
                    break;
                }
            }
            {
                long previous_status = m_subscription_status;
                unsigned __int64 seconds = 0;
                c_static_wchar_string<256> status;
                bool valid = true;
                valid = valid && parser.read_string("Status: ", &status);
                if (valid) {
                    if (wcsncmp(status.get_string(), L"NeverSubscribed", 256) == 0)
                        m_subscription_status = _subscription_status_never_subscribed;
                    else if (wcsncmp(status.get_string(), L"Subscribed", 256) == 0)
                        m_subscription_status = _subscription_status_subscribed;
                    else if (wcsncmp(status.get_string(), L"SubscribedRenew", 256) == 0)
                        m_subscription_status = _subscription_status_subscribed_renew;
                    else if (wcsncmp(status.get_string(), L"Expired", 256) == 0)
                        m_subscription_status = _subscription_status_expired;
                    else {
                        valid = false;
                        m_subscription_status = _subscription_status_none;
                    }
                }
                valid = valid && parser.read_qword("NextOfferID: ", &m_subscription_next_offer_id);
                valid = valid && parser.read_string("HQButton: ", &m_subscription_message[_message_type_headquarters_button]);
                valid = valid && parser.read_string("HQMessage: ", &m_subscription_message[_message_type_headquarters_message]);
                valid = valid && parser.read_string("FileShareButton: ", &m_subscription_message[_message_type_file_share_button]);
                valid = valid && parser.read_string("FileShareMessage: ", &m_subscription_message[_message_type_file_share_message]);
                valid = valid && parser.read_string("FileShareHelp: ", &m_subscription_message[_message_type_file_share_help]);
                valid = valid && parser.read_string("JustSubscribedMessage: ", &m_subscription_message[_message_type_just_subscribed_message]);
                valid = valid && parser.read_string("CurrentlySubscribedMessage: ", &m_subscription_message[_message_type_currently_subscribed_message]);
                valid = valid && parser.read_string("OverQuotaMessage: ", &m_subscription_message[_message_type_over_quota_message]);
                valid = valid && parser.read_qword("SubscriptionSecondsPast19700101: ", &seconds);
                valid = valid && parser.read_long("SubscriptionHash: ", &m_subscription_hash);
                m_subscription_expiration_time = seconds;
                m_subscription_info_valid = valid;
                completion_result = _marketplace_state_none;
                m_subscription_details_cookie++;
                if ((previous_status == _subscription_status_never_subscribed || previous_status == _subscription_status_expired) && (m_subscription_status == _subscription_status_subscribed || m_subscription_status == _subscription_status_subscribed_renew)) {
                    if (m_subscription_message[_message_type_just_subscribed_message].length() > 0)
                        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__bnet_just_subscribed_custom_message, 0, m_subscription_message[_message_type_just_subscribed_message].get_string(),
                            m_controller_index, false, true);
                }
            }
        } while (false);
    } else {
        m_downloader.reset();
        m_subscription_info_valid = false;
        m_subscription_status = _subscription_status_none;
        memset(&m_subscription_info_checked, 0, sizeof(m_subscription_info_checked));
        completion_result = _marketplace_state_none;
    }
    return completion_result;
}
// @address 0x4bbc90 c_player_marketplace::update_assets_enumerate
long c_player_marketplace::update_assets_enumerate(c_controller_interface *controller, bool signed_in, long state)
{
    if (signed_in) {
        short task_state = m_enumerate_assets_task.get_task_state();
        if (task_state == _overlapped_task_state_succeeded) {
            for (long index = 0; index < m_enumerate_assets_task.m_result_count; index++) {
                if (m_enumerate_assets_task.m_results[index].quantity > 0) {
                    g_gui_error_manager.clear_error(_string_id_gui_alert__bnet_bought_subscription_wait_for_download, m_purchase_task.m_controller_index, 0);
                    m_asset_to_consume_valid = true;
                    m_asset_to_consume = m_enumerate_assets_task.m_results[index];
                    break;
                }
            }
            state = m_asset_to_consume_valid ? _marketplace_state_asset_consume_pre_updating_website : _marketplace_state_none;
        } else if (task_state == _overlapped_task_state_failed) {
            state = _marketplace_state_none;
        }
    } else {
        overlapped_task_terminate(&m_enumerate_assets_task);
        m_consumable_assets_checked = _task_state_none;
        state = _marketplace_state_none;
    }
    return state;
}

// @address 0x4bbf68 c_player_marketplace::show_purchase_ui
bool c_player_marketplace::show_purchase_ui(unsigned __int64 offer_id)
{
    bool result = false;
    if (!m_purchase_task.busy()) {
        m_purchase_task.initialize(m_controller_index, offer_id);
        result = overlapped_task_start_internal(&m_purchase_task, "..\\interface\\c_player_marketplace.cpp", 659);
        m_purchase_attempted_this_session = true;
    }
    return result;
}

// 0x1eb020
static __forceinline unsigned long saved_game_files_unique_name_length(const wchar_t *string, unsigned long maximum)
{
    unsigned long length = 0;
    while (length < maximum && string[length])
        length++;
    return length;
}

static __forceinline wchar_t *saved_game_files_unique_name_copy(wchar_t *dest, const wchar_t *src, long count)
{
    const wchar_t *s = src;
    for (long i = 0; i <= count - 1; i++) {
        wchar_t c = *s;
        dest[i] = c;
        if (c == 0)
            break;
        ++s;
    }
    dest[count - 1] = 0;
    return dest;
}


// @address 0x1fb4e8 saved_game_files_uniquify_name
extern "C" void saved_game_files_uniquify_name(long controller_index, long saved_game_file_type, wchar_t *name, unsigned long maximum_characters)
{
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
    unsigned long length = saved_game_files_unique_name_length(name, maximum_characters);
    if (content_catalogue_has_storage_device(catalogue)) {
        long content_type = (long)saved_game_file_type_to_game_content_type((e_saved_game_file_type)saved_game_file_type);
        if (!(unsigned char)content_catalogue_content_item_name_unique(catalogue, name, content_type)) {
            if (iswdigit(name[length - 1]) && iswdigit(name[length - 2]) && iswdigit(name[length - 3])) {
                unsigned long space_index = length - 4;
                if (name[space_index] == L' ') {
                    length = space_index;
                    name[space_index] = 0;
                }
            }

            wchar_t *suffix = length + 4 < maximum_characters ? &name[length] : &name[maximum_characters - 6];
            if (suffix < name)
                suffix = name;

            long first_number = g_saved_games_uniqify_seed[saved_game_file_type] < 1 ? 1 : g_saved_games_uniqify_seed[saved_game_file_type];
            long number = first_number;
            bool wrapped = false;
            while (true) {
                if (number > 999) {
                    number = 1;
                    wrapped = true;
                }
                if (number == first_number && wrapped)
                    break;

                wchar_t number_string[5];
                number_string[0] = L' ';
                number_string[1] = (wchar_t)(L'0' + number / 100);
                number_string[2] = (wchar_t)(L'0' + number % 100 / 10);
                number_string[3] = (wchar_t)(L'0' + number % 10);
                number_string[4] = 0;
                saved_game_files_unique_name_copy(suffix, number_string, 5);
                if ((unsigned char)content_catalogue_content_item_name_unique(catalogue, name, content_type))
                    break;
                number++;
            }

            if (g_saved_games_uniqify_seed[saved_game_file_type] != number) {
                g_saved_games_uniqify_seed[saved_game_file_type] = number;
                g_saved_games_uniqify_seed_dirty = true;
            }
        }
    }
}


static __forceinline bool saved_game_files_valid_handle(void *handle)
{
    return handle != 0 && handle != (void *)-1;
}

// @address 0x1fd8a8 async_perform_operation_between_files
// its one caller (0x1e9f60) passes the source path, the callback and the priority/category constants
extern "C" long async_perform_operation_between_files(const char *file_name_a, const char *file_name_b, long, long, long,
    long, long, long, long, long, s_async_task *task, void *file_operation_callback, c_synchronized_long *done,
    void **out_file_handle_a, void **out_file_handle_b)
{
    s_file_reference source;
    s_file_reference destination;
    unsigned long error;
    e_async_completion (*work_callback)(s_async_task *) = saved_game_files_copy_file_into_content_item_callback;
    *out_file_handle_a = 0;
    *out_file_handle_b = 0;
    long result = -1;
    bool created = false;

    file_reference_create_from_path(&source, "cache1:\\sf_snippet.film", false);
    file_reference_create_from_path(&destination, file_name_b, false);
    if (!file_exists(&destination)) {
        file_create_parent_directories_if_not_present(&destination);
        created = ::file_create(&destination);
    }
    if (file_open(&source, FLAG(_permission_read_bit), &error)) {
        if (file_open(&destination, FLAG(_permission_write_bit), &error)) {
            *out_file_handle_a = source.handle;
            if (*out_file_handle_a != 0) {
                *out_file_handle_b = destination.handle;
                if (*out_file_handle_b != 0) {
                    if (saved_game_files_valid_handle(*out_file_handle_a) && saved_game_files_valid_handle(*out_file_handle_b)) {
                        result = ::async_task_add_ex(_async_priority_blocking_generic, task, _async_category_saved_games, work_callback,
                            done, true);
                        if (result != -1)
                            return result;
                    }
                }
            }
            file_close(&destination);
        }
        file_close(&source);
    }
    if (created)
        file_delete(&destination);
    return result;
}

// @address 0x8e69a8 c_player_marketplace::x_active_count
long c_player_marketplace::x_active_count;


__forceinline long c_player_marketplace::update_asset_consume_pre_updating_website(long state)
{
    struct s_download_output { const char *data; long size; } output;
    output.data = 0;
    output.size = 0;

    long result = m_downloader.get_data(&output.data, &output.size);
    if (result == _http_download_status_succeeded)
        state = _marketplace_state_asset_consume;
    else if (result != _http_download_status_pending)
        state = _marketplace_state_none;
    return state;
}

__forceinline long c_player_marketplace::update_asset_consume(long state)
{
    // Bungie's own slip: this looks at the task that listed the assets, which finished long ago, not at m_consume_asset_task.
    short task_state = m_enumerate_assets_task.get_task_state();
    if (task_state == _overlapped_task_state_succeeded)
        state = _marketplace_state_asset_consume_post_updating_website;
    else if (task_state == _overlapped_task_state_failed)
        state = _marketplace_state_none;
    return state;
}

__forceinline long c_player_marketplace::update_asset_consume_post_updating_website(long state)
{
    struct s_download_output { long size; const char *data; } output;
    output.data = 0;
    output.size = 0;

    long result = m_downloader.get_data(&output.data, &output.size);
    if (result == _http_download_status_succeeded) {
        m_asset_to_consume_valid = false;
        m_subscription_info_valid = false;
        state = _marketplace_state_none;
    } else if (result != _http_download_status_pending)
        state = _marketplace_state_none;
    return state;
}

// @address 0x9acf0 c_player_marketplace::update_states
long c_player_marketplace::update_states(c_controller_interface *controller, long state)
{
    long next_state = state;
    bool signed_in = controller->is_signed_in_to_live() && !controller->is_guest();
    if (signed_in) {
        switch (state) {
        case _marketplace_state_none:
            if (x_active_count == 0) {
                if (m_consumable_assets_checked == _task_state_none)
                    next_state = _marketplace_state_assets_enumerate;
                else if (m_subscription_info_checked == _task_state_none)
                    next_state = _marketplace_state_subscription_get_details;
            }
            break;
        case _marketplace_state_assets_enumerate:
            next_state = update_assets_enumerate(controller, signed_in, _marketplace_state_assets_enumerate);
            break;
        case _marketplace_state_asset_consume_pre_updating_website:
            next_state = update_asset_consume_pre_updating_website(_marketplace_state_asset_consume_pre_updating_website);
            break;
        case _marketplace_state_asset_consume:
            next_state = update_asset_consume(_marketplace_state_asset_consume);
            break;
        case _marketplace_state_asset_consume_post_updating_website:
            next_state = update_asset_consume_post_updating_website(_marketplace_state_asset_consume_post_updating_website);
            break;
        case _marketplace_state_subscription_get_details:
            next_state = update_subscription_get_details(controller, signed_in, _marketplace_state_subscription_get_details);
            break;
        }
    } else {
        m_subscription_info_valid = false;
        m_subscription_status = _subscription_status_none;
        m_subscription_next_offer_id = 0;
        m_consumable_assets_checked = _task_state_none;
        m_subscription_info_checked = _task_state_none;
    }
    if (next_state == _marketplace_state_none) {
        if (m_consumable_assets_checked == _task_state_pending)
            m_consumable_assets_checked = _task_state_complete;
        if (m_subscription_info_checked == _task_state_pending)
            m_subscription_info_checked = _task_state_complete;
    }
    return next_state;
}

// @address 0x1fab18 ?saved_game_files_copy_file_into_content_item_callback@@YA?AW4e_async_completion@@PAUs_async_task@@@Z
e_async_completion saved_game_files_copy_file_into_content_item_callback(s_async_task *task)
{
    s_saved_game_files_copy_task *enumerate_task = (s_saved_game_files_copy_task *)task;
    e_async_completion result;
    s_saved_game_item_metadata metadata;
    s_file_reference file;
    long state = enumerate_task->state;
    long validate_flag = enumerate_task->validate;
    long last_state = enumerate_task->last_state;
    long catalogue_index = enumerate_task->catalogue_index;
    long content_item_index = enumerate_task->content_item_index;
    bool validate = validate_flag != 0;
    if (enumerate_task->state >= 0 && enumerate_task->state < k_number_of_copy_file_work_states) {
        result = async_copy_file_callback(task);
        if (result == _async_completion_done) {
            long success = enumerate_task->done->value;
            __lwsync();
            if (success == 1) {
                enumerate_task->state = 5;
                enumerate_task->done->set(0);
                result = _async_completion_retry;
            }
        }
    } else {
        bool failed = false;
        if (state <= last_state) {
            failed = true;
            long file_type = -1;
            c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[catalogue_index];
            if (content_catalogue_has_storage_device(catalogue) && content_item_index != -1) {
                if (validate) {
                    e_game_content_type content_type = content_catalogue_content_item_get_game_content_type(catalogue, content_item_index);
                    file_type = game_content_type_to_saved_game_file_type(content_type);
                    if ((unsigned long)file_type <= _saved_game_screen_shot &&
                        content_catalogue_content_item_get_game_file_reference(catalogue,
                            content_item_index, (s_file_reference *)&file) &&
                        content_catalogue_content_item_retrieve_saved_game_metadata_internal(catalogue, content_item_index))
                    {
                        memset(&metadata, 0, sizeof(metadata));
                        if (content_catalogue_content_item_get_saved_game_metadata(catalogue, content_item_index, &metadata)) {
                            content_catalogue_content_item_get_display_name(catalogue, content_item_index, metadata.display_name, 16);
                            if (content_catalogue_content_item_set_saved_game_metadata(catalogue, content_item_index, &metadata)) {
                                if (((bool (*)(s_file_reference *, const s_saved_game_item_metadata *, int,
                                        int))saved_game_write_metadata_to_file)(&file, &metadata, content_type, 1))
                                    failed = false;
                            }
                        }
                    }
                } else {
                    if (content_catalogue_content_item_retrieve_saved_game_metadata_internal(catalogue, content_item_index))
                        failed = false;
                }
                content_catalogue_content_item_unmount(catalogue, content_item_index, true);
            }
            if (!failed && file_type == _saved_game_film && ((bool (*)(char *, long, long))saved_film_manager_get_last_recorded_film)((char *)&metadata, 256, 0))
                file_delete(file_reference_create_from_path(&file, (char *)&metadata, false));
        }
        if (failed)
            enumerate_task->done->set(0);
        enumerate_task->done->set(!failed);
        result = _async_completion_done;
    }
    if (result == _async_completion_done && enumerate_task->buffer)
        overlapped_free(enumerate_task->buffer);
    return result;
}


// @address 0x1f8488 saved_game_files_create_saved_game_file_reference
extern "C" bool saved_game_files_create_saved_game_file_reference(long controller_index, e_game_content_type content_type,
    const wchar_t *display_name, const char *file_name, s_file_reference *out_file, long *out_content_item_index)
{
    long content_item_index = -1;
    bool success = false;
    bool unknown_flag = false;
    c_content_catalogue *catalogue = &content_catalogues().user_catalogues[controller_index];
    long maximum_size = 0;
    wchar_t name[128];
    saved_game_files_get_extra_metadata_display_name_string(game_content_type_to_saved_game_file_type(content_type), name, 128);
    if (content_type == _game_content_personal_files) {
        unknown_flag = true;
        maximum_size = 0xa00000;
    }
    if (!saved_game_files_requests_blocked() || catalogue->m_enumeration_metadata_task == -1) {
        content_item_index = content_catalogue_content_item_overwrite(
            (c_content_catalogue *)catalogue, display_name, name, content_type, unknown_flag, maximum_size, 0);
        if (content_item_index != -1) {
            char path[256];
            if (content_catalogue_content_item_get_directory_file_path((c_content_catalogue *)catalogue, content_item_index, path, 256, 1)) {
                csstrnzcat(path, file_name);
                file_reference_create_from_path(out_file, path, false);
                success = true;
            }
        }
    }
    if (out_content_item_index)
        *out_content_item_index = content_item_index;
    return success;
}


// @address 0x1fa428 saved_game_files_create_content_item_and_copy_file
extern "C" long saved_game_files_create_content_item_and_copy_file(
    long controller_index, long game_content_type, const wchar_t *display_name, const char *source_file_name, c_synchronized_long *success,
    c_synchronized_long *done, long *content_item_index_out)
{
    long result = -1;
    c_controller_interface *controller = &controller_globals().controller[controller_index];
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller - controller_globals().controller];
    unsigned long size = 0x10000;
    void *buffer = ::overlapped_malloc_tracked(size, (char const *)(0), 0);
    while (buffer == 0 && size >= 0x1000) {
        size >>= 1;
        buffer = ::overlapped_malloc_tracked(size, (char const *)(0), 0);
    }
    unsigned long buffer_size = buffer != 0 ? size : 0;
    success->set(0);
    done->set(0);
    if (buffer != 0) {
        char path[256];
        if (content_catalogue_has_storage_device(catalogue) && content_catalogue_get_free_slots_for_content(catalogue, _game_content_saved_film_clip, 1) > 0) {
            e_saved_game_file_type file_type = game_content_type_to_saved_game_file_type(_game_content_saved_film_clip);
            long content_item_index;
            {
                wchar_t name[128];
                saved_game_files_get_extra_metadata_display_name_string(file_type, name, 128);
                content_item_index = content_catalogue_content_item_create(catalogue, display_name, name, _game_content_saved_film_clip, 1, 0, true);
            }
            if (content_item_index != -1 && content_catalogue_content_item_get_directory_file_path(catalogue, content_item_index, path, 256, 1)) {
                csnzappendf(path, 256, (const char *)::saved_game_files_get_saved_game_file_name(file_type));
                s_saved_game_files_copy_task task;
                memset(&task, 0, sizeof(task));
                task.state = _copy_file_task_state_create_src;
                task.buffer = (char *)buffer;
                task.buffer_size = buffer_size;
                task.done = success;
                task.last_state = 5;
                task.catalogue_index = controller_index;
                task.content_item_index = content_item_index;
                task.validate = 1;
                result = async_perform_operation_between_files("cache1:\\sf_snippet.film", path, 0, 1, 0, 0, 1, 2, 8, 5,
                    (s_async_task *)&task, (void *)saved_game_files_copy_file_into_content_item_callback,
                    done, &task.source_handle, &task.destination_handle);
                *content_item_index_out = content_item_index;
            }
        }
        if (result == -1)
            overlapped_free(buffer);
    }
    return result;
}


// @address 0x4f91e0 create_and_copy_to_content_item_callback
extern "C" long create_and_copy_to_content_item_callback(s_saved_game_files_write_buffer_task *task)
{
    bool success = false;
    bool done = false;
    if (task->state == 0)
    {
        long controller_index = task->controller_index;
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[controller_index];
        if (content_catalogue_has_storage_device(catalogue))
        {
            saved_game_files_uniquify_name(controller_index, _saved_game_screen_shot, task->display_name, 16);
            if (saved_game_files_create_saved_game_file_reference(task->controller_index, _game_content_saved_screen_shot, task->display_name,
                (const char *)::saved_game_files_get_saved_game_file_name(_saved_game_screen_shot), task->file, task->content_item_index) &&
                    *task->content_item_index != -1 &&
                content_catalogue_content_item_mount(catalogue, *task->content_item_index, true) &&
                    ::file_create((s_file_reference *)task->file))
            {
                content_catalogue_content_item_flush(catalogue, *task->content_item_index, true);
                unsigned long error;
                if (file_open(task->file, FLAG(_permission_write_bit), &error))
                {
                    task->state = 1;
                    success = true;
                }
            }
        }
    }
    else if (task->state == 1)
    {
        if (file_write(task->file, task->buffer_size, task->buffer))
        {
            success = true;
            done = true;
        }
        file_close(task->file);
    }
    if (done || !success)
    {
        long content_item_index = *task->content_item_index;
        if (content_item_index != -1)
        {
            c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[task->controller_index];
            if (content_catalogue_has_storage_device(catalogue))
            {
                content_catalogue_content_item_unmount(catalogue, content_item_index, true);
                if (!success)
                    content_catalogue_content_item_delete(catalogue, *task->content_item_index, true);
            }
        }
    }
    task->success->set(success && done);
    return done || !success;
}

// @address 0x1fa2f0 ?saved_game_files_create_personal_storage_file_reference@@YA_NW4e_controller_index@@PB_WPBDPAUs_file_reference@@_N4@Z
bool saved_game_files_create_personal_storage_file_reference(
    enum e_controller_index p0, wchar_t const *p1, char const *p2, struct s_file_reference *p3, bool p4, bool p5)
{
    (void)p4;
    if (!saved_game_files_controller_can_persist((long)p0) || !p1 || !p2 || !p3)
        return false;
    c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().user_catalogues[p0];
    long content_item_index = catalogue->content_item_try_and_get_personal_storage_item(p1);
    bool success = false;
    if (content_item_index == -1 && p5)
        content_item_index = content_catalogue_content_item_create(catalogue, p1, 0, _game_content_personal_files, 1, 0xa00000, true);
    if (content_item_index != -1)
    {
        char path[256];
        if (content_catalogue_content_item_get_directory_file_path(catalogue, content_item_index, path, 256, 1))
        {
            csstrnzcat(path, p2);
            file_reference_create_from_path(p3, path, false);
            success = true;
        }
    }
    return success;
}


extern "C" {
// match: noalias declaration preserves caller live registers


}


// @address 0x239548 autosave_queue_save_current_map_to_queue
extern "C" void autosave_queue_save_current_map_to_queue(bool)
{
    game_globals_storage *game_globals = tls_game_globals();
    game_options *options = &game_globals->options;
    s_blffile_map_variant file_data;
    if (game_engine_is_sandbox())
    {
        s_game_engine_globals *engine_globals = game_engine_globals;
        if (!engine_globals->sandbox.legal_accepted)
            return;
        engine_globals->runtime_map_variant.save_to(&file_data.variant.map_variant);
        if (wcslen(file_data.variant.map_variant.m_metadata.display_name) == 0)
            game_engine_set_map_info_name(&file_data.variant.map_variant, options->map_variant.m_metadata.display_name);
    }
    else
    {
        options->map_variant.save_to(&file_data.variant.map_variant);
    }

    long count = 0;
    s_saved_game_item_enumeration_data items[25];
    if (!enumerate_synchronously(_autosave_queue_type_map_variant, items, 0, 25, &count, 0))
        return;

    long newest_index = -1;
    for (long index = 0; index < count; index++)
    {
        if (newest_index == -1 || CompareFileTime((const FILETIME *)&items[newest_index].modification_date,
            (const FILETIME *)&items[index].modification_date) < 0)
            newest_index = index;
    }
    if (newest_index != -1 && items[newest_index].metadata.unique_id == map_variant_get_unique_id(&file_data.variant.map_variant))
        return;

    c_static_string<256> path;
    memcpy(&file_data.get_metadata(), &file_data.variant.map_variant.m_metadata, sizeof(s_saved_game_item_metadata));
    file_data.get_metadata().unique_id = map_variant_get_unique_id(&file_data.variant.map_variant);
    file_data.get_metadata().unique_id = map_variant_get_unique_id(&file_data.variant.map_variant);
    file_data.end_of_file.total_file_size = 0xE1D8;
    autosave_queue_generate_new_filename(_saved_game_map_variant, &path);

    c_file_reference file(path.m_string, 2);
    s_saved_game_files_buffered_file_writer file_writer(&file);
    aligned_buffered_file_writer_write(&file_writer.writer, &file_data, sizeof(file_data));
    file_writer.flush();
    if (file.m_is_open)
        file_close(&file);
}

// @address 0x3ecb4 k_saved_game_autosave_directory
