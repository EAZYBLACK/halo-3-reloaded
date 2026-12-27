#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ACTION_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ACTION_H

#include "math/real_math_types.h"

// values of s_simulation_unit_throw_initiate_event_data::throw_type, s_simulation_unit_throw_release_event_data::throw_type
enum
{
    _simulation_throw_type_grenade = 0,
    _simulation_throw_type_equipment,
    k_simulation_throw_type_count
};

enum
{
    _simulation_query_control_motion = 0,
    _simulation_query_control_weapon,
    k_simulation_query_control_count
};

// values of s_simulation_unit_pickup_event_data::pickup_type, s_pickup_event_payload::pickup_type
enum
{
    _simulation_unit_pickup_type_weapon = 0,
    _simulation_unit_pickup_type_ammo,
    _simulation_unit_pickup_type_grenade,
    _simulation_unit_pickup_type_powerup,
    _simulation_unit_teleporter_blocked,
    k_simulation_unit_pickup_type_count
};

enum e_simulation_map_variant_slot_update
{
    _simulation_map_variant_update_position = 0,
    _simulation_map_variant_update_object_indices,
    _simulation_map_variant_update_properties,
    _simulation_map_variant_update_budget,
    k_number_of_map_variant_slot_update_flags
};

// Functions defined in tu/networkinglibxbox/simulation_game_action.cpp.

class c_global_material_type;
struct object_placement_data;
union real_point3d;
union real_vector3d;
struct s_damage_aftermath_result_data;
struct s_game_engine_event_data;
struct s_location;
struct s_player_editor_request_event_data;
struct s_projectile_hit;
enum e_simulation_entity_type;

void simulation_action_pickup_ammo(long unit_index, long item_definition_index, long weapon_definition_index, long ammo_count);
void simulation_action_object_update(long object_index, unsigned long flags);
bool simulation_query_object_is_predicted(long object_index);
void simulation_action_object_delete(long object_index);
bool simulation_query_object_placement(const object_placement_data *placement_data);
bool simulation_query_local_predictive_control(long object_index, long query_type);
bool simulation_query_predictive_event(long object_index, long query_type, long *out_exclude_player_index);
void simulation_action_game_engine_globals_create(void);
void simulation_action_game_engine_globals_update(unsigned long flags);
void simulation_action_game_statborg_create(void);
void simulation_action_game_statborg_update(unsigned long player_mask);
void simulation_action_game_engine_player_create(short player_absolute_index);
void simulation_action_game_engine_player_update(short player_absolute_index, unsigned long mask);
void simulation_action_game_engine_player_delete(short player_absolute_index);
void simulation_action_object_create(long object_index);
void simulation_action_object_create_build_entity_types(long object_index, long parent_object_index, long maximum_entity_count,
    long *out_entity_count, e_simulation_entity_type *out_entity_types, long *out_entity_object_indices);
void simulation_action_actor_create(long unit_index);
void simulation_action_actor_died(long unit_index);
void simulation_action_breakable_surfaces_create(void);
void simulation_action_weapon_state_update(long weapon_index);
void simulation_action_projectile_attached(long projectile_index, long parent_object_index, short parent_node_index,
    const real_point3d *position, const s_location *location);
void simulation_action_projectile_detonate(long projectile_index, unsigned long projectile_effect_flags,
    const c_global_material_type *hit_material_type, const real_vector3d *hit_normal, const s_projectile_hit *location, bool force_event_generation);
void simulation_action_damage_aftermath(long object_index, const s_damage_aftermath_result_data *result_data);
void simulation_action_pickup_equipment(long unit_index, long equipment_definition_index);
void simulation_action_unit_exit_vehicle(long unit_index);
void simulation_request_player_event(const s_player_editor_request_event_data *event_data);
void simulation_request_player_respawn_target(long player_index, long desired_spawn_target_index);
void simulation_request_object_refresh(long projectile_index);
void simulation_update_object_interpolation(long object_index);
void simulation_disable_object_interpolation(long object_index);
void simulation_set_object_orientation_for_interpolation(long object_index, const real_vector3d *forward, const real_vector3d *up);
bool simulation_get_object_interpolated_position(long object_index, real_point3d *position_out);
bool simulation_get_object_interpolated_orientation(long object_index, real_vector3d *forward_out, real_vector3d *up_out);
void simulation_action_multiplayer_event(const s_game_engine_event_data *in_event_data);
void simulation_action_weapon_effect(long weapon_index, const real_point3d *position, long effect_type);
void simulation_action_unit_board_vehicle(long unit_index);
void simulation_action_unit_grenade_initiate(long unit_index, short grenade_type);
void simulation_action_unit_melee_initiate(long unit_index, long target_object_index, long player_melee_type, long melee_prediction_type);
void simulation_action_unit_reload(long unit_index, bool reload_primary, bool reload_secondary);
void simulation_action_weapon_empty_click(long weapon_index);

struct collision_result;
struct s_simulation_action_projectile_fire_result;

extern "C" void simulation_action_game_map_variant_create_for_chunk(long chunk_index);
extern "C" void simulation_action_game_map_variant_update_internal(long map_variant_index, unsigned long flags, bool force);
extern "C" void simulation_action_game_map_variant_delete(void);
extern "C" void simulation_action_pickup_powerup(long unit_index, long equipment_index);
extern "C" void simulation_action_unit_melee_clang(long clang_effect_index, const real_point3d *position, const real_vector3d *forward);
extern "C" void simulation_action_unit_interrupt_reload(long unit_index, bool interrupt_reload_primary, bool interrupt_reload_secondary);
extern "C" void simulation_request_put_away_weapon(long unit_index, short weapon_set_index);
extern "C" void simulation_request_drop_weapon(long unit_index, short weapon_set_index);
extern "C" void simulation_request_unit_throw_release(long unit_index, short throw_type, long throw_type_index,
    const real_point3d *aiming_origin, const real_vector3d *aiming_vector);
extern "C" void simulation_request_pickup_weapon(long unit_index, long weapon_index, long add_weapon_mode);
extern "C" void simulation_action_weapon_fire(long weapon_index, long barrel_index, unsigned char barrel_should_recover,
    const s_simulation_action_projectile_fire_result *projectile_results, long projectile_result_count, bool insert_in_simulation_queue);
extern "C" void simulation_action_projectile_impact(bool detonation_timer_started, long projectile_index, float material_effect_scale, float material_effect_error,
    const real_vector3d *impact_direction_normal, const collision_result *collision, bool generated_from_impact);

// bits of s_simulation_object_interpolation_data::flags
enum
{
    _simulation_object_interpolation_relative_position_valid_bit = 0,
    _simulation_object_interpolation_orientation_valid_bit
};

struct s_simulation_object_interpolation_data
{
    unsigned long flags;
    real_point3d relative_position;
    real_vector3d up;
    real_vector3d forward;
};

typedef char simulation_object_interpolation_size[(sizeof(s_simulation_object_interpolation_data) == 0x28) ? 1 : -1];

bool simulation_query_predictive_control(long object_index, long control_type, long *controlling_player_index);
void simulation_action_game_engine_globals_delete(void);
void simulation_action_game_statborg_delete(void);
extern "C" void simulation_update_object_interpolated_orientation(long object_index, s_simulation_object_interpolation_data *data);
extern "C" void simulation_update_object_interpolated_position(long object_index, s_simulation_object_interpolation_data *interpolation_data);

enum e_damage_section_response_type;
void simulation_action_damage_section_response(long object_index, long damage_section_index, long response_index, e_damage_section_response_type response_type);

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_ACTION_H
