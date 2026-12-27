// blamlibxbox/game_time.obj: from the records 0x80668 0x983e0 0xd5d60 0xd5e80 0xf1968 0x17a670 0x1d6ed8 0x1d6f30 0x1d6fb8 0x1d6fe8 0x1d7098 0x1d7148 0x1d7400 0x1d74a0 0x1e1d88 0x23f330 0x2416a0
// @flags /TP /O2
#include "bink/bink_playback_types.h"
#include "interface/controller_inline.h"
#include "sound/sound_pause.h"
#include "memory/tls_data_arrays.h"
#include "sound/sound_manager_types.h"
#include "game/game_time_types.h"
#include "memory/static_arrays.h"
#include "game/game_globals_storage.h"
#include <ppcintrinsics.h>
#include <string.h>
#include <stdlib.h>
#include "cache/restricted_memory_regions.h"
#include "game/game.h"
#include "cutscene/cinematics.h"
#include "game/game_time.h"
#include "math/integer_math.h"
#include "networking/logic/network_session_interface.h"
#include "render/render_water.h"
#include "simulation/simulation_world.h"
#include "game/game_globals.h"
#include "bink/bink_playback.h"
#include "interface/controller_types.h"
#include "simulation/simulation_globals.h"
#include "sound/sound_pause_state_types.h"
#include "cutscene/cinematic_title_types.h"
#include "cutscene/cinematic_globals_types.h"
#include "game/game_time_runtime.h"
#include "cache/restricted_memory_layout.h"
#include "game/game_time_access.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory_regions_inline.h"
#include "multithreading/thread_tls.h"
#include "game/game_time_allocator.h"
#include "interface/user_interface_messages.h"
#include "networking/online/online_globals_types.h"
#include "sound/sound_manager.h"
#include "saved_games/saved_film_timing.h"
#include "saved_games/saved_film_tick.h"
#include "simulation/simulation_world_types.h"
#include "memory/data_inline.h"
#include "game/game_simulation_types.h"
// @address 0x1e6ef0 ?game_time_set_rate_scale_direct@@YAXM@Z


// @address 0x1201e80 game_globals
// @address 0x1201ebc game_time_globals
__declspec(thread) game_time_globals_definition *game_time_globals;
// @address 0x119cb88 g_controller_globals
// @address 0x8295e0 g_simulation_globals
// @address 0x970410 saved_film_manager_globals
// @address 0x97040c g_universal_saved_film_tick




// 0x80668

// @address 0x90668 game_time_get_paused
extern "C" bool game_time_get_paused(void)
{
    bool result = false;
    if (game_time_globals->initialized) {
        // match: 0x2a2f98: preserve the original volatile TLS read in game_time_get_paused.
        bool campaign = static_cast<game_globals_storage *volatile &>(game_globals)->options.game_mode == _game_mode_campaign;
        bool paused = game_is_playback() && !game_is_authoritative_playback();
        const bool allowed = campaign && !paused;
        unsigned short flags = game_time_globals->paused_flags;
        result = flag_test(flags, _game_time_pause_debug);
        if (flag_test(flags, _game_time_pause_ui) || flag_test(flags, _game_time_pause_postgame))
            result = allowed | result;
        if (flag_test(flags, _game_time_pause_controller0_removal) || flag_test(flags, _game_time_pause_controller1_removal) || flag_test(flags, _game_time_pause_controller2_removal) || flag_test(flags, _game_time_pause_controller3_removal))
            result = allowed | result;
        if (flag_test(flags, _game_time_pause_xbox_guide_ui))
            result = allowed | result;
    }
    return result;
}

float game_time_get_safe_in_seconds()
{
    if (game_time_globals != 0 && game_time_globals->initialized)
        return game_ticks_to_seconds((float)game_time_globals->time);
    return 0.0f;
}

