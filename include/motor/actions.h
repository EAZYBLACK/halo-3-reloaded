#ifndef MOTOR_ACTIONS_H
#define MOTOR_ACTIONS_H

#include "units/motor_enums.h"

// Functions defined in tu/objectslibxbox/actions.cpp.

struct action_request;

bool unit_action_open_submit(long unit_index, struct action_request const * request);
extern "C" bool unit_action_melee_player_next_animation(long unit_index, long melee_player_type, long target_unit_index, unsigned char target_unit_override, long melee_prediction_type);
void deploy_turret(long unit_index);
void leap_anticipation_finished(long unit_index, e_action action_type);

struct s_unit_action_player_melee_strike;
extern "C" const s_unit_action_player_melee_strike k_melee_player_strikes[];

#endif // MOTOR_ACTIONS_H
