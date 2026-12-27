// @address 0x50c18 k_gui_data_vtable
#include "interface/gui_location_manager.h"
#include "memory/runtime_state_allocation.h"
// interfacelibxbox/user_interface.obj: from the records 0x88fa0 0x89550 0x895b0 0x8b188 0x8dcf8 0x8df10 0x8dff0 0x8e108 0x909d8 0x46e778 0x46e980 0x46eab8 0x46ec40 0x46edf0 0x46eec8 0x46f0b0 0x46f138 0x46f190 0x46f1f0 0x46f290 0x46f3a8 0x4a6330
// @compiler xdk6130
// @flags /TP /O2 /Oc

#define XVIDEO_MODE XDK_VIDEO_MODE
#define XLaunchNewImage XDK_XLaunchNewImage
#define XNotifyPositionUI XDK_XNotifyPositionUI
#include "bink/bink_playback_types.h"
#undef XNotifyPositionUI
#undef XLaunchNewImage
#undef XVIDEO_MODE

#include "main/main_flags.h"
#include "text/font_cache_lock.h"
#include "bink/bink_playback_globals.h"
#include "interface/gui_custom_bitmap_storage.h"
#include "memory/data.h"
#include "sound/game_looping_sound_data.h"
#include "interface/user_interface_clock.h"
#include "networking/logic/network_session_interface.h"
#include "cseries/crt_xdk.h"
#include "tag_files/tag_groups.h"
#include <string.h>
#include <stdlib.h>
#include "shell/shell.h"
#include "game/game_globals_storage.h"
#include "game/game_globals_interface_types.h"
#include "math/real_math_types.h"
#include "interface/interface_constants.h"
// @address 0x995b0 ?user_interface_tag_globals_try_and_get@@YAPBUs_user_interface_tag_globals@@XZ
// @address 0x9b110 ?interface_get_global_datasource@@YAPAVc_gui_data@@J@Z
// @address 0xa08c8 ?get_alpha_is_locked_down@@YA_NXZ
// @address 0x486018 ?get_alpha_is_internal_beta@@YA_NXZ
#include "cseries/cseries.h"
#include <ppcintrinsics.h>
#include "multithreading/synchronization.h"
#include "multithreading/synchronization_types.h"
#include "multithreading/synchronized_value.h"
#include "game/game_engine.h"
#include "interface/user_interface.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "simulation/simulation.h"
#include "sound/game_sound.h"
#include "interface/user_interface_controller.h"
#include "interface/user_interface_messages.h"
#include "interface/user_interface_message_globals.h"
#include "interface/user_interface_networking.h"
#include "main/main.h"
#include "memory/memory_pool.h"
#include "rasterizer/rasterizer_main.h"
#include "text/font_cache.h"
#include "networking/session/network_session.h"
#include "bink/bink_playback.h"
#include "interface/main_menu_scene.h"
#include "cache/cache_files_windows.h"
#include "interface/user_interface_main_menu_music.h"
#include "networking/logic/network_banhammer.h"
#include "saved_games/content_catalogue.h"
#include "text/font_cache_globals_types.h"
#include "tag_files/tag_types.h"
#include "memory/data_types.h"
#include "interface/gui_game_mode_types.h"
#include "networking/network_configuration_types.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/user_interface_global_text_parsers.h"
#include "interface/user_interface_window_manager.h"
#include "render/render.h"
#include "game/players.h"
#include "saved_games/saved_game_files.h"
#include "interface/user_interface_error_manager.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "networking/online/online_globals_types.h"
#include "../../port/probe/splitscreen_view.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "cache/cache_file_globals.h"
#include "networking/network_configuration.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "game/player_mapping_types.h"
#include "memory/tls_globals.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "game/game_globals.h"
#include "interface/user_interface_data.h"
#include "cutscene/cinematic_globals_types.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/c_window_manager.h"
#include "rasterizer/rasterizer.h"
#if !defined(_XBOX) || defined(__clang__)
#include "rasterizer/rasterizer_globals.h"
#include "main/port_game_exit.h"
#endif

#include "interface/user_interface_externs.h"
#include "visibility/visibility_projections_and_volumes.h"
#include "shell/utility_drive.h"
// @address 0x8c3f05 g_utility_drive_mounted
// @address 0x75a248 ?render_globals@c_rasterizer@@2Us_rasterizer_render_globals@@A
// @address 0x76b844 g_runtime_state_allocation

/* Finds the entry (of 32, 272 bytes each) whose identifier matches; null when none does. */



#include "interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h"
#include "tag_files/string_ids.h"
#include "cache/cache_file_progress_types.h"
#include "cache/critical_sections_types.h"


