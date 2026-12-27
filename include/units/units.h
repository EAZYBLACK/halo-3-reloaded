#ifndef UNITS_UNITS_H
#define UNITS_UNITS_H

enum e_unit_melee_type
{
    _unit_melee_default = 0,
    _unit_melee_landing,
    _unit_melee_flurry,
    k_unit_melee_type_count
};

// values of s_simulation_unit_throw_initiate_event_data::grenade_definition_index, s_simulation_unit_throw_release_event_data::grenade_type, unit_definition::grenade_type
enum
{
    _unit_grenade_human_fragmentation = 0,
    _unit_grenade_covenant_plasma,
    _unit_grenade_brute_claymore,
    _unit_grenade_firebomb,
    k_unit_grenade_types_count
};

// bits of unit_notify_of_tracking_or_locking::flags
enum
{
    _unit_tracking_silent_bit = 0,
    _unit_tracking_locking_bit,
    _unit_tracking_locked_bit,
    _unit_tracking_launched_bit
};

union real_point3d;
union real_vector3d;
class c_global_material_type;
void unit_cause_melee_damage_response(long unit_index, long damage_definition_index, long damage_response_index, long target_object_index,
    c_global_material_type target_global_material_type, const real_point3d *collision_point, const real_vector3d *collision_normal);

extern "C" {
extern float k_unit_unsuspecting_angle;
bool unit_unsuspecting(long unit_index, const real_point3d *attacker_position, const real_vector3d *attacker_direction);
}

// Functions defined in tu/objectslibxbox/units.cpp.

struct real_matrix4x3;
union real_point3d;
union real_rectangle2d;
union real_vector3d;
struct s_damage_aftermath_result_data;
struct s_damage_data;
struct s_scenario_unit_datum;
struct s_unit_weapon_set;
struct unit_control_data;
struct unit_seat;
struct unit_seat_source;
enum e_unit_seat_flags;

bool unit_adjust_first_person_camera(long unit_index, real_vector3d *aiming_vector);
long unit_get_aiming_unit_index(long unit_index);
long unit_get_active_primary_weapon(long unit_index, long *gunner_unit_index_ref);
void unit_get_camera_position(long unit_index, real_point3d *camera_position);
short unit_inventory_get_must_be_readied_weapon(long unit_index);
bool unit_can_zoom(long unit_index);
short unit_inventory_next_grenade(long unit_index, short current_index, short delta);
void unit_control_clear(unit_control_data *control);
void unit_control(long unit_index, const unit_control_data *control_data);
void unit_get_head_position(long unit_index, real_point3d *head_position);
bool unit_get_body_position(long unit_index, real_point3d *body_position);
long unit_seat_get_occupant(long unit_index, short seat_index);
bool unit_seat_test_flag(long vehicle_index, short seat_index, e_unit_seat_flags flag);
bool unit_get_aim_position(long unit_index, real_point3d *aim_position);
bool unit_get_gun_position(long unit_index, bool primary_trigger, real_point3d *gun_position);
float unit_get_weapon_dual_error_theta(long unit_index, long weapon_index);
bool unit_has_seat_entrance_animation(long unit_index, long parent_unit_index, short seat_index);
float unit_compute_boost_fraction(long unit_index);
float unit_get_zoom_magnification(long unit_index, short zoom_level);
long unit_get_current_backpack_weapon(long unit_index);
bool unit_has_seat_animation(long unit_index, long vehicle_index, short seat_index);
short unit_rotate_zoom_level(long unit_index, short zoom_level);
unit_seat *unit_get_current_seat(long unit_index);
void unit_check_ping_thresholds(long unit_index, float shield_damage, float body_damage, long *result);
void unit_handle_weapon_state_change(long unit_index, long weapon_index, long new_weapon_state);
bool any_unit_is_dangerous(long *dangerous_object_index);
bool unit_is_dying(long unit_index);
short unit_get_driver_seat(long unit_index);
void unit_update_driver_and_gunner(long parent_object_index);
void unit_add_equipment_to_inventory(long unit_index, long equipment_index);
bool unit_has_weapon_definition_index(long unit_index, long weapon_definition_index);
void unit_get_all_seats_internal(long object_index, struct unit_seat_source *seat_array, short *count, short max_number_of_seats, unsigned char allow_dead_vehicles);
void unit_apply_predicted_weapon_state(long unit_index, long inventory_index);
void unit_update_predicted_vehicle(long unit_index);
void unit_update_predicted_controller(long unit_index);
void unit_active_camouflage_disable(long unit_index, float transition_time);
void unit_active_camouflage_ding(long unit_index, float ding_amount, float transition_time);
bool unit_evict_parent_seat_occupant(long unit_index, bool kill_occupant, bool immediate);
void unit_seat_try_opening(long unit_index, long seat_index, bool immediate, bool start_only, bool testing_late);
void unit_seat_try_closing(long unit_index, long seat_index, bool immediate, bool start_only, bool testing_early);
void unit_delete_current_equipment(long unit_index);
void unit_set_actively_controlled(long unit_index, bool actively_controlled);
void unit_drop_current_equipment(long unit_index);
void unit_delete_all_weapons(long unit_index);
bool unit_put_away_weapon(long unit_index, short weapon_set_index, bool immediate);
bool unit_placement_try_to_put_unit_in_seat_using_marker_name(long unit_index, long parent_index, long seat_marker_name);
bool unit_can_pickup_equipment(long unit_index, long equipment_index);
bool unit_can_use_weapon_in_seat(long unit_index, long desired_seat, long weapon_index);
void unit_start_running_blindly(long unit_index);
short unit_weapon_next_index(long unit_index, long desired_seat, short current_index, short delta);
void unit_adjust_projectile_ray(long unit_index, real_point3d *origin, real_vector3d *forward, real_vector3d *inherited_velocity, real_point3d *first_person_weapon_offset,
    bool offset_origin, bool offset_aim, bool verify_origin);
