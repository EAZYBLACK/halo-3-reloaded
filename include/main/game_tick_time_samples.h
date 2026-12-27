#ifndef MAIN_GAME_TICK_TIME_SAMPLES_H
#define MAIN_GAME_TICK_TIME_SAMPLES_H

#include "cseries/cseries_wrapped.h"

// bits of s_game_tick_time_samples::flags
enum e_game_tick_publishing_flags
{
    _game_published_new_game_tick = 0,
    _game_published_shell_paused,
    _game_published_game_time_unchanged,
    _game_published_game_time_paused,
    _game_published_game_paused,
    _game_published_pregame,
    _game_published_main_time_halted,
    _game_published_game_speed_slowed,
    _game_published_framerate_infinite,
    _game_published_ui_request,
    _game_published_network_playback_client,
    _game_published_maintain_minimal_framerate
};

// main.cpp reserves 20 bytes for each timing accumulator; main_render.cpp reads
// the accumulated seconds at +0xc. Wind consumes the same published samples.
struct s_game_tick_time_samples
{
    c_flags_no_init<long, unsigned long, 12> flags;
    float shell_dt;
    float world_dt;
    float game_dt;
    long elapsed_game_ticks;

    __forceinline bool publishing_flags_empty() const { return flags.is_empty(); }
    __forceinline void reset() { flags.clear(); shell_dt = 0.0f; world_dt = 0.0f; game_dt = 0.0f; elapsed_game_ticks = 0; }
    __forceinline void initialize() { reset(); }
    __forceinline void accum(const s_game_tick_time_samples *incremental)
    {
        flags = incremental->flags;
        shell_dt += incremental->shell_dt;
        world_dt += incremental->world_dt;
        game_dt += incremental->game_dt;
        elapsed_game_ticks = incremental->elapsed_game_ticks;
    }
};

typedef char game_tick_time_samples_size[(sizeof(s_game_tick_time_samples) == 20) ? 1 : -1];

// Published render timing accumulator in TLS.
extern "C" {
extern __declspec(thread) s_game_tick_time_samples *g_main_gamestate_timing_data;
extern __declspec(thread) s_game_tick_time_samples *g_main_render_timing_data;
}

static __forceinline s_game_tick_time_samples *tls_game_tick_time_samples()
{
    return g_main_render_timing_data;
}

#endif // MAIN_GAME_TICK_TIME_SAMPLES_H