extern "C" {



// @address 0x8e68ab g_main_halt_requested



// match: 0x597ad0: SDK header adoption is blocked by this unit's current types/API arguments: '<unnamed-tag>' : 'enum' type redefinition.

// match: 0x5b6518: SDK header adoption is blocked by this unit's current types/API arguments: '<unnamed-tag>' : 'enum' type redefinition.

}
// match: intrinsic pragma selects hardware instruction form
// @address 0x723cd4 XCustomRegisterDynamicActions
// @address 0x723ce4 XCustomUnregisterDynamicActions
static __forceinline bool user_interface_online_dialog_active();















#if !defined(_XBOX) || defined(__clang__)
static long user_interface_elapsed_milliseconds(float elapsed_seconds)
{
    const float elapsed_milliseconds = elapsed_seconds * 1000.0f;
    if (port_d3d_vertical_blank_rate() <= 60)
        return (long)elapsed_milliseconds;

    // Preserve sub-millisecond time across high-rate passes.
    static float remainder;
    const float milliseconds = elapsed_milliseconds + remainder;
    const long whole_milliseconds = (long)milliseconds;
    remainder = milliseconds - (float)whole_milliseconds;
    return whole_milliseconds;
}

// tmp/probe (GAME-CHANGES "High-Hz camera"): this main-loop pass's time in the console's frames (one 60 Hz vertical
// blank each), for c_gui_model_widget right-stick rotation at >60 Hz.
static float g_user_interface_pass_console_frames = 1.0f;

float user_interface_pass_console_frames()
{
    return g_user_interface_pass_console_frames;
}
#endif

// @address 0x98fa0 ?user_interface_update@@YAXM@Z
void user_interface_update(float shell_seconds_elapsed)
{
    s_user_interface_globals *clock = &g_user_interface_globals;
    __lwsync();
#if !defined(_XBOX) || defined(__clang__)
    g_user_interface_pass_console_frames = port_d3d_vertical_blank_rate() <= 60 ? 1.0f : shell_seconds_elapsed * 60.0f;
    _InterlockedExchangeAdd(&clock->m_current_milliseconds.value, user_interface_elapsed_milliseconds(shell_seconds_elapsed));
#else
    _InterlockedExchangeAdd(&clock->m_current_milliseconds.value, (long)(shell_seconds_elapsed * 1000.0f));
#endif
    unsigned long milliseconds = clock->m_current_milliseconds.peek();
    long player_count = tls_player_mapping_globals()->active_output_user_count;
    bool player_count_changed = clock->active_user_count != player_count;
    clock->active_user_count = player_count;
    if (g_main_halt_requested)
        main_halt_and_display_errors();
    game_globals_storage *game = tls_game_globals();
    bool in_progress = false;
    if (game && game->game_in_progress && !game->initializing && game->map_active)
        in_progress = true;
    if (in_progress)
    {
        user_interface_controller_update();
        saved_game_files_update();
        update_xenon_messages();
        user_interface_update_console_scoreboard();
        for (long controller_index = 0; controller_index < 4; controller_index++)
        {
            c_controller_interface *controller = controller_get((e_controller_index)controller_index);
            bool in_use = controller->is_signed_in_to_machine() || controller->is_unsigned_in_user();
            if (!in_use && !user_interface_should_show_console_scoreboard(0))
                c_gui_screen_scoreboard::hide_scoreboard((e_controller_index)controller_index);
        }
        g_window_manager.update(milliseconds);
        gui_error_manager_update(&g_gui_error_manager, milliseconds);
        if (g_gui_pregame_setup_manager.get_pending_setup()->game_mode != -1 && game_in_progress() && tls_game_globals()->options.game_mode == _game_mode_ui_shell)
        {
            gui_pregame_setup_manager_restore_game_setup_internal(&g_gui_pregame_setup_manager, g_gui_pregame_setup_manager.get_pending_setup());
            g_gui_pregame_setup_manager.get_pending_setup()->game_mode = -1;
        }
        user_interface_networking_start_game_when_ready_update();
        user_interface_network_dialogs_update();
        user_interface_networking_join_update();
        user_interface_networking_in_progress_update();
        user_interface_session_string_verify_update();
        if (user_interface_online_dialog_active())
        {
            long now = clock->m_current_milliseconds.peek();
            __lwsync();
            _InterlockedExchange(&clock->last_event_handled_milliseconds.value, now);
        }
        if (attract_mode_should_start())
            attract_mode_start();
        g_user_interface_globals.music_manager.update();
        if (tls_game_globals()->options.game_mode == _game_mode_ui_shell)
        {
            __lwsync();
            _InterlockedExchange(&clock->last_fancy_render_time.value, milliseconds);
        }
        do
        {
            if (tls_game_globals()->options.game_mode == _game_mode_ui_shell)
            {
                if (player_count_changed)
                    user_interface_update_toast_position();
                if (!user_interface_squad_exists())
                    break;
                if (network_life_cycle_squad_session_get_ui_game_mode() != _gui_game_setup_mode_campaign)
                    break;
            }
            else if (tls_game_globals()->options.game_mode != _game_mode_campaign)
                break;
            if (!clock->campaign_custom_music_warning_shown && bink_is_idle_and_drive_empty())
            {
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__custom_music_in_campaign, 0, 0, k_any_controller, false, true);
                clock->campaign_custom_music_warning_shown = true;
            }
        } while (false);
    }
    if (clock->user_interface_shutdown_start_time != -1 && GetTickCount() > (unsigned long)(clock->user_interface_shutdown_start_time + 2000))
    {
        if (g_utility_drive_mounted)
            XFlushUtilityDrive();
#if !defined(_XBOX) || defined(__clang__)
        // The frame loop owns the render lock during orderly shutdown.
        if (port_request_game_exit())
            return;
#endif
        _internal_halt_render_thread_and_lock_resources("..\\interface\\user_interface.cpp", 400);
        XLaunchNewImage(0, 0);
    }
}