void unit_unzoom(long unit_index, bool unzoom_binoculars_only);
void unit_handle_deleted_object(long unit_index, long deleted_object_index);
void unit_notify_of_tracking_or_locking(long unit_index, long tracking_object_index, short flags);
bool unit_can_see_point(long unit_index, const real_point3d *point, float theta);
long unit_get_best_seat_entrance_animation(long unit_index, long parent_unit_index, short seat_index, real_point3d *seat_marker_pos, real_point3d *animation_start_pos);
bool unit_add_grenade_to_inventory(long unit_index, long equipment_index);
bool unit_clip_vector_to_aiming_screen_bounds(long unit_index, real_vector3d *vector, bool use_looking_screen);
void unit_damage_aftermath_apply(long unit_index, const s_damage_aftermath_result_data *result_data);
void unit_perform_detach_and_damage(long unit_index, long vehicle_index);
void unit_add_starting_profile_equipment(long unit_index, short starting_profile_index, bool reset, bool infinite_supply);
void unit_set_weapon_type(long unit_index, long inventory_index, long definition_index,
    short multiplayer_weapon_identifier, short simulation_weapon_identifier, const s_unit_weapon_set *desired_weapon_set);
void unit_euler_aiming_update(const real_matrix4x3 *orientation, float future_yaw, real_vector3d *aiming_vector, const real_vector3d *desired_aiming_vector,
    float dt, real_vector3d *aiming_velocity, const real_rectangle2d *input_aiming_bounds, float angular_velocity_limit,
    float angular_acceleration_limit, float *out_unclipped_yaw);
bool unit_can_enter_seat(long unit_index, long parent_unit_index, short seat_index, long *occupant_unit_index_reference, bool *boarding_seat_reference, bool *banned_seat_reference);
void unit_estimate_position(long unit_index, short estimate_mode, const real_point3d *body_position,
    const real_vector3d *body_normal, const real_vector3d *desired_facing_vector, const real_vector3d *desired_gun_offset, real_point3d *estimated_position);
void unit_consider_nearby_seats(long unit_index, long parent_unit_index, long *best_unit_index, short *best_seat_index, short *best_seat_type, float *best_seat_distance, bool *best_seat_driver);
void unit_place(long unit_index, s_scenario_unit_datum *scenario_unit);
void unit_damage_aftermath_compute(long unit_index, long being_damaged_flags, const s_damage_data *damage_data, s_damage_aftermath_result_data *result_data);
bool unit_can_access_object(long unit_index, long object_index);
bool unit_fix_position(long unit_index, long line_of_site_object_index, real_point3d const *known_safe_location, real_point3d const *new_position, real_point3d *final_position,
    float minimum_xy_radius, float max_radius_fudge_factor, bool fix_below_new_position);
