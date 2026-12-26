// objectslibxbox/motor_system_biped.obj: from the records 0xe6440 0xe6660 0xe6c18 0xe8c70 0x10b210 0x10b4e0 0x10d7c8 0x10ee80 0x10f0d8 0x36d600 0x36daa0 0x36dc20 0x36dda0 0x36df68 0x36e6f8 0x36e968 0x36eab0 0x36f0d0 0x36f290 0x36f448
#include "tag_files/string_ids.h"
#include "physics/physics_constants_tls.h"
#include "objects/object_reference_types.h"
#include "physics/havok_group_types.h"
#include "objects/ragdoll_source_types.h"
#include "math/real_math.h"
#include "math/real_math_constant_storage.h"
#include "game/game_globals_storage.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_types.h"
#include "game/player_traits.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "physics/character_physics_move_output.h"
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include "units/motor_enums.h"
#include "units/motor_request.h"
#include "ai/sector_ref.h"
#include "animations/animation_id.h"
#include "math/matrix_math.h"
#include <math.h>
#include "cseries/crt_xdk.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "math/periodic_functions.h"
#include "motor/motor_system.h"
#include "motor/motor_system_biped.h"
#include "objects/damage_owner.h"
#include "physics/havok.h"
#include "units/bipeds.h"
#include "game/game_time.h"
#include "game/game_globals.h"
#include "physics/character_physics_component.h"
#include "physics/character_physics.h"
#include "objects/object_early_movers.h"
#include "game/materials.h"
#include "physics/character_physics_mode_flying.h"
#include "units/biped_melee_target_parameters_types.h"
#include "cache/cache_files.h"
#include "motor/motor_animation.h"
#include "scenario/scenario.h"
#include "physics/havok_component.h"
#include "game/game_time_types.h"
#include "memory/tls_globals.h"
#include "units/biped_types.h"
#include "physics/havok_component_class.h"
#include "physics/havok_contact_point.h"
#include "game/player_types.h"
#include "units/biped_definitions.h"
#include "ai/actor_datum.h"
#include "ai/command_script_data.h"
#include "units/motor_program_state.h"
#include "game/player_control_constants.h"
#include "physics/character_physics_definition_types.h"
#include "physics/character_physics_move_input.h"
#include "physics/character_physics_mode_melee.h"
#include "animations/animation_manager.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "physics/character_physics_mode_dead.h"
#include "cseries/cseries.h"
#include "physics/character_physics_ground_helpers.h"
#include "game/falling_damage_types.h"
#include "objects/damage_data.h"
#include "objects/damage.h"
#include "game/game_ragdoll.h"
#include "game/player_information_definition.h"
#include "physics/character_physics_shape_types.h"
#include "physics/collision_test_flags.h"
#include "physics/collision_types.h"
#include "physics/collision_vector_query.h"
#include "memory/data.h"
#include "objects/object_header.h"
#include "objects/object_node_matrices_inline.h"
#include "physics/havok_component_datum_access.h"
#include "physics/character_physics_globals.h"
#include "tag_files/tag_groups.h"
#include "game/game_time_access.h"
#include "game/game_time_inline.h"
#include "units/unit_animation_types.h"
#include "objects/damage_reporting_types.h"
#include "ai/pathfinding_object_reference.h"
#include "math/function_definition_types.h"
extern "C" {
#include "animations/animation_definition_storage.h"
}
#include "physics/physics_constants_globals.h"
// @flags /TP /O2 /Oc
struct s_biped_input_arguments {
    const real_point3d *position;
    c_character_physics_component *component;
};

// @address 0xf64b8 ?biped_set_forward_vector@@YAXJPBTreal_vector3d@@@Z
// @address 0x3851b0 ?biped_ground_plane_fix_transform_to_physics@@YAXJPAUreal_matrix4x3@@@Z
// @address 0x11b3a8 ?biped_calculate_crouch_velocity_delta@@YA_NJPAM@Z
// @address 0x383988 ?biped_build_axes_from_desired_facing@@YAXPBTreal_vector3d@@00PAT1@@Z
// @address 0x383b08 ?biped_get_control_vectors@@YAXJ_NPATreal_vector3d@@11@Z
// @address 0x383c88 biped_get_player_specific_scale
// @address 0x384850 ?biped_calculate_crouch_delta@@YAMJ@Z
// @address 0xbdc38 ?matrix4x3_transform_point@@YAPATreal_point3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z
// @address 0xfd3f0 ?matrix4x3_transform_vector@@YAPATreal_vector3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x11efa0 ?biped_get_sentinel_animation_node_position_and_velocity@@YAXJPATreal_point3d@@PATreal_vector3d@@@Z
// @address 0x11ed48 ?biped_falling_damage@@YAXJ@Z

// @address 0x11fd7dc g_biped_forward_sticky_threshold_cosine
float g_biped_forward_sticky_threshold_cosine;
// @address 0x11fd7e0 g_biped_forward_threshold_cosine
float g_biped_forward_threshold_cosine;
// @address 0x11fd7e4 g_biped_forward_threshold_initialization_flags
unsigned int g_biped_forward_threshold_initialization_flags;
struct real_matrix4x3;


typedef char command_script_datum_crouch_speed_offset[(offsetof(command_script_datum, crouch_speed) == 0x11c) ? 1 : -1];


struct s_game_globals;


static __forceinline real_vector3d *motor_system_biped_cross_product3d_inline(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    float i = a->j * b->k - a->k * b->j;
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    result->i = i;
    result->j = j;
    result->k = k;
    return result;
}

static __forceinline bool crouch_melee_is_running(c_character_physics_component *physics)
{
    return physics->get_mode_melee()->is_running_invisible_crouched_uber_melee();
}
static __forceinline int crouch_physics_get_mode(c_character_physics_component *physics)
{
    return physics->m_mode;
}
static __forceinline actor_datum *crouch_actor_get(int actor_index)
{
    return datum_get<actor_datum>((s_data_array *)actor_data, actor_index);
}
static __forceinline bool crouch_cs_get_modifier(int actor_index, float *modifier)
{
    actor_datum *actor = crouch_actor_get(actor_index);
    bool has_modifier = false;
    if (actor->first_command_script_index != -1 && actor->swarm == 0) {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), actor->first_command_script_index);
        if (script->crouch_speed > 0.0f) {
            *modifier = script->crouch_speed;
            has_modifier = true;
        }
    }
    return has_modifier;
}
static __forceinline bool crouch_biped_is_running_invisible_crouched_uber_melee(int biped_index)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    bool is_running = false;
    if (crouch_physics_get_mode(&biped->biped.physics) == c_character_physics_component::_mode_melee && (unsigned char)crouch_melee_is_running(&biped->biped.physics) != 0) {
        is_running = true;
    }
    return is_running;
}
static __forceinline float crouch_game_tick_length(void)
{
    return game_time_globals->tick_length;
}
static __forceinline bool crouch_actor_get_velocity(int actor_index, float *velocity)
{
    actor_datum *actor = crouch_actor_get(actor_index);
    bool has_velocity = false;
    if (actor->first_command_script_index != -1) {
        has_velocity = crouch_cs_get_modifier(actor_index, velocity);
    }
    return has_velocity;
}

static __forceinline bool crouch_physics_flag_test(const unsigned long *flags, int bit)
{
    return (*flags & (1 << bit)) != 0;
}

static __forceinline short crouch_game_tick_rate(void)
{
    return game_time_globals->tick_rate;
}

bool biped_calculate_crouch_velocity_delta(long biped_index, float *crouch_velocity_delta)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    biped_definition *definition = ((biped_definition *)tag_get(1651077220, biped->object.definition_index));
    float crouch_delta = biped_calculate_crouch_delta(biped_index);
    bool result = false;
    if (!crouch_physics_flag_test(&definition->physics.flags, s_character_physics_definition::_shape_spherical_bit)
        && (motor_system_in_airborne_state(biped_index) || crouch_biped_is_running_invisible_crouched_uber_melee(biped_index))
        && crouch_delta != 0.0f) {
        *crouch_velocity_delta = (definition->physics.collision_height_standing - definition->physics.collision_height_crouching) * (float)crouch_game_tick_rate() * crouch_delta;
        result = true;
    }
    return result;
}

void biped_build_axes_from_desired_facing(const real_vector3d *desired_facing_vector, const real_vector3d *current_facing_vector,
    const real_vector3d *up_vector, real_vector3d *movement_axes)
{
    if (up_vector) {
        movement_axes[0] = *desired_facing_vector;
        motor_system_biped_cross_product3d_inline(up_vector, desired_facing_vector, &movement_axes[1]);
        normalize3d(&movement_axes[1]);
        motor_system_biped_cross_product3d_inline(&movement_axes[1], up_vector, &movement_axes[0]);
        normalize3d(&movement_axes[0]);
    } else {
        movement_axes[0] = *desired_facing_vector;
        movement_axes[0].k = 0.0f;
        if (normalize3d(&movement_axes[0]) == 0.0f) {
            movement_axes[0] = *current_facing_vector;
            movement_axes[0].k = 0.0f;
            if (normalize3d(&movement_axes[0]) == 0.0f) {
                const real_vector3d *forward = &k_real_math_identity_matrix_storage.forward;
                movement_axes[0] = *forward;
            }
        }
        set_real_vector3d(&movement_axes[1], -movement_axes[0].j, movement_axes[0].i, 0.0f);
    }
}