const s_user_interface_tag_globals *user_interface_tag_globals_try_and_get(void)
{
    void *result = 0;
    if (global_scenario && global_game_globals && global_game_globals->interface_tag_references.count != 0) {
        s_game_globals_interface_tag_references *interface_tags = (s_game_globals_interface_tag_references *)global_game_globals->interface_tag_references.address;
        if (interface_tags) {
            int index = -1;
            switch (global_scenario->type) {
            case _scenario_type_solo:
                index = interface_tags->singleplayer_scenario_user_interface_globals.index;
                break;
            case _scenario_type_multiplayer:
                index = interface_tags->multiplayer_scenario_user_interface_globals.index;
                break;
            case _scenario_type_main_menu:
                index = interface_tags->mainmenu_scenario_user_interface_globals.index;
                break;
            }
            if (index != -1)
                result = tag_get('wgtz', index);
        }
    }
    return (const s_user_interface_tag_globals *)result;
}

c_gui_data *interface_get_global_datasource(long identifier)
{
    c_gui_data *result = 0;
    for (int i = 0; i < g_user_interface_globals.global_datasources_count; i++) {
        if (g_user_interface_globals.global_datasources[i].m_name == identifier) {
            result = (c_gui_data *)&g_user_interface_globals.global_datasources[i];
            break;
        }
    }
    return result;
}

extern "C" {
// @address 0x74c4e1 g_should_music_be_playing
#if !defined(_XBOX) || defined(__clang__)
bool g_should_music_be_playing = true;
#endif
// @address 0x750434 g_interface_authoring_to_target_dimensions_scaling
real_vector2d g_interface_authoring_to_target_dimensions_scaling = { 1.0f, 1.0f };
}

// @address 0x8e6934 ?g_user_interface_is_alpha@@3_NA
bool g_user_interface_is_alpha;

// TU2 (12070): guessed name. Set by the NEW 0x486498 (called from user_interface_initialize_for_new_map) from a global
// datasource; picks title id "2" instead of "1" for /gameapi/ URLs (online_url_get_title_string).
// @address 0x8e6935 ?g_user_interface_is_alternate_title@@3_NA
bool g_user_interface_is_alternate_title;

// @address 0x74c4e3 ?g_eula_accepted@@3_NA
#if !defined(_XBOX) || defined(__clang__)
bool g_eula_accepted = true;
#endif

// @address 0x9deb0 ?update@c_user_interface_main_menu_music@@QAAXXZ
void c_user_interface_main_menu_music::update()
{
  update_game_shell_music_state();
  int value = m_game_shell_music_state;
  if (!g_should_music_be_playing)
    value = _music_state_stopped;
  bool flags_set = bink_globals.initialized && bink_globals.playing;
  if (flags_set)
    value = _music_state_stopped;
  if (g_user_interface_globals.user_interface_shutdown_start_time != -1)
    value = _music_state_stopped;
  bool locked = render_is_load_recently_complete();
  if (locked)
    value = _music_state_stopped;
  c_gui_screen_widget *screen = g_window_manager.get_screen_by_name(_console_window, _string_id_gui__alpha_legal);
  if (screen != 0)
    value = _music_state_stopped;
  m_next_music_state = value;
  change_state_update();
}



// @address 0x9e0a8 ?change_state_update@c_user_interface_main_menu_music@@AAAXXZ
void c_user_interface_main_menu_music::change_state_update()
{
  if (m_music_state == m_next_music_state)
    return;
  int now = g_user_interface_globals.m_current_milliseconds.peek();
  if (m_last_music_state_set_time != 0)
  {
    int delay = c_user_interface_main_menu_music::get_music_fade_time_milliseconds();
    if (now - m_last_music_state_set_time <= delay)
      return;
  }
  if (m_next_music_state == _music_state_playing)
  {
    const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
    if (globals != 0 && globals->main_menu_music.index != -1)
      m_looping_sound_index = (int)unattached_looping_sound_start(globals->main_menu_music.index, -1, 1.0f);
  }
  else if (m_looping_sound_index != -1)
  {
    game_looping_sound_datum *datum = datum_get<game_looping_sound_datum>(game_looping_sound_data, m_looping_sound_index);
    datum->flags.set(_game_looping_sound_unattached_stop_bit, true);
    m_looping_sound_index = -1;
    m_msecs_when_stopped = (int)GetTickCount();
  }
  m_last_music_state_set_time = now;
  m_music_state = m_next_music_state;
}