void unit_cause_player_melee_attack(long unit_index, long unit_action, short melee_prediction_type, float scale);
void unit_cause_ai_melee_attack(long unit_index, short melee_type);
extern "C" long unit_get_aim_assist_dash_target(long unit_index);
extern "C" void unit_active_camouflage_enable(long unit_index, float transition_time, bool super_camouflage);
extern "C" bool unit_is_player_controlled(long unit_index);
extern "C" int unit_calculate_is_in_illegal_position(int unit_index);
extern "C" void unit_play_random_ping(long unit_index);
extern "C" void unit_force_detach_from_parent_object(long unit_index);
extern "C" void unit_force_drop_weapon(long unit_index, long weapon_index, bool desire_new_weapon, long suppress_network_event);
extern "C" void unit_create_reflexive_damage(long unit_index, long damage_effect_or_response_index, float scale);

struct euler_axis_plan;

extern "C" unsigned char unit_vehicle_is_flying(long object_index);
bool unit_update_control(long unit_index);
void unit_update_vision_mode(long unit_index);
bool unit_update_seats(long unit_index);
bool unit_can_use_seat_entry_marker(long unit_index, long parent_unit_index, short seat_index, const real_point3d *entry_marker_position, const real_vector3d *entry_marker_forward);
void unit_add_initial_weapons(long unit_index);
bool unit_update_damage(long unit_index);
extern "C" void unit_update_active_camouflage(long unit_index);
void unit_update_team_index(long unit_index);
void unit_euler_axis_couple(struct euler_axis_plan * plan1, struct euler_axis_plan * plan2, float velocity_limit, float acceleration_limit);
void unit_delete_all_weapons_internal(long unit_index);
extern "C" void unit_dialogue_setup(long object_index, unsigned char alternate);
extern "C" float unit_get_open_amount(long unit_index);
void unit_running_blind(long unit_index, real_vector3d *run_vector);
void play_unit_sound(long unit_index, short sound_index);
void unit_seat_acceleration_update(long unit_index);
bool unit_update_weapons(long unit_index);
bool unit_update_aiming(long unit_index);
void unit_died(long unit_index, long death_acceleration_node_index, const real_vector3d *death_acceleration, bool created_dead, bool about_to_be_destroyed);
void unit_toss_item(long unit_index, long item_index, long drop_marker, float toss_scale, bool toss_randomly);

struct unit_datum;
struct unit_passenger_iterator;

struct unit_datum * unit_passenger_iterator_next(struct unit_passenger_iterator * iterator);

struct unit_interface_state;

void unit_build_unit_interface_state(long unit_index, struct unit_interface_state * state);
void unit_euler_axis_buildplan(float position, float velocity, float maximum_velocity, float acceleration, euler_axis_plan *plan);

enum e_weapon_addition_method;

bool unit_add_weapon_to_inventory(long unit_index, long weapon_index, e_weapon_addition_method addition_method);

enum e_unit_drop_type;
enum e_unit_animation_key_frame_status;
enum e_animation_playback_flags;
struct unit_weapon_pickup_result;

void unit_drop_item(long unit_index, long item_index, e_unit_drop_type drop_type);
void unit_inventory_set_weapon_index(long unit_index, short inventory_index, long weapon_index, e_unit_drop_type drop_type);
e_unit_animation_key_frame_status unit_animation_get_key_frame_status(long unit_index, bool flag);
bool unit_animations_find_playback_flag(long unit_index, e_animation_playback_flags playback_flag);
bool unit_can_pickup_weapon(long unit_index, long weapon_index, e_weapon_addition_method method, unit_weapon_pickup_result *result);
bool unit_test_pickup_with_mode(long unit_index, const unit_weapon_pickup_result *result, e_weapon_addition_method method, short *inventory_index);

// The animation state names that count as entering a seat: five string ids.
extern "C" long unit_vehicle_enter_animation_names[5];

enum e_unit_hand;

void unit_inventory_drop_weapon(long unit_index, short inventory_index, e_unit_drop_type drop_type, bool desire_new_weapon);
void unit_show_weapon_from_inventory(long weapon_index, long unit_index, e_unit_hand hand);


class c_global_material_type;
c_global_material_type unit_override_damage_info_material_type(long object_index, c_global_material_type material_type);

extern "C" void unit_set_melee_attack_resolved(long unit_index);
extern "C" void unit_set_player_melee_suppression(long unit_index, long remaining);

void unit_delete(long unit_index);

#endif // UNITS_UNITS_H
