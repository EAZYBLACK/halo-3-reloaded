#ifndef GAME_GAME_ENGINE_EVENT_DATA_H
#define GAME_GAME_ENGINE_EVENT_DATA_H

#include <stddef.h>

// Shared 40-byte event passed to game_engine_send_event and the
// simulation/event-response consumers. March's send-event assertion checks
// the identifier field. The event
// initializers store a word at +0x20 and a halfword at +0x24.
struct s_game_engine_event_data
{
    long event_type;
    long event;
    long event_identifier;
    long audience_player_index;
    long cause_player_index;
    long cause_team_index;
    long effect_player_index;
    long effect_team_index;
    long event_quantity;
    short territory_index;
};

typedef char game_engine_event_data_size[(sizeof(s_game_engine_event_data) == 40) ? 1 : -1];
typedef char game_engine_event_data_off_territory_index[(offsetof(s_game_engine_event_data, territory_index) == 0x24) ? 1 : -1];

static __forceinline void game_engine_initialize_event(long event_type, long event, s_game_engine_event_data *event_data)
{
    event_data->event_type = event_type;
    event_data->event = event;
    event_data->event_identifier = -1;
    event_data->audience_player_index = -1;
    event_data->cause_player_index = -1;
    event_data->cause_team_index = -1;
    event_data->effect_player_index = -1;
    event_data->effect_team_index = -1;
    event_data->event_quantity = 0;
    event_data->territory_index = -1;
}

#endif // GAME_GAME_ENGINE_EVENT_DATA_H