void biped_get_control_vectors(long biped_index, bool variable_up, real_vector3d *current_facing_vector, real_vector3d *desired_aiming_vector, real_vector3d *movement_vector)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    ::object_get_orientation(biped_index, current_facing_vector, 0);
    real_vector3d axes[2];
    biped_build_axes_from_desired_facing(&biped->unit.desired_facing_vector, &biped->object.forward, variable_up ? &biped->object.up : 0, axes);
    scale_vector3d(&axes[0], biped->unit.throttle.i, movement_vector);
    point_from_line3d(movement_vector, &axes[1], biped->unit.throttle.j, movement_vector);
    *desired_aiming_vector = biped->unit.desired_aiming_vector;
    if (variable_up) {
        real_vector3d left;
        motor_system_biped_cross_product3d_inline(&biped->object.up, desired_aiming_vector, &left);
        motor_system_biped_cross_product3d_inline(&left, &biped->object.up, desired_aiming_vector);
    } else {
        desired_aiming_vector->k = 0.0f;
    }
    if (normalize3d(desired_aiming_vector) == 0.0f) {
        *desired_aiming_vector = biped->unit.desired_aiming_vector;
    }
}


void biped_set_forward_vector(long biped_index, const real_vector3d *input_vector)
{
    object_datum *biped = (object_datum *)object_get(biped_index);
    real_vector3d forward = *input_vector;
    normalize3d(&forward);
    object_adjust_node_orientations_for_facing_change(biped_index, &biped->forward, &forward);
    biped->forward = forward;
}

extern "C" float biped_get_player_specific_scale(long biped_index)
{
    float speed_scale = 1.0f;
    unit_datum *unit = (unit_datum *)object_get(biped_index);
    c_motor_program_state *unit_flags = (c_motor_program_state *)((char *)unit + unit->unit.motor_offset);
    if (unit->unit.player_index != -1) {
        float ramp = 0.0f;
        s_game_globals_player_control *globals = (s_game_globals_player_control *)global_game_globals->player_control.address;
        player_datum *player = datum_get<player_datum>(player_data, unit->unit.player_index);
        long delay_ticks = game_seconds_to_ticks_round(globals->sprint_seconds_to_start);
        long elapsed_ticks = player->sprint_timer - (long)((float)player->sprint_decay_timer * globals->sprint_decay_rate + 0.5f);
        float trait_speed = player->player_traits.get_movement_traits()->get_speed();
        if (elapsed_ticks > delay_ticks) {
            float fraction = (float)(elapsed_ticks - delay_ticks) / (float)(game_seconds_to_ticks_round(globals->sprint_seconds_to_full_speed) - 1);
            fraction = PIN(fraction, 0.0f, 1.0f);
            ramp = transition_function_evaluate(_transition_function_early, fraction);
            if (ramp > 0.0f) {
                unit_flags->generic_flags |= FLAG(_motor_generic_temporary_sprinting_bit);
            }
        }
        speed_scale = (globals->sprint_full_speed_multiplier - 1.0f) * ramp + trait_speed;
    }
    return speed_scale;
}

float biped_calculate_crouch_delta(long biped_index)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    biped_definition *definition = ((biped_definition *)tag_get(1651077220, biped->object.definition_index));
    float crouch_velocity = definition->runtime_crouch_transition_velocity;
    if (biped->unit.actor_index != -1) {
        crouch_actor_get_velocity(biped->unit.actor_index, &crouch_velocity);
    }
    float crouch_delta = crouch_game_tick_length() * crouch_velocity;
    if ((unsigned char)crouch_physics_flag_test(&biped->unit.unit_flags, _unit_crouching_bit) != 0) {
        crouch_delta = crouch_delta < 1.0f - biped->unit.crouch_amount ? crouch_delta : 1.0f - biped->unit.crouch_amount;
    } else {
        crouch_delta = -(crouch_delta < biped->unit.crouch_amount ? crouch_delta : biped->unit.crouch_amount);
    }
    if ((unsigned char)crouch_biped_is_running_invisible_crouched_uber_melee(biped_index) != 0) {
        crouch_delta = 1.0f - biped->unit.crouch_amount > 1.0f ? 1.0f : 1.0f - biped->unit.crouch_amount;
    }
    return crouch_delta;
}


void biped_get_sentinel_animation_node_position_and_velocity(long biped_index, real_point3d *position, real_vector3d *velocity)
{
    bool success = false;
    biped_datum *biped = (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    const c_animation_manager *animation_manager = (c_animation_manager *)object_header_block_get(biped_index, &biped->object.animation);
    real_matrix4x3 world_matrix;
    ::object_get_world_matrix(biped_index, &world_matrix);
    if (animation_manager->get_pill_offset_data(position, velocity)) {
        matrix4x3_transform_point(&world_matrix, position, position);
        matrix4x3_transform_vector(&world_matrix, velocity, velocity);
        success = true;
    } else {
        const biped_definition *definition = TAG_GET('bipd', biped_definition, biped->object.definition_index);
        short node_index = definition->runtime_physics_control_node_index;
        if (node_index != -1) {
            long node_count;
            biped_datum *node_object = (biped_datum *)object_get_and_verify_type(biped_index, -1);
            const real_matrix4x3 *node_matrices = (const real_matrix4x3 *)object_header_block_get(node_object, &node_object->object.node_matrices);
            node_count = node_object->object.node_matrices.size / sizeof(real_matrix4x3);
            if (node_index >= 0 && node_index < node_count) {
                real_point3d origin;
                object_get_origin(biped_index, &origin);
                *position = node_matrices[node_index].position;
                position->z = origin.z;
                *velocity = k_real_math_zero_vector3d_storage;
                success = true;
            }
        }
    }
    if (!success) {
        *position = world_matrix.position;
        *velocity = k_real_math_zero_vector3d_storage;
    }
}


static __forceinline real_point3d *motor_system_biped_point3d_from_line3d(
    const real_point3d *point, const real_vector3d *vector, float scale, real_point3d *result)
{
    result->x = point->x + vector->i * scale;
    result->y = point->y + vector->j * scale;
    result->z = point->z + vector->k * scale;
    return result;
}

void biped_ground_plane_fix_transform_to_physics(long biped_index, real_matrix4x3 *world_matrix)
{
    biped_datum *biped = (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    if (biped->object.havok_component_index != -1 && biped->biped.physics.m_mode == c_character_physics_component::_mode_ground) {
        biped_definition *definition = TAG_GET('bipd', biped_definition, biped->object.definition_index);
        float offset = definition->physics.collision_radius;
        const real_vector3d *plane = biped->biped.physics.get_mode_ground()->get_ground_plane();
        const real_vector3d up = {0.0f, 0.0f, 1.0f};
        const real_vector3d forward = {1.0f, 0.0f, 0.0f};
        real_vector3d left;
        motor_system_biped_cross_product3d_inline(&up, &world_matrix->forward, &left);
        if (normalize3d(&left) == 0.0f) {
            motor_system_biped_cross_product3d_inline(&forward, &world_matrix->forward, &left);
        }
        real_vector3d facing;
        motor_system_biped_cross_product3d_inline(&left, &up, &facing);
        normalize3d(&facing);
        real_point3d position = world_matrix->position;
        matrix4x3_rotation_from_vectors(world_matrix, &facing, &k_real_math_identity_matrix_storage.up);
        world_matrix->position = position;
        motor_system_biped_point3d_from_line3d(&world_matrix->position, plane, offset, &world_matrix->position);
        motor_system_biped_point3d_from_line3d(&world_matrix->position, &up, -offset, &world_matrix->position);
    }
}
static __forceinline bool motor_system_biped_input_test_flag(unsigned long flags, long bit) { return (flags >> bit) & 1; }

static __forceinline const real_vector3d &motor_system_biped_input_aiming_vector(long index)
{
    return ((biped_datum *)object_get_and_verify_type(index, _object_mask_biped))->unit.aiming_vector;
}

static __forceinline void motor_system_biped_input_initialize_ground(
    s_character_physics_move_input_datum *input, c_character_physics_component *component, bool enabled)
{
    input->sub_initialized = true;
    input->last_support_havok_component_index = component->get_mode_ground()->get_support_havok_component_index();
    input->last_support_rigid_body_index = component->get_mode_ground()->get_support_rigid_body_index();
    input->simple_ground_plane_calculation = enabled;
}

static __forceinline short motor_system_biped_input_body_index(const c_havok_component *component)
{
    long index = component->m_object_postion_controlling_rigid_body_index;
    return index >= 0 && index < component->m_rigid_bodies.m_size ? index : -1;
}
static __forceinline void motor_system_biped_input_body_position(const c_havok_component *component, long index, real_point3d *out)
{
    const phys_rigid_body *body = component->m_rigid_bodies[index].m_rigid_body;
    out->x = body->get_contact_position()(0); out->y = body->get_contact_position()(1); out->z = body->get_contact_position()(2);
}
static __forceinline void motor_system_biped_input_initialize_sentinel(s_character_physics_move_input_datum *input, const real_point3d *position)
{
    input->sub_initialized = true; input->sentinel_physics_position = *position;
}

static __forceinline void motor_system_biped_input_initialize_dead(
    s_character_physics_move_input_datum *input, const c_character_physics_component *component, bool enabled)
{
    input->in_relaxation_state = enabled;
    input->sub_initialized = true;
}
static __forceinline void motor_system_biped_input_initialize_flying(
    s_character_physics_move_input_datum *input, const c_character_physics_component *component)
{
    input->sub_initialized = true;
}
static __forceinline void motor_system_biped_input_initialize_melee(s_character_physics_move_input_datum *input) { input->sub_initialized = true; }

// @address 0x3845e0 ?biped_initialize_character_physics_move_input@@YAXJPAUs_character_physics_move_input_datum@@_N1111@Z
void biped_initialize_character_physics_move_input(long biped_index, s_character_physics_move_input_datum *physics_input,
    bool jumped, bool airborne, bool recovering_from_jump, bool relaxed, bool climb_anything)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, -1));
    long offset = biped->unit.animation_storage.offset;
    const biped_definition *definition =
        (const biped_definition *)tag_get(0, biped->object.definition_index);
    {
    real_matrix4x3 world_matrix;
    real_vector3d forward;
    object_get_world_matrix(biped_index, &world_matrix);
    if (motor_system_biped_input_test_flag(definition->unit.flags, _unit_simple_creature_bit)) {
        forward = world_matrix.forward;
    } else {
        forward = motor_system_biped_input_aiming_vector(biped_index);
    }
    unsigned short flags = *(const unsigned short *)((const char *)biped + offset);
    bool interp_flag;
    if (motor_system_biped_input_test_flag(flags, s_character_physics_move_input_datum::_running_custom_animation_with_no_translation_bit)) {
        interp_flag = true;
        if (!motor_system_biped_input_test_flag(flags, s_character_physics_move_input_datum::_jumped_bit))
            interp_flag = false;
    } else {
        interp_flag = false;
    }
    bool physics_flag = motor_system_biped_input_test_flag(biped->object.physics_flags, _object_at_rest_bit);
    character_physics_move_input_datum_initialize(physics_input, &biped->biped.physics, &definition->physics,
        biped_index, biped->object.havok_component_index, physics_flag,
        airborne, interp_flag, recovering_from_jump, false, climb_anything, biped->unit.actor_index != -1, climb_anything,
        &world_matrix.position, &world_matrix.up, &forward, &biped->unit.throttle);
    }
    c_character_physics_component *physics = &biped->biped.physics;
    switch (biped->biped.physics.get_mode()) {
    case c_character_physics_component::_mode_ground:
        motor_system_biped_input_initialize_ground(physics_input, physics, false);
        break;
    case c_character_physics_component::_mode_dead:
        motor_system_biped_input_initialize_dead(physics_input, physics, relaxed);
        break;
    case c_character_physics_component::_mode_posture:
    case c_character_physics_component::_mode_climbing: {
        unsigned short component_index = (unsigned short)biped->object.havok_component_index;
        const c_havok_component *component =
            datum_get<c_havok_component>(g_havok_component_data, component_index);
        short rigid_body_index = motor_system_biped_input_body_index(component);
        real_point3d sentinel_position;
        motor_system_biped_input_body_position(component, rigid_body_index, &sentinel_position);
        motor_system_biped_input_initialize_sentinel(physics_input, &sentinel_position);
        break;
    }
    case c_character_physics_component::_mode_flying:
        motor_system_biped_input_initialize_flying(physics_input, physics);
        break;
    case c_character_physics_component::_mode_melee:
        motor_system_biped_input_initialize_melee(physics_input);
        break;
    default:
        // match: 0x3845e0: unreachable hint omits dead branch check
        __assume(0);
    }
}




