#ifndef ANIMATIONS_ANIMATION_DEFINITIONS_H
#define ANIMATIONS_ANIMATION_DEFINITIONS_H

#include "animations/animation_definition_types.h"

// Functions defined in tu/blamlibxbox/animation_definitions.cpp that other units call.

class c_model_animation;
class c_model_animation_graph;
class c_animation_id;
struct render_model_definition;
struct real_matrix4x3;
struct s_tag_block;

extern "C" void animation_graph_get_animation_root_matrix(long graph_index, c_animation_id animation_id, float animation_time,
    const render_model_definition *model, real_matrix4x3 *matrix);

struct animation_aiming_screen_bounds
{
    float negative_yaw_delta;
    float positive_yaw_delta;
    short negative_yaw_frame_count;
    short positive_yaw_frame_count;
    float negative_pitch_delta;
    float positive_pitch_delta;
    short negative_pitch_frame_count;
    short positive_pitch_frame_count;
};
typedef char animation_aiming_screen_bounds_size[(sizeof(animation_aiming_screen_bounds) == 0x18) ? 1 : -1];

typedef char animation_aiming_screen_bounds_size[(sizeof(animation_aiming_screen_bounds) == 24) ? 1 : -1];

float compute_relative_frame_index(const c_model_animation *src_animation, const c_model_animation *dest_animation, float src_frame_index);

class c_animation_data;
class c_channel_base;

extern "C" bool animation_definitions_try_and_get_data(const c_channel_base *channel, c_animation_data *out_data);

// Data defined in tu/blamlibxbox/animation_definitions.cpp that other units use.

extern long damage_type_string_id_list[];

union real_vector3d;
extern "C" void compute_blend_ratio_between_animations_from_desired_velocity(const c_model_animation_graph *graph, c_animation_id primary_id, c_animation_id secondary_id,
    const real_vector3d *desired_velocity3d, bool force_walking, float *blend_ratio_out, float *playback_speed_out);
extern "C" bool model_animation_graph_animation_is_part_of_a_variation_chain(const c_model_animation_graph *definition, c_animation_id input);
extern "C" c_animation_id *model_animation_graph_choose_random_permutation(c_animation_id *out, const c_model_animation_graph *definition,
    c_animation_id reference, bool deterministic);
extern "C" void animation_definitions_compute_movement_totals(
    const c_model_animation_graph *graph, c_animation_id reference, short component, float *at_key, float *total);

#endif // ANIMATIONS_ANIMATION_DEFINITIONS_H
