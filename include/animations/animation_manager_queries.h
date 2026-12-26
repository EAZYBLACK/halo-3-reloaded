#ifndef ANIMATIONS_ANIMATION_MANAGER_QUERIES_H
#define ANIMATIONS_ANIMATION_MANAGER_QUERIES_H

class c_aiming_channel;
class c_facial_animation_channel;
class c_animation_id;
class c_animation_manager;
struct animation_aiming_screen_bounds;
struct animation_aiming_screen_bounds;
struct flags256;
struct real_orientation;

extern "C" const animation_aiming_screen_bounds *mixing_board_get_blend_screen_bounds(const c_aiming_channel *channel);
#ifdef HALO3_64BIT
extern "C" void facial_animation_channel_get_nodes_moved_by_animation(c_facial_animation_channel *channel, void *node_flags);
#else
extern "C" void facial_animation_channel_get_nodes_moved_by_animation(c_facial_animation_channel *channel, int argument);
#endif
extern "C" void compute_node_orientations_from_blend_screen(long graph_index, c_animation_id animation_id, long total_nodes, float yaw,
    float pitch, const animation_aiming_screen_bounds *blend_screen, float weight, const flags256 *destination_node_mask, real_orientation *orientation_list);

#endif // ANIMATIONS_ANIMATION_MANAGER_QUERIES_H
