#ifndef DEVICES_DEVICES_H
#define DEVICES_DEVICES_H

struct s_data_array;
struct object_placement_data;



extern "C" __declspec(thread) s_data_array *g_device_groups_data;

static __forceinline s_data_array *tls_device_groups_data()
{
    return g_device_groups_data;
}


// Functions defined in tu/objectslibxbox/devices.cpp.

union real_point3d;
union real_vector3d;
struct s_device_animation_control;

void __tls_set_g_impact_data_allocator(void *new_address);
void __tls_set_g_device_groups_data_allocator(void *new_address);
void device_set_animation_changed(long object_index);
void device_group_change_only_once_more_set(long device_group_index, bool change_only_once_more);
void device_set_power(long device_index, float power);
void device_set_actual_position(long device_index, float desired_value);
void device_group_set_actual_value(long device_group_index, float value);
void setup_device_animation_control(s_device_animation_control *control, float target_pos, float total_time, float acceleration_time,
    float deceleration_time, float start_velocity, float end_velocity);
bool device_set_overlay_track(long device_index, long animation_name);
void device_touched(long device_index, long unit_index);
bool device_allow_interaction(long device_index, const real_point3d *point, const real_vector3d *vector);
void device_effect_new(long device_index, long effect_index);
bool device_group_set_desired_value(long device_index, long device_group_index, float desired_value);
extern "C" bool device_set_position_track(long device_index, long animation_name, float interpolation_time);
struct s_game_cluster_bit_vectors;
bool device_compute_activation(long device_index, const s_game_cluster_bit_vectors *cluster_activation, bool *out_active);
bool device_new(long device_index, object_placement_data *placement, bool *out_of_memory);
bool device_setup_position_animation_channel(long device_index, long animation_name);
bool device_setup_power_and_overlay_track_animation_channel(long device_index, long animation_name);

class c_animation_channel;
class c_animation_manager;

extern "C" bool update_device_animation_control(long device_index, s_device_animation_control *control, const c_animation_manager *animation_manager,
    c_animation_channel *animation_channel, float frame_pos_in, float *frame_pos_out);

// Data defined in tu/objectslibxbox/devices.cpp that other units use.
extern bool device_groups_non_gamestate;

void devices_dispose(void);
void devices_initialize_for_new_map(void);

#endif // DEVICES_DEVICES_H
