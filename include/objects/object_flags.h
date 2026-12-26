#ifndef OBJECTS_OBJECT_FLAGS_H
#define OBJECTS_OBJECT_FLAGS_H

// Per-object state flags. Bit positions are fixed; each name describes what its bit controls.
enum e_object_data_flags {
    _object_hidden_bit = 0,
    _object_always_active_bit = 1,
    _object_being_created_bit = 2,
    _object_wholly_under_media_bit = 3,
    _object_has_attached_lights_bit = 4,
    _object_has_attached_looping_sounds_bit = 5,
    _object_has_unattached_lights_bit = 6,
    _object_in_limbo_bit = 7,
    _object_connected_to_map_bit = 8,
    _object_uses_collidable_list_bit = 9,
    _object_mirrored_bit = 10,
    _object_render_model_has_instances_bit = 11,
    _object_static_lighting_recompute_bit = 12,
    _object_static_lighting_raycast_sideways_bit = 13,
    _object_render_time_node_matrices_complete_bit = 14,
    _object_clip_plane_bit = 15,
    _object_shadowless_bit = 16,
    _object_deleted_when_deactivated_bit = 17,
    _object_outside_of_map_bit = 18,
    _object_cinematic_lod_bit = 19,
    _object_cinematic_collision_bit = 20,
    _object_cinematic_visibility_bit = 21,
    _object_static_pathfinding_bit = 22,
    _object_dynamic_pathfinding_disabled_bit = 23,
    _object_uses_cinematic_lighting_bit = 24,
    _object_has_override_bit = 25,
    _object_created_with_parent_bit = 26,
    _object_reconnect_to_map_bit = 27,
    _object_ever_referenced_by_hs_bit = 28,
    _object_orientations_frozen_bit = 29,
    _object_render_only_orientations_needed_bit = 30,
    _object_is_prt_and_lightmapped_bit = 31,
    k_object_data_flags_count = 32
};

// March vehicle_try_to_join_local_physics uses unsigned-long storage and nineteen bits.
enum e_object_physics_flags
{
    _object_is_early_mover_bit = 0,
    _object_was_in_local_physics_bit,
    _object_in_local_physics_bit,
    _object_accepted_local_physics_bit,
    _object_is_early_mover_child_bit,
    _object_new_disconnected_from_parent_bit,
    _object_dynamic_simulation_disabled_bit,
    _object_connected_to_physics_bit,
    _object_disable_physics_bit,
    _object_at_rest_bit,
    _object_in_water_bit,
    _object_has_scripted_function_variables_bit,
    _object_physics_phantom_power_on_bit,
    _object_has_havok_shape_phantoms_bit,
    _object_has_proxy_bit,
    _object_phantom_volume_was_latched_bit,
    _object_phantom_volume_latched_bit,
    _object_phantom_was_on_last_update_bit,
    _object_must_check_for_child_bounding_sphere_radius_override,
    _object_soft_ceilings_active_bit,
    _object_physics_force_dynamic,
    _object_physics_non_camera_collision_bit,
    _object_physics_invisible_to_projectile_aiming_bit,
    _object_build_with_inexpensive_physics_bit,
    k_object_physics_flags_count = 19
};

#endif // OBJECTS_OBJECT_FLAGS_H