// @address 0x9df90 ?update_game_shell_music_state@c_user_interface_main_menu_music@@AAAXXZ
void c_user_interface_main_menu_music::update_game_shell_music_state()
{
  if (global_scenario == 0 || global_scenario->type != _scenario_type_main_menu) {
    m_game_shell_music_state = _music_state_stopped;
    return;
  }
  c_gui_screen_widget *screen = c_gui_location_manager::get_location_screen();
  if (screen == 0)
    return;
  e_gui_location state = screen->get_gui_location();
  switch (state) {
  case _gui_location_main_menu:
    if (g_user_interface_globals.user_interface_shutdown_start_time != -1)
      return;
    m_game_shell_music_state = _music_state_playing;
    return;
  case _gui_location_pregame_lobby:
    break;
  case _gui_location_matchmaking_searching:
  case _gui_location_matchmaking_match_found:
  case _gui_location_in_game:
  case _gui_location_postgame_lobby:
    m_game_shell_music_state = _music_state_stopped;
    return;
  default:
    return;
  }
  bool any = false;
  for (long i = 0; i < 16; i++) {
    if (user_interface_session_is_player_valid(i) && !user_interface_session_is_local_player(i))
      any = true;
  }
  if (user_interface_squad_in_or_after_countdown())
    any = true;
  if (!any)
    return;
  m_game_shell_music_state = _music_state_stopped;
}


bool get_alpha_is_locked_down(void)
{
    return g_user_interface_is_alpha != 0 && (g_network_configuration.alpha_ui_level == _alpha_ui_level_locked || g_eula_accepted == 0);
}


static __forceinline bool user_interface_online_dialog_active()
{
    return g_message_globals.m_xbox_guide_active != 0;
}




// @address 0x485ac8 user_interface_dispose_from_old_map
extern "C" void user_interface_dispose_from_old_map(void)
{
  c_message_globals *messages = &g_message_globals;
  c_message_globals::s_message_queue_node *node = messages->m_next_read;
  while (node->m_message != 0) {
    c_message *message = const_cast<c_message *>(node->m_message);
    messages->m_next_read = node->m_next;
    c_message_globals::s_message_queue_node *previous = node->m_previous;
    node->m_next->m_previous = previous;
    previous->m_next = node->m_next;
    node->m_message = 0;
    c_message_globals::s_message_queue_node *after_write = messages->m_next_write->m_next;
    after_write->m_previous = node;
    messages->m_next_write->m_next = node;
    c_message_globals::s_message_queue_node *write = messages->m_next_write;
    node->m_next = after_write;
    node->m_previous = write;
    message->~c_message();
    user_interface_free(message);
    node = messages->m_next_read;
  }
  {
    c_font_cache_scope_lock lock;
    g_gui_custom_bitmap_storage_manager.dispose_from_old_map();
    for (long window_index = 0; window_index < k_number_of_render_windows; window_index++) {
      while (g_window_manager.m_current_channel_count[window_index].peek() > 0)
        g_window_manager.dispose_screen(g_window_manager.m_channels[window_index][0]);
    }
    g_window_manager.m_hs_thread_index = -1;
  }
  g_user_interface_globals.music_manager.reset();
  for (long i = 0; i < g_user_interface_globals.global_datasources_count; i++) {
    c_gui_data *entry = &g_user_interface_globals.global_datasources[i];
    entry->dispose();
  }
  g_user_interface_globals.global_datasources_count = 0;
}

extern "C" {
// @address 0x8e6984 g_bink_last_activity_time

}
static __forceinline bool user_interface_idle_screen_is_open()
{
    c_window_manager *stacks = &g_window_manager;
    c_gui_screen_widget *screen = 0;
    long screen_name = NONE;
    if (stacks->m_current_channel_count[4].peek() > 0
        && (screen = stacks->m_channels[4][stacks->m_current_channel_count[4].peek() - 1]) != 0)
        screen_name = screen->get_name();
    // TU2 (12070): the message-of-the-day popup (0x10005) over the main menu counts as idle too.
    return screen_name == _string_id_gui__main_menu || screen_name == _string_id_gui__message;
}