void __tls_set_g_game_time_globals_allocator(void *new_address);
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_time_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x1e6d30: assumption keeps the zero alignment-bits load (li r7,0) in reserve_memory.
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_register_member(k_game_state_shared_region, name, type, size, alignment_bits, __tls_set_g_game_time_globals_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

void game_time_initialize()
{
    
game_time_globals = (game_time_globals_definition *)g_game_time_globals_allocator.reserve_memory(
        "game time globals", 0, sizeof(game_time_globals_definition), 0);
    memset(game_time_globals, 0, sizeof(game_time_globals_definition));
}
void game_time_initialize_for_new_map()
{
    memset(game_time_globals, 0, sizeof(game_time_globals_definition));
    // match: 0x1e6d88: preserve the original volatile TLS read during new-map initialization.
    game_time_globals->tick_rate = static_cast<game_globals_storage *volatile &>(game_globals)->options.game_tick_rate;
    game_time_globals->tick_length = 1.0f / (float)game_time_globals->tick_rate;
    game_time_globals->speed = 1.0f;
    game_time_globals->initialized = true;
}
void game_time_dispose_from_old_map()
{
    if (game_time_globals != 0 && game_time_globals->initialized)
        game_time_globals->initialized = false;
}

// @address 0x233de8 ?game_time_dispose@@YAXXZ
void game_time_dispose()
{
}
void game_time_set_rate_scale_direct(float rate_scale)
{
    // match: 0x1e6ef0: preserve the original volatile TLS read for the direct rate-scale options.
    const game_options *options = &static_cast<game_globals_storage *volatile &>(game_globals)->options;
    float scale = rate_scale > 0.01f ? rate_scale : 0.01f;
    int ticks_per_second = (int)((float)options->game_tick_rate / scale + 0.5f);
    game_time_globals->tick_rate = (short)ticks_per_second;
    game_time_globals->tick_length = 1.0f / (float)ticks_per_second;
    game_time_globals->speed = (float)options->game_tick_rate / (float)ticks_per_second;
}

// @address 0x3d264 k_game_time_pause_reason_for_controller
// @rdata 0x8203d264..0x8203d274
extern "C" {
const long k_game_time_pause_reason_for_controller[4] = { _game_time_pause_controller0_removal, _game_time_pause_controller1_removal, _game_time_pause_controller2_removal, _game_time_pause_controller3_removal };
}
// @rdata-end

static __forceinline bool game_time_pause_reason_test(long reason)
{
    if (game_time_globals->initialized)
        return (game_time_globals->paused_flags >> reason) & 1;
    return false;
}

static __forceinline void game_time_pause_flag_set(long bit, bool set)
{
    long mask = 1 << bit;
    unsigned short flags;
    if (set)
        flags = mask | game_time_globals->paused_flags;
    else
        flags = game_time_globals->paused_flags & ~mask;
    game_time_globals->paused_flags = flags;
}

static __forceinline long game_time_pausing_allowed(game_globals_storage *game_globals)
{
    if (game_globals->options.game_mode == _game_mode_campaign && game_is_or_was_cooperative()) {
        bool local_simulation = true;
        if (game_globals->options.game_simulation == _game_simulation_synchronous_client || game_globals->options.game_simulation == _game_simulation_distributed_client)
            local_simulation = false;
        if (local_simulation && user_interface_squad_get_machine_count() <= 1)
            return true;
        return false;
    }
    return true;
}


static __forceinline bool game_time_pause_reason_mask_test(long reason)
{
    if (game_time_globals->initialized)
        return (game_time_globals->paused_flags & (1 << reason)) != 0;
    return false;
}





// 0x1d6fe8
static __forceinline bool game_time_user_interface_active()
{
    return bink_globals.initialized && bink_globals.playing;
}

// @address 0x1e6e40 game_time_set_paused
extern "C" void game_time_set_paused(bool paused, long reason)
{
    game_time_globals_definition *globals = game_time_globals;
    if (paused)
        globals->paused_flags = (1 << reason) | globals->paused_flags;
    else
        globals->paused_flags = globals->paused_flags & ~(1 << reason);
    game_time_update_paused_flags();
    cinematic_game_pause_handler(game_time_get_paused());
    if (game_time_get_paused()) {
        if (g_sound_manager_globals->paused != 1)
            sound_pause(_sound_pause_state_pausing, true);
    } else if (g_sound_manager_globals->paused != 0) {
        sound_pause(_sound_pause_state_resuming, false);
    }
}

// @address 0x1e6fa0 game_time_update_paused_flags
extern "C" void game_time_update_paused_flags(void)
{
    game_time_globals_definition *globals = game_time_globals;
    if (!globals->initialized || (globals->paused_flags & FLAG(_game_time_pause_recursion_lock_internal)))
        return;
    // match: 0x1e6fa0: preserve the original volatile TLS-slot read before setting the pause flags.
    game_globals_storage *game = static_cast<game_globals_storage *volatile &>(game_globals);
    // match: 0x1e6fa0: volatile pointer cast preserves memory access order
    ((volatile game_time_globals_definition *)globals)->paused_flags |= FLAG(_game_time_pause_recursion_lock_internal);

    unsigned char can_pause = game_time_pausing_allowed(game);
    if (game_time_user_interface_active())
        can_pause = false;

    if (flag_test(globals->paused_flags, _game_time_pause_ui) && !can_pause)
        game_time_set_paused(0, _game_time_pause_ui);

    const long *pause_reasons = k_game_time_pause_reason_for_controller;
    e_controller_index controller_index = _controller0;
    do {
        c_controller_interface *controller = &g_controller_globals.controller[controller_index];
        // match: 0x1e6fa0: unsigned-short read keeps the controller flag test an unsigned compare (cmplwi).
        if (controller_in_use(controller) && !((unsigned short)controller->m_state_flags.m_storage & FLAG(_attached_bit)) && can_pause && controller->m_user_index != -1) {
            game_time_set_paused(1, pause_reasons[controller_index]);
        } else if (game_time_pause_reason_mask_test(pause_reasons[controller_index])) {
            game_time_set_paused(0, pause_reasons[controller_index]);
        }
        controller_index = next_controller(controller_index);
    } while (controller_index != k_no_controller);

    if (g_message_globals.m_xbox_guide_active) {
        if (can_pause && !game_time_pause_reason_test(_game_time_pause_xbox_guide_ui))
            game_time_set_paused(1, _game_time_pause_xbox_guide_ui);
    } else if (game_time_pause_reason_test(_game_time_pause_xbox_guide_ui)) {
        game_time_set_paused(0, _game_time_pause_xbox_guide_ui);
    }
    game_time_pause_flag_set(0, false);
}
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_time_globals_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
void __tls_set_g_cinematic_globals_allocator(void *new_address)
{
    cinematic_globals = (s_cinematic_globals_definition *)new_address;
}

// @address 0x1e7310 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_game_time_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_time_globals_allocator>::deallocate(
    void *allocation)
{
    long member_index = m_member_index;
    game_time_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, member_index);
}



