#ifndef GAME_GAME_ENGINE_EVENTS_H
#define GAME_GAME_ENGINE_EVENTS_H

struct s_game_engine_event_data;

void game_engine_send_event(s_game_engine_event_data *event_data);
void game_engine_award_medal(
    int medal, int player_absolute_index, long cause_player_index, long effect_player_index, int *kill_flags);

#endif // GAME_GAME_ENGINE_EVENTS_H
