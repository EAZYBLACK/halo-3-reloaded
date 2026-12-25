#ifndef UNITS_VEHICLE_ANIMATION_H
#define UNITS_VEHICLE_ANIMATION_H
struct render_model_definition;
class c_animation_channel;
extern "C" void vehicle_impulse_channel_node_preprocess_callback(long vehicle_index, const render_model_definition *render_model,
	c_animation_channel *animation_channel, float scalar_x, float scalar_y, float blend_weight, void *user_data);
#endif