// @address 0x9dc80 attract_mode_should_start
extern "C" bool attract_mode_should_start(void)
{
    bool timeout_expired = false;
    game_globals_storage *game = tls_game_globals();
    bool game_active = false;
    if (game != 0 && game->game_in_progress && !game->initializing && game->map_active)
        game_active = true;
    bool in_main_menu = game_active && game->options.game_mode == _game_mode_ui_shell;
    if (in_main_menu) {
        bool copy_idle = true;
        if (cache_files_copy_in_progress_internal(0))
            copy_idle = false;
        if (copy_idle) {
            if (!user_interface_squad_exists()) {
                bool bink_busy = bink_globals.initialized && bink_globals.playing;
                if (!bink_busy) {
                    if (!g_message_globals.m_xbox_guide_active) {
                        const s_user_interface_shared_globals *shared = ::user_interface_shared_tag_globals_try_and_get();
                        long timeout_seconds;
                        if (shared != 0)
                            timeout_seconds = shared->attract_mode_delay_seconds;
                        else
                            timeout_seconds = 75;
                        s_user_interface_globals *clock
                            = &g_user_interface_globals;
                        long timeout_ms = timeout_seconds * 1000;
                        unsigned long milliseconds = clock->m_current_milliseconds.peek();
                        unsigned long last_input = clock->last_event_handled_milliseconds.peek();
                        unsigned long last = MAX(g_bink_last_activity_time, last_input);
                        unsigned long elapsed = milliseconds - last;
                        bool open = user_interface_idle_screen_is_open();
                        long fade = 0;
                        const s_user_interface_shared_globals *shared2 = ::user_interface_shared_tag_globals_try_and_get();
                        if (shared2 != 0)
                            fade = shared2->main_menu_music_fade_time;
                        if (render_is_load_recently_complete())
                            fade = 3000;
                        if (elapsed < (unsigned long)(timeout_ms - fade) || !open)
                            g_should_music_be_playing = true;
                        else
                            g_should_music_be_playing = false;
                        if (elapsed >= (unsigned long)timeout_ms && open)
                            timeout_expired = true;
                    }
                }
            }
        }
    }
    return timeout_expired;
}

static __forceinline bool user_interface_unit_cinematic_in_progress()
{
  bool result = false;
  if (cinematic_globals)
    result = cinematic_globals->cinematic_in_progress;
  return result;
}

enum e_online_guide_toast_position
{
    _toast_position_top_left = 0,
    _toast_position_top_center,
    _toast_position_top_right,
    _toast_position_center_left,
    _toast_position_center,
    _toast_position_center_right,
    _toast_position_bottom_left,
    _toast_position_bottom_center,
    _toast_position_bottom_right,
    k_toast_position_count
};

static __forceinline long user_interface_unit_pick_index()
{
  if (tls_game_globals()->options.game_mode != _game_mode_ui_shell) {
    if (user_interface_unit_cinematic_in_progress())
      return _toast_position_top_right;
    if (tls_player_mapping_globals()->active_output_user_count > 1)
      return _toast_position_top_right;
  }
  return _toast_position_bottom_center;
}

// @address 0x485c78 user_interface_update_toast_position
extern "C" void user_interface_update_toast_position(void)
{
  long index = user_interface_unit_pick_index();
  long values[9] = { 5, 1, 9, 4, 0, 8, 6, 2, 10 };
  XNotifyPositionUI(values[index]);
}

// @address 0x485f38 user_interface_get_projection_plane_distances
extern "C" void user_interface_get_projection_plane_distances(float *near_clip_plane_distance, float *projection_plane_distance, float *far_clip_plane_distance)
{
  const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
  *near_clip_plane_distance = globals ? globals->near_clip_plane_distance : 10.0f;
  *projection_plane_distance = globals ? globals->projection_plane_distance : 100.0f;
  *far_clip_plane_distance = globals ? globals->far_clip_plane_distance : 1000.0f;
}

// @address 0x485fc0 get_alpha_is_external_beta
extern "C" bool get_alpha_is_external_beta(void)
{
  long mode = g_network_configuration.alpha_ui_level;
  return g_user_interface_is_alpha && (mode == _alpha_ui_level_locked || mode == _alpha_ui_level_external_beta || !g_eula_accepted);
}

bool get_alpha_is_internal_beta(void)
{
  long mode = g_network_configuration.alpha_ui_level;
  return g_user_interface_is_alpha && (mode == _alpha_ui_level_locked || mode == _alpha_ui_level_external_beta || mode == _alpha_ui_level_internal_beta || !g_eula_accepted);
}

inline bool get_is_alpha_version() { return g_user_interface_is_alpha; }

// @address 0x486078 get_alpha_custom_games_disabled
extern "C" bool get_alpha_custom_games_disabled(void)
{
  bool result = false;
  if (get_is_alpha_version() && get_alpha_is_internal_beta() && g_network_configuration.disable_custom_games)
    result = true;
  else if (!get_alpha_is_internal())
    result = true;
  return result;
}

