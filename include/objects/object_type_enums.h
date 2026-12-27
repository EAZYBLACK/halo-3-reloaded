#ifndef OBJECTS_OBJECT_TYPE_ENUMS_H
#define OBJECTS_OBJECT_TYPE_ENUMS_H

enum e_object_type {
    _object_type_none = -1,
    _object_type_first = 0,
    _object_type_biped = 0,
    _object_type_vehicle = 1,
    _object_type_weapon = 2,
    _object_type_equipment = 3,
    _object_type_terminal = 4,
    _object_type_projectile = 5,
    _object_type_scenery = 6,
    _object_type_machine = 7,
    _object_type_control = 8,
    _object_type_sound_scenery = 9,
    _object_type_crate = 10,
    _object_type_creature = 11,
    _object_type_giant = 12,
    _object_type_effect_scenery = 13,
    k_object_types_count = 14
};

// Sets of object types, as given to the object lookups.
enum {
    _object_mask_all = 0xffffffffUL,
    _object_mask_biped = (1UL << _object_type_biped),
    _object_mask_vehicle = (1UL << _object_type_vehicle),
    _object_mask_weapon = (1UL << _object_type_weapon),
    _object_mask_equipment = (1UL << _object_type_equipment),
    _object_mask_terminal = (1UL << _object_type_terminal),
    _object_mask_projectile = (1UL << _object_type_projectile),
    _object_mask_scenery = (1UL << _object_type_scenery),
    _object_mask_machine = (1UL << _object_type_machine),
    _object_mask_control = (1UL << _object_type_control),
    _object_mask_sound_scenery = (1UL << _object_type_sound_scenery),
    _object_mask_crate = (1UL << _object_type_crate),
    _object_mask_creature = (1UL << _object_type_creature),
    _object_mask_giant = (1UL << _object_type_giant),
    _object_mask_effect_scenery = (1UL << _object_type_effect_scenery),
    _object_mask_item = _object_mask_weapon | _object_mask_equipment,
    _object_mask_device = _object_mask_terminal | _object_mask_machine | _object_mask_control,
    _object_mask_unit = _object_mask_biped | _object_mask_vehicle | _object_mask_giant,
    _object_mask_mover = _object_mask_biped | _object_mask_vehicle | _object_mask_creature | _object_mask_giant,
    _object_mask_bsp_policy_always_placed = _object_mask_biped | _object_mask_vehicle | _object_mask_weapon |
        _object_mask_equipment | _object_mask_crate | _object_mask_creature | _object_mask_giant,
    _object_mask_persistent_state_always = _object_mask_biped | _object_mask_vehicle | _object_mask_weapon |
        _object_mask_equipment | _object_mask_terminal | _object_mask_machine | _object_mask_control |
        _object_mask_crate | _object_mask_creature | _object_mask_giant,
    _object_mask_can_have_persistent_state = _object_mask_scenery,
    _object_mask_unit_non_giant = _object_mask_biped | _object_mask_vehicle,
    _object_mask_sightblocking = _object_mask_vehicle | _object_mask_scenery | _object_mask_machine |
        _object_mask_crate | _object_mask_giant,
    _object_mask_cannot_interpolate = _object_mask_terminal | _object_mask_projectile | _object_mask_scenery |
        _object_mask_machine | _object_mask_control | _object_mask_sound_scenery | _object_mask_effect_scenery,
    _object_mask_placed_per_bsp = _object_mask_scenery,
    _object_mask_has_permutation = _object_mask_biped | _object_mask_vehicle | _object_mask_weapon |
        _object_mask_scenery | _object_mask_crate | _object_mask_giant,
    _object_mask_pathfinding_obstacle = _object_mask_biped | _object_mask_vehicle | _object_mask_equipment |
        _object_mask_scenery | _object_mask_machine | _object_mask_crate | _object_mask_giant,
    _object_mask_physically_simulated = _object_mask_biped | _object_mask_vehicle | _object_mask_weapon |
        _object_mask_equipment | _object_mask_terminal | _object_mask_scenery | _object_mask_machine |
        _object_mask_crate | _object_mask_creature | _object_mask_giant,
    _object_mask_computes_own_node_matrices = _object_mask_machine | _object_mask_giant,
    _object_mask_custom_activation = _object_mask_scenery | _object_mask_machine | _object_mask_sound_scenery,
    _object_mask_awoken_by_movement = _object_mask_mover,
    _object_mask_player_spawn_location = _object_mask_scenery,
    _object_mask_player_respawn_zone = _object_mask_scenery,
    _object_mask_teleporter = _object_mask_scenery | _object_mask_crate,
    _object_mask_ctf_area = _object_mask_scenery | _object_mask_crate,
    _object_mask_koth_hill = _object_mask_scenery | _object_mask_crate,
    _object_mask_oddball_spawn_location = _object_mask_scenery | _object_mask_crate,
    _object_mask_infection_safe_haven = _object_mask_scenery | _object_mask_crate,
    _object_mask_territories_territory = _object_mask_scenery | _object_mask_crate,
    _object_mask_juggernaut_destination_zone = _object_mask_scenery | _object_mask_crate,
    _object_mask_vip_destination_zone = _object_mask_scenery | _object_mask_crate,
    _object_mask_multiplayer_candy_monitored = _object_mask_vehicle | _object_mask_weapon | _object_mask_equipment |
        _object_mask_crate,
    _object_mask_multiplayer_teleportable = _object_mask_vehicle
};

#endif // OBJECTS_OBJECT_TYPE_ENUMS_H
