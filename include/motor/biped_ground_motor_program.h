#ifndef MOTOR_BIPED_GROUND_MOTOR_PROGRAM_H
#define MOTOR_BIPED_GROUND_MOTOR_PROGRAM_H

#include "physics/character_physics_output.h"

enum
{
    _biped_landing_soft = 0,
    _biped_landing_hard,
    NUMBER_OF_BIPED_LANDING_TYPES
};

// Functions defined in tu/objectslibxbox/biped_ground_motor_program.cpp.

class c_animation_manager;
class c_motor_task;
struct s_animation_control_data;

bool biped_ground_takeoff_finished(long unit_index, c_motor_task *task);
char get_biped_state_index_from_string(c_animation_manager *animation_manager, long state_name);
bool biped_update_jumping(long biped_index);
void biped_landing_animation(long biped_index, s_animation_control_data *animation_control_data);
bool biped_jump(long biped_index);
void biped_start_landing(long biped_index, float landing_velocity);

// Other callers retain incompatible C bridge signatures.
extern "C" bool biped_update_melee_turning(long biped_index, s_animation_control_data *animation_control_data);

extern bool g_biped_fake_hard_landing;

#endif // MOTOR_BIPED_GROUND_MOTOR_PROGRAM_H
