#ifndef UNITS_VEHICLES_H
#define UNITS_VEHICLES_H

#include "units/vehicle_types.h"

// Functions defined in tu/objectslibxbox/vehicles.cpp.

class c_sector_ref;
union real_point3d;

bool vehicle_is_flipped(long vehicle_index);
bool vehicle_is_running_trick(long vehicle_index);
bool vehicle_physics_disabled(long vehicle_index);
long vehicle_get_ultimate_parent(long vehicle_index);
short vehicle_get_driver_seat(long vehicle_index, long *vehicle_index_ref);
bool vehicle_about_to_detonate_near_any_player(long * dangerous_object_index);
void vehicle_set_auto_turret(long vehicle_index, long trigger_volume, float min_range, float alt_range, float alt_time, long creator_object_index);
void vehicle_hover(long vehicle_index, bool hover_flag);
void vehicle_find_pathfinding_location(long vehicle_index, short *structure_index_ref, long *surface_index_ref, c_sector_ref *sector_ref,
    real_point3d *pathfinding_point_ref, long *pathfinding_object_index_ref, unsigned long *pathfinding_bsp_reference_ref);
bool vehicle_moving_near_any_player(long *dangerous_object_index);

class c_vehicle_type_human_plane;
struct render_model_definition;
class c_animation_channel;
typedef c_animation_channel vehicles_animation_channel;

void vehicle_process_animation_channels(long object_index,
    void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *), void *data);

extern "C" void vehicle_impulse_process_animation(
    c_vehicle_type_human_plane *record, long object_index,
    void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
    void *user, c_animation_channel *channel, bool refresh);
extern "C" void vehicle_impulse_channel_node_preprocess_callback(long vehicle_index, const render_model_definition *render_model, c_animation_channel *animation_channel,
    float scalar_x, float scalar_y, float blend_weight, void *user_data);
void vehicle_reset(long vehicle_index);
e_vehicle_type vehicle_get_type(long vehicle_index);
void vehicle_handle_deleted_object(long vehicle_object_index, long deleted_object_index);

struct s_scenario_vehicle;
void vehicle_place(long vehicle_index, s_scenario_vehicle *scenario_vehicle);
bool vehicle_compute_function_value(long vehicle_index, long function_name, long function_owner_definition_index, float *value, bool *active, bool *deterministic);

#endif // UNITS_VEHICLES_H