static __forceinline bool motor_system_biped_is_sentinel_mode(const c_character_physics_component *physics)
{
    c_character_physics_component::e_mode mode = physics->get_mode();
    return mode == c_character_physics_component::_mode_posture
        || mode == c_character_physics_component::_mode_climbing;
}

static __forceinline bool motor_system_biped_is_physics_model_havok_component(const c_havok_component *component)
{
    return motor_system_biped_input_test_flag(component->m_flags, c_havok_component::_is_physics_model_havok_component_bit);
}

static __forceinline void motor_system_biped_set_desired_velocities(long object_index, const real_vector3d *linear_velocity,
    const real_vector3d *angular_velocity, bool unknown)
{
    if (linear_velocity) {
        biped_datum *object =
            (biped_datum *)((biped_datum *)object_get_and_verify_type(object_index, _object_mask_biped));
        object->object.translational_velocity = *linear_velocity;
    }
    havok_object_set_velocities(object_index, linear_velocity, angular_velocity, unknown);
}

static __forceinline void motor_system_biped_set_flag448(biped_datum *biped, bool enable)
{
    if (enable)
        biped->biped.flags |= FLAG(_biped_magic_deceleration_bit);
    else
        biped->biped.flags &= ~FLAG(_biped_magic_deceleration_bit);
}

// @address 0xf8ac8 ?motor_system_biped_physics_postupdate_moving@@YAXJPAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@PA_N@Z
void motor_system_biped_physics_postupdate_moving(long biped_index, s_character_physics_update_input_datum *physics_input,
    s_character_physics_update_output_datum *physics_output, bool *crouching)
{
    biped_datum *biped =
        (biped_datum *)((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    if (motor_system_biped_is_sentinel_mode(&biped->biped.physics) && physics_output->is_origin_translated_flag)
        object_set_position_direct(biped_index, &physics_output->translated_origin, 0, 0, 0, false);
    biped_physics_update_crouch(biped_index, physics_output, crouching);
    if (motor_system_biped_input_test_flag(biped->object.physics_flags, _object_connected_to_physics_bit)) {
        if (biped->object.havok_component_index != -1) {
            const c_havok_component *component = havok_component_get(biped->object.havok_component_index);
            if (!motor_system_biped_is_physics_model_havok_component(component)) {
                bool accelerating;
                if (motor_system_relaxation_state(biped_index) != _biped_relaxation_state_none || magnitude_squared3d(&physics_input->desired_movement_speed) <= 0.0f)
                    accelerating = false;
                else
                    accelerating = true;
                bool remain_active;
                if (biped_should_remain_active(biped_index) || accelerating)
                    remain_active = true;
                else
                    remain_active = false;
                motor_system_biped_set_desired_velocities(biped_index, &physics_output->new_velocity, 0, remain_active);
            }
        }
        if ((physics_output->flags & FLAG(s_character_physics_update_output_datum::_applied_magic_deceleration_bit)) != 0)
            motor_system_biped_set_flag448(biped, motor_system_biped_input_test_flag(physics_output->flags, s_character_physics_update_output_datum::_continue_magic_deceleration_bit));
    } else {
        real_point3d new_position;
        motor_system_biped_point3d_from_line3d(&biped->object.relative_position, &physics_output->new_velocity, crouch_game_tick_length(), &new_position);
        object_set_position_internal(biped_index, &new_position, 0, 0, 0, false, true, false, false);
        object_set_requires_motion(biped_index);
        motor_system_biped_set_desired_velocities(biped_index, &k_real_math_zero_vector3d_storage, 0, false);
        motor_system_biped_set_flag448(biped, false);
    }
}


static __forceinline void biped_clear_pathfinding_cache(long biped_index)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    if (!motor_system_biped_input_test_flag(biped->object.physics_flags, _object_at_rest_bit)) {
        biped->biped.pathfinding_structure_index = -1;
        biped->biped.pathfinding_surface_index = -1;
        biped->biped.pathfinding_sector.m_bsp_index = -1;
        biped->biped.pathfinding_sector.sector_index = -1;
        biped->biped.pathfinding_instanced_geometry_index = -1;
        biped->biped.pathfinding_object_index = -1;
        biped->biped.pathfinding_bsp_reference = -1;
    }
}

// @address 0x11b0d8 ?motor_system_biped_move@@YA_NJ_N000PAUs_character_physics_move_output_datum@@@Z
bool motor_system_biped_move(long biped_index, bool airborne, bool recovering_from_jump, bool relaxed, bool climb_anything, s_character_physics_move_output_datum *physics_output)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    float velocity_delta;
    real_vector3d velocity;
    s_character_physics_move_input_datum input;
    bool result = false;
    if (biped->object.havok_component_index != -1) {
        c_havok_component *havok_entry = havok_component_get(biped->object.havok_component_index);
        float crouch_delta = biped_calculate_crouch_delta(biped_index);
        if (biped_calculate_crouch_velocity_delta(biped_index, &velocity_delta)) {
            object_get_velocities(biped_index, &velocity, 0);
            velocity.k = velocity.k - velocity_delta;
            object_set_velocities(biped_index, &velocity, 0);
        }
        biped->unit.crouch_amount = PIN(biped->unit.crouch_amount + crouch_delta, 0.0f, 1.0f);
        long mover_offset = biped->unit.motor_offset;
        c_motor_program_state *mover = (c_motor_program_state *)((char *)biped + mover_offset);
        mover->generic_flags &= ~FLAG(_motor_generic_crouch_velocity_active_bit);
        if (havok_component_is_active(havok_entry) || !motor_system_biped_input_test_flag(biped->object.physics_flags, _object_connected_to_physics_bit)) {
            biped->biped.flags &= ~FLAG(_biped_pathfinding_ground_collision_valid_bit);
            object_get_origin(biped_index, &biped->biped.pathfinding_point);
            biped_clear_pathfinding_cache(biped_index);
            if ((biped->object.parent_object_index == -1 && motor_system_biped_input_test_flag(biped->object.physics_flags, _object_connected_to_physics_bit))
                || motor_system_biped_input_test_flag(biped->object.physics_flags, _object_is_early_mover_child_bit)) {
                bool extra;
                if (climb_anything) {
                    extra = true;
                } else {
                    const biped_definition *definition = ((biped_definition *)tag_get(0, biped->object.definition_index));
                    extra = false;
                    if (motor_system_biped_input_test_flag(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit))
                        extra = true;
                }
                biped_initialize_character_physics_move_input(biped_index, &input, false, airborne, recovering_from_jump, relaxed, extra);
                biped->biped.physics.move(physics_output, &input);
                if (biped->biped.physics.get_mode() == c_character_physics_component::_mode_ground) {
                    if (motor_system_biped_input_test_flag(physics_output->flags, s_character_physics_move_output_datum::_localized_physics_accepted_bit))
                        biped->object.physics_flags |= FLAG(_object_accepted_local_physics_bit);
                    else
                        biped->object.physics_flags &= ~FLAG(_object_accepted_local_physics_bit);
                }
                if (motor_system_biped_input_test_flag(~physics_output->flags, s_character_physics_move_output_datum::_no_contact_with_ground_bit))
                    biped->biped.flags |= FLAG(_biped_contact_with_ground_bit);
                else
                    biped->biped.flags &= ~FLAG(_biped_contact_with_ground_bit);
                biped_update_pathfinding_cache(biped_index, physics_output);
                biped_bumped_object(biped_index, physics_output->bumped_object_index, &havok_entry->m_rigid_bodies[0].m_pre_simulation_linear_velocity);
                result = true;
            }
        }
    }
    biped->biped.flags &= ~FLAG(_biped_effected_by_phantom_this_tick_bit);
    return result;
}

