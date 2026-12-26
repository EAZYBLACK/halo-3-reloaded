#ifndef GAME_GAME_ENGINE_TERRITORIES_TYPES_H
#define GAME_GAME_ENGINE_TERRITORIES_TYPES_H

#include "game/game_engine_area_types.h"
#include "game/game_engine_scoring_globals.h"

// values of s_territory_data::state
enum e_territory_state
{
    _territory_state_normal = 0,
    _territory_state_locked,
    _territory_state_contested,
    _territory_state_capturing,
    k_number_of_territory_states
};

struct s_territory_data : c_area
{
    unsigned short team_capture_time[8];
    unsigned char team_capture_time_in_seconds[8];
    long controlling_team_designator;
    long state;
    __forceinline s_territory_data()
    {
        controlling_team_designator = _multiplayer_team_designator_neutral;
        for (long index = 0; index < 8; ++index)
            team_capture_time_in_seconds[index] = 0;
        for (long index = 0; index < 8; ++index)
            team_capture_time[index] = 0;
        state = _territory_state_normal;
    }
    long get_object_index() const { return m_object_index; }
};
struct s_territory_area_set
{
    s_territory_data areas[8];
    long number_of_areas;
    long team_designator, area_object_type_flags, area_flags;
    __forceinline s_territory_area_set()
    {
        number_of_areas = 0;
        area_object_type_flags = 0;
        area_flags = 0;
    }
    s_territory_data *begin() { return areas; }
    s_territory_data *end() { return areas + number_of_areas; }
    long get_area_count() const { return number_of_areas; }
    s_territory_data &operator[](long index) { return areas[index]; }
    const s_territory_data &operator[](long index) const { return areas[index]; }
};
struct s_territories_globals : s_territory_area_set
{
    long defending_team_index;
    long sudden_death_time_left, grace_period_time_left;
    __forceinline s_territories_globals()
    {
        defending_team_index = -1;
        sudden_death_time_left = -1;
        grace_period_time_left = -1;
    }
};

typedef char territory_data_size[(sizeof(s_territory_data) == 0x84) ? 1 : -1];
typedef char territories_globals_size[(sizeof(s_territories_globals) == 0x43c) ? 1 : -1];

__forceinline s_territories_globals &s_game_engine_globals::territories()
{
    return *(s_territories_globals *)multiplayer_globals_storage;
}

#endif