// @address 0x99550 ?user_interface_shared_tag_globals_try_and_get@@YAPBUs_user_interface_shared_globals@@XZ
struct s_user_interface_shared_globals const * user_interface_shared_tag_globals_try_and_get(void)
{
  const s_user_interface_shared_globals *result = 0;
  const s_user_interface_tag_globals *definition = user_interface_tag_globals_try_and_get();
  if (definition && definition->shared_globals.index != -1)
    result = (const s_user_interface_shared_globals *)global_tag_instances[(unsigned short)definition->shared_globals.index].definition;
  return result;
}

// @address 0x486118 ?user_interface_initialize_global_datasources@@YAXXZ
void user_interface_initialize_global_datasources(void)
{
    const s_user_interface_shared_globals *tag = ::user_interface_shared_tag_globals_try_and_get();
    g_user_interface_globals.global_datasources_count = 0;
    if (tag != 0) {
        for (int i = 0; i < tag->global_datasources.count; i++) {
            int index = ((s_tag_reference *)tag->global_datasources.address)[i].index;
            if (index != -1) {
                int *p = TAG_GET('dsrc', int, index);
                g_user_interface_globals.global_datasources[g_user_interface_globals.global_datasources_count] = c_gui_tag_datasource(index);
                g_user_interface_globals.global_datasources[g_user_interface_globals.global_datasources_count].initialize(*p);
                g_user_interface_globals.global_datasources_count++;
            }
        }
    }
}

// match: intrinsic pragma selects hardware instruction form

// @address 0x486498 user_interface_detect_blue_disk
// TU2 (12070): new; guessed name. Reads the first row of global datasource 0x105bb that has an integer 0x105bb
// and sets g_user_interface_is_alternate_title when it's non-zero; leaves the flag alone without one.
static void user_interface_detect_blue_disk(void)
{
#if !defined(_XBOX) || defined(__clang__)
    // A scene choice must not advertise a multiplayer-only title to peers or disable Resume.
    if (port_mythic_menu_active())
    {
        g_user_interface_is_alternate_title = false;
        return;
    }
#endif
    const long k_alternate_title_name = _string_id_gui__new;
    c_gui_data *datasource = interface_get_global_datasource(k_alternate_title_name);
    if (datasource)
    {
        for (long element_handle = datasource->get_first_element_handle(); element_handle != NONE;
             element_handle = datasource->get_next_element_handle(element_handle))
        {
            long value = NONE;
            if (datasource->get_integer_value(element_handle, k_alternate_title_name, &value))
            {
                g_user_interface_is_alternate_title = value != 0;
                return;
            }
        }
    }
}

// @address 0x485938 ?user_interface_initialize_for_new_map@@YAXXZ
void user_interface_initialize_for_new_map(void)
{
    unsigned char zero;
    int clock_value;
    g_message_globals.initialize_for_new_map();
    g_gui_error_manager.initialize_for_new_map();
    if (tls_game_globals()->options.game_mode == _game_mode_ui_shell) {
        g_gui_custom_bitmap_storage_manager.m_d3dx_scratch_buffer_length = 0xa00000;
        g_gui_custom_bitmap_storage_manager.m_d3dx_scratch_buffer = user_interface_malloc_tracked(0xa00000, 0, 0);
    }
    zero = 0;
    g_window_manager.m_fade_amount = visibility_projections_and_volumes_zero;
    g_window_manager.m_fade_in = zero;
    g_window_manager.m_fade_out_and_quit_campaign = zero;
    // match: 0x485938: volatile pointer cast preserves memory access order
    clock_value = g_user_interface_globals.m_current_milliseconds.peek();
    __lwsync();
    // match: 0x485938: volatile pointer cast preserves memory access order
    _InterlockedExchange(&g_user_interface_globals.last_scenario_load_time_milliseconds.value, clock_value);
    __lwsync();
    // match: 0x485938: volatile pointer cast preserves memory access order
    _InterlockedExchange(&g_user_interface_globals.last_fancy_render_time.value, 0);
    user_interface_initialize_global_datasources();
    user_interface_detect_blue_disk();
    user_interface_update_toast_position();
    if (tls_game_globals()->options.game_mode == _game_mode_multiplayer)
        network_banhammer_check_manifest_for_file_hash(cache_files_get_header()->signature);
    user_interface_networking_globals.start_game_when_ready = 0;
    content_catalogue_initialize_for_new_map();
}

