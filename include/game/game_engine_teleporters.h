#include "game/game_engine_teleporter_types.h"
#ifndef GAME_GAME_ENGINE_TELEPORTERS_H
#define GAME_GAME_ENGINE_TELEPORTERS_H

enum e_sandbox_edit_mode
{
    _sandbox_player_mode_edit = 0,
    _sandbox_player_mode_play,
    k_number_of_sandbox_edit_modes
};

// Functions defined in tu/blamlibxbox/game_engine_teleporters.cpp.

class c_teleporter_area;
union real_point3d;

void sandbox_engine_set_player_mode(class c_teleporter_area * _sym_p0, long player_index, long mode);
void game_engine_teleporters_update();
extern "C" void display_teleporter_blocked_message(unsigned int blocked_player_index);
long get_teleporter_recharge_time_ticks(void);
c_teleporter_area *teleporter_try_and_get_from_object_index(long object_index);
extern "C" bool game_engine_teleporters_check_teleport_feasibility(const real_point3d *origin, const real_point3d *receiver_point);
extern "C" float game_engine_teleporter_active(long teleporter_object_index);
extern "C" unsigned char teleporter_has_object_inside_boundary_area(c_teleporter_area *area, long unused);
extern "C" bool attach_biped_to_player(long player_index);
extern "C" void teleporter_area_update_players(c_teleporter_area *area);
class c_teleporter_area * teleporter_try_and_get_random_available_receiver(class c_teleporter_area * sender, long object_index, long * blocked_ticks);
extern "C" bool teleporter_sender_has_connected_receiver(c_teleporter_area *area);
bool teleporter_can_pass_object(c_teleporter_area *teleporter, long teleported_object_index);
extern "C" void teleporter_get_teleport_destination_position(c_teleporter_area *sender, c_teleporter_area *receiver, long teleported_object_index, real_point3d *result);
extern "C" bool teleporter_is_blocked_for_object(c_teleporter_area *sender, c_teleporter_area *receiver, long teleported_object_index);
void teleporter_flag_object_as_having_teleported_recursive(long parent_object_index);
extern "C" unsigned char teleporter_teleport_object(c_teleporter_area *sender, c_teleporter_area *receiver, long teleported_object_index);

extern "C" bool teleporter_is_sender(const c_teleporter_area *area);

#endif // GAME_GAME_ENGINE_TELEPORTERS_H