static __forceinline bool game_time_saved_film_in_progress()
{
    // match: 0x1f1d00: preserve the original volatile TLS read in the saved-film predicate.
    game_globals_storage *globals = static_cast<game_globals_storage *volatile &>(game_globals);
    bool result = false;
    if (globals && globals->game_in_progress && !globals->initializing && globals->map_active)
        result = true;
    return result;
}

// 0x1e1d88
// @address 0x1f1d00 saved_film_manager_seeking
extern "C" unsigned char saved_film_manager_seeking(long *seek_time_available_out)
{
    bool result = false;
    s_saved_film_manager_globals *timers = &saved_film_manager_globals;
    if (game_time_saved_film_in_progress() && game_is_playback() && timers->saved_film.get_film_state() == _saved_film_open_for_read) {
        long limit = timers->seek_film_tick;
        long now = g_universal_saved_film_tick.peek();
        if (timers->seek_film_tick != -1 && limit >= now) {
            *seek_time_available_out = limit - now;
            result = 1;
        }
    }
    return result;
}

class c_simulation_world;



// match: 0xa8190: helper boundary retains the networked predicate materialization.
static __forceinline bool game_time_is_networked(const game_options *options)
{
    bool result = false;
    if ((unsigned long)(options->game_simulation - 2) <= 3)
        result = true;
    return result;
}

static __forceinline long game_time_simulation_time_get_maximum_available(bool *match_remote_time)
{
    long maximum_available = 0x7fffffff;
    *match_remote_time = false;
    if (g_simulation_globals.initialized)
    {
        c_simulation_world *world = g_simulation_globals.world;
        if (world->m_world_type != _simulation_world_type_none)
        {
            if (world->is_out_of_sync())
                maximum_available = 0;
            else
                maximum_available = simulation_world_time_get_available(world, match_remote_time, 0);
        }
    }
    return maximum_available;
}

