#ifndef GAME_GAME_ENGINE_JUGGERNAUT_EVENTS_H
#define GAME_GAME_ENGINE_JUGGERNAUT_EVENTS_H

// Accepted juggernaut caller uses the raw kill flag word.
extern "C" void game_engine_player_killed_player(const void *engine, long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire, unsigned long special_kill_flags, long consecutive_kill_count);

#endif // GAME_GAME_ENGINE_JUGGERNAUT_EVENTS_H
