#ifndef GAME_GAME_ENGINE_H
#define GAME_GAME_ENGINE_H

#include "cache/restricted_memory_region_types.h"
#include "game/game_types.h"

// Functions defined in tu/blamlibxbox/game_engine.cpp.

class c_game_statborg;
struct game_engine_interface_state;
union real_point3d;
struct s_multiplayer_weapon_tracker;
enum e_game_engine_end_condition;

void game_engine_update_player_sitting_out(void);
bool game_engine_running(void);
c_game_statborg *game_engine_get_statborg(void);
void game_engine_update_after_game(void);
bool game_engine_player_has_shield(long player_index);
void game_engine_build_allowable_team_designators(void);
long game_engine_get_player_score_for_display(long team_index, bool combined);
long game_engine_get_player_score(long player_index);
long game_engine_get_score_to_win_round(void);
bool game_engine_player_is_playing(long player_index);
short get_ever_active_team_or_player_count(void);
long game_engine_get_player_place(long player_index);
bool game_engine_are_teams_tied(void);
bool game_engine_are_players_tied(void);
bool game_engine_in_round(void);
long game_engine_get_round(void);
long game_engine_choose_winner_index(void);
bool game_engine_adjust_player_score(long player_index, long score_adjustment);
void game_engine_end_round_with_winner(long winner_index, bool end_game_instead_of_round, e_game_engine_end_condition end_condition);
bool game_engine_player_is_out_of_lives(long player_index);
void game_engine_multiplayer_weapon_reset(long weapon_index, const real_point3d *position);
s_multiplayer_weapon_tracker *game_engine_multiplayer_weapon_get_internal(long weapon_index);
const s_multiplayer_weapon_tracker *game_engine_multiplayer_weapon_get(short multiplayer_weapon_identifier);
void game_engine_multiplayer_weapons_delete_all(void);
void game_engine_garbage_collect();
long game_engine_compare_players(long player_index_a, long player_index_b, bool full_compare);
long game_engine_compare_teams(long team_index_a, long team_index_b, bool full_compare);
bool game_engine_weapon_is_bomb(long weapon_index);
bool game_engine_game_object_has_fallen_too_far(long object_index);
bool weapon_has_infinite_ammo(long weapon_index);
long game_engine_get_player_state_index(long player_index);
void user_interface_update_console_scoreboard(void);
void game_engine_client_respond_to_new_state(long new_state);
void game_engine_game_starting(void);
bool game_engine_get_hud_interface_state(long user_index, game_engine_interface_state *state_data);
void game_engine_update(void);

struct c_static_wchar_string_1024;
struct s_player_navpoint_data;

extern "C" long game_engine_get_team_score_for_display(long player_index, bool combined);
extern "C" void game_engine_player_set_spawn_timer(long player_index, long respawn_timer);
extern "C" void game_engine_get_multiplayer_string(long string_index, c_static_wchar_string_1024 *buffer);
extern "C" void game_engine_game_ending(void);
extern "C" void game_engine_boot_player(long booted_player_index);
extern "C" s_player_navpoint_data *player_navpoint_data_set_action(s_player_navpoint_data *player_navpoint_data, signed char action);
extern "C" void game_engine_interface_update(float world_seconds_elapsed);
extern "C" void map_variant_create_additional_objects(void *map_variant_data);
extern "C" long game_engine_get_team_place(long team_index);

class c_game_variant;

extern "C" void process_game_engine_globals_messages(void);
extern "C" void game_engine_update_user_directors(long value);
extern "C" long game_engine_get_winning_team(void);
extern "C" long game_engine_get_winning_player(void);
extern "C" void game_engine_get_winning_status(long player_index, long *win_status);
extern "C" bool game_engine_player_has_infinite_ammo(long player_index);
void game_engine_reset_stats_for_round_switch(void);
extern "C" bool game_engine_grenades_on_map_allowed(void);
extern "C" bool game_engine_current_game_rules_symmetric(void);
extern "C" bool game_engine_current_game_rules_asymmetric(void);
void __tls_set_g_game_engine_globals_allocator(void *new_address);
extern "C" void game_statborg_stats_start(c_game_statborg *statborg);
extern "C" long simulation_get_player_netdebug_filled_bar_count(long player_index);
extern "C" void player_navpoint_data_update(s_player_navpoint_data *player_navpoint_data);
void data_mine_insert_multiplayer_game_options(const char *event_name, const c_game_variant *variant);
void data_mine_insert_multiplayer_statistics(void);
void game_engine_update_time(void);
extern "C" void game_engine_update_after_game_update_state(void);
void game_engine_update_score_and_standing(void);
void game_engine_update_player_states(void);
void update_player_waypoint_data(long player_index);
void game_engine_garbage_collect_for_round_switch(void);
void game_engine_update_global_fade_timers(float world_seconds_elapsed);
void game_engine_initialize_for_new_round(void);
long game_engine_get_team_score(e_game_team team_index);
void game_engine_adjust_team_score_for_composition(e_game_team team_index);
extern "C" long game_engine_get_team_rounds_won(e_game_team team_index);


#include "cseries/cseries_types.h"

// Shared declarations used by game_engine.cpp.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
struct s_list_globals;
struct s_game_engine_ranking_cache;
void __tls_set_g_local_game_engine_globals_allocator(void *new_address);
extern "C" s_game_engine_ranking_cache g_game_engine_score_cache[2];
extern "C" s_list_globals g_game_engine_globals_messages;
extern t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_local_game_engine_globals_allocator> g_local_game_engine_globals_allocator;
extern t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_game_engine_globals_allocator> g_game_engine_globals_allocator;
void game_engine_end_game(e_game_engine_end_condition game_engine_end_condition);

extern "C" bool game_engine_player_is_awaiting_respawn(unsigned long player_index);


extern char k_boot_betrayer_screen_message_vtable[];

void game_engine_initialize(void);
void game_engine_dispose(void);
void game_engine_initialize_for_new_map(void);
void game_engine_dispose_from_old_map(void);


#endif // GAME_GAME_ENGINE_H
