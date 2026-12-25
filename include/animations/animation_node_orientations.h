#ifndef ANIMATIONS_ANIMATION_NODE_ORIENTATIONS_H
#define ANIMATIONS_ANIMATION_NODE_ORIENTATIONS_H

#include "cseries/cseries.h"
#include "animations/animation_id.h"
#include "animations/mixing_board/channels/anim_computation_flags_types.h"
#include "math/real_math_types.h"

extern "C" void internal_compute_node_orientations_new(long graph_index, c_animation_id animation_id, long total_orientations, float frame_time,
    float blend_weight, const c_static_flags_no_init<255> *optional_node_mask, real_orientation *orientation_list,
    c_flags<e_anim_computation_flags, unsigned long, 1> computation_flags, bool dual_frame, float dual_frame_time, float dual_blend_rate);

#endif // ANIMATIONS_ANIMATION_NODE_ORIENTATIONS_H
