#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_UPDATE_FLAGS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_UPDATE_FLAGS_H

// what an update carries for every object

enum
{
    _simulation_object_update_dead_bit = 0,
    _simulation_object_update_position_bit,
    _simulation_object_update_forward_and_up_bit,
    _simulation_object_update_scale_bit,
    _simulation_object_update_translational_velocity_bit,
    _simulation_object_update_angular_velocity_bit,
    _simulation_object_update_body_vitality_bit,
    _simulation_object_update_shield_vitality_bit,
    _simulation_object_update_region_state_bit,
    _simulation_object_update_constraints_bit,
    _simulation_object_update_owner_team_bit,
    _simulation_object_update_parent_bit,
    _simulation_object_update_multiplayer_properties_bit,
    _simulation_object_update_map_variant_index_bit
};
const unsigned long k_simulation_object_update_mask = (1 << (_simulation_object_update_map_variant_index_bit + 1)) - 1;

// what an update carries for a unit, after the parts every object has
enum
{
    _simulation_unit_update_control_bit = 14,
    _simulation_unit_update_parent_vehicle_bit,
    _simulation_unit_update_desired_aiming_vector_bit,
    _simulation_unit_update_desired_weapon_bit,
    _simulation_unit_update_first_weapon_type_bit,
    _simulation_unit_update_last_weapon_type_bit = 21,
    _simulation_unit_update_first_weapon_state_bit,
    _simulation_unit_update_last_weapon_state_bit = 25,
    _simulation_unit_update_grenade_counts_bit,
    _simulation_unit_update_active_camouflage_bit,
    _simulation_unit_update_equipment_bit,
    _simulation_unit_update_hud_info_bit,
    _simulation_unit_update_map_editor_flags_bit,
    _simulation_unit_update_control_context_bit
};

// what an update carries for an item, after the parts every object has
enum
{
    _simulation_item_update_at_rest_bit = 14,
    _simulation_item_equipment_deployed_bit,
    _simulation_item_equipment_activated_bit,
    _simulation_item_equipment_creator_bit
};
const unsigned long k_simulation_item_update_mask = (1 << (_simulation_item_equipment_creator_bit + 1)) - 1;

// what an update carries for a weapon, after the parts every object has
enum
{
    _simulation_weapon_update_multiplayer_flags_bit = 18,
    _simulation_weapon_update_multiplayer_weapon_identifier_bit,
    _simulation_weapon_update_ammo_bit
};

// what an update carries for a vehicle, after the parts every object has
enum
{
    _simulation_vehicle_update_auto_turret_triggers_bit = 14,
    _simulation_vehicle_update_auto_turret_aiming_bit,
    _simulation_vehicle_update_emp_timer_bit
};

// what an update carries for a device, after the parts every object has
enum
{
    _simulation_device_update_position_bit = 14,
    _simulation_device_update_position_group_position_bit,
    _simulation_device_update_power_bit,
    _simulation_device_update_power_group_power_bit
};

// what an update carries for any other object, after the parts every object has
enum
{
    _simulation_generic_update_rigid_body_transforms_bit = 14
};

// what an update carries for a projectile, after the parts every object has
enum
{
    _simulation_projectile_update_at_rest_bit = 14
};

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_OBJECT_UPDATE_FLAGS_H
