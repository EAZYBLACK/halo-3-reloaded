// objectslibxbox/motor_system_creature.obj: from the records 0xe12a8 0x108098
// @flags /TP /O2 /Oc
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "physics/character_physics_component.h"
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include "physics/character_physics_move_input.h"
#include "physics/character_physics_move_output.h"
#include "objects/objects.h"
#include "motor/motor_system_creature.h"
#include "physics/character_physics.h"
#include "physics/havok.h"
#include "memory/data_typed_access.h"
#include "cseries/bit_test.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
#include "physics/character_physics_mode_flying.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "physics/character_physics_mode_dead.h"
#include "physics/havok_component.h"
#include "physics/havok_component_class.h"
#include "creatures/creature_datum.h"
#include "creatures/creature_definitions.h"
#include "physics/physics_constants_globals.h"

#include "physics/character_physics_ground_helpers.h"



// @address 0x11b748 ?move@c_character_physics_component@@QAAXPAUs_character_physics_move_output_datum@@PBUs_character_physics_move_input_datum@@@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x11b4c8 ?character_physics_move_input_datum_initialize@@YAXPAUs_character_physics_move_input_datum@@PAVc_character_physics_component@@PBUs_character_physics_definition@@JJ_N3333333PBTreal_point3d@@PBTreal_vector3d@@55@Z

