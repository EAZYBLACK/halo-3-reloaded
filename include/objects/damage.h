#ifndef OBJECTS_DAMAGE_H
#define OBJECTS_DAMAGE_H

// Functions defined in tu/objectslibxbox/damage.cpp that other units call.

union real_vector3d;
struct s_damage_aftermath_result_data;
struct s_damage_data;
struct s_collision_test_flags;
struct s_damage_owner;
struct s_model_damage_info;
enum e_physics_model_constraint_type;

const s_model_damage_info *object_get_damage_info(long object_index);
float damage_armor_table_lookup(long default_damage_type, long specific_damage_type, long default_armor_type, long specific_armor_type);
bool object_scripting_vitality_pinned(long object_index);
void object_initialize_vitality(long object_index, float *custom_body_vitality, float *custom_shield_vitality);
void object_damage_handle_resurrection(long object_index);
void damage_handle_vehicle_exit(long unit_index, long parent_unit_index);
short object_model_targets_destroyed(long object_index, long model_target_name_id);
long armor_modifier_bsearch_proc(const void *inA, const void *inB, const void *compare_data);
void object_set_damage_taking_internal(long object_list_index, unsigned char can_take_damage);
void object_destroy_with_information(long object_index, long damage_owner_player_index, long damage_owner_object_index, unsigned char damage_reporting_info, unsigned char skip_delayed_effects);
void damage_data_new(s_damage_data *damage_data, long definition_index);
void object_damage_constraints(long object_index, unsigned short broken_constraints, unsigned short loosened_constraints);
bool object_constraint_is_broken(long object_index, e_physics_model_constraint_type constraint_type, long constraint_index);
bool object_constraint_is_loosened(long object_index, e_physics_model_constraint_type constraint_type, long constraint_index);
void damage_effect_new_on_weapon(long weapon_index, long damage_response_or_effect_index);
void object_cause_fatal_damage_aftermath(long object_index);
void object_apply_damage_aftermath(long object_index, const s_damage_aftermath_result_data *result_data);
void object_damage_damage_section(long object_index, long damage_section_string_id, float damage);
long area_of_effect_cause_damage(s_damage_data *damage_data, long collision_object_index, long ignore_object_index);
void damage_spawn_effect_from_marker_name(long definition_index, long object_index, const s_damage_owner *damage_owner,
    long marker_name, bool unattached, bool ignore_sounds);
void object_cause_damage(s_damage_data *damage_data, long object_index, short node_index, short region_index,
    short material_index, const real_vector3d *object_normal);
void object_damage_new(long object_index);
bool object_damage_update(long object_index);
extern "C" void object_scripting_cannot_die(unsigned long object_index, bool cannot_die);
extern "C" void update_helper_position(long map_variant_index);
extern "C" long hs_object_list_get_element(long object_list_index, short element_index);

union real_point3d;
struct s_damage_response_data;
struct s_damage_seat_info;
struct s_damage_seat_region_state_setting;
struct s_instantaneous_damage_response;

bool area_effect_infection_form_damage(long object_index, s_damage_data *damage, bool *result);
void damage_section_damage_one_constraint(const s_model_damage_info *damage_info, const s_instantaneous_damage_response *response,
    unsigned short object_constraint_damage_flags, unsigned short *damage_response_constraint_damage_flags);
long object_find_constraint_search_initial_region(long object_index);
float object_determine_rider_damage_scale(s_damage_data *damage_data, long object_index, long parent_object_index);
void damage_seat_get_transfer_info(long object_index, s_damage_seat_info *info, s_damage_seat_region_state_setting *setting);
void damage_section_deplete(const s_model_damage_info *info, long object_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_info, long damage_section_index, s_damage_response_data *response_data);
void object_deplete_shield_internal(long object_index, const s_damage_owner *depleter, s_damage_response_data *response_data);
bool area_effect_damage_test_obstruction(long object_index, const real_point3d *closest_point, const s_damage_data *damage_data);

extern "C" {
float object_acceleration_scale_get(int object_index);
bool object_is_vehicle_occupied_by_object_or_player(long object_index, bool players_only, bool include_boarding_units, long damaging_player_index,
    bool *driver_was_enemy, long *enemy_occupant_count);
// Stored to acceleration-info flags bit 1; no code path tests that bit (only bits 0 and 2 are read).
void damage_acceleration_queue(long object_index, bool damage_aftermath_area_of_effect, long node_index, bool detonate_explosives, bool biped_magic_deceleration,
    const real_point3d *epicenter, const real_vector3d *acceleration);
void object_kill_instantly(long, unsigned char, unsigned char, unsigned char, const s_damage_owner *, unsigned char);
long object_find_constraint_connected_regions(long object_index, long region_index, long *not_physical_regions);
void damage_section_respond_to_damage(const s_model_damage_info *damage_info, long object_index, const s_damage_owner *damage_owner,
    unsigned char damage_reporting_info, long damage_section_index, float section_relative_damage, long custom_response_label, s_damage_response_data *response);
}

void object_compute_damage_aftermath(long object_index, const s_damage_data *damage_data,
    const s_damage_response_data *damage_response_data, s_damage_aftermath_result_data *result);



#endif // OBJECTS_DAMAGE_H
