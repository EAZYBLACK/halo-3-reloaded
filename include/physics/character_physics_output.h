#ifndef PHYSICS_CHARACTER_PHYSICS_OUTPUT_H
#define PHYSICS_CHARACTER_PHYSICS_OUTPUT_H

#include <stddef.h>

#include "math/matrix_math_types.h"

// What one character physics update reports back to its motor program (0x70 bytes).
struct s_character_physics_update_output_datum {
        // bits of s_character_physics_update_output_datum::flags
        enum e_flag
        {
            _slipping_bit = 0,
            _can_swap_shape,
            _mode_failed_bit,
            _in_physics_local_space_bit,
            _applied_magic_deceleration_bit,
            _continue_magic_deceleration_bit
        };

    enum e_animation_state
    {
        _state_none = 0,
        _state_idle,
        _state_move_right,
        _state_move_left,
        _state_move_front,
        _state_move_back,
        _state_stunned_move_right,
        _state_stunned_move_left,
        _state_stunned_move_front,
        _state_stunned_move_back,
        // the climbing (sentinel) mode sets these from the vertical movement input
        _state_climb_up,
        _state_climb_down,
        k_state_count
    };

    unsigned long flags;
    e_animation_state animation_state;
    bool animation_state_urgent;
    real_vector3d new_velocity;
    real_vector3d forward;
    real_vector3d up;
    real_matrix3x3 local_space_rotation; // (ground update copies its support rotation)
    bool is_origin_translated_flag;
    real_point3d translated_origin;
    real_vector3d surface_velocity;
};

typedef char char_phys_output_size[(sizeof(s_character_physics_update_output_datum) == 0x70) ? 1 : -1];
typedef char char_phys_output_off_rotation[(offsetof(s_character_physics_update_output_datum, local_space_rotation) == 0x30) ? 1 : -1];

#endif // PHYSICS_CHARACTER_PHYSICS_OUTPUT_H
