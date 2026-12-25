#ifndef GAME_GAME_ENGINE_NOTIFICATIONS_H
#define GAME_GAME_ENGINE_NOTIFICATIONS_H

#include "game/game_types.h"

// Functions defined in tu/blamlibxbox/game_engine_notifications.cpp that other units call.

void game_engine_player_nearby_item(long player_index, long item_index);
short game_engine_notify_shot_fired(long player_index, unsigned char damage_reporting_info);
void game_engine_player_deleted(long player_index);
void game_engine_player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b);
void game_engine_player_changed_indices(long player_old_index, long player_new_index);
void game_engine_player_rejoined(long player_index);
void game_engine_multiplayer_weapon_register(long weapon_index, short multiplayer_weapon_identifier);
void game_engine_multiplayer_weapon_deregister(long weapon_index);
void game_engine_multiplayer_weapon_picked_up(long weapon_index, long unit_index);
void item_update_player_inventory(long item_index);
void game_engine_multiplayer_weapon_drop_internal(long weapon_index, long unit_index);
void game_engine_player_left(long player_index);
void game_engine_unit_entered_vehicle(long unit_index, long vehicle_index);
void game_engine_player_added(long player_index);
void game_engine_player_damaged_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire);
extern "C" void game_engine_unit_exited_vehicle(long unit_index, long vehicle_index);
extern "C" void game_engine_notify_player_activated(long object_index);
extern "C" void game_engine_player_prepare_to_change_team(long player_index, long team_index);
extern "C" void game_engine_user_has_new_unit_index(long user_index, long unit_index);
extern "C" void game_engine_player_killed(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire, unsigned char damage_reporting_info, bool killer_did_death_blow);
void game_engine_player_changed_teams(long player_index, e_game_team old_team_index, e_game_team new_team_index);

#endif // GAME_GAME_ENGINE_NOTIFICATIONS_H
