#ifndef AI_AI_VEHICLES_H
#define AI_AI_VEHICLES_H

#include "game/game_types.h"

// Counts seats without the boarding flag.
short ai_vehicle_seat_count(long vehicle_index, bool include_boarding_seats);

// Functions defined in tu/ailibxbox/ai_vehicles.cpp.

struct seat_entry_info;
enum e_motor_program;

long ai_get_root_vehicle(long vehicle_index);
short ai_vehicle_get_num_flip_actors(long vehicle_index);
void actor_handle_seat_entry(long actor_index, long parent_unit_index, short parent_seat_index);
void actor_handle_seat_exit(long actor_index, long vehicle_index, short seat_index, e_motor_program *motor_program);
void ai_handle_driver_change(long parent_unit_index);
void actor_attach_to_seat(long actor_index, long unit_index, short seat_index, float score, bool scripted);
void actor_attach_to_vehicle(long actor_index, long vehicle_index, bool scripted);
bool ai_vehicle_choose_seat(long actor_index);
bool ai_vehicle_check_seat(long actor_index, seat_entry_info *seat_entry);
bool ai_vehicle_cancel_reservation(long actor_index);
void ai_vehicle_handle_allegiance_change(long actor_index);
bool ai_vehicle_turret_valid_angle(long actor_index, long vehicle_index, long prop_ref_index);
bool ai_vehicle_desirable(long actor_index, long vehicle_index, bool check_turret, bool p3);
bool actor_handle_seat_attach(long actor_index, long parent_unit_index, short parent_seat_index);
bool ai_vehicle_evaluate_seat(long actor_index, long unit_index, short seat_index, bool airborne, seat_entry_info *info);
void ai_player_handle_seat_exit(long player_index, long parent_unit_index, short parent_seat_index);
float ai_unit_get_seat_score(long actor_index, long vehicle_index, short seat_index, float distance, bool immediate);
extern "C" void ai_player_handle_seat_entry(long player_index, long parent_unit_index, short parent_seat_index);
bool ai_vehicle_reserve_seat(long actor_index, long vehicle_index, long seat_index, float score);
extern "C" float ai_unit_get_seat_preference(int unit_index, short seat_index, unsigned char driver_seat_filled, unsigned char other_actors_available, unsigned char scary_actors_present);
bool ai_vehicle_seats_available(long actor_index, long vehicle_index);
bool ai_vehicle_occupied_by_enemy(long vehicle_index, e_game_team team_index);

struct unit_seat_source;

bool ai_unit_seat_allowed(long actor_index, long unit_index, short seat_index, e_game_team team_index);
bool ai_unit_seat_disallowed(long actor_index, long unit_index, short seat_index, e_game_team team_index);
void ai_vehicle_lock_actors(long vehicle_index, e_game_team team_index);
extern "C" bool ai_vehicle_find_seat(long actor_index, long vehicle_unit_index, unit_seat_source *seat_array, short num_seats, seat_entry_info * info);
long ai_vehicle_get_reservation(long vehicle_index, long seat_index, enum e_game_team team_index);
short ai_vehicle_get_num_reservations(long vehicle_index, e_game_team team_index, bool locked);
long ai_vehicle_get_driver(long vehicle_index, enum e_game_team team_index);

#endif // AI_AI_VEHICLES_H
