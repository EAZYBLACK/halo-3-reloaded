#ifndef AI_BEHAVIOR_COVER_STATE_H
#define AI_BEHAVIOR_COVER_STATE_H

#include "ai/behavior.h"
#include "math/real_math_types.h"

// bits of c_cover_state_data::flags, cover_peek_state::flags
enum
{
    _cover_flags_initialized_bit = 0,
    _cover_flags_find_new_firing_position_bit,
    _cover_flags_at_cover_point_bit,
    _cover_flags_finished_bit,
    _cover_flags_alignment_valid_bit,
    _cover_flags_never_finish_bit,
    _cover_flags_peeking_bit,
    _cover_flags_reloaded_weapon_bit,
    _cover_flags_target_not_visible_bit
};

// values of c_cover_state_data::cover_face_state
enum
{
    _cover_face_target = 0,
    _cover_face_movement,
    _cover_face_alignment,
    k_cover_face_count
};

// Cover control, destination testing and next-state selection share this payload.
class c_cover_state_data : public c_behavior_state
{
public:
    short flags;
    short cover_ticks;
    short disallow_position_selection_ticks;
    short facing_target_ticks;
    short cover_face_state;
    short cover_time;
    real_vector3d alignment;
};

typedef char cover_state_layout_1[(offsetof(c_cover_state_data, flags) == 0x24) ? 1 : -1];
typedef char cover_state_layout_2[(offsetof(c_cover_state_data, disallow_position_selection_ticks) == 0x28) ? 1 : -1];
typedef char cover_cover_face_state_layout_3[(offsetof(c_cover_state_data, cover_face_state) == 0x2c) ? 1 : -1];
typedef char cover_state_layout_4[(offsetof(c_cover_state_data, alignment) == 0x30) ? 1 : -1];
typedef char cover_state_layout_5[(sizeof(c_cover_state_data) == 0x3c) ? 1 : -1];

#endif // AI_BEHAVIOR_COVER_STATE_H
