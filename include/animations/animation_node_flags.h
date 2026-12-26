#ifndef ANIMATIONS_ANIMATION_NODE_FLAGS_H
#define ANIMATIONS_ANIMATION_NODE_FLAGS_H
#include "cseries/cseries.h"

enum e_animation_node_model_flags
{
    k_animation_node_primary_model_bit = 0,
    k_animation_node_secondary_model_bit,
    k_animation_node_model_root_bit,
    k_animation_node_model_left_hand_bit,
    k_animation_node_model_right_hand_bit,
    k_animation_node_model_left_arm_bit
};
bool combine_node_flag_masks(const c_static_flags_no_init<255> *node_process_mask_0,
    const c_static_flags_no_init<255> *node_process_mask_1, c_static_flags_no_init<255> *result);
#endif
