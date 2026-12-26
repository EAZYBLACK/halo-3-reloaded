// blamlibxbox/saved_film_snippet.obj: from the records 0x1e1c98 0x1e20f0 0x1e2b20 0x280130 0x280198 0x3bc810
// @flags /TP /O2 /Oc
// @address 0x8e62f8 ?g_camera_globals@@3Us_camera_globals@@A
// @address 0x3d2d28 ?print@?$c_static_string@$0DA@@@QAAPBDPBDZZ
// @address 0x970410 saved_film_manager_globals
// @address 0x8295e0 g_simulation_globals
// @address 0x1201f0c g_director_globals
// @address 0x12020cc ?g_observer_globals@@3PAUs_observer_globals@@A
// @address 0x97040c g_universal_saved_film_tick
#include "saved_games/saved_film_work_types.h"
#include "memory/tls_globals.h"
#include "camera/camera_globals.h"
#include "game/game_globals_storage.h"
#include <stdio.h>
#include "math/real_math.h"
#include <stdarg.h>
#include "cache/cache_file_tag_resource_runtime.h"
#include "camera/observer.h"
#include "saved_games/saved_film_snippet.h"
#include "camera/director.h"
#include "saved_games/saved_film.h"
#include "simulation/simulation_world.h"
#include "camera/observer_director.h"
#include "simulation/simulation_globals.h"
#include "game/player_types.h"
#include "simulation/simulation_world_types.h"
#include "camera/camera_mode_types.h"
#include "game/player_mapping_types.h"
#include "saved_games/saved_film_globals.h"
#include "saved_games/saved_film_timing.h"
#include "saved_games/saved_film_recording_types.h"
#include "saved_games/saved_film_encoding.h"
#include "camera/camera_types.h"
#include "camera/observer_globals_types.h"
#include "saved_games/saved_film_snippet_internals.h"
#include "camera/saved_film_director_internals.h"
#include "saved_games/saved_film_tick.h"
#include "game/game_state_accessors.h"
#include "game/player_absolute_index.h"

// @address 0x1f1c10 saved_film_manager_notify_reverted_gamestate_loaded
extern "C" void saved_film_manager_notify_reverted_gamestate_loaded(long history_record_index, long update_number, const void *gamestate, long gamestate_size)
{
    if (saved_film_manager_globals.seek_film_tick != -1 && saved_film_snippet_globals.current_state != _saved_film_snippet_state_none)
        saved_film_snippet_finished_revert_for_seek(update_number, gamestate, gamestate_size);
    if (game_in_progress_inline())
        simulation_world_notify_playback_control(g_simulation_globals.world, _network_synchronous_playback_control_revert, history_record_index, update_number);
}

// @address 0x291570 saved_film_history_record_manager_get_current_working_record_index
extern "C" long saved_film_history_record_manager_get_current_working_record_index(s_saved_film_history_archive_record *markers)
{
    long last_recorded_index = -1;
    for (long marker_index = 0; marker_index < k_saved_film_history_record_count; marker_index++)
    {
        if (markers[marker_index].working)
            last_recorded_index = marker_index;
    }
    return last_recorded_index;
}

// @address 0x2915d8 saved_film_history_record_manager_get_closest_record_less_than_tick
extern "C" long saved_film_history_record_manager_get_closest_record_less_than_tick(s_saved_film_history_archive_record *markers, long film_tick, bool chapters_only)
{
    long best_index = -1;
    long best_tick = 0;
    for (long marker_index = 0; marker_index < k_saved_film_history_record_count; marker_index++)
    {
        s_saved_film_history_archive_record *marker = &markers[marker_index];
        if (marker->valid && marker->film_tick <= film_tick &&
            (best_index == -1 || film_tick - marker->film_tick < film_tick - best_tick) &&
            (!chapters_only || marker->chapter))
        {
            best_index = marker_index;
            best_tick = marker->film_tick;
        }
    }
    return best_index;
}

template<long k_maximum_count>
const char *c_static_string<k_maximum_count>::print(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    _vsnprintf(m_string, k_maximum_count - 1, format, args);
    m_string[k_maximum_count - 1] = 0;
    return m_string;
}
template const char *c_static_string<48>::print(const char *format, ...);

static __forceinline bool saved_film_snippet_user_is_active(long user_index)
{
    bool result = false;
    if (user_index != -1)
        result = tls_player_mapping_globals()->output_user_player_mapping[user_index] != -1;
    return result;
}

static __forceinline c_saved_film_director *saved_film_snippet_get_director(long user_index)
{
    s_director_globals *globals = g_director_globals;
    s_director_storage *storage = globals->directors + user_index;
    return static_cast<c_saved_film_director *>(storage->get_director());
}

