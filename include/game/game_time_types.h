#ifndef GAME_GAME_TIME_TYPES_H
#define GAME_GAME_TIME_TYPES_H

// bits of game_time_globals_definition::paused_flags
enum e_game_time_pause_reason
{
    _game_time_pause_recursion_lock_internal = 0,
    _game_time_pause_debug,
    _game_time_pause_ui,
    _game_time_pause_controller0_removal,
    _game_time_pause_controller1_removal,
    _game_time_pause_controller2_removal,
    _game_time_pause_controller3_removal,
    _game_time_pause_xbox_guide_ui,
    _game_time_pause_postgame,
    k_game_time_pause_reason_count
};

// Global game time state: tick rate, current time, pause tick, and time-scale blending.
struct game_time_globals_definition {
    unsigned char initialized;
    char pad1;
    unsigned short paused_flags;
    short tick_rate;
    float tick_length;
    long time;
    float speed;
    float leftover_ticks;
    float rate_scale_timer;
    float rate_scale_duration;
    float rate_scale_initial;
    float rate_scale_final;
    long game_message_tick;
};

typedef char game_time_globals_size_must_be_44[(sizeof(game_time_globals_definition) == 44) ? 1 : -1];

// Thread-local game time state (TLS slot 0x831df6bc), owned by game_time.cpp (March 2007 debug name and type).
extern __declspec(thread) game_time_globals_definition *game_time_globals;

#endif // GAME_GAME_TIME_TYPES_H
