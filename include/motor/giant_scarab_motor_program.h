#ifndef MOTOR_GIANT_SCARAB_MOTOR_PROGRAM_H
#define MOTOR_GIANT_SCARAB_MOTOR_PROGRAM_H

// Functions defined in tu/objectslibxbox/giant_scarab_motor_program.cpp.

struct s_animation_control_data;
struct s_giant_locomotion_cycle;

bool giant_update_movement_speed(long giant_index);
bool giant_build_locomotion_cycle(long giant_index, s_giant_locomotion_cycle *locomotion_cycle);
bool giant_update_buckling_state(long giant_index, s_animation_control_data *animation_control);
bool giant_update_animation_desires(long giant_index, s_animation_control_data *animation_control);

#endif // MOTOR_GIANT_SCARAB_MOTOR_PROGRAM_H