// @address 0x1f2068 saved_film_manager_set_director_state
extern "C" void saved_film_manager_set_director_state(s_saved_film_manager_user_director_state *director_state)
{
    int lock = ::tag_resources_lock_game();
    for (long user_index = 0; user_index < 4; ++user_index)
    {
        s_saved_film_snippet_player_state *saved_player = &director_state[user_index].player;
        if (saved_film_snippet_user_is_active(user_index) &&
            saved_film_snippet_get_director(user_index)->get_type() == _director_mode_saved_film && saved_player->valid)
        {
            c_saved_film_director *director = saved_film_snippet_get_director(user_index);
            s_saved_film_manager_user_director_state *state = &director_state[user_index];
            observer_clear((s_observer *)(&g_observer_globals->observers[user_index]));
            director->force_set_camera_mode(state->camera_mode, 0.0f);
            long camera_index = state->desired_camera_mode;
            director->m_watched_player_index = -1;
            director->m_desired_camera_mode = camera_index;
            director->get_camera()->set_target(-1);
            c_camera *camera = director->get_camera();
            long absolute_index = saved_player->camera_target_player_absolute_index;
            long player_index;
            player_datum *player = 0;
            if (absolute_index != -1)
                player = (player_datum *)datum_try_and_get_absolute(tls_player_data(), absolute_index);
            if (player)
                player_index = player_index_from_absolute_player_index(absolute_index);
            if (player)
            {
                if (!(player->flags & FLAG(_player_left_game_bit)))
                {
                    director_set_watched_player(director, player_index);
                    if (!director_in_free_camera_mode(director))
                    {
                        long unit_index = player->unit_index;
                        if (unit_index == -1)
                            unit_index = player->dead_unit_index;
                        camera->set_target(unit_index);
                    }
                }
            }
            camera->set_position(&state->position);
            camera->set_forward(&state->forward);
        }
    }
    ::tag_resources_unlock_game((*(long *)(&lock)));
}

// @address 0x1f2a98 ?saved_film_manager_perform_revert@@YAXPAX@Z
void saved_film_manager_perform_revert(void *set_director_state_out)
{
    long tick = g_universal_saved_film_tick;
    if (saved_film_manager_globals.seek_film_tick != -1 && saved_film_manager_globals.seek_film_tick <= tick)
    {
        long marker_index = saved_film_history_record_manager_get_closest_record_less_than_tick(saved_film_history_globals.archive_records, saved_film_manager_globals.seek_film_tick, false);
        if (marker_index != -1)
            saved_film_history_revert_internal(marker_index);

        if (saved_film_manager_snippets_available())
        {
            if (saved_film_snippet_globals.current_state == _saved_film_snippet_state_previewing_waiting_for_seek)
            {
                saved_film_snippet_globals.current_state = _saved_film_snippet_state_previewing;
                saved_film_manager_update_seeking(g_universal_saved_film_tick);
            }
            else
            {
                if (saved_film_snippet_globals.current_state == _saved_film_snippet_state_resetting &&
                    g_universal_saved_film_tick == saved_film_snippet_globals.recording_start_tick)
                {
                    saved_film_manager_set_director_state(saved_film_snippet_globals.start_recording_director_state);
                    saved_film_snippet_initialize_state();
                    *(unsigned char *)set_director_state_out = 1;
                }
                saved_film_manager_update_seeking(g_universal_saved_film_tick);
            }
        }
        else
        {
            saved_film_manager_update_seeking(g_universal_saved_film_tick);
        }
    }
    else
    {
        if (saved_film_manager_globals.desired_revert_type != _saved_film_revert_none)
        {
            long pending_index = saved_film_history_get_target_record_index_by_revert_type(saved_film_manager_globals.desired_revert_type);
            if (pending_index != -1)
                saved_film_history_revert_internal(pending_index);
        }
        else if (saved_film_manager_globals.desired_revert_index != -1)
        {
            long other_index = saved_film_manager_globals.desired_revert_index;
            if (other_index == 0)
            {
                saved_film_manager_globals.authored_cam_set_for_user.clear();
                other_index = saved_film_manager_globals.desired_revert_index;
            }

            bool active = false;
            if (saved_film_history_globals.archive_records[other_index].valid)
                active = saved_film_history_revert_internal(other_index);
            if (!active && !saved_film_manager_globals.playback_aborted)
            {
                saved_film_manager_globals.playback_aborted = true;
                saved_film_manager_globals.playback_abort_reason = _saved_film_playback_history_failed_to_revert_by_index;
            }
        }
    }

    for (long user_index = 0; user_index < 4; ++user_index)
    {
        if (saved_film_snippet_user_is_active(user_index) &&
            g_director_globals->directors[user_index].get_director()->get_type() == _director_mode_saved_film)
        {
            s_director_globals *globals = g_director_globals;
            static_cast<c_saved_film_director *>(globals->directors[user_index].get_director())->m_speed_controlled_by_trigger = false;
            float value = -g_camera_globals.saved_film_rewind_fade_in_time;
            globals->fade_timer = value;
            globals->fade_maximum = value;
        }
    }
    saved_film_manager_globals.desired_revert_type = _saved_film_revert_none;
    saved_film_manager_globals.desired_revert_index = -1;
}
