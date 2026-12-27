#ifndef GAME_GAME_ALLEGIANCE_H
#define GAME_GAME_ALLEGIANCE_H

#include "cache/restricted_memory_region_types.h"
#include "game/game_types.h"

enum
{
    _allegiance_incident_accident = 0,
    _allegiance_incident_betrayal,
    _allegiance_incident_forgive,
    _allegiance_incident_critical
};

// Functions defined in tu/blamlibxbox/game_allegiance.cpp that other units call.

struct game_allegiance;

void game_allegiance_broken(struct game_allegiance * _sym_p0, bool currently_broken, bool permanently_broken, bool propagate_broken);
void __tls_set_g_game_allegiance_globals_allocator(void *new_address);
extern "C" long game_get_player_team(long player_index);
extern "C" void game_allegiance_propogate_broken(long team1_index, long team2_index, bool currently_broken, bool permanently_broken);
bool game_team_is_friendly(e_game_team our_team, e_game_team other_team);
bool game_team_is_enemy(e_game_team our_team, e_game_team other_team);
bool game_team_is_ally(e_game_team our_team, e_game_team other_team);
bool game_team_is_traitor(e_game_team our_team, e_game_team other_team);
bool game_allegiance_remove(e_game_team team1_index, e_game_team team2_index);
bool game_allegiance_incident(e_game_team aggressor_team_index, e_game_team victim_team_index, short incident);
void game_allegiance_provoke(e_game_team aggressor_team_index, e_game_team victim_team_index);
void game_allegiance_create(e_game_team team1_index, bool team1_suspicious, e_game_team team2_index, bool team2_suspicious, short incident_threshold, short incident_decay_time);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_shared_region,
	static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_game_allegiance_globals_allocator> g_game_allegiance_globals_allocator;

typedef t_restricted_allocation_manager<k_game_state_shared_region,
	static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_game_allegiance_globals_allocator> t_game_allegiance_allocation_manager;

void game_allegiance_initialize();
void game_allegiance_dispose();
void game_allegiance_initialize_for_new_map();
void game_allegiance_dispose_from_old_map();

#endif // GAME_GAME_ALLEGIANCE_H
