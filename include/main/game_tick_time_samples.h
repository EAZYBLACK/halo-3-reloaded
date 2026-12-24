#ifndef MAIN_GAME_TICK_TIME_SAMPLES_H
#define MAIN_GAME_TICK_TIME_SAMPLES_H

#include "cseries/cseries_wrapped.h"

// main.cpp reserves 20 bytes for each timing accumulator; main_render.cpp reads
// the accumulated seconds at +0xc. Wind consumes the same published samples.
struct s_game_tick_time_samples
{
    union
    {
        long count;
        c_flags_no_init<long, unsigned long, 12> flags;
    };
    float shell_dt;
    float world_dt;
    float game_dt;
    long elapsed_game_ticks;

    __forceinline bool publishing_flags_empty() const { return ((unsigned long)count & 0xfff) == 0; }
    __forceinline void reset() { count = 0; shell_dt = 0.0f; world_dt = 0.0f; game_dt = 0.0f; elapsed_game_ticks = 0; }
    __forceinline void initialize() { reset(); }
    __forceinline void accum(const s_game_tick_time_samples *samples)
    {
        count = samples->count;
        shell_dt += samples->shell_dt;
        world_dt += samples->world_dt;
        game_dt += samples->game_dt;
        elapsed_game_ticks = samples->elapsed_game_ticks;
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