// @address 0x3834e8 ?biped_move_calculate_controlled_by_aiming@@YAXJPBTreal_vector3d@@00_NPAT1@PAF@Z
void biped_move_calculate_controlled_by_aiming(long biped_index, const real_vector3d *movement_vector, const real_vector3d *forced_aim_direction,
    const real_vector3d *current_facing_vector, bool move_in_3d, real_vector3d *desired_facing_vector_ref, short *facing_direction_ref)
{
    bool valid = true;
    long type = 0;
    biped_datum *biped = (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    if (!(g_biped_forward_threshold_initialization_flags & 1)) {
        g_biped_forward_threshold_initialization_flags |= 1;
        g_biped_forward_threshold_cosine = (float)cos((double)(40.0f * 0.017453292f));
    }
    if (!(g_biped_forward_threshold_initialization_flags & 2)) {
        g_biped_forward_threshold_initialization_flags |= 2;
        g_biped_forward_sticky_threshold_cosine = (float)cos((double)(50.0f * 0.017453292f));
    }
    real_vector3d axes[4];

    if (move_in_3d) {
        axes[0] = *movement_vector;
        if (normalize3d(&axes[0]) == 0.0f) {
            valid = false;
            axes[0] = *current_facing_vector;
        }
        if (biped->unit.player_index != -1) {
            const real_vector3d up = {0.0f, 0.0f, 1.0f};
            motor_system_biped_cross_product3d_inline(&up, &axes[0], &axes[2]);
            normalize3d(&axes[2]);
        } else {
            motor_system_biped_cross_product3d_inline(&biped->object.up, &axes[0], &axes[2]);
            normalize3d(&axes[2]);
            motor_system_biped_cross_product3d_inline(&axes[2], &biped->object.up, &axes[0]);
            normalize3d(&axes[0]);
        }
    } else {
        axes[0] = *movement_vector;
        axes[0].k = 0.0f;
        if (normalize3d(&axes[0]) == 0.0f) {
            valid = false;
            axes[0] = *current_facing_vector;
        }
        set_real_vector3d(&axes[2], -axes[0].j, axes[0].i, 0.0f);
    }

    if (!valid) {
        *facing_direction_ref = (short)type;
        if (desired_facing_vector_ref) {
            *desired_facing_vector_ref = *forced_aim_direction;
            if (!move_in_3d) {
                desired_facing_vector_ref->k = 0.0f;
                if (normalize3d(desired_facing_vector_ref) == 0.0f) {
                    *desired_facing_vector_ref = *current_facing_vector;
                }
            }
        }
    } else {
        bool moving_forward = *facing_direction_ref == _biped_facing_forward || *facing_direction_ref == _biped_facing_backward;
        bool moving_sideways = *facing_direction_ref == _biped_facing_left || *facing_direction_ref == _biped_facing_right;
        negate_vector3d(&axes[0], &axes[1]);
        negate_vector3d(&axes[2], &axes[3]);

        float forward_amount;
        float sideways_amount;
        float vertical_amount;
        if (move_in_3d) {
            forward_amount = dot_product3d(forced_aim_direction, &axes[0]);
            sideways_amount = dot_product3d(forced_aim_direction, &axes[2]);
            vertical_amount = dot_product3d(forced_aim_direction, &biped->object.up);
        } else {
            const real_vector3d up = {0.0f, 0.0f, 1.0f};
            forward_amount = dot_product2d(&forced_aim_direction->xy, &axes[0].xy);
            sideways_amount = dot_product2d(&forced_aim_direction->xy, &axes[2].xy);
            vertical_amount = dot_product3d(forced_aim_direction, &up);
        }

        float threshold = moving_sideways ? g_biped_forward_threshold_cosine
            : (moving_forward ? g_biped_forward_sticky_threshold_cosine : g_biped_forward_threshold_cosine);
        bool forward_dominant = (float)fabs(forward_amount) > threshold;
        bool vertical_dominant = (float)fabs(vertical_amount) > 0.9f;
        if (forward_dominant || vertical_dominant) {
            type = forward_amount >= 0.0f ? 0 : 1;
        } else if (sideways_amount >= 0.0f) {
            type = 2;
        } else {
            type = 3;
        }
        *facing_direction_ref = type;
        if (desired_facing_vector_ref) {
            *desired_facing_vector_ref = axes[type];
        }
    }
}

// @address 0x11ed48 ?biped_falling_damage@@YAXJ@Z


// match: noalias declaration preserves caller live registers

void biped_falling_damage(long biped_index)
{
    s_game_globals_falling_damage *options = (s_game_globals_falling_damage *)global_game_globals->falling_damage.address;
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_motor_program_state *mover = (c_motor_program_state *)((char *)biped + biped->unit.motor_offset);
    biped_definition *definition = (biped_definition *)((biped_definition *)tag_get(0, biped->object.definition_index));
    bool skip_damage = motor_system_biped_input_test_flag(biped->unit.unit_flags, _unit_no_falling_damage_bit)
        || motor_system_biped_input_test_flag(definition->flags, _biped_immune_to_falling_damage_bit)
        || motor_system_biped_input_test_flag(biped->object.damage_flags, _object_cannot_take_damage_bit);
    float threshold = definition->physics.ground.gravity_scale;
    float scale;
    if (threshold > 0.0f)
        scale = threshold;
    else
        scale = 1.0f;
    if (game_globals->options.game_mode != _game_mode_multiplayer && biped->object.parent_object_index == -1) {
        union {
            real_vector3d linear;
            real_point3d center;
        };
        float crouch_delta;
        float velocity_z;
        real_vector3d early_offset;
        real_vector3d early_axis;
        object_get_velocities(biped_index, &linear, 0);
        velocity_z = linear.k;
        short mover_flags = (short)mover->generic_flags;
        if ((mover_flags & 1) != 0 && biped_calculate_crouch_velocity_delta(biped_index, &crouch_delta))
            velocity_z -= crouch_delta;
        object_get_center_of_mass(biped_index, &center);
        if (object_get_early_mover_local_space_velocity(biped_index, &center, &early_offset, &early_axis, false, false))
            velocity_z -= early_offset.k;
        if (biped->biped.physics.get_mode() == c_character_physics_component::_mode_ground
            && velocity_z < -(options->runtime_maximum_falling_velocity * scale)) {
            if (!skip_damage && !motor_system_biped_input_test_flag(biped->object.damage_flags, _object_dead_bit)) {
                biped->biped.flags |= FLAG(_biped_falling_to_his_death_bit);
                s_damage_data damage;
                damage_data_new(&damage, options->maximum_distance_damage.index);
                damage.damage_reporting_info = _damage_reporting_type_falling_damage << 2;
                damage.flags |= FLAG(_damage_kill_instantly_bit);
                damage_compute_damage_owner_from_object_index(biped_index, &damage.damage_owner);
                object_cause_damage(&damage, biped_index, -1, -1, -1, 0);
            }
            if (game_globals->options.game_mode != _game_mode_multiplayer
                && motor_system_biped_input_test_flag(biped->object.object_flags, _object_outside_of_map_bit)
                && biped->unit.player_index == -1
                && !simulation_query_object_is_predicted(biped_index))
                object_delete(biped_index);
        }
    }
}


static __forceinline void *motor_system_biped_crouch_header_block_get(long object_index, const object_header_block_reference *reference)
{
    return (char *)((biped_datum *)object_get(object_index)) + reference->offset;
}
static __forceinline c_havok_component *motor_system_biped_crouch_havok_component_get(long index)
{
    return datum_get<c_havok_component>(g_havok_component_data, index);
}
static __forceinline short motor_system_biped_crouch_controlling_rigid_body_index(const c_havok_component *component)
{
    long rigid_body_index = component->m_object_postion_controlling_rigid_body_index;
    if (rigid_body_index < 0 || rigid_body_index >= component->m_rigid_bodies.m_size)
        rigid_body_index = -1;
    return (short)rigid_body_index;
}

// @rdata 0x8202496c
static const float k_motor_system_biped_crouch_epsilon = 0.0001f;
// @address 0x3849d0 ?biped_physics_update_crouch@@YAXJPAUs_character_physics_update_output_datum@@PA_N@Z
void biped_physics_update_crouch(long biped_index, s_character_physics_update_output_datum *physics_output, bool *crouching)
{
    bool crouch_requested = crouch_physics_flag_test(&physics_output->flags, s_character_physics_update_output_datum::_can_swap_shape);
    biped_datum *biped = ((biped_datum *)object_get(biped_index));
    bool crouch_control = crouch_physics_flag_test(&biped->unit.control_flags, _unit_control_crouch_modifier_bit);
    c_motor_program_state *mover = (c_motor_program_state *)motor_system_biped_crouch_header_block_get(biped_index, &biped->unit.motor_state);
    biped_definition *definition = ((biped_definition *)tag_get(1651077220, biped->object.definition_index));

    if (biped->biped.physics.get_mode() == c_character_physics_component::_mode_melee)
    {
        c_character_physics_mode_melee_datum *melee = biped->biped.physics.get_mode_melee();
        if (melee->get_exit_invisible_crouched_uber_melee_offset() != 0 && !crouch_biped_is_running_invisible_crouched_uber_melee(biped_index))
            melee->decrement_invisible_crouched_uber_melee_offset();
    }

    bool was_crouching = crouch_physics_flag_test(&biped->unit.unit_flags, _unit_crouching_bit);
    *crouching = was_crouching;
    bool running_melee = crouch_biped_is_running_invisible_crouched_uber_melee(biped_index);

    if (biped->biped.physics.get_mode() != c_character_physics_component::_mode_posture && !running_melee && !game_time_get_paused())
    {
        if ((!was_crouching && crouch_control) || (was_crouching && !crouch_control && crouch_requested))
        {
            if (crouch_control)
                biped->unit.unit_flags |= FLAG(_unit_crouching_bit);
            else
                biped->unit.unit_flags &= ~FLAG(_unit_crouching_bit);
            havok_object_rebuild(biped_index, 0);
        }
    }

    if (biped->biped.physics.get_mode() == c_character_physics_component::_mode_melee &&
        !biped->biped.physics.get_mode_melee()->is_invisible_crouched_uber_melee_physics_initialized() && running_melee && !*crouching)
    {
        c_character_physics_mode_melee_datum *melee = biped->biped.physics.get_mode_melee();
        float range = -(definition->physics.collision_height_standing - definition->physics.collision_height_crouching);
        long exit_offset = (long)(range / (crouch_game_tick_length() * 0.15f) + 0.5f);
        havok_object_rebuild(biped_index, 0);
        melee->start_invisible_crouched_uber_melee(exit_offset);
    }

    float crouch_delta = biped_calculate_crouch_delta(biped_index);
    if (!crouch_physics_flag_test(&definition->physics.flags, s_character_physics_definition::_shape_spherical_bit) && (motor_system_in_airborne_state(biped_index) || running_melee))
        physics_output->new_velocity.k += (definition->physics.collision_height_standing - definition->physics.collision_height_crouching) * (float)crouch_game_tick_rate() * crouch_delta;

    if (biped->object.parent_object_index == -1 && biped->unit.player_index != -1 && !crouch_physics_flag_test(&biped->object.damage_flags, _object_dead_bit) &&
        !motor_system_in_airborne_state(biped_index))
    {
        float velocity = (definition->physics.collision_height_standing - definition->physics.collision_height_crouching) * (float)crouch_game_tick_rate() * crouch_delta;
        if (!(fabs(velocity - 0.0f) < k_motor_system_biped_crouch_epsilon))
        {
            const float search_radius = 0.4f;
            long closest_index = -1;
            float closest_distance_squared = search_radius * search_radius;
            real_point3d origin;
            long object_indices[8];
            object_get_origin(biped_index, &origin);
            long object_count = objects_in_sphere(0, _object_mask_biped, &biped->object.location, &origin, search_radius, object_indices, 8);
            for (long object_index = 0; object_index < object_count; object_index++)
            {
                long candidate_index = object_indices[object_index];
                biped_datum *candidate = ((biped_datum *)object_get(candidate_index));
                if (candidate->object.parent_object_index == -1 && crouch_physics_flag_test(&candidate->object.damage_flags, _object_dead_bit))
                {
                    object_marker marker;
                    if (internal_object_get_markers_by_string_id(candidate_index, _string_id_global__body, &marker, 1, false) == 1)
                    {
                        float distance_squared = distance_squared3d(&origin, &marker.matrix.position);
                        if (distance_squared < closest_distance_squared)
                        {
                            closest_index = candidate_index;
                            closest_distance_squared = distance_squared;
                        }
                    }
                }
            }
            if (closest_index != -1)
            {
                object_marker marker;
                if (internal_object_get_markers_by_string_id(closest_index, _string_id_global__body, &marker, 1, false) == 1)
                {
                    biped_datum *closest = ((biped_datum *)object_get(closest_index));
                    if (motor_system_relaxation_state(closest_index) != _biped_relaxation_state_in_progress && game_can_create_additonal_ragdoll(_ragdoll_source_default))
                    {
                        c_motor_request request;
                        request.setup_force_relaxation_state(_action_none, c_motor_request::_force_relaxation_type_start, false);
                        motor_system_submit(closest_index, &request);
                    }
                    if (motor_system_relaxation_state(closest_index) == _biped_relaxation_state_in_progress)
                    {
                        long havok_component_index = closest->object.havok_component_index;
                        if (havok_component_index != -1)
                        {
                            c_havok_component *component = motor_system_biped_crouch_havok_component_get(havok_component_index);
                            long rigid_body_index = motor_system_biped_crouch_controlling_rigid_body_index(component);
                            if (crouch_physics_flag_test(&component->m_flags, c_havok_component::_is_physics_model_havok_component_bit) && rigid_body_index != -1)
                            {
                                float acceleration_scale = 0.3f;
                                float maximum_offset = 0.02f;
                                real_point3d center_of_mass;
                                component->get_rigid_body_center_of_mass(rigid_body_index, &center_of_mass);
                                real_vector3d offset;
                                vector_from_points3d(&center_of_mass, &origin, &offset);
                                scale_vector3d(&marker.matrix.up, dot_product3d(&offset, &marker.matrix.up), &offset);
                                limit3d(&offset, maximum_offset);
                                motor_system_biped_point3d_from_line3d(&center_of_mass, &offset, 1.0f, &center_of_mass);
                                real_vector3d acceleration;
                                scale_vector3d(global_up3d, acceleration_scale * -velocity, &acceleration);
                                component->rigid_body_apply_acceleration_at_point(rigid_body_index, &center_of_mass, &acceleration);
                            }
                        }
                    }
                }
            }
        }
    }
    mover->generic_flags |= FLAG(_motor_generic_crouch_velocity_active_bit);
}



static __forceinline c_character_physics_component *motor_system_biped_initialize_component_input(
    long object_index, s_character_physics_update_input_datum *input, const s_biped_input_arguments &arguments,
    biped_datum *biped, const s_character_physics_definition *definition, long havok_component_index, const c_animation_manager *animation_manager,
    float movement_scale, e_havok_group havok_group, bool connected_to_physics, bool playing_turning_animation, unsigned long biped_flags, bool ignore_animation_translation,
    bool at_rest, bool airborne, bool has_contact_with_ground, bool slipping, bool stunned, bool climb_anything,
    bool ground_plane_relative_slopes, bool magic_deceleration,
    float gravity, float boost_power,
    const real_vector3d *forward, const real_vector3d *up, const real_vector3d *desired_facing_vector, const real_vector3d *aiming,
    const real_vector3d *velocity, const phys_shape *shape_switch_request)
{
    character_physics_update_input_datum_initialize(object_index, input, arguments.component, definition, havok_component_index, animation_manager,
        movement_scale, havok_group, connected_to_physics, playing_turning_animation, TEST_BIT(biped_flags, _biped_pathfinding_ground_collision_valid_bit), ignore_animation_translation, at_rest, airborne,
        has_contact_with_ground, slipping, stunned, climb_anything, ground_plane_relative_slopes, magic_deceleration, gravity,
        boost_power, &biped->unit.throttle, arguments.position,
        forward, up, desired_facing_vector, aiming, velocity, shape_switch_request);
    return arguments.component;
}


// mode-specific fields of s_character_physics_update_input_datum that the canonical header leaves as padding


template<typename t_storage>
static __forceinline bool motor_system_biped_initialize_flag_test(const t_storage *flags, long bit)
{
    typedef c_flags_no_init<long, t_storage, sizeof(t_storage) * 8> flags_type;
    return ((const flags_type *)flags)->test(bit);
}

static __forceinline const phys_shape *motor_system_biped_physics_definition_get_shape(const s_character_physics_definition *definition)
{
    const phys_shape *shape = NULL;
    if (definition->pills.count)
        shape = (const phys_shape *)&((const s_character_physics_pill *)definition->pills.address)->shape;
    else if (!motor_system_biped_input_test_flag(definition->flags, s_character_physics_definition::_centered_at_origin_bit))
        shape = (const phys_shape *)&((const s_character_physics_dead_sphere *)definition->spheres.address)->transform;
    else
        shape = (const phys_shape *)&((const s_character_physics_dead_sphere *)definition->spheres.address)->shape;
    return shape;
}
static __forceinline long motor_system_biped_game_difficulty_get()
{
    if (game_globals->options.game_mode == _game_mode_campaign)
        return game_globals->options.campaign_difficulty;
    return _campaign_difficulty_level_normal;
}
static __forceinline bool motor_system_biped_character_physics_flag(short flags)
{
    return (flags & 1) != 0;
}
static __forceinline void motor_system_biped_havok_rigid_body_position(const c_havok_component *component, long index, real_point3d *position)
{
    const phys_rigid_body *body = component->m_rigid_bodies[index].m_rigid_body;
    set_real_point3d(position, body->get_contact_position()(0), body->get_contact_position()(1), body->get_contact_position()(2));
}
static __forceinline void motor_system_biped_update_input_initialize_dead(s_character_physics_update_input_datum *input,
    const c_character_physics_mode_dead_datum *mode,
    bool size_increase, bool size_reset)
{
    const real_vector3d *ground_plane = mode->m_contact_with_ground_ticks ? &mode->m_resting_surface_normal : global_up3d;
    input->dead.resting_surface_normal = *ground_plane;
    input->dead.update_size = size_increase;
    input->dead.in_relaxation_state = size_reset;
    input->sub_initialized = true;
}
template<long k_depth>
static __forceinline long motor_system_biped_update_input_word(long value)
{
    // match: 0x383e50: const-reference over rotl-by-0 pins r10/r11 coloring in inlined callers; a direct passthrough swaps them
    const long &word = (long)_rotl((unsigned long)motor_system_biped_update_input_word<k_depth - 1>(value), 0);
    return word;
}
template<>
__forceinline long motor_system_biped_update_input_word<0>(long value)
{
    return value;
}

static __forceinline void motor_system_biped_update_input_initialize_melee(s_character_physics_update_input_datum *input,
    c_character_physics_component *component,
    bool movement, const real_point3d *target_position, const real_vector3d *target_velocity, float radius, float target_radius, float distance)
{
    // NOTE: keep the pun + <7> depth: a typed bool store emits extra normalization
    // (clrlwi/cntlzw/rlwinm/xori) and dropping the depth recolors 0x36df68 GPRs.
    *(unsigned char *)&input->melee.has_target =
        (unsigned char)motor_system_biped_update_input_word<7>(movement);
    input->melee.physics_radius = radius;
    input->melee.target_physics_radius = target_radius;
    input->melee.target_position = *target_position;
    input->melee.target_velocity = *target_velocity;
    input->melee.target_distance = distance;
    input->sub_initialized = true;
}
static __forceinline void motor_system_biped_update_input_initialize_sentinel(s_character_physics_update_input_datum *input,
    c_character_physics_component *component,
    c_animation_id animation_id, const real_point3d *previous_position, const real_point3d *position, const real_vector3d *velocity)
{
    input->sentinel.animation_id = animation_id;
    input->sentinel.position = *previous_position;
    input->sentinel.animation_position = *position;
    input->sentinel.desired_velocity = *velocity;
    input->sub_initialized = true;
}

static __forceinline void motor_system_biped_input_snap_facing(c_character_physics_component *component,
    real_vector3d *forward, real_vector3d *up, const s_character_physics_update_input_datum *physics_input)
{
    switch (component->get_mode()) {
    case c_character_physics_component::_mode_ground:
        component->get_mode_ground()->snap_facing(forward, up, physics_input);
        break;
    case c_character_physics_component::_mode_flying:
        component->get_mode_flying()->snap_facing(forward, up, physics_input);
        break;
    case c_character_physics_component::_mode_dead:
        component->get_mode_dead()->snap_facing(forward, up, physics_input);
        break;
    case c_character_physics_component::_mode_posture:
    case c_character_physics_component::_mode_climbing:
    case c_character_physics_component::_mode_melee:
        break;
    default:
        // match: 0x383e50: unreachable-default hint keeps the ground-then-dead branch order; a plain default swaps the dead/ground branch entries
        __assume(0);
    }
}

static __forceinline bool motor_system_biped_transition_channel_valid_inline(const c_animation_channel *channel)
{
    return channel->m_initialized && motor_system_biped_update_input_word<36>(channel->m_graph_index) != -1
        && (unsigned short)channel->m_animation_id.m_index < 0x8000;
}
static __forceinline const c_animation_channel *motor_system_biped_choose_active_channel(
    const c_animation_channel *channel, const c_animation_channel *transition)
{
    if (motor_system_biped_transition_channel_valid_inline(transition))
        channel = transition;
    return channel;
}
static __forceinline const c_animation_channel *motor_system_biped_get_active_channel(const c_animation_manager *manager)
{
    return motor_system_biped_choose_active_channel(&manager->m_state_channel, &manager->m_transition_channel);
}
static __forceinline c_animation_id motor_system_biped_channel_get_animation_id(const c_animation_channel *channel)
{
    return channel->m_animation_id;
}
static __forceinline c_animation_id motor_system_biped_get_active_animation_id(const c_animation_manager *manager)
{
    return motor_system_biped_channel_get_animation_id(motor_system_biped_get_active_channel(manager));
}

// @address 0x383e50 ?biped_initialize_character_physics_update_input@@YAXJPAUs_character_physics_update_input_datum@@_N1M11@Z
void biped_initialize_character_physics_update_input(long biped_index, s_character_physics_update_input_datum *physics_input,
    bool paralyze, bool biped_airborne, float bank, bool relaxed, bool climb_anything)
{
    biped_datum *biped = (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    s_biped_input_arguments arguments;
    biped_datum *animation_owner = (biped_datum *)object_get_and_verify_type(biped_index, -1);
    arguments.component = &animation_owner->biped.physics;
    const biped_definition *definition = TAG_GET('bipd', biped_definition, biped->object.definition_index);
    c_havok_component *havok_component = motor_system_biped_crouch_havok_component_get(biped->object.havok_component_index);
    const unsigned short *unit_animation_flags = (const unsigned short *)((const char *)biped + biped->unit.animation_storage.offset);
    const c_animation_manager *animation_manager = (const c_animation_manager *)((char *)animation_owner + biped->object.animation.offset);
    bool c_stunned_data = animation_manager->get_state_name() == _string_id_global__user_animation;
    const phys_shape *shape = NULL;
    float scale = 1.0f;
    float gravity = g_physics_constants->gravity;
    float stun_fraction = (game_ticks_to_seconds((float)biped->biped.stun_ticks)) / definition->stun_duration;
    bool component_flag = motor_system_biped_character_physics_flag(animation_owner->biped.physics.m_flags);
    real_point3d origin;
    object_get_origin(biped_index, &origin);
    real_vector3d linear_velocity;
    havok_component->get_rigid_body_linear_velocity(0, &linear_velocity);
    real_vector3d aiming;
    if (motor_system_biped_initialize_flag_test(&definition->unit.flags, _unit_simple_creature_bit))
        aiming = biped->object.forward;
    else
        aiming = biped->unit.aiming_vector;
    if (paralyze) {
        scale = 0.0f;
    } else {
        if (animation_owner->biped.physics.get_mode() == c_character_physics_component::_mode_ground) {
            bool sprint_scale = motor_system_biped_initialize_flag_test(&definition->physics.flags, s_character_physics_definition::_use_player_physics_bit) && !c_stunned_data;
            if (sprint_scale) {
                const s_game_globals_player_information *information = (const s_game_globals_player_information *)
                    global_game_globals->player_information.address;
                scale *= biped_get_player_specific_scale(biped_index);
                scale *= 1.0f - information->stun_movement_penalty * biped->unit.movement_stun;
            }
        }
        if (motor_system_biped_initialize_flag_test(&definition->flags, _biped_random_speed_increase_bit) && biped->unit.aiming_speed == _unit_aiming_speed_alert) {
            float difficulty_scale = game_difficulty_get_value_by_difficulty(_game_difficulty_infection_form_toughness, (short)motor_system_biped_game_difficulty_get());
            scale = 1.0f + difficulty_scale * ((float)((unsigned long)biped_index % 137) / 137.0f);
        }
    }
    // match: 0x383e50: using control_flags directly moves the object-header TLS offset from r16 to r17.
    const unsigned long biped_flags = (unsigned long)motor_system_biped_update_input_word<22>((long)biped->unit.control_flags);
    if (!motor_system_biped_initialize_flag_test(&biped_flags, _biped_player_accept_melee_aiming_from_unit_bit) && motor_system_biped_initialize_flag_test(&biped->unit.unit_flags, _unit_crouching_bit))
        shape = motor_system_biped_physics_definition_get_shape(&definition->physics);
    if (biped->unit.player_index != -1) {
        player_datum *player = &((player_datum *)player_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(biped->unit.player_index)];
        gravity *= player->player_traits.get_movement_traits()->get_gravity();
    } else if (biped_airborne) {
        gravity *= biped_get_gravity_scale(biped_index);
    }
    // match: 0x383e50: reading physics.flags directly moves the incoming climb_anything from r28 to r29.
    climb_anything |= (motor_system_biped_update_input_word<32>(definition->physics.flags) & FLAG(s_character_physics_definition::_climb_any_surface_bit)) != 0;
    float acceleration_scale =
        TEST_BIT(biped_flags, _biped_request_immediate_ragdoll_bit) ? 1.0f + unit_compute_boost_fraction(biped_index) * (definition->unit.boost_peak_power - 1.0f) : 1.0f;
    bool stun_active;
    if (stun_fraction > 0.0f)
        stun_active = true;
    else
        stun_active = false;
    bool facing_constrained;
    if (animation_manager->get_state_name() == _string_id_global__turn_left || animation_manager->get_state_name() == _string_id_global__turn_right)
        facing_constrained = true;
    else
        facing_constrained = false;
    bool animation_disabled = motor_system_biped_initialize_flag_test(unit_animation_flags, _unit_animation_ignore_translation_bit);
    arguments.position = &origin;
    c_character_physics_component *component = motor_system_biped_initialize_component_input(
        biped_index, physics_input, arguments, biped, &definition->physics, biped->object.havok_component_index, animation_manager,
        scale, _havok_group_bipeds,
        motor_system_biped_initialize_flag_test(&biped->object.physics_flags, _object_connected_to_physics_bit),
        facing_constrained,
        biped_flags,
        animation_disabled,
        motor_system_biped_initialize_flag_test(&biped->object.physics_flags, _object_at_rest_bit),
        biped_airborne,
        motor_system_biped_initialize_flag_test(&biped->biped.flags, _biped_contact_with_ground_bit),
        component_flag,
        stun_active,
        climb_anything,
        climb_anything,
        motor_system_biped_initialize_flag_test(&biped->biped.flags, _biped_magic_deceleration_bit),
        gravity,
        acceleration_scale,
        &biped->object.forward, &biped->object.up, &biped->unit.facing_vector, &aiming, &linear_velocity, shape);
    switch (animation_owner->biped.physics.get_mode()) {
    case c_character_physics_component::_mode_ground:
        character_physics_update_input_datum_initialize_ground(physics_input, component, c_stunned_data, animation_manager->get_mode_name() == _string_id_global__patrol,
            motor_system_biped_initialize_flag_test(&biped->biped.flags, _biped_effected_by_phantom_this_tick_bit), stun_fraction, biped->unit.crouch_amount);
        if (definition->physics.ground.ground_adhesion_velocity_scale > 0.0f)
            physics_input->ground.adhesion_velocity_scale = definition->physics.ground.ground_adhesion_velocity_scale;
        break;
    case c_character_physics_component::_mode_flying:
        character_physics_update_input_datum_initialize_flying(biped_index, physics_input, component, bank, biped->unit.crouch_amount);
        break;
    case c_character_physics_component::_mode_dead:
        motor_system_biped_update_input_initialize_dead(physics_input, animation_owner->biped.physics.get_mode_dead(), true, relaxed);
        break;
    case c_character_physics_component::_mode_melee: {
        long target_index = motor_system_biped_update_input_word<0>(animation_owner->biped.physics.get_mode_melee()->get_target_unit_index());
        float radius = definition->physics.collision_radius;
        union { real_point3d target_position; long target_position_words[3]; };
        target_position = origin;
        real_vector3d target_velocity = *global_zero_vector3d;
        float target_radius;
        float distance = 0.0f;
        target_radius = 0.0f;
        bool movement = false;
        if (target_index != -1) {
            s_object_header *target_header = object_header_get(target_index);
            if (((1 << target_header->object_type) & _object_mask_biped) != 0 && !motor_system_biped_input_test_flag(target_header->datum->damage_flags, _object_dead_bit)) {
                s_biped_melee_target_parameters parameters;
                biped_calculate_melee_target_parameters(biped_index, target_index, &biped->unit.aiming_vector, &parameters);
                target_position_words[0] = motor_system_biped_update_input_word<16>(parameters.target_position_words[0]);
                target_position_words[1] = parameters.target_position_words[1];
                target_position_words[2] = parameters.target_position_words[2];
                target_radius = parameters.target_radius;
                distance = parameters.distance_to_target;
                target_velocity = parameters.target_velocity;
                movement = true;
            }
        }
        motor_system_biped_update_input_initialize_melee(physics_input, component, movement, &target_position, &target_velocity, radius, target_radius, distance);
        break;
    }
    case c_character_physics_component::_mode_posture:
    case c_character_physics_component::_mode_climbing: {
        real_point3d position;
        real_vector3d velocity;
        biped_get_sentinel_animation_node_position_and_velocity(biped_index, &position, &velocity);
        real_point3d rigid_body_position;
        motor_system_biped_havok_rigid_body_position(havok_component, 0, &rigid_body_position);
        motor_system_biped_update_input_initialize_sentinel(
            physics_input, component, motor_system_biped_get_active_animation_id(animation_manager), &rigid_body_position, &position, &velocity);
        break;
    }
    default:
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x383e50: a normal default inserts cmplwi and bgt before the physics-mode jump table.
        __assume(0);
#else
        break;
#endif
    }
    real_vector3d old_forward = biped->object.forward;
    if (!motor_system_biped_input_test_flag(motor_system_biped_update_input_word<1>(biped->object.physics_flags), _object_is_early_mover_child_bit)) {
        motor_system_biped_input_snap_facing(component, &biped->object.forward, &biped->object.up, physics_input);
    }
    object_adjust_node_orientations_for_facing_change(biped_index, &old_forward, &biped->object.forward);
}

static __forceinline bool motor_system_biped_animation_flag(const unsigned short *animation_flags)
{
    unsigned short flags = *animation_flags;
    if (flags & 4)
        return true;
    return false;
}

// @address 0xf6a70 ?motor_system_biped_physics_preupdate_moving@@YA_NJPAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@_N2M22@Z
bool motor_system_biped_physics_preupdate_moving(long biped_index, s_character_physics_update_input_datum *physics_input,
    s_character_physics_update_output_datum *physics_output, bool paralyze, bool biped_airborne, float bank, bool relaxed, bool climb_anything)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    const unsigned short *unit_animation_flags = (const unsigned short *)((const char *)biped + biped->unit.animation_storage.offset);
    c_animation_manager *animation = (c_animation_manager *)((char *)biped + biped->object.animation.offset);
    c_motor_program_state *motor = (c_motor_program_state *)((char *)biped + biped->unit.motor_offset);
    bool result = false;
    biped_initialize_character_physics_update_input(biped_index, physics_input, paralyze, biped_airborne, bank, relaxed, climb_anything);
    motor->generic_flags &= ~FLAG(_motor_generic_temporary_sprinting_bit);
    if (!motor_system_biped_input_test_flag(biped->object.physics_flags, _object_at_rest_bit)
        || !motor_system_biped_input_test_flag(biped->object.damage_flags, _object_dead_bit)
        || (!animation->paused() && !animation->state_channel_finished()
            && !motor_system_biped_animation_flag(unit_animation_flags))) {
        if (motor_system_biped_input_test_flag(biped->biped.flags, _biped_turn_on_pivot_point)) {
            point_from_line2d(&physics_input->desired_movement_speed.xy,
                &biped->biped.pivot_fixup, 1.0f, &physics_input->desired_movement_speed.xy);
            biped->biped.pivot_fixup = k_real_math_zero_vector3d_storage.xy;
        }
        c_character_physics_component *physics = &biped->biped.physics;
        physics->update(physics_output, physics_input);
        real_vector3d old_facing = biped->object.forward;
        biped->object.forward = physics_output->forward;
        physics_input->forward = biped->object.forward;
        unsigned long physics_flags = biped->object.physics_flags;
        biped->object.up = physics_output->up;
        if (!motor_system_biped_input_test_flag(physics_flags, _object_is_early_mover_child_bit)) {
            switch (physics->get_mode()) {
            case c_character_physics_component::_mode_ground:
                physics->get_mode_ground()->snap_facing(&biped->object.forward, &biped->object.up, physics_input);
                break;
            case c_character_physics_component::_mode_flying:
                physics->get_mode_flying()->snap_facing(&biped->object.forward, &biped->object.up, physics_input);
                break;
            case c_character_physics_component::_mode_dead:
                physics->get_mode_dead()->snap_facing(&biped->object.forward, &biped->object.up, physics_input);
                break;
            case c_character_physics_component::_mode_posture:
            case c_character_physics_component::_mode_climbing:
            case c_character_physics_component::_mode_melee:
                break;
            default:
                // match: 0xf6a70: unreachable hint omits dead branch check
                __assume(0);
            }
        }
        object_adjust_node_orientations_for_facing_change(biped_index, &old_facing, &biped->object.forward);
        result = true;
    }
    return result;
}

static __forceinline c_character_physics_component::e_mode motor_system_biped_physics_mode(
    c_enum<c_character_physics_component::e_mode, unsigned char, 0, 7> mode)
{
    return mode;
}



static __forceinline void motor_system_biped_melee_bounding_sphere(const object_datum *object, real_point3d *center, float *radius)
{
    *center = object->bounding_sphere_center;
    *radius = object->bounding_sphere_radius;
}


// match: 0x384ff0: keep the forwarding boundary; calling the extern directly shifts 26 words in 17 runs under the full image.
static __forceinline bool motor_system_biped_collision_test_vector_inline(s_collision_test_flags flags, const real_point3d *point,
    const real_vector3d *vector, long first_ignore_object_index, long second_ignore_object_index, collision_result *collision)
{
    return collision_test_vector(flags, false, point, vector, first_ignore_object_index, second_ignore_object_index, -1, collision);
}

// @address 0x384ff0 ?biped_can_melee_target_unit@@YA_NJJ@Z
bool biped_can_melee_target_unit(long biped_index, long target_unit_index)
{
    biped_datum *biped =
        (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    bool result = true;
    if (biped->unit.player_index != -1) {
        s_object_header *target_header = object_header_get(target_unit_index);
        if (((1 << target_header->object_type) & _object_mask_biped) != 0) {
            const biped_definition *definition =
                TAG_GET('bipd', const biped_definition, target_header->datum->definition_index);
            real_point3d point;
            float height;
            long count;
            if ((definition->physics.flags & FLAG(s_character_physics_definition::_centered_at_origin_bit)) != 0) {
                float radius;
                motor_system_biped_melee_bounding_sphere(target_header->datum, &point, &radius);
                count = 1;
                height = 0.0f;
            } else {
                float offset;
                biped_get_melee_target_physics_pill(target_unit_index, &point, &height, &offset);
                count = 3;
            }
            real_point3d camera;
            unit_get_camera_position(biped_index, &camera);
            result = false;
            for (long i = 0; i < count; i++) {
                collision_result collision;
                real_vector3d direction;
                collision.global_material_type.m_index = -1;
                direction.i = point.x - camera.x;
                direction.j = point.y - camera.y;
                direction.k = point.z - camera.z;
                if (!motor_system_biped_collision_test_vector_inline(
                        _collision_test_pathfinding_flags, &camera, &direction, biped_index, target_unit_index, &collision)) {
                    result = true;
                    break;
                }
                if (count > 1) {
                    long long divisor = (long long)(count - 1);
                    point.z = point.z + height / (float)divisor;
                }
            }
        }
    }
    return result;
}

// @address 0x385368 ?biped_ground_plane_fix_transform_from_physics@@YAXJPAUreal_matrix4x3@@@Z
void biped_ground_plane_fix_transform_from_physics(long biped_index, real_matrix4x3 *world_matrix)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    if (biped->object.havok_component_index != -1) {
        c_character_physics_component::e_mode mode = motor_system_biped_physics_mode((c_character_physics_component::e_mode)biped->biped.physics.m_mode);
        if (mode == c_character_physics_component::_mode_ground) {
            const real_vector3d *plane = biped->biped.physics.get_mode_ground()->get_ground_plane();
            biped_definition *definition = ((biped_definition *)tag_get(1651077220, biped->object.definition_index));
            float offset = definition->physics.collision_radius;
            real_vector3d left;
            motor_system_biped_cross_product3d_inline(plane, &world_matrix->forward, &left);
            if (normalize3d(&left) == 0.0f) {
                motor_system_biped_cross_product3d_inline(&biped->object.forward, &world_matrix->forward, &left);
            }
            real_vector3d facing;
            motor_system_biped_cross_product3d_inline(&left, plane, &facing);
            normalize3d(&facing);
            real_point3d position = world_matrix->position;
            matrix4x3_rotation_from_vectors(world_matrix, &facing, plane);
            world_matrix->position = position;
            motor_system_biped_point3d_from_line3d(&world_matrix->position, global_up3d, offset, &world_matrix->position);
            motor_system_biped_point3d_from_line3d(&world_matrix->position, plane, -offset, &world_matrix->position);
        }
    }
}

// @rdata 0x820298ac..0x820298b8
static const short biped_facing_antitheses[6] = { _biped_facing_backward, _biped_facing_forward, _biped_facing_right, _biped_facing_left, _biped_facing_free, _biped_facing_forward };
// @rdata-end
// @address 0xf6298 ?biped_update_desired_facing@@YAXJ_NPAFPATreal_vector3d@@PA_N@Z
void biped_update_desired_facing(long biped_index, bool variable_up, short *facing_direction_ref, real_vector3d *movement_vector_ref, bool *snap_facing_ref)
{
    biped_datum *biped = (biped_datum *)object_get(biped_index);
    real_vector3d *desired_facing = &biped->unit.throttle;
    *snap_facing_ref = false;
    short facing_direction = *facing_direction_ref;
    real_vector3d facing;
    real_vector3d aiming;
    real_vector3d movement;
    real_vector3d axes[2];
    biped_get_control_vectors(biped_index, variable_up, &facing, &aiming, &movement);
    if (fabsf(desired_facing->i) > 0.0f || fabsf(desired_facing->j) > 0.0f || fabsf(desired_facing->k) > 0.0f)
    {
        if ((biped->unit.control_flags & FLAG(_unit_control_lock_facing_to_aiming_bit)) != 0)
        {
            biped_move_calculate_controlled_by_aiming(biped_index, &movement, &aiming, &facing, variable_up, &biped->unit.facing_vector, &facing_direction);
            biped_build_axes_from_desired_facing(&biped->unit.facing_vector, &biped->object.forward, variable_up ? &biped->object.up : 0, axes);
            float forward_amount = dot_product3d(&movement, &axes[0]);
            float left_amount = dot_product3d(&movement, &axes[1]);
            desired_facing->i = forward_amount;
            desired_facing->j = left_amount;
            desired_facing->k = 0.0f;
            limit3d(desired_facing, 1.0f);
            if (biped->unit.player_index == -1 &&
                !motor_animation_resource_busy(biped_index, _motor_resource_state) &&
                dot_product3d(&movement, movement_vector_ref) > 0.95f &&
                *facing_direction_ref != -1 &&
                *facing_direction_ref != facing_direction &&
                *facing_direction_ref != biped_facing_antitheses[facing_direction])
            {
                *snap_facing_ref = true;
            }
        }
        else
        {
            facing_direction = 0;
        }
    }
    else
    {
        facing_direction = -1;
    }
    *movement_vector_ref = movement;
    *facing_direction_ref = facing_direction;
}
static c_havok_contact_point *motor_system_biped_pathfinding_contact_get(long component_index,
    const s_havok_contact_point_reference *contact_reference)
{
    if (component_index == -1)
        return 0;
    long body_index = contact_reference->rigid_body_index;
    c_havok_component *component =
        datum_get<c_havok_component>(g_havok_component_data, component_index);
    if (body_index < 0 || body_index >= component->m_rigid_bodies.m_size)
        return 0;
    long contact_index = contact_reference->contact_point_index;
    if (contact_index < 0)
        return 0;
    c_havok_component::c_rigid_body *body = &component->m_rigid_bodies[body_index];
    if (contact_index >= body->m_havok_contact_points.getSize())
        return 0;
    return body->get_contact_point(contact_index);
}

// @address 0x11d690 ?biped_update_pathfinding_cache@@YAXJPAUs_character_physics_move_output_datum@@@Z
void biped_update_pathfinding_cache(long biped_index, s_character_physics_move_output_datum *physics_output)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    if (biped->object.havok_component_index == -1
        || motor_system_biped_input_test_flag(biped->object.physics_flags, _object_at_rest_bit)
        || (unsigned short)physics_output->ground.rigid_body_index == 0xffff)
        return;
    long component_index = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped))->object.havok_component_index;
    c_havok_contact_point *contact = motor_system_biped_pathfinding_contact_get(component_index, &physics_output->ground);
    if (!contact)
        return;
    unsigned long identifier = contact->m_environment_shape_key;
    bool found = false;
    if (identifier != 0xffffffff) {
        long type = (long)(identifier >> 29);
        long index = (long)(identifier & 0xffff);
        switch (type) {
        case _pathfinding_object_type_crate: {
        biped->biped.pathfinding_instanced_geometry_index = index;
        long material = contact->m_structure_bsp_index;
        biped->biped.pathfinding_surface_index = (long)((identifier >> 16) & 0x1fff);
        biped->biped.pathfinding_object_index = -1;
        found = true;
        biped->biped.pathfinding_bsp_reference = -1;
        biped->biped.pathfinding_structure_index = material;
        biped->biped.pathfinding_sector.clear();
        break;
        }
        case _pathfinding_object_type_scenery: {
        biped->biped.pathfinding_instanced_geometry_index = -1;
        long material = contact->m_structure_bsp_index;
        biped->biped.pathfinding_surface_index = index;
        biped->biped.pathfinding_object_index = -1;
        found = true;
        biped->biped.pathfinding_bsp_reference = -1;
        biped->biped.pathfinding_structure_index = material;
        biped->biped.pathfinding_sector.clear();
        break;
        }
        default:
            break;
        }
    }
    if (!found && contact->m_contact_point_object_index != -1) {
        object_datum *other =
            (object_datum *)((biped_datum *)object_get_and_verify_type(contact->m_contact_point_object_index, _object_mask_biped));
        if (motor_system_biped_input_test_flag(other->object_flags, _object_static_pathfinding_bit)) {
            biped->biped.pathfinding_instanced_geometry_index = -1;
            biped->biped.pathfinding_object_index = contact->m_contact_point_object_index;
            biped->biped.pathfinding_structure_index = contact->m_structure_bsp_index;
            biped->biped.pathfinding_surface_index = -1;
            biped->biped.pathfinding_bsp_reference = -1;
            biped->biped.pathfinding_sector.clear();
        }
    }
    biped->biped.pathfinding_ground_collision_point = contact->m_position;
    biped->biped.pathfinding_ground_collision_normal = contact->m_normal;
    normalize3d_with_default(&biped->biped.pathfinding_ground_collision_normal, &k_real_math_identity_matrix_storage.up);
    biped->biped.m_flags.set(_biped_pathfinding_ground_collision_valid_bit, true);
    biped->biped.pathfinding_point = biped->biped.pathfinding_ground_collision_point;
}