// @address 0x4855f8 ?user_interface_initialize@@YAXXZ
void user_interface_initialize(void)
{
    s_data_array *first_array;
    s_data_array *second_array;
    c_allocation_base *heap = (c_allocation_base *)&g_runtime_state_allocation;
    memset(g_parse_manager.m_tag_parsers, 0, sizeof(g_parse_manager.m_tag_parsers));
    user_interface_register_global_text_parsers();
    g_message_globals.notification_handle = XNotifyCreateListener(111);
    XCustomRegisterDynamicActions();
    first_array = data_new("active screens list", 32, sizeof(s_screen_handle), 0, heap);
    g_window_manager.m_active_screens = first_array;
    first_array->valid = 1;
    data_delete_all(first_array);
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    second_array = data_new("gui bitmap storage", 32, 148, 0, heap);
    g_gui_custom_bitmap_storage_manager.m_bitmap_storage_items = second_array;
    second_array->valid = 1;
    data_delete_all(second_array);
    internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
    g_gui_error_manager.initialize();
    __lwsync();
    _InterlockedExchange(&g_user_interface_globals.flags.value, 0);
    __lwsync();
    _InterlockedExchange(&g_user_interface_globals.m_reload_from_persistent_storage_controller_at_next_map_load.value, -1);
    user_interface_controller_initialize();
    __lwsync();
    _InterlockedExchange(&g_user_interface_globals.m_selected_campaign_id.value, -1);
    __lwsync();
    _InterlockedExchange(&g_user_interface_globals.m_selected_campaign_map_id.value, -1);
    __lwsync();
    _InterlockedExchange(&g_user_interface_globals.m_selected_campaign_difficulty.value, -1);
    __lwsync();
    _InterlockedExchange(&g_user_interface_globals.last_fancy_render_time.value, 0);
    g_user_interface_globals.user_interface_shutdown_start_time = -1;
    g_user_interface_globals.active_user_count = 0;
    g_user_interface_globals.campaign_custom_music_warning_shown = 0;
    memset(&user_interface_networking_globals, 0, sizeof(user_interface_networking_globals));
    user_interface_networking_globals.current_error_controller_index = -1;
    user_interface_networking_globals.current_screen_name = -1;
    user_interface_networking_globals.active_alert = -1;
    user_interface_networking_globals.active_dialog = -1;
    user_interface_networking_globals.previous_join_alert = -1;
    g_user_interface_globals.flags.set_bit(s_user_interface_globals::_defer_storage_device_selector_ui_bit, true);
}

// @address 0x486230 user_interface_get_number_of_render_windows
// match: 0x486230: pointer __restrict qualifier prevents alias reload
extern "C" void user_interface_get_number_of_render_windows(long user_index,long *__restrict horizontal_window_count,long *vertical_window_count) {
 long count = players_get_active_user_count();
 if(count>1) {
  long window = player_get_user_from_controller(controller_index_from_user_index(user_index));
  if(window<0 || window>=count) window=0;
  const s_splitscreen_view_config *view=&splitscreen_view_config(rasterizer_get_is_widescreen()->fIsWideScreen!=0,count,window);
  *horizontal_window_count = view->right-view->left>0.5f ? 1:2;
  *vertical_window_count = view->bottom-view->top>0.5f ? 1:2;
 } else {
  *horizontal_window_count=1;
  *vertical_window_count=1;
 }
}

struct s_synchronization_globals;
// match: intrinsic pragma selects hardware instruction form
// @address 0x4bdc10 ?dispose_from_old_map@c_gui_custom_bitmap_storage_manager@@QAAXXZ
void c_gui_custom_bitmap_storage_manager::dispose_from_old_map()
{
  c_data_iterator<s_bitmap_storage_handle_datum> iterator;
  bool freed;
  do {
    internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
    iterator.begin(m_bitmap_storage_items);
    freed = false;
    if (iterator.next()) {
      s_bitmap_storage_handle_datum *slot = iterator.get_datum();
      if (slot->state != _bitmap_storage_state_loading) {
        c_gui_custom_bitmap_storage_item *item = &slot->storage_item;
        item->clear();
        internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
        void *buffer = (void *)item->m_bitmap_pixel_buffer_allocation;
        if (buffer != 0) {
          user_interface_free(buffer);
          item->m_bitmap_pixel_buffer_allocation = 0;
        }
        item->m_bitmap_initialized = false;
        _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_ui_custom_bitmaps_lock].lock_count.value);
        RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_ui_custom_bitmaps_lock].critical_section);
        ::datum_delete(m_bitmap_storage_items, iterator.get_index());
      }
      freed = true;
    }
    _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_ui_custom_bitmaps_lock].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_ui_custom_bitmaps_lock].critical_section);
    if (freed)
      SwitchToThread();
  } while (freed);
  if (m_d3dx_scratch_buffer != 0) {
    user_interface_free(m_d3dx_scratch_buffer);
    m_d3dx_scratch_buffer = 0;
  }
}

