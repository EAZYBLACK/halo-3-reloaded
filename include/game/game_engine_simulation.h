#ifndef GAME_GAME_ENGINE_SIMULATION_H
#define GAME_GAME_ENGINE_SIMULATION_H

enum
{
    _game_engine_event_audience_cause_player = 0,
    _game_engine_event_audience_cause_team,
    _game_engine_event_audience_effect_player,
    _game_engine_event_audience_effect_team,
    _game_engine_event_audience_all,
    k_number_of_game_engine_event_audiences
};

// Functions defined in tu/blamlibxbox/game_engine_simulation.cpp.

struct s_game_engine_event_data;

long game_engine_globals_get_gamestate_index(void);
long game_engine_globals_get_statborg_gamestate_index(void);
long game_engine_globals_get_player_gamestate_index(short absolute_player_index);
void game_engine_promote_to_simulation_authority(void);
void game_engine_events_update(void);
void game_engine_event_build_player_response_list(struct s_game_engine_event_data const * event_data, long * player_response_list, long player_response_list_max_count,
	struct s_game_engine_event_data const * player_response_list_count_out);
extern "C" void game_engine_handle_event(const s_game_engine_event_data *event_data, bool queue_event);
bool game_engine_globals_apply_simulation_update(unsigned long update_mask, long state_data_size, const void *state_data);

struct s_multiplayer_event_response_definition;

s_multiplayer_event_response_definition *audience_member_find_response(long player_index, const s_game_engine_event_data *event_data);
s_multiplayer_event_response_definition *find_event_response(long player_index, const s_game_engine_event_data *event_data, long audience);
extern "C" void player_submit_event_response(long player_index, const s_game_engine_event_data *event_data, s_multiplayer_event_response_definition *response_definition);
extern "C" void player_submit_event_response_sounds(long player_index, const s_game_engine_event_data *event_data, s_multiplayer_event_response_definition *response_definition);

enum e_simulation_entity_type;
e_simulation_entity_type game_engine_globals_get_simulation_entity_type(void);

#endif // GAME_GAME_ENGINE_SIMULATION_H
