#ifndef MOTOR_BIPED_DEAD_MOTOR_PROGRAM_H
#define MOTOR_BIPED_DEAD_MOTOR_PROGRAM_H

// Functions defined in tu/objectslibxbox/biped_dead_motor_program.cpp.

union real_vector3d;

bool biped_dead_in_airborne_state(long biped_index);
void biped_update_constraint_limits(long biped_index);
void biped_relaxation_finish(long biped_index);
void biped_relaxation_calculate_object_relative_safe_position(long biped_index);
void biped_update_out_of_map_status(long biped_index);
void biped_initialize_head_shot_death(long biped_index, long best_parent_rigid_body_index, const real_vector3d *death_node_acceleration);
extern "C" void biped_dead_force_airborne(long biped_index);
void biped_exit_relaxation(long biped_index, bool fixup_position);
bool biped_start_relaxation(long biped_index, bool perform_z_fixup);

enum e_biped_relaxation_pose;
void biped_relaxation_pose_set(long biped_index, e_biped_relaxation_pose pose);

extern "C" float k_muscle_relaxation_angular_velocity;
extern "C" unsigned char debug_objects_freeze_ragdolls;
extern "C" unsigned char debug_objects_disable_relaxation;
extern "C" const float biped_dead_update_pool[];

#endif // MOTOR_BIPED_DEAD_MOTOR_PROGRAM_H
