#ifndef ANIMATIONS_ANIMATION_SCALAR_NODE_ORIENTATIONS_H
#define ANIMATIONS_ANIMATION_SCALAR_NODE_ORIENTATIONS_H

#include "animations/animation_id.h"
#include "math/real_math_types.h"

// match: keep scalar flags ABI; the canonical c_flags parameter emits extra code.
struct flags256;
extern "C" void internal_compute_node_orientations_new(long graph_index, c_animation_id animation_id, long total_orientations, float frame_time,
    float blend_weight, const flags256 *optional_node_mask, real_orientation *orientation_list, unsigned long computation_flags, bool dual_frame,
    float dual_frame_time, float dual_blend_rate);

#endif
