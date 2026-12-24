#ifndef ANIMATIONS_ANIMATION_BLEND_NODE_ORIENTATIONS_H
#define ANIMATIONS_ANIMATION_BLEND_NODE_ORIENTATIONS_H

#include "animations/animation_codec_flags.h"
#include "animations/animation_inheritence.h"
#include "math/real_math_types.h"

template <long k_blend_mode, bool k_remap>
void animation_blend_node_orientations(long, const s_animation_inheritence *inheritance,
    const c_node_component_flags *correction_flags, const real_orientation *corrections, const c_node_component_flags *flags,
    const real_orientation *source, long, real_orientation *destination, real ratio, real inverse_ratio);

#endif