static __forceinline bool game_time_update_in_progress(const game_globals_storage *globals)
{
    bool result = false;
    if (globals && globals->game_in_progress && !globals->initializing && globals->map_active)
        result = true;
    return result;
}

static __forceinline void game_time_advance_rate_scale_timer(float &timer, float seconds)
{
    const float &previous_timer = timer;
    timer = previous_timer + seconds;
}

// @address 0xa8190
bool game_time_update(float world_dt, float *elapsed_game_dt, long *game_ticks_elapsed_out)
{
    bool result = false;
    float game_seconds_elapsed = 0.0f;
    float game_ticks = 0.0f;
    long game_ticks_target = 0;
    long game_ticks_limit = 0;
    long game_ticks_elapsed = 0;
    float game_ticks_leftover = 0.0f;
    bool clamped = false;

    game_time_update_paused_flags();
    if (game_is_playback())
        game_time_globals->speed = saved_film_manager_globals.playback_game_speed;

    // match: 0xa8190: preserve the original volatile TLS snapshot read in game_time_update.
    const game_globals_storage *game = static_cast<game_globals_storage *volatile &>(game_globals);
    if (game_time_update_in_progress(game) && game_time_globals->rate_scale_duration > 0.0f)
    {
        game_time_advance_rate_scale_timer(game_time_globals->rate_scale_timer, world_dt);
        if (game_time_globals->rate_scale_timer < game_time_globals->rate_scale_duration)
        {
            float fraction = game_time_globals->rate_scale_timer / game_time_globals->rate_scale_duration;
            float scale = (1.0f - fraction) * game_time_globals->rate_scale_initial + fraction * game_time_globals->rate_scale_final;
            game_time_set_rate_scale_direct(scale);
        }
        else
        {
            game_time_set_rate_scale_direct(game_time_globals->rate_scale_final);
            game_time_globals->rate_scale_duration = 0.0f;
        }
    }

    if (game_time_update_in_progress(game) && !game_time_get_paused() && game_time_globals->speed > 0.0f)
    {
        game_time_globals_definition *globals = game_time_globals;
        bool match_remote_time = false;
        bool unrestricted_time = false;
        if (inl_cinematic_in_progress())
            unrestricted_time = true;

        if (game_time_is_networked(&game->options) || game_is_playback())
        {
            game_ticks_limit = game_time_simulation_time_get_maximum_available(&match_remote_time);
            long film_ticks = 0;
            if (saved_film_manager_seeking(&film_ticks))
                game_ticks_limit = game_ticks_limit <= film_ticks ? game_ticks_limit : film_ticks;
        }
        else
            game_ticks_limit = globals->tick_rate * 5;

        if (!match_remote_time && !unrestricted_time)
        {
            float speed = (globals->speed > 1.0f ? globals->speed : 1.0f) < 5.0f
                ? (globals->speed > 1.0f ? globals->speed : 1.0f) : 5.0f;
            long maximum_ticks = (long)(2.0f * speed + 0.5f);
            game_ticks_limit = game_ticks_limit <= maximum_ticks ? game_ticks_limit : maximum_ticks;
        }

        game_seconds_elapsed = world_dt * globals->speed;
        game_ticks = game_seconds_elapsed * (float)globals->tick_rate + globals->leftover_ticks;
        game_ticks_target = (long)game_ticks;
        if (match_remote_time)
        {
#if !defined(_XBOX) || defined(__clang__)
            // A client in a synchronous (co-op) game follows the host's clock smoothly (from Summer's halo-3 port,
            // v0.10.2): it keeps a small buffer of the host's updates and runs slightly faster or slower to hold it,
            // instead of the retail catch-up that stutters at high frame rates.
            static long s_pll_last_time = -1;
            static float s_pll_smooth_buf = 0.45f;
            static float s_pll_target_buf = 0.45f;

            const float raw_ticks = game_seconds_elapsed * (float)globals->tick_rate;
            const float dt_sec = world_dt > 0.0f
                ? (world_dt < 0.25f ? world_dt : 0.25f) : 0.0f;
            const float inst_buf = (float)game_ticks_limit - globals->leftover_ticks;

            if (s_pll_last_time < 0 || globals->time < s_pll_last_time || globals->time - s_pll_last_time > 8)
            {
                s_pll_smooth_buf = inst_buf;
                s_pll_target_buf = 0.45f;
            }
            else
            {
                float alpha = dt_sec * 5.0f;
                if (alpha > 1.0f) alpha = 1.0f;
                s_pll_smooth_buf += alpha * (inst_buf - s_pll_smooth_buf);

                s_pll_target_buf -= dt_sec * 0.15f;
                if (s_pll_target_buf < 0.35f) s_pll_target_buf = 0.35f;
                if (game_ticks_limit == 0 && globals->leftover_ticks > 0.70f)
                {
                    s_pll_target_buf += dt_sec * 1.2f;
                    if (s_pll_target_buf > 0.90f) s_pll_target_buf = 0.90f;
                }
            }

            const float err = s_pll_smooth_buf - s_pll_target_buf;
            float rate_adjust = err * 0.14f;
            const float max_speedup = game_ticks_limit >= 3 ? 0.25f : 0.12f;
            if (rate_adjust < -0.04f) rate_adjust = -0.04f;
            else if (rate_adjust > max_speedup) rate_adjust = max_speedup;

            const float scaled_ticks = raw_ticks * (1.0f + rate_adjust);
            game_ticks = scaled_ticks + globals->leftover_ticks;
            game_ticks_target = (long)game_ticks;

            if (game_ticks_limit > 7)
            {
                game_ticks_elapsed = game_ticks_limit - 1;
                game_ticks_leftover = 0.0f;
                game_seconds_elapsed = (float)game_ticks_elapsed * globals->tick_length;
                s_pll_smooth_buf = 1.0f;
            }
            else if (game_ticks_target > game_ticks_limit)
            {
                game_ticks_elapsed = game_ticks_limit;
                game_ticks_leftover = 0.9999f;
                game_seconds_elapsed = (float)game_ticks_elapsed * globals->tick_length;
                s_pll_target_buf += 0.25f;
                if (s_pll_target_buf > 0.90f) s_pll_target_buf = 0.90f;
            }
            else
            {
                game_ticks_elapsed = game_ticks_target;
                game_ticks_leftover = game_ticks - (float)game_ticks_elapsed;
                game_seconds_elapsed = scaled_ticks * globals->tick_length;
            }
            s_pll_last_time = globals->time + game_ticks_elapsed;
            result = true;
            game_time_globals->leftover_ticks = game_ticks_leftover;
            if (elapsed_game_dt) *elapsed_game_dt = game_seconds_elapsed;
            if (game_ticks_elapsed_out) *game_ticks_elapsed_out = game_ticks_elapsed;
            return result;
#else
            if (game_ticks_target > game_ticks_limit)
            {
                game_ticks_elapsed = game_ticks_limit - 1 < 0 ? 0 : game_ticks_limit - 1;
                clamped = true;
            }
            else if (game_ticks_target + 7 < game_ticks_limit)
            {
                game_ticks_elapsed = game_ticks_limit - 1 < 0 ? 0 : game_ticks_limit - 1;
                clamped = true;
            }
            else if (game_ticks_target + 1 < game_ticks_limit)
            {
                game_ticks_elapsed = game_ticks_target + 1;
                clamped = true;
            }
            else if (game_ticks_target + 1 > game_ticks_limit)
            {
                game_ticks_elapsed = game_ticks_target - 1 < 0 ? 0 : game_ticks_target - 1;
                clamped = true;
            }
            else
                game_ticks_elapsed = game_ticks_target;
#endif
        }
        else if (game_ticks_target > game_ticks_limit)
        {
            game_ticks_elapsed = game_ticks_limit;
            clamped = true;
        }
        else
            game_ticks_elapsed = game_ticks_target;

        if (clamped)
        {
            game_ticks_elapsed = game_ticks_limit;
            game_seconds_elapsed = (float)game_ticks_elapsed * globals->tick_length;
        }
        else
            game_ticks_leftover = game_ticks - (float)game_ticks_elapsed;
        result = true;
    }
    game_time_globals->leftover_ticks = game_ticks_leftover;
    if (elapsed_game_dt)
        *elapsed_game_dt = game_seconds_elapsed;
    if (game_ticks_elapsed_out)
        *game_ticks_elapsed_out = game_ticks_elapsed;
    return result;
}


game_time_globals_allocator_type g_game_time_globals_allocator;
