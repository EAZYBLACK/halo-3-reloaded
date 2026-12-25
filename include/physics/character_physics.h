#ifndef PHYSICS_CHARACTER_PHYSICS_H
#define PHYSICS_CHARACTER_PHYSICS_H

#include "physics/havok_group_types.h"

// Functions defined in tu/blamlibxbox/character_physics.cpp that other units call.

class c_character_physics_component;
union real_point3d;
union real_vector3d;
struct s_character_physics_definition;
struct s_character_physics_move_input_datum;
struct s_character_physics_update_input_datum;
class c_animation_manager;
class phys_shape;

void character_physics_move_input_datum_initialize(s_character_physics_move_input_datum *physics_input, c_character_physics_component *character_physics_component,
    const s_character_physics_definition *character_physics_definition, long object_index, long havok_component_index, bool at_rest, bool airborne,
    bool running_custom_animation_with_no_translation, bool recovering_from_jump, bool jumped, bool climb_anything, bool does_not_climb_ladders, bool ground_plane_relative_slopes,
    const real_point3d *position, const real_vector3d *up, const real_vector3d *aiming, const real_vector3d *throttle);
void character_physics_update_input_datum_initialize_ground(s_character_physics_update_input_datum *physics_input, c_character_physics_component *character_physics_component,
    bool disable_player_physics, bool walking, bool affected_by_phantom_this_tick, float stun_fraction, float crouch);
void character_physics_update_input_datum_initialize_flying(long object_index, s_character_physics_update_input_datum *physics_input,
    c_character_physics_component *character_physics_component, float bank, float crouch);
extern "C" void character_physics_update_input_datum_initialize(long object_index, s_character_physics_update_input_datum *physics_input,
    c_character_physics_component *character_physics_component,
    const s_character_physics_definition *character_physics_definition, long havok_component_index, const c_animation_manager *animation_manager,
    float movement_scale, e_havok_group havok_group, bool connected_to_physics, bool playing_turning_animation, bool animation_control_exact_facing, bool ignore_animation_translation,
    bool at_rest, bool use_actor_gravity, bool has_contact_with_ground, bool slipping, bool stunned, bool climb_anything,
    bool ground_plane_relative_slopes, bool magic_deceleration,
    float gravity, float boost_power, const real_vector3d *throttle, const real_point3d *position,
    const real_vector3d *forward, const real_vector3d *up, const real_vector3d *desired_facing_vector, const real_vector3d *aiming,
    const real_vector3d *velocity, const phys_shape *shape_switch_request);

extern "C" bool enable_flight_noise;

#endif // PHYSICS_CHARACTER_PHYSICS_H