// @address 0x485800 ?user_interface_dispose@@YAXXZ
struct s_memory_pool;
void user_interface_dispose(void)
{
  if (network_life_cycle_globals_get()->initialized != 0) {
    c_network_session *session = network_life_cycle_globals_get()->manager.m_target_session;
    if (session != 0 && !session->disconnected()) {
      session->m_disconnection_policy = _network_session_disconnection_allow;
      session->disconnect();
    }
  }
  memset(&user_interface_networking_globals, 0, sizeof(user_interface_networking_globals));
  user_interface_networking_globals.current_error_controller_index = -1;
  user_interface_networking_globals.current_screen_name = -1;
  user_interface_networking_globals.active_alert = -1;
  user_interface_networking_globals.active_dialog = -1;
  user_interface_networking_globals.previous_join_alert = -1;
  content_catalogue_dispose();
  internal_critical_section_enter(k_crit_section_ui_custom_bitmaps_lock);
  if (g_gui_custom_bitmap_storage_manager.m_bitmap_storage_items != 0) {
    data_dispose(g_gui_custom_bitmap_storage_manager.m_bitmap_storage_items);
    g_gui_custom_bitmap_storage_manager.m_bitmap_storage_items = 0;
  }
  internal_critical_section_leave(k_crit_section_ui_custom_bitmaps_lock);
  s_data_array *active_screens = g_window_manager.m_active_screens;
  if (active_screens != 0) {
    data_dispose(active_screens);
    g_window_manager.m_active_screens = 0;
  }
  XCustomUnregisterDynamicActions();
  void *handle = g_message_globals.notification_handle;
  if (handle != 0 && handle != (void *)-1) {
    CloseHandle(handle);
    g_message_globals.notification_handle = 0;
  }
  user_interface_unregister_global_text_parsers();
  if (g_ui_memory_pool != 0) {
    memory_pool_dispose(g_ui_memory_pool);
    g_ui_memory_pool = 0;
  }
}


#if !defined(_XBOX) || defined(__clang__)
extern "C" void lobby_friends_render(long user_index, const rectangle2d *window_bounds, bool is_screenshot);
#endif

// @address 0x485d50 user_interface_render
extern "C" void user_interface_render(
    long controller, long user_index, long window, const rectangle2d *viewport_bounds, long rasterizer_render_surface, bool is_screenshot)
{
    c_rasterizer::begin_high_quality_blend();
    c_rasterizer::set_render_target(0, (c_rasterizer::e_surface)rasterizer_render_surface);
    c_rasterizer::set_render_target(1, c_rasterizer::_surface_none);
    if (VALID_INDEX(window, 5))
        window_manager_render(&g_window_manager, (e_window_index)window, user_index, viewport_bounds, is_screenshot);
#if !defined(_XBOX) || defined(__clang__)
    // PC: the lobby's friends online, drawn under its roster as more of its rows (port/probe/extra/lobby_friends.h)
    if (window == _console_window)
        lobby_friends_render(user_index, viewport_bounds, is_screenshot);
#endif
    if (window == _console_window && TEST_BIT((unsigned long)g_user_interface_globals.flags.peek(), 0))
    {
        struct user_interface_safe_area
        {
            float fraction;
            unsigned long color;
        } safe_areas[] = {
            { 0.0f, 0xffff0000 },
            { 0.05f, 0xffff7f00 },
            { 0.075f, 0xffffff00 },
            { 0.1f, 0xff00ff00 }
        };
        short width = (short)c_rasterizer::render_globals.k_render_resolution_x;
        short height = (short)c_rasterizer::render_globals.k_render_resolution_y;
        for (unsigned long index = 0; index < NUMBEROF(safe_areas); index++)
        {
            point2d points[5];
            points[0].x = (short)(safe_areas[index].fraction * width);
            points[0].y = (short)(safe_areas[index].fraction * height);
            points[1].x = points[0].x;
            points[1].y = (short)((1.0f - safe_areas[index].fraction) * height - 1.0f);
            points[2].x = (short)((1.0f - safe_areas[index].fraction) * width - 1.0f);
            points[2].y = (short)((1.0f - safe_areas[index].fraction) * height - 1.0f);
            points[3].x = (short)((1.0f - safe_areas[index].fraction) * width - 1.0f);
            points[3].y = points[0].y;
            points[4].x = points[0].x;
            points[4].y = points[0].y;
            c_rasterizer::draw_debug_linestrip2d(points, NUMBEROF(points), safe_areas[index].color);
        }
    }
}

typedef char ui_datasource_registry_global_datasources_offset[(offsetof(s_user_interface_globals, global_datasources) == 0x40) ? 1 : -1];
typedef char ui_datasource_registry_global_datasources_count_offset[(sizeof(void *) != 4 || (offsetof(s_user_interface_globals, global_datasources_count) == 0x2240)) ? 1 : -1];

s_user_interface_globals g_user_interface_globals;

extern "C" {
// @address 0x11bc930 g_gui_custom_bitmap_storage_manager
c_gui_custom_bitmap_storage_manager g_gui_custom_bitmap_storage_manager;
}
