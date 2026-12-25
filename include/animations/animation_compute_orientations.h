#ifndef ANIMATIONS_ANIMATION_COMPUTE_ORIENTATIONS_H
#define ANIMATIONS_ANIMATION_COMPUTE_ORIENTATIONS_H

#include "cseries/cseries.h"
#include "animations/animation_id.h"
#include "math/real_math_types.h"

#include "animations/animation_node_flags.h"
extern "C" void internal_compute_node_orientations_new(long graph_index, c_animation_id animation_id,
    long total_orientations, real frame_time, real blend_weight, const c_static_flags_no_init<255> *optional_node_mask,
    real_orientation *orientation_list, bool computation_flags, bool dual_frame, real dual_frame_time, real dual_blend_rate);

#endif // ANIMATIONS_ANIMATION_COMPUTE_ORIENTATIONS_H
