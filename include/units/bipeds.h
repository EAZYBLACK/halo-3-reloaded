#ifndef UNITS_BIPEDS_H
#define UNITS_BIPEDS_H

enum
{
    _unit_estimate_none = 0,
    _unit_estimate_head_standing,
    _unit_estimate_head_crouching,
    _unit_estimate_gun_position,
    _unit_estimate_aiming_standing,
    _unit_estimate_aiming_crouching,
    k_unit_estimate_position_modes_count
};

// Functions defined in tu/objectslibxbox/bipeds.cpp that other units call.

struct real_matrix4x3;
union real_point3d;
union real_vector3d;
extern "C" void biped_get_sight_position(long biped_index, short estimate_mode, bool offset_camera,
    const real_point3d *estimated_body_position, const real_vector3d *estimated_normal,
    const real_vector3d *desired_facing_vector, const real_vector3d *desired_gun_offset, real_point3d *sight_position);
struct s_animation_control_data;
struct s_animation_event_data;
struct s_biped_melee_target_parameters;
enum e_biped_seat_impulse_type;
enum e_effect_type;
enum e_contact_point;
class c_animation_manager;
class ik_point_iterator;

void biped_impulse_vehicle_seat(long unit_index, e_biped_seat_impulse_type biped_seat_impulse_type);

bool biped_should_remain_active(long biped_index);
void biped_locate_auxilary_animations(long biped_index);
bool biped_calculate_invisible_crouched_uber_melee_z_offset(long biped_index, float *z_offset);
bool unit_animation_eye_tracking_in_progress(long unit_index);
long biped_get_current_weapon(long biped_index);
void biped_get_melee_target_physics_pill(long biped_index, real_point3d *base, float *height, float *width);
void biped_get_physics_pill_from_definition(long biped_index, union real_point3d * base, float * height, float * width);
float biped_get_physics_model_node_matrix_z_offset(long biped_index);
void biped_compute_lean(long biped_index, real_point3d *camera_position, real_vector3d *camera_forward, real_vector3d *camera_up);
void biped_bring_ragdoll_inside_world(long biped_index, bool test_stretching);
void biped_enter_dead_physics(long biped_index);
void biped_enter_posture_physics(long biped_index, const real_point3d *origin, const real_vector3d *alignment);
void biped_enter_climbing_physics(long biped_index, const real_point3d *origin);
void biped_enter_default_physics(long biped_index);
void biped_exit_invisible_crouched_uber_melee(long biped_index);
void biped_died(long biped_index, long death_acceleration_node_index, const real_vector3d *death_acceleration, bool created_dead, bool allow_death_without_being_marked_dead);
void biped_calculate_melee_target_parameters(long biped_index, long biped_melee_target_index, const real_vector3d *aiming_vector,
    s_biped_melee_target_parameters *parameters);
bool biped_fix_position(long biped_index, long line_of_site_object_index, const real_point3d *known_safe_location,
    const real_point3d *new_position, real_point3d *final_position, float minimum_xy_radius, float max_radius_fudge_factor, bool fix_below_new_position, bool use_radius_as_multiplier);
void biped_pill_clear_obstacle(long biped_index, long obstacle_index);
void biped_handle_footfall_events(long biped_index, const s_animation_event_data *animation_event_data);
long biped_calculate_better_melee_target(long biped_index, long target_unit_index_a, long target_unit_index_b);
void biped_bumped_object(long biped_index, long object_index, const real_vector3d *old_velocity);
bool biped_bring_ragdoll_inside_world(long biped_index, bool test_stretching, const real_point3d *safe_position, float safe_radius);
void biped_adjust_node_matrices(long biped_index, long node_matrices_count, real_matrix4x3 *node_matrices);
bool biped_calculate_melee_aiming(long biped_index, real_vector3d *aiming_vector);
void biped_get_autoaim_pill(long biped_index, union real_point3d *base, union real_vector3d *vector, float *width);
bool biped_can_trade_weapon_with_player(long player_index, long biped_index);
extern "C" void biped_dash(long biped_index, long target_biped_index, long ticks_until_attack, bool uber_dash);
extern "C" int biped_get_velocity_from_root_movement(long biped_index, real_vector3d *translational_velocity_out, real_vector3d *angular_velocity_out);
extern "C" unsigned char unit_get_custom_animation_root_velocity(long unit_index, real_vector3d *out_root_velocity);
extern "C" float biped_get_gravity_scale(long object_index);
extern "C" void biped_update_mixing_board(long biped_index);
extern "C" bool biped_melee_target_parameters_in_range(const s_biped_melee_target_parameters *biped_melee_target_parameters, bool is_energy_blade, bool melee_in_progress);
extern "C" bool weapon_is_energy_blade(long weapon_index);
extern "C" void process_all_ik_points(long hand_object_index, long grip_object_index, long alternate_grip_object_index, bool process_weapon_ik, float scale,
    const c_animation_manager *animation_manager, ik_point_iterator *iterator, long node_matrices_count, real_matrix4x3 *node_matrices);
extern "C" void render_model_apply_two_bone_ik(long hand_render_model_index, long hand_node_index, const real_matrix4x3 *hand_marker_matrix, const real_matrix4x3 *grip_marker_matrix,
    float scale, long node_matrices_count, real_matrix4x3 *node_matrices);
void biped_make_footstep(long biped_index, e_effect_type effect_type, e_contact_point contact_point_index, float scale);

class c_sector_ref;

void biped_find_pathfinding_location(long biped_index, short *, long *, c_sector_ref *sector_ref, real_point3d *point, long *object_index,
    unsigned long *flags);

// Data defined in tu/objectslibxbox/bipeds.cpp that other units use.

extern float global_lean_pivot_offset;

bool biped_find_surface(long biped_index, long only_against_this_object_index, long only_against_this_instanced_geometry_index, float ground_distance, const real_point3d *ground_point, const real_vector3d *ground_direction,
    real_point3d *surface_point, real_vector3d *surface_normal, short *structure_index, long *surface_index, long *instanced_geometry_index,
    long *object_index, unsigned long *bsp_reference);

bool unit_fix_position(long a, long line_of_site_object_index, const real_point3d *known_safe_location, const real_point3d *new_position, real_point3d *final_position, float minimum_xy_radius, float max_radius_fudge_factor, bool fix_below_new_position);
struct s_scenario_biped;
void biped_place(long biped_index, s_scenario_biped *scenario_biped);
bool biped_compute_function_value(long biped_index, long function_type, long function_owner_definition_index, float *value_out, bool *active, bool *deterministic);
void biped_postprocess_node_matrices(long biped_index, long node_matrices_count, real_matrix4x3 *node_matrices);

#endif // UNITS_BIPEDS_H