static __forceinline void motor_system_creature_move_input_initialize_ground(
    s_character_physics_move_input_datum *input, c_character_physics_component *component, bool enabled)
{
    input->last_support_havok_component_index = component->get_mode_ground()->get_support_havok_component_index();
    input->last_support_rigid_body_index = component->get_mode_ground()->get_support_rigid_body_index();
    input->simple_ground_plane_calculation = enabled;
    input->sub_initialized = true;
}
static __forceinline void motor_system_creature_move_input_initialize_flying(
    s_character_physics_move_input_datum *input, c_character_physics_component *component)
{
    input->sub_initialized = true;
}
static __forceinline void motor_system_creature_input_initialize_dead(s_character_physics_update_input_datum *input,
    c_character_physics_component *component)
{
    input->dead.resting_surface_normal = *component->get_mode_dead()->get_resting_surface_normal();
    input->dead.update_size = false;
    input->dead.in_relaxation_state = false;
    input->sub_initialized = true;
}
static __forceinline void object_set_desired_velocities(
    long object_index, const real_vector3d *translational_velocity, const real_vector3d *angular_velocity, bool force_active)
{
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, _object_mask_creature);
    if (translational_velocity)
        object->translational_velocity = *translational_velocity;
    havok_object_set_velocities(object_index, translational_velocity, angular_velocity, force_active);
}
static __forceinline bool motor_system_creature_velocities_unknown(long object_index)
{
    creature_datum *creature = (creature_datum *)object_get_and_verify_type(object_index, _object_mask_creature);
    bool result = false;
    if (!test_bit(creature->object.damage_flags, _object_dead_bit)) {
        if (test_bit(creature->creature.flags, _creature_airborne_bit) || test_bit((creature->creature.flags >> 4) & 0xfff, 0))
            result = true;
    }
    return result;
}
// @address 0xf1100 ?motor_system_creature_physics_update@@YA_NJPAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@@Z
bool motor_system_creature_physics_update(long creature_index, s_character_physics_update_input_datum *physics_input,
    s_character_physics_update_output_datum *physics_output)
{
    creature_datum *creature = (creature_datum *)object_get_and_verify_type(creature_index, _object_mask_creature);
    _creature_definition *definition = TAG_GET('crea', _creature_definition, creature->object.definition_index);
    const c_animation_manager *animation_manager = (const c_animation_manager *)object_header_block_get(creature,
        &creature->object.animation);
    real_point3d origin;
    real_vector3d linear_velocity;
    object_get_origin(creature_index, &origin);
    if (test_bit(definition->physics.flags, s_character_physics_definition::_not_physical_bit))
        linear_velocity = creature->object.translational_velocity;
    else
        object_get_velocities(creature_index, &linear_velocity, 0);
    c_character_physics_component *component = &creature->creature.physics;
    bool climb_any_surface = test_bit(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit);
    bool slipping = test_bit(creature->creature.flags, _creature_slipping_bit);
    bool contact_with_ground = test_bit(creature->creature.flags, _creature_contact_with_ground_bit);
    bool airborne = test_bit(creature->creature.flags, _creature_airborne_bit);
    bool at_rest = test_bit(creature->object.physics_flags, _object_at_rest_bit);
    bool connected_to_physics = test_bit(creature->object.physics_flags, _object_connected_to_physics_bit);
    character_physics_update_input_datum_initialize(creature_index, physics_input, component, &definition->physics,
        creature->object.havok_component_index, animation_manager,
        1.0f, _havok_group_creatures, connected_to_physics, false, true, false,
        at_rest, airborne, contact_with_ground, slipping,
        false, climb_any_surface, false, false, global_gravity_get(), 1.0f,
        &creature->creature.control_data.throttle, &origin, &creature->object.forward, &creature->object.up,
            &creature->object.forward, &creature->object.forward, &linear_velocity, 0);
    switch (creature->creature.physics.get_mode()) {
    case c_character_physics_component::_mode_ground:
        character_physics_update_input_datum_initialize_ground(physics_input, component, false, false,
            test_bit(creature->creature.flags, _creature_effected_by_phantom_this_tick_bit), 0.0f, 0.0f);
        break;
    case c_character_physics_component::_mode_flying:
        character_physics_update_input_datum_initialize_flying(creature_index, physics_input, component,
            creature->creature.bank, 0.0f);
    switch (component->get_mode()) {
    case c_character_physics_component::_mode_ground:
        component->get_mode_ground()->snap_facing(&creature->object.forward, &creature->object.up, physics_input);
        break;
    case c_character_physics_component::_mode_flying:
        component->get_mode_flying()->snap_facing(&creature->object.forward, &creature->object.up, physics_input);
        break;
    case c_character_physics_component::_mode_dead:
        component->get_mode_dead()->snap_facing(&creature->object.forward, &creature->object.up, physics_input);
        break;
    case c_character_physics_component::_mode_posture:
    case c_character_physics_component::_mode_climbing:
    case c_character_physics_component::_mode_melee:
        break;
    default:
        // match: 0xf1100: __assume(0) closes the switch; break adds an edge flipping EXTRN order, r17-r26 colors, spill layout
        __assume(0);
    }
        break;
    case c_character_physics_component::_mode_dead:
        motor_system_creature_input_initialize_dead(physics_input, &creature->creature.physics);
        break;
    }
    component->update(physics_output, physics_input);
    bool moving = magnitude_squared3d(&physics_input->desired_movement_speed) > 0.0f;
    if (moving)
        creature->creature.flags |= FLAG(_creature_moving_bit);
    else
        creature->creature.flags &= ~FLAG(_creature_moving_bit);
    object_set_desired_velocities(creature_index, &physics_output->new_velocity, 0,
        motor_system_creature_velocities_unknown(creature_index));
    return true;
}
// @address 0x117f60 ?motor_system_creature_move@@YA_NJPAUs_character_physics_move_output_datum@@@Z
bool motor_system_creature_move(long creature_index, s_character_physics_move_output_datum *physics_output)
{
    creature_datum *creature = (creature_datum *)object_get_and_verify_type(creature_index, _object_mask_creature);
    bool result = false;
    _creature_definition *definition = TAG_GET('crea', _creature_definition, creature->object.definition_index);
    if (creature->object.havok_component_index != -1) {
        c_havok_component *havok_component = datum_get_typed<c_havok_component>(g_havok_component_data,
            creature->object.havok_component_index);
        if (havok_component_is_active(havok_component) || !test_bit(creature->object.physics_flags, _object_connected_to_physics_bit)) {
            real_point3d origin;
            object_get_origin(creature_index, &origin);
            s_character_physics_move_input_datum input;
            character_physics_move_input_datum_initialize(&input, &creature->creature.physics, &definition->physics,
                creature_index,
                creature->object.havok_component_index, test_bit(creature->object.physics_flags, _object_at_rest_bit),
                    test_bit(creature->creature.flags, _creature_airborne_bit), false, false, false,
                test_bit(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit), false, false, &origin, &creature->object.up,
                    &creature->object.forward, &creature->creature.control_data.throttle);
            switch (creature->creature.physics.m_mode) {
            case c_character_physics_component::_mode_flying: motor_system_creature_move_input_initialize_flying(&input,
                &creature->creature.physics); break;
            case c_character_physics_component::_mode_ground: motor_system_creature_move_input_initialize_ground(&input,
                &creature->creature.physics, true); break;
            default: input.in_relaxation_state = false; input.sub_initialized = true; break;
            }
            creature->creature.physics.move(physics_output, &input);
            unsigned long output_flags = physics_output->flags;
            if (test_bit(output_flags,
                s_character_physics_move_output_datum::_localized_physics_accepted_bit)) creature->object.physics_flags |= FLAG(_object_accepted_local_physics_bit); else creature->object.physics_flags &= ~FLAG(_object_accepted_local_physics_bit);
            if (test_bit(~output_flags, s_character_physics_move_output_datum::_no_contact_with_ground_bit)) creature->creature.flags |= FLAG(_creature_contact_with_ground_bit); else creature->creature.flags &= ~FLAG(_creature_contact_with_ground_bit);
            result = true;
        }
        if (test_bit(definition->physics.flags, s_character_physics_definition::_not_physical_bit)) creature->object.physics_flags &= ~FLAG(_object_at_rest_bit);
    }
    return result;
}
