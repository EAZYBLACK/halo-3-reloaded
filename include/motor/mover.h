#ifndef MOTOR_MOVER_H
#define MOTOR_MOVER_H

// Functions defined in tu/objectslibxbox/mover.cpp that other units call.

bool mover_is_in_entering_state(long mover_index);

void mover_move(long mover_index);
void mover_delete(long mover_index);

struct real_matrix4x3;
struct real_orientation;
template<long k_maximum_count> class c_static_flags;

// The mover part of an object type: each hands the call to the object's current motor program.
void mover_handle_deleted_object(long mover_index, long deleted_object_index);
void mover_fix_transform_to_physics(long mover_index, real_matrix4x3 *world_matrix);
void mover_fix_transform_from_physics(long mover_index, real_matrix4x3 *world_matrix);
void mover_preprocess_node_orientations(long mover_index, const c_static_flags<255> *node_mask, long node_orientation_count,
    real_orientation *node_orientations);
void mover_preprocess_root_node_matrix(long mover_index, real_matrix4x3 *world_matrix);

#endif // MOTOR_MOVER_H
