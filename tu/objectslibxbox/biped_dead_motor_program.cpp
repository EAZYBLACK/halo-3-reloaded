// objectslibxbox/biped_dead_motor_program.obj: from the records 0x3865b0 0x386800 0x386900 0x3869c8 0x386eb8 0x386f90 0x387060 0x3870a0 0x387330 0x387480 0x387920 0x387a90 0x387f50 0x3884d0 0x388628 0x388668 0x388740 0x388820 0x388960 0x388d68 0x388e48 0x389220 0x3893b8 0x389468 0x3895a0 0x389770 0x389930 0x389ae8 0x389e20 0x389ea0 0x389f48 0x389f80
// @flags /TP /O2 /J /Oc
#include "cseries/cseries_types.h"
#include "animations/animation_state_change_settings.h"
#include "physics/havok_group_types.h"
#include "objects/ragdoll_source_types.h"
#include "objects/object_scheduler.h"
#include <string.h>
#include <math.h>
#include "game/game_time_types.h"
#include "objects/object_placement.h"
#include "objects/object_header.h"
#include "game/game_globals_storage.h"
#include <float.h>
#include "cseries/cseries.h"
#include "math/matrix_math.h"
#include "math/real_math.h"
#include "math/real_constant_pool.h"
#include "phys/phys_base.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "ai/ai_actions.h"
#include "motor/motor_system.h"
#include "motor/motor_system_biped.h"
#include "objects/damage.h"
#include "objects/object_early_movers.h"
#include "physics/havok.h"
#include "physics/havok_utilities.h"
#include "units/unit_animation.h"
#include "game/game_time.h"
#include "game/game_time_inline.h"
#include "physics/physics_model_definitions.h"
#include "motor/biped_dead_motor_program.h"
#include "units/motor_request.h"
#include "animations/animation_id.h"
#include "motor/motor_programs.h"
#include "motor/action_system.h"
#include "physics/character_physics_mode_dead.h"
#include "physics/character_physics_mode_flying.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "units/unit_animation_key_frame_status_types.h"
#include "cache/cache_files.h"
#include "physics/havok_component.h"
#include "physics/character_physics_move_output.h"
#include "physics/havok_component_class.h"
#include "phys/phys_ragdoll_data.h"
#include "units/biped_types.h"
#include "animations/animation_control_data.h"
#include "physics/havok_constants_types.h"
#include "units/biped_definitions.h"
#include "models/model_types.h"
#include "memory/tls_globals.h"
#include "objects/damage_globals.h"
#include "models/model_variant_types.h"
#include "physics/physics_model_types.h"
#include "phys/phys_limited_hinge_data.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "game/game_time_conversion.h"
#include "physics/physics_model_constraint_reference.h"
#include "math/real_math_constants.h"
#include "units/bipeds.h"
#include "math/real_math_functions.h"
#include "physics/character_physics_ground_helpers.h"
#include "units/motor_enums.h"
#include "animations/animation_search_path_iterator.h"
#include "game/game_ragdoll.h"
#include "units/units.h"
#include "animations/animation_interpolation.h"
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include <new>
#include "physics/character_physics_shape_types.h"
#include "units/motor_program_state.h"
#include "units/unit_types.h"
#include "math/random_math_range.h"
#include "physics/havok_component_datum_access.h"
#include "tag_files/tag_groups.h"
#include "tag_files/string_ids.h"
#include "units/unit_animation_types.h"
#include "physics/physics_model_constraint_types.h"
// @address 0x3b0c4 k_real_math_identity_matrix_storage

// @address 0x18d7c8 ?matrix4x3_inverse_transform_point@@YAPATreal_point3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z

enum e_biped_relaxation_state
{
    _biped_relaxation_state_none = 0,
    _biped_relaxation_state_in_progress = 1,
    _biped_relaxation_state_finished = 2
};
enum e_biped_relaxation_pose { _biped_relaxation_pose_grounded_head = 0 };
typedef object_header_block_reference biped_dead_animation_block_reference;
typedef c_animation_id biped_dead_animation_id;

struct c_biped_dead_state {
    // bits of c_biped_dead_state::flags, c_biped_dead_state::m_flags
    enum e_flag
    {
        _failed_to_create_ragdoll_bit = 0,
        _late_ragdoll_relaxation_bit,
        _ragdolls_disabled_bit,
        _allocated_game_ragdoll_bit,
        _is_super_collidable_ragdoll_bit
    };

    e_motor_program m_program_type;
    unsigned short m_generic_flags;
    union { unsigned long flags; c_flags_no_init<long, unsigned long, 32> m_flags; };
    signed char m_airborne_ticks;
    signed char m_grounded_ticks;
    signed char relaxation_pose;
    signed char relaxation_counter;
    volatile long relaxation_full_muscle_power_time;
    volatile long ragdoll_creation_time;
    unsigned char m_relaxation_state;

    volatile long m_relaxation_state_change_time;
    __forceinline e_biped_relaxation_state get_relaxation_state() const { return (e_biped_relaxation_state)(signed char)m_relaxation_state; }
    __forceinline void set_relaxation_state(e_biped_relaxation_state biped_relaxation_state)
    {
        m_relaxation_state_change_time = game_time_get();
        m_relaxation_state = (unsigned char)(signed char)biped_relaxation_state;
        if (biped_relaxation_state == _biped_relaxation_state_finished) { relaxation_pose = -1; relaxation_full_muscle_power_time = -1; }
    }
};
typedef char dead_state_relaxation_pose_offset[(offsetof(c_biped_dead_state, relaxation_pose) == 14) ? 1 : -1];
typedef char dead_relaxation_state_relaxation_offset[(offsetof(c_biped_dead_state, m_relaxation_state) == 24) ? 1 : -1];
typedef char dead_state_size[(sizeof(c_biped_dead_state) == 32) ? 1 : -1];

// the object's datum: the block at +12 of its header entry

// The relaxation and recent-death readers retain their original nonvolatile
// accesses through const_cast; other holder readers intentionally use volatile time fields.
// the state byte at +24 of the object's holder (its datum plus the header offset)
static __forceinline unsigned char biped_dead_header_byte24(void *object)
{
    biped_datum *biped = (biped_datum *)object;
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    return holder->m_relaxation_state;
}

static __forceinline real_vector3d *biped_dead_vector_from_line3d(const real_vector3d *a, const real_vector3d *b, float t, real_vector3d *result)
{
    result->i = a->i + t * b->i;
    result->j = a->j + t * b->j;
    result->k = a->k + t * b->k;
    return result;
}

// @address 0x39fde8 ?biped_dead_relaxation_state@@YAFJ@Z
short biped_dead_relaxation_state(long object_index)
{
    object_datum *object = object_get(object_index);
    biped_datum *biped = (biped_datum *)object;
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    return (signed char)holder->m_relaxation_state;
}

static __forceinline long biped_dead_seconds_to_ticks_round(float seconds)
{
    return (long)((float)game_time_globals->tick_rate * seconds + 0.5f);
}
static __forceinline float biped_dead_ragdoll_transition_fraction(c_character_physics_mode_dead_datum *physics)
{
    float result=1.0f;
    if (physics->m_z_transition_start_time != -1) {
        long ticks=game_time_get()-physics->m_z_transition_start_time;
        float seconds=game_ticks_to_seconds((float)ticks);
        result=seconds / 1.25f;
        result=(result > 0.0f ? result : 0.0f) < 1.0f ? (result > 0.0f ? result : 0.0f) : 1.0f;
    }
    return result;
}

extern "C" {
// @address 0x39e508 ?biped_relaxation_finish@@YAXJ@Z
// @address 0x3b08c k_real_math_origin3d
}
// @address 0xb9118 ?normalize3d@@YAMPATreal_vector3d@@@Z

static __forceinline void biped_dead_scale_constraint_limit_tau(c_havok_component *component, long constraint_index, float tau)
{
    c_havok_component::c_constraint *item = &component->m_constraints[constraint_index];
    long type = item->m_header.constraint_type;
    switch (type)
    {
    case _physics_model_constraint_type_limited_hinge:
        ((phys_limited_hinge_data *)component->m_constraints[constraint_index].m_constraint->get_chain_data())
            ->m_data_atoms.m_ang_limit.m_ang_limits_tau_factor = tau;
        break;
    case _physics_model_constraint_type_ragdoll:
        phys_ragdoll_data *data = (phys_ragdoll_data *)component->m_constraints[constraint_index].m_constraint->get_chain_data();
        data->m_data_atoms.m_twist_limit.m_ang_limits_tau_factor = tau;
        data->m_data_atoms.m_cone_limit.m_ang_limits_tau_factor = tau;
        data->m_data_atoms.m_planes_limit.m_ang_limits_tau_factor = tau;
        break;
    }
}
static __forceinline short biped_dead_controlling_rigid_body_index(const c_havok_component *component)
{
    long result = component->m_object_postion_controlling_rigid_body_index;
    if (result < 0 || result >= component->m_rigid_bodies.m_size) result = -1;
    return result;
}

static __forceinline const short biped_dead_object_position_controlling_rigid_body_index(const c_havok_component *component)
{
    return (short)((component->m_object_postion_controlling_rigid_body_index >= 0 &&
        component->m_object_postion_controlling_rigid_body_index < component->m_rigid_bodies.m_size)
        ? component->m_object_postion_controlling_rigid_body_index : -1);
}

// 0x389e20: the flag word of the holder at +8 (bit 3) and the dead-flag count in the game globals
// @address 0x39fcc0 biped_notify_game_ragdoll_allocation_state_change
extern "C" void biped_notify_game_ragdoll_allocation_state_change(c_biped_dead_state *dead_state,bool set)
{
    if (set)
        game_globals->game_ragdoll_count++;
    else {
        unsigned char flagged=(unsigned char)((dead_state->flags >> c_biped_dead_state::_allocated_game_ragdoll_bit) & 1);
        if (flagged != 0)
            game_globals->game_ragdoll_count--;
    }
    if (set)
        dead_state->flags |= FLAG(c_biped_dead_state::_allocated_game_ragdoll_bit);
    else
        dead_state->flags &= ~FLAG(c_biped_dead_state::_allocated_game_ragdoll_bit);
}

// 0x389ea0
// @address 0x39fd40 ?biped_dead_in_airborne_state@@YA_NJ@Z
bool biped_dead_in_airborne_state(long biped_index)
{
    biped_datum *biped=OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *header=(c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    unsigned char dead_bit=(unsigned char)((biped->object.physics_flags >> _object_at_rest_bit) & 1);
    bool result=dead_bit == 0 && header->m_airborne_ticks >= biped_dead_seconds_to_ticks_round(0.18f) && biped->object.parent_object_index == -1;
    return result;
}

// @address 0x39fe20 biped_dead_is_super_collidable_ragdoll
bool biped_dead_is_super_collidable_ragdoll(long biped_index)
{
    biped_datum *biped=OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *header=(c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    bool result=false;
    unsigned char flagged=(unsigned char)((biped->object.damage_flags >> _object_dead_bit) & 1);
    if (flagged != 0) {
        if (const_cast<long &>(header->ragdoll_creation_time) != -1) {
            if (game_time_get()-const_cast<long &>(header->ragdoll_creation_time) < biped_dead_seconds_to_ticks_round(2.0f))
                result=true;
        }
    }
    return result;
}

// 0x3884d0: the object's rigid bodies take the input direction's share of the object's velocity
// @address 0x39e370 ?biped_initialize_melee_death@@YAXJJPBTreal_vector3d@@@Z
void biped_initialize_melee_death(long biped_index,long best_parent_rigid_body_index,const real_vector3d *death_node_acceleration)
{
    biped_datum *biped=OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    if (biped->object.havok_component_index != -1) {
        c_havok_component *component=havok_component_get(biped->object.havok_component_index);
        real_vector3d velocity;
        real_vector3d localized_velocity[2];
        ::object_get_localized_velocities(biped_index, &velocity, 0,
            localized_velocity, 0);
        real_vector3d direction=*death_node_acceleration;
        float length=normalize3d(&direction);
        if (length != 0.0f) {
            float speed=dot_product3d(&velocity,&direction);
            speed=speed>0.0f?speed:0.0f;
            float acceleration=length-speed;
            if (acceleration>0.0f) {
                long rigid_body_count=component->m_rigid_bodies.m_size;
                long i=0;
                add_vectors3d(localized_velocity,&velocity,localized_velocity);
                biped_dead_vector_from_line3d(localized_velocity,&direction,acceleration,localized_velocity);
                if (rigid_body_count > 0) {
                    do {
                        component->set_rigid_body_linear_velocity(i, localized_velocity);
                        i++;
                    } while (i < component->m_rigid_bodies.m_size);
                }
            }
        }
    }
}

// 0x388628: the state-1 object's relaxation finishes
// @address 0x39e4c8 ?biped_dead_motor_program_early_mover_localize_callback@@YAXJ@Z
void biped_dead_motor_program_early_mover_localize_callback(long biped_index)
{
    object_datum *object = object_get(biped_index);
    if (biped_dead_header_byte24(object) != _biped_relaxation_state_in_progress)
        return;
    ::biped_relaxation_finish(biped_index);
}

// 0x388740: the object's safe position, relative to the object, from its controlling body's world position

// 0x387060: the holder's dead flag is cleared when the object's state byte is 1
// @address 0x39cf00 ?biped_dead_delete@@YAPAUs_dead_flag_holder@@J@Z
void biped_dead_delete(long biped_index)
{
    object_datum *object = object_get(biped_index);
    c_biped_dead_state *holder=(c_biped_dead_state *)object_header_block_get(object, &((biped_datum *)object)->unit.motor_state);
    if (biped_dead_header_byte24(object) == _biped_relaxation_state_in_progress)
        biped_notify_game_ragdoll_allocation_state_change(holder,false);
}

// @address 0x39d1d0 ?biped_update_constraint_limits@@YAXJ@Z
void biped_update_constraint_limits(long biped_index) {
    biped_datum *biped=OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    if ((unsigned char)biped->biped.physics.get_mode() == c_character_physics_component::_mode_dead && biped->object.havok_component_index != -1) {
        c_havok_component *component=havok_component_get(biped->object.havok_component_index);
        if (component->is_physics_model_havok_component()) {
            float fraction=biped_dead_ragdoll_transition_fraction(biped->biped.physics.get_mode_dead());
            for (long constraint_index=0; constraint_index < component->get_constraint_count(); ++constraint_index)
                biped_dead_scale_constraint_limit_tau(component, constraint_index, fraction);
        }
    }
}

// @rdata 0x82022e18 4
static const float k_biped_relaxation_key_scale = 0.1f;

// @address 0x39d7c0 ?biped_move_relaxation@@YAXJ@Z
void biped_move_relaxation(long biped_index)
{
    biped_datum *biped=OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    bool physics_disabled = ((biped->object.physics_flags >> _object_at_rest_bit) & 1) != 0;
    bool physics_flag4 = ((biped->object.physics_flags >> _object_is_early_mover_child_bit) & 1) != 0;
    if (!physics_disabled && !physics_flag4) {
        long period=biped_dead_seconds_to_ticks_round(0.3f);
        if (biped_dead_header_byte24(biped) == _biped_relaxation_state_in_progress && biped->object.havok_component_index != NONE) {
            c_havok_component *component=havok_component_get(biped->object.havok_component_index);
            long key=object_scheduler_update_phase_index(biped_index,period,(float)(double)component->m_constraints.m_size * k_biped_relaxation_key_scale);
            if (key == -1)
                key=biped_index & 0xffff;
            object_compute_node_matrices(biped_index);
            if ((game_time_get() + key) % period == 0)
                biped_bring_ragdoll_inside_world(biped_index,true);
            ::biped_update_constraint_limits(biped_index);
        }
        object_in_early_mover_physics_move(biped_index,biped_dead_motor_program_early_mover_localize_callback);
        return;
    }
    biped->object.high_frequency_physics_deactivation_count=0;
    biped->object.low_frequency_physics_deactivation_count=0;
}

// Finish relaxation by freezing the node orientations and rebuilding physics.
void biped_relaxation_finish(long biped_index)
{
    object_datum *object = object_get(biped_index);
    c_biped_dead_state *holder=(c_biped_dead_state *)object_header_block_get(object, &((biped_datum *)object)->unit.motor_state);
    bool finished=(signed char)holder->m_relaxation_state == _biped_relaxation_state_in_progress;
    ::biped_relaxation_calculate_object_relative_safe_position(biped_index);
    if (finished) {
        object_compute_node_matrices(biped_index);
        object_reverse_compute_node_orientations_from_matrices(biped_index,0);
    }
    object_freeze_node_orientations(biped_index,true);
    long time=game_time_get();
    holder->m_relaxation_state=_biped_relaxation_state_finished;
    holder->relaxation_pose=-1;
    const_cast<long &>(holder->relaxation_full_muscle_power_time)=-1;
    const_cast<long &>(holder->m_relaxation_state_change_time)=time;
    object_set_velocities(biped_index,global_zero_vector3d,global_zero_vector3d);
    ::havok_object_rebuild(biped_index, 0);
    if (finished)
        biped_notify_game_ragdoll_allocation_state_change(holder,false);
}

static __forceinline __vector4 biped_dead_vector_set(float x, float y, float z, float w)
{
    __vector4 result;
    result.v[0] = x;
    result.v[1] = y;
    result.v[2] = z;
    result.v[3] = w;
    return result;
}
static __forceinline long biped_dead_get_rigid_body_count(const c_havok_component *component) { return component->m_rigid_bodies.m_size; }
static __forceinline void biped_dead_get_rigid_body_linear_velocity(c_havok_component *component, long rigid_body_index, real_vector3d *linear_velocity)
{
    phys_rigid_body *rigid_body = component->m_rigid_bodies[rigid_body_index].m_rigid_body;
    if (rigid_body->m_motion.get_type_id() != phys_motion::MOTION_FIXED) {
        const phys_vec4 &velocity = rigid_body->m_motion.m_linear_velocity;
        linear_velocity->i = velocity(0);
        linear_velocity->j = velocity(1);
        linear_velocity->k = velocity(2);
    } else {
        *linear_velocity = *global_zero_vector3d;
    }
}
static __forceinline void biped_dead_set_rigid_body_linear_velocity(c_havok_component *component, long rigid_body_index, const real_vector3d *linear_velocity)
{
    phys_rigid_body *rigid_body = component->m_rigid_bodies[rigid_body_index].m_rigid_body;
    if (rigid_body->m_motion.get_type_id() != phys_motion::MOTION_FIXED) {
        phys_vec4 velocity;
        velocity.m_simd_quad = biped_dead_vector_set(linear_velocity->i, linear_velocity->j, linear_velocity->k, 0.0f);
        rigid_body->activate();
        rigid_body->m_motion.set_linear_velocity(velocity);
    }
}
// @address 0x39e5e0 ?biped_relaxation_calculate_object_relative_safe_position@@YAXJ@Z
void biped_relaxation_calculate_object_relative_safe_position(long biped_index) {
    biped_datum *biped=OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    if (biped->object.havok_component_index != -1) {
        c_havok_component *component=havok_component_get(biped->object.havok_component_index);
        long body_index=biped_dead_controlling_rigid_body_index(component);
        real_point3d world_position;
        component->get_rigid_body_center_of_mass(body_index, &world_position);
        real_matrix4x3 world_matrix;
        ::object_get_world_matrix(biped_index, &world_matrix);
        real_point3d relative_position;
        matrix4x3_inverse_transform_point(&world_matrix,&world_position,&relative_position);
        biped->biped.physics.get_mode_dead()->m_object_relative_safe_position=relative_position;
    }
}
// @address 0x39e6c0 ?biped_update_out_of_map_status@@YAXJ@Z
void biped_update_out_of_map_status(long biped_index)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    bool physics_disabled = ((biped->object.physics_flags >> _object_at_rest_bit) & 1) != 0;
    bool out_of_map = ((biped->biped.flags >> _biped_outside_map_bit) & 1) != 0;
    if (!physics_disabled && !out_of_map && biped->object.havok_component_index != -1 && ((unsigned long)(game_time_get() + biped_index) & 3) == 0) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        short rigid_body_index = biped_dead_controlling_rigid_body_index(component);
        if (rigid_body_index != -1) {
            float radius = g_havok_constants.havok_collision_tolerance;
            real_point3d center_of_mass;
            real_point3d fixed_position;
            component->get_rigid_body_center_of_mass(rigid_body_index, &center_of_mass);
            if (!calculate_sphere_fixed_position(g_havok_constants.havok_collision_tolerance, radius, _havok_group_ragdoll_bipeds, 1, biped_index,
                    &center_of_mass, 0, -1, &fixed_position, false))
            {
                biped->biped.m_flags.set(_biped_outside_map_bit, true);
                biped->biped.m_flags.set(_biped_falling_to_his_death_bit, true);
            }
        }
    }
}
extern "C" {
// @address 0x7bde04 k_muscle_relaxation_angular_velocity
}

const real biped_dead_relaxation_scale_maximum = 1.0f;

static __forceinline float biped_dead_normalize3d(real_vector3d *vector, float &inverse)
{
    float length = magnitude3d(vector);
    if (fabsf(length) >= 0.0001f) {
        inverse = 1.0f / length;
        vector->i /= length;
        vector->j *= inverse;
        vector->k *= inverse;
    } else
        length = 0.0f;
    return length;
}
static __forceinline real_point3d *biped_dead_point_from_line3d(const real_point3d *point, const real_point3d *vector, float t, real_point3d *result)
{
    result->x = point->x + vector->x * t;
    result->y = point->y + vector->y * t;
    result->z = point->z + vector->z * t;
    return result;
}
static __forceinline real_point3d *biped_dead_scale_point3d(const real_point3d *point, float scale, real_point3d *result)
{
    result->x = point->x * scale;
    result->y = point->y * scale;
    result->z = point->z * scale;
    return result;
}
// a head shot pushes the dead biped's rigid bodies sideways about its center of mass, scaled by the object's speed
// @address 0x39ddf0 ?biped_initialize_head_shot_death@@YAXJJPBTreal_vector3d@@@Z
void biped_initialize_head_shot_death(long biped_index, long best_parent_rigid_body_index, const real_vector3d *death_node_acceleration)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    if (biped->object.havok_component_index != -1) {
        biped_definition *definition =
            TAG_GET('bipd', biped_definition, biped->object.definition_index);
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        const float minimum_acceleration = 1.5f;
        const float maximum_acceleration = 3.25f;
        const float minimum_up_acceleration = 0.75f;
        const float maximum_up_acceleration = 1.5f;
        const float back_acceleration_scale = 0.65f;
        const float hit_body_acceleration_scale = 2.0f;
        const float maximum_definition_scale = 0.7f;
        float acceleration_scale = _real_random_range(TLS_RANDOM_SEED, minimum_acceleration, maximum_acceleration);
        float up_scale = _real_random_range(TLS_RANDOM_SEED, minimum_up_acceleration, maximum_up_acceleration);
        float total_mass = 0.0f;
        real_point3d center_of_mass = *global_origin3d;
        const float maximum_speed = 2.4f;
        const float minimum_strength = 0.5f;
        const float velocity_weight = 0.5f;
        real_vector3d linear_velocity;
        object_get_localized_velocities(biped_index, &linear_velocity, 0, 0, 0);
        float speed = sqrtf(dot_product3d(&linear_velocity, &linear_velocity)) / maximum_speed;
        speed = PIN(speed, 0.0f, 1.0f);
        float scale = speed * velocity_weight;
        if (normalize3d(&linear_velocity) != 0.0f) {
            real_vector3d hit_direction = *death_node_acceleration;
            if (normalize3d(&hit_direction) != 0.0f) {
                float dot = linear_velocity.i * hit_direction.i + (hit_direction.k * linear_velocity.k + linear_velocity.j * hit_direction.j);
                if (dot < 0.0f)
                    scale += -dot * (1.0f - velocity_weight);
            }
        }
        float strength = scale * (1.0f - minimum_strength) + minimum_strength;
        float acceleration = strength * acceleration_scale;
        float up_acceleration = strength * up_scale;

        real_point3d head_position;
        component->get_rigid_body_center_of_mass(best_parent_rigid_body_index, &head_position);
        for (long i = 0; i < biped_dead_get_rigid_body_count(component); i++) {
            long mass = (long)component->get_rigid_body_mass(i);
            real_point3d position;
            component->get_rigid_body_center_of_mass(i, &position);
            total_mass += mass;
            biped_dead_point_from_line3d(&center_of_mass, &position, mass, &center_of_mass);
        }
        biped_dead_scale_point3d(&center_of_mass, 1.0f / total_mass, &center_of_mass);

        float inverse_length;
        real_vector3d axis;
        vector_from_points3d(&center_of_mass, &head_position, &axis);
        float distance = biped_dead_normalize3d(&axis, inverse_length);
        if (distance > 0.001f) {
            real_vector3d projection;
            real_vector3d tangent;
            float dot = dot_product3d(death_node_acceleration, &axis);
            projection.i = axis.i * dot;
            projection.j = axis.j * dot;
            projection.k = axis.k * dot;
            subtract_vectors3d(death_node_acceleration, &projection, &tangent);
            if (normalize3d(&tangent) != 0.0f) {
                scale_vector3d(&tangent, MIN(definition->head_shot_death_acceleration_scale, maximum_definition_scale) * acceleration, &tangent);

                float maximum_distance = 0.0f;
                for (long i = 0; i < biped_dead_get_rigid_body_count(component); i++) {
                    real_point3d position;
                    component->get_rigid_body_center_of_mass(i, &position);
                    real_vector3d offset;
                    vector_from_points3d(&center_of_mass, &position, &offset);
                    float distance = dot_product3d(&offset, &axis);
                    maximum_distance = MAX(maximum_distance, distance);
                }
                for (long i = 0; i < biped_dead_get_rigid_body_count(component); i++) {
                    real_point3d position;
                    component->get_rigid_body_center_of_mass(i, &position);
                    real_vector3d offset;
                    vector_from_points3d(&center_of_mass, &position, &offset);
                    float distance = dot_product3d(&offset, &axis);
                    float fraction = (distance < 0.0f ? back_acceleration_scale : 1.0f) * (1.0f / maximum_distance) * distance;
                    if (i == best_parent_rigid_body_index)
                        fraction *= hit_body_acceleration_scale;
                    real_vector3d acceleration_vector;
                    scale_vector3d(&tangent, fraction, &acceleration_vector);
                    acceleration_vector.k += up_acceleration;
                    real_vector3d velocity;
                    biped_dead_get_rigid_body_linear_velocity(component, i, &velocity);
                    add_vectors3d(&velocity, &acceleration_vector, &velocity);
                    biped_dead_set_rigid_body_linear_velocity(component, i, &velocity);
                }
            }
        }
    }
}

// the relaxation constraints ease in from the last motion time
// @address 0x39f440 ?biped_relaxation_pose_update_scale@@YAXJ@Z
void biped_relaxation_pose_update_scale(long biped_index)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *relaxation = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    if ((unsigned char)relaxation->relaxation_pose != 0xff && biped->object.havok_component_index != NONE) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        if (havok_component_is_active(component) && component->is_physics_model_havok_component()) {
            float scale = 0.0f;
            {
                real_vector3d linear_velocity;
                real_vector3d angular_velocity;
                ::object_get_localized_velocities(biped_index, &linear_velocity,
                    &angular_velocity, 0, 0);
                if (linear_velocity.i * linear_velocity.i + linear_velocity.k * linear_velocity.k +
                        linear_velocity.j * linear_velocity.j > 1.0f * 1.0f ||
                    angular_velocity.i * angular_velocity.i + angular_velocity.k * angular_velocity.k +
                        angular_velocity.j * angular_velocity.j >
                        k_muscle_relaxation_angular_velocity * k_muscle_relaxation_angular_velocity)
                    const_cast<long &>(relaxation->relaxation_full_muscle_power_time) = game_time_get();
            }
            if (const_cast<long &>(relaxation->relaxation_full_muscle_power_time) != NONE) {
                float elapsed = game_ticks_to_seconds((float)(game_time_get() - const_cast<long &>(relaxation->relaxation_full_muscle_power_time)));
                if (elapsed < 1.0f) {
                    scale = 1.0f - elapsed / 1.0f;
                    scale = PIN(scale, 0.0f, biped_dead_relaxation_scale_maximum);
                }
            }
            for (long constraint_index = 0; constraint_index < component->get_constraint_count(); constraint_index++)
                component->scale_constraint_motor_power(constraint_index, scale);
        }
    }
}

static const float biped_relaxation_worst_dot = -FLT_MAX;
static const real_vector3d biped_dead_up3d = { 0.0f, 0.0f, 1.0f };
static const real_vector3d biped_dead_down3d = { 0.0f, 0.0f, -1.0f };
static __forceinline const real_vector3d *biped_dead_global_up3d_get() { return &biped_dead_up3d; }
static __forceinline const real_vector3d *biped_dead_global_down3d_get() { return &biped_dead_down3d; }
// @address 0x10cdf8 ?internal_object_get_markers_by_string_id@@YAFJJPAUobject_marker@@F_N@Z

// the facing direction (and airborne offset) with the best relaxation dot product
// @address 0x39f7d0 ?biped_relaxation_calculate_best_relaxation_pose@@YA?AW4e_biped_relaxation_pose@@J@Z
e_biped_relaxation_pose biped_relaxation_calculate_best_relaxation_pose(long object_index)
{
    float best = biped_relaxation_worst_dot;
    long pose;
    bool airborne = ::biped_dead_in_airborne_state(object_index);
    const real_vector3d *directions[6] = {biped_dead_global_down3d_get(), biped_dead_global_up3d_get(), biped_dead_global_down3d_get(),
        biped_dead_global_up3d_get(), biped_dead_global_down3d_get(), biped_dead_global_up3d_get()};
    object_marker marker;
    real_matrix4x3 matrix;
    real_matrix3x3 *m;
    if (internal_object_get_markers_by_string_id(object_index, _string_id_global__body, &marker, 1, false) == 1)
        m = (real_matrix3x3 *)&marker.matrix.forward;
    else {
        ::object_get_world_matrix(object_index, &matrix);
        m = (real_matrix3x3 *)&matrix.forward;
    }
    const real_vector3d *vectors[6] = { &m->up, &m->up, &m->forward, &m->forward, &m->left, &m->left };
    for (unsigned long i = 0; i < 6; i++) {
        float dot = dot_product3d(vectors[i], directions[i]);
        if (dot > best) {
            best = dot;
            pose = (airborne ? 6 : 0) + i;
        }
    }
    return (e_biped_relaxation_pose)pose;
}

// ---- relaxation pose ----

// match: noalias declaration preserves caller live registers

// @address 0x39f988 ?biped_keyframe_ragdoll_motors_to_nodes@@YAXJ@Z
void biped_keyframe_ragdoll_motors_to_nodes(long object_index)
{
    biped_datum *biped = (biped_datum *)object_get(object_index);
    long havok_index = biped->object.havok_component_index;
    if (havok_index == -1)
        return;
    c_havok_component *component = havok_component_get(havok_index);
    if (!component->is_physics_model_havok_component())
        return;
    char *node_base = (char *)biped + biped->object.node_orientations.offset;
    biped_definition *object_def = TAG_GET('bipd', biped_definition, biped->object.definition_index);
    s_model_definition *model_def = TAG_GET('hlmt', s_model_definition, object_def->unit.model.index);
    s_physics_model_definition *physics_def = TAG_GET('phmo', s_physics_model_definition, model_def->physics_model_index);
    for (long index = 0; index < component->get_constraint_count(); index++)
    {
        c_havok_component::c_constraint *c = &component->m_constraints[index];
        if ((c->m_header.flags & FLAG(c_havok_component::c_constraint::_flag_powered_bit)) == 0)
            continue;
        short type = c->m_header.constraint_type;
        short body = c->m_header.constraint_type_index;
        long node_a = -1;
        long node_b = -1;
        s_physics_model_constraint_reference reference;
        reference.constraint_type = type;
        reference.constraint_type_index = body;
        long body_b_index;
        long body_a_index;
        ((c_havok_component *)component)->get_constraint_rigid_bodies(index, &body_a_index, &body_b_index);
        c_havok_component::c_rigid_body *body_a = &component->m_rigid_bodies[body_a_index];
        if (body_a->m_rigid_body_indexes.m_size > 0)
            node_a = physics_def->rigid_bodies[(signed char)body_a->m_rigid_body_indexes.m_data[0]].node_index;
        c_havok_component::c_rigid_body *body_b = &component->m_rigid_bodies[body_b_index];
        if (body_b->m_rigid_body_indexes.m_size > 0)
            node_b = physics_def->rigid_bodies[(signed char)body_b->m_rigid_body_indexes.m_data[0]].node_index;
        if (node_a == -1 || node_b == -1)
            continue;
        s_model_node *anim = &((s_model_node *)model_def->runtime_nodes.address)[node_b];
        real_quaternion node_rotation = anim->default_rotation;
        node_rotation.w *= -1.0f;
        real_quaternion out_rotation;
        union { real_matrix3x3 rotation; __vector4 quad[3]; } basis;
        quaternions_multiply(&node_rotation, (const real_quaternion *)(node_base + (node_b << 5)), &out_rotation);
        matrix3x3_rotation_from_quaternion(&basis.rotation, &out_rotation);
        physics_model_constraint_reference_get_constraint_bodies((s_physics_model_definition *)physics_def, &reference);
        if (type != _physics_model_constraint_type_limited_hinge)
        {
            if (type == _physics_model_constraint_type_ragdoll)
            {
                real_matrix4x3 target_matrix = *global_identity4x3;
                phys_mat3 result_frame;
                target_matrix.rotation = basis.rotation;
                matrix4x3_inverse(&target_matrix, &target_matrix);
                c = &component->m_constraints[index];
                if ((c->m_header.flags & FLAG(c_havok_component::c_constraint::_flag_powered_bit)) == 0)
                    continue;
                phys_constraint_data *data = c->m_constraint->get_chain_data();
                phys_mat3 *from_frame = (phys_mat3 *)&basis;
                ::phys_mat3_from_matrix3x3((phys_rotation *)from_frame, &target_matrix.rotation);
                phys_mat3 source_frame(((phys_ragdoll_data *)data)->m_data_atoms.m_transform_atom.m_transform_b.get_rotation());
                result_frame.set_mul(*from_frame, source_frame);
                ((phys_ragdoll_data *)data)->set_ragdoll_target(result_frame);
            }
        }
        else
        {
            float angle = (float)atan2((double)basis.rotation.left.i, (double)basis.rotation.left.j);
            c = &component->m_constraints[index];
            if ((c->m_header.flags & FLAG(c_havok_component::c_constraint::_flag_powered_bit)) == 0)
                continue;
            phys_constraint_data *data = c->m_constraint->get_chain_data();
            ((phys_limited_hinge_data *)data)->m_data_atoms.m_ang_motor.m_target_angle = angle;
        }
    }
}

static __forceinline bool biped_dead_channel_valid(const c_animation_manager *channel)
{
    return channel->m_state_channel.m_initialized != 0 && channel->m_state_channel.m_graph_index != -1 &&
        channel->m_state_channel.m_animation_id.m_index >= 0;
}

static __forceinline void biped_dead_channel_set_position(c_animation_manager *channel, float position)
{
    if (biped_dead_channel_valid(channel))
        ((c_animation_channel *)channel)->set_frame_position(position);
}

// the relaxation pose is applied to the animation and the ragdoll motors are keyframed to the nodes
// @address 0x39f610 ?biped_relaxation_pose_set@@YAXJW4e_biped_relaxation_pose@@@Z
void biped_relaxation_pose_set(long biped_index, e_biped_relaxation_pose pose)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *relaxation = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    c_animation_manager *animation = (c_animation_manager *)object_header_block_get(biped, &biped->object.animation);
    bool first = (signed char)relaxation->relaxation_pose == NONE;
    relaxation->relaxation_pose = (unsigned char)pose;
    relaxation->relaxation_counter = 0;
    if (biped->object.havok_component_index != NONE) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        if (component->is_physics_model_havok_component()) {
            biped_dead_animation_id id =
                TAG_GET('jmad', const c_model_animation_graph, animation->m_graph_tag_index)
                    ->find_animation(_string_id_global__relaxation_poses);
            if (id.animation_index >= 0) {
                if (first)
                    const_cast<long &>(relaxation->relaxation_full_muscle_power_time) = game_time_get();
                biped->biped.flags |= FLAG(_biped_setting_relaxation_pose_bit);
                ((c_animation_manager *)animation)->set_custom_goal(id, 0);
                biped_dead_channel_set_position(animation, (float)pose);
                ((c_animation_manager *)animation)->pause_state_channel(true);
                object_freeze_node_orientations(biped_index, false);
                object_compute_node_matrices(biped_index);
                biped_keyframe_ragdoll_motors_to_nodes(biped_index);
                biped->biped.flags &= ~FLAG(_biped_setting_relaxation_pose_bit);
                object_compute_node_matrices(biped_index);
                object_freeze_node_orientations(biped_index, true);
                biped_relaxation_pose_update_scale(biped_index);
            }
        }
    }
}

// @address 0x39f258 ?biped_relaxation_pose_rebuild@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_relaxation_pose_rebuild(long biped_index, const c_motor_request *request)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *relaxation = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    long pose = (signed char)relaxation->relaxation_pose;
    if (pose != NONE && biped->object.havok_component_index != NONE) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        if (component->is_physics_model_havok_component()) {
            biped_relaxation_pose_set(biped_index, (e_biped_relaxation_pose)pose);
            biped_relaxation_pose_update_scale(biped_index);
        }
    }
    return _motor_immediate;
}

// @address 0x39f308 ?biped_relaxation_pose_update@@YAXJ@Z
void biped_relaxation_pose_update(long biped_index)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *relaxation = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    long old_pose = (signed char)relaxation->relaxation_pose;
    if (old_pose != NONE && biped->object.havok_component_index != NONE) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        if (component->is_physics_model_havok_component()) {
            long ticks = relaxation->relaxation_counter + 1;
            signed char new_ticks = (signed char)(ticks < 126 ? ticks : 126);
            relaxation->relaxation_counter = new_ticks;
            if (new_ticks > biped_dead_seconds_to_ticks_round(0.1f)) {
                long best_pose = biped_relaxation_calculate_best_relaxation_pose(biped_index);
                if (best_pose != old_pose)
                    biped_relaxation_pose_set(biped_index, (e_biped_relaxation_pose)best_pose);
            }
            biped_relaxation_pose_update_scale(biped_index);
        }
    }
}

// the dead-motor holder: the relaxation state (pose, ticks, last motion time) sits in it too

// @address 0x35d5c0 ?biped_enter_dead_physics@@YAXJ@Z

// Reset the dead motor state, enter dead physics, and service a pending relaxation finish.
// @address 0x39ce30 biped_dead_activate
bool biped_dead_activate(long biped_index)
{
    biped_datum *biped = (biped_datum *)object_get(biped_index);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    holder->flags = 0;
    holder->m_generic_flags = 0;
    long time = game_time_get();
    holder->m_relaxation_state = _biped_relaxation_state_none;
    holder->m_airborne_ticks = 0;
    holder->m_grounded_ticks = 127;
    holder->relaxation_pose = -1;
    holder->m_relaxation_state_change_time = time;
    holder->relaxation_full_muscle_power_time = -1;
    holder->ragdoll_creation_time = -1;
    if ((unsigned char)biped->biped.physics.get_mode() != c_character_physics_component::_mode_dead)
        biped_enter_dead_physics(biped_index);
    unsigned char pending = (biped->biped.flags >> _biped_request_immediate_dead_airborne_bit) & 1;
    if (pending != 0) {
        biped_dead_force_airborne(biped_index);
        biped->biped.flags &= ~FLAG(_biped_request_immediate_dead_airborne_bit);
    }
    return true;
}

#if defined(__clang__)
static __forceinline float biped_dead_velocity_magnitude_squared(const real_vector3d &velocity);
static __forceinline void biped_dead_apply_relaxation_velocity(long object_index, const real_vector3d *velocity, float speed_squared);
#endif

// @address 0x39ec08 biped_dead_force_airborne
extern "C" void biped_dead_force_airborne(long biped_index)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    short header_offset = biped->unit.motor_state.offset;
    unsigned short physics_flags = biped->biped.physics.m_flags;
    c_biped_dead_state *holder = (c_biped_dead_state *)((char *)biped + header_offset);
    biped->biped.physics.m_flags = physics_flags | FLAG(c_character_physics_component::_no_contact_with_ground_bit);
    short tick_rate = game_time_globals->tick_rate;
    holder->m_grounded_ticks = 0;
    holder->m_airborne_ticks = (unsigned char)(long)((float)tick_rate * 0.18f + 0.5f);
    object_set_at_rest(biped_index, false);
    biped->biped.physics.get_mode_dead()->m_contact_with_ground_ticks = 0;
    biped->biped.physics.get_mode_dead()->m_on_restable_slope_ticks = 0;
    if (holder->m_relaxation_state == _biped_relaxation_state_in_progress) {
        game_time_globals_definition *time_globals = game_time_globals;
        holder->m_flags.set(c_biped_dead_state::_is_super_collidable_ragdoll_bit, true);
        holder->ragdoll_creation_time = time_globals->time;
#if defined(__clang__)
        // Melee death applies knockback directly to the live rigid bodies.
        real_vector3d object_velocity = biped->object.translational_velocity;
        real_vector3d body_velocity = *global_zero_vector3d;
        if (biped->object.havok_component_index != NONE) {
            c_havok_component *component = havok_component_get(biped->object.havok_component_index);
            short rigid_body_index = biped_dead_controlling_rigid_body_index(component);
            if (rigid_body_index != NONE)
                biped_dead_get_rigid_body_linear_velocity(component, rigid_body_index, &body_velocity);
        }
#endif
        havok_object_rebuild(biped_index, 0);
#if defined(__clang__)
        float body_speed_squared = biped_dead_velocity_magnitude_squared(body_velocity);
        float object_speed_squared = biped_dead_velocity_magnitude_squared(object_velocity);
        if (!(object_speed_squared <= body_speed_squared))
            biped_dead_apply_relaxation_velocity(biped_index, &object_velocity, object_speed_squared);
        else
            biped_dead_apply_relaxation_velocity(biped_index, &body_velocity, body_speed_squared);
#endif
    }
}

// @address 0x39c6a0 ?biped_dead_force_airborne_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
enum e_motor_result biped_dead_force_airborne_submit(long biped_index, class c_motor_request const *request)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    enum e_motor_result result = _motor_failed;
    bool exit_relaxation = true;
    if (biped->object.parent_object_index != -1 && (unsigned char)((biped->object.physics_flags >> _object_is_early_mover_child_bit) & 1))
        object_in_early_mover_detach(biped_index);
    if (biped->object.parent_object_index == -1) {
        bool accepted;
        switch ((signed char)holder->m_relaxation_state) {
        case _biped_relaxation_state_none:
            accepted = true;
            break;
        case _biped_relaxation_state_in_progress:
            accepted = true;
            exit_relaxation = false;
            break;
        case _biped_relaxation_state_finished:
            if (game_can_create_additonal_ragdoll(_ragdoll_source_default) && biped_start_relaxation(biped_index, false)) {
                accepted = true;
                exit_relaxation = false;
            } else {
                accepted = true;
                exit_relaxation = true;
            }
            break;
        default:
            // match: 0x39c6a0: unreachable hint omits dead branch check
            __assume(0);
            break;
        }
        if (accepted) {
            if (exit_relaxation)
                biped_exit_relaxation(biped_index, true);
            biped_dead_force_airborne(biped_index);
            result = _motor_immediate;
        }
        holder->relaxation_full_muscle_power_time = game_time_get();
    }
    return result;
}

// @address 0x39c7a0 ?biped_dead_force_relaxation_state_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_dead_force_relaxation_state_submit(long biped_index, const c_motor_request *request)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);

    if ((unsigned long)request->m_force_relaxation_state.force_relaxation_type >= c_motor_request::_force_relaxation_type_exit) {
        if ((unsigned long)request->m_force_relaxation_state.force_relaxation_type != c_motor_request::_force_relaxation_type_exit) {
            if (holder->m_relaxation_state == _biped_relaxation_state_finished)
                biped_exit_relaxation(biped_index, request->m_force_relaxation_state.fixup_position);
            if (game_can_create_additonal_ragdoll(_ragdoll_source_default) && holder->m_relaxation_state != _biped_relaxation_state_in_progress)
                biped_start_relaxation(biped_index, false);
        } else {
            biped_exit_relaxation(biped_index, request->m_force_relaxation_state.fixup_position);
        }
    } else {
        biped_relaxation_finish(biped_index);
    }
    return _motor_immediate;
}

// @address 0x39f0c0 ?biped_dead_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
enum e_motor_program biped_dead_move(long biped_index, class c_motor_request *new_program_motor_request)
{
    
    object_datum *datum = object_get(biped_index);
    biped_datum *object = (biped_datum *)datum;
    biped_definition *definition = TAG_GET('bipd', biped_definition, object->object.definition_index);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(datum, &object->unit.motor_state);
    e_motor_program result = _motor_program_none;
    biped_move_relaxation(biped_index);
    signed char relaxation_state = (signed char)holder->m_relaxation_state;
    bool airborne = ::biped_dead_in_airborne_state(biped_index);
    s_character_physics_move_output_datum output;
    s_character_physics_move_output_datum *output_pointer = &output;
    motor_system_biped_move(biped_index, airborne, false, relaxation_state != _biped_relaxation_state_none, false, output_pointer);
    if (object->biped.stun_ticks == 1 && object->biped.physics.m_mode == c_character_physics_component::_mode_dead &&
        (bool)((definition->flags >> _biped_dead_physics_when_stunned_bit) & 1) && !(bool)((object->object.damage_flags >> _object_dead_bit) & 1)) {
        biped_enter_default_physics(biped_index);
        motor_animation_set_mode_weapons_and_state(biped_index, _string_id_global__default, _string_id_global__current, _string_id_global__current,
            _string_id_global__default, 0.0f, FLAG(_allow_default_state), k_animation_playback_looping_flags, false);
        object_freeze_node_orientations(biped_index, false);
        if (object->biped.physics.m_mode == c_character_physics_component::_mode_flying) {
            c_character_physics_mode_flying_datum *flying = object->biped.physics.get_mode_flying();
            flying->m_turning_disabled_counter = biped_dead_seconds_to_ticks_round(1.5f);
            flying->m_uprighting_angular_velocity = *global_zero_vector3d;
        }
        result = mover_default_program(biped_index);
    }
    return result;
}

extern "C" {
// @address 0x7bde04 k_muscle_relaxation_angular_velocity
float k_muscle_relaxation_angular_velocity = 4.712389f;
// @address 0x8e6496 debug_objects_freeze_ragdolls
unsigned char debug_objects_freeze_ragdolls;
// @address 0x8e6497 debug_objects_disable_relaxation
unsigned char debug_objects_disable_relaxation;
}

// @address 0x39d930 ?biped_update_relaxation@@YA_NJ@Z
bool biped_update_relaxation(long biped_index)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    bool allow = (biped->unit.special_death_type != _object_damage_aftermath_special_damage_type_none && !(bool)((holder->flags >> c_biped_dead_state::_late_ragdoll_relaxation_bit) & 1)) ? true : false;
    bool result = false;
    switch ((signed char)holder->m_relaxation_state) {
    case _biped_relaxation_state_none: {
        if (allow == 0) {
            bool both_set = (biped->biped.physics.get_mode_dead()->m_on_fixed_surface != 0
                && biped->biped.physics.get_mode_dead()->m_contact_with_ground_ticks != 0);
            if (!both_set) {
                bool relaxation_locked = ((biped->biped.flags >> _biped_request_immediate_ragdoll_bit) & 1);
                if (!relaxation_locked)
                    break;
            }
        }
        do {
            biped_definition *definition =
                TAG_GET('bipd', biped_definition, biped->object.definition_index);
            s_model_definition *entry = TAG_GET('hlmt', s_model_definition, definition->unit.model.index);
            if (entry->physics_model_index != -1 && !(bool)((holder->flags >> c_biped_dead_state::_ragdolls_disabled_bit) & 1)) {
                result = true;
                if (debug_objects_disable_relaxation == 0) {
                    if ((bool)((definition->flags >> _biped_always_ragdoll_when_dead_bit) & 1))
                        break;
                    if (game_can_create_additonal_ragdoll((e_ragdoll_source)!allow)) {
                        e_unit_animation_key_frame_status key_primary = unit_animation_get_key_frame_status(biped_index, true);
                        e_unit_animation_key_frame_status key_secondary = unit_animation_get_key_frame_status(biped_index, false);
                        bool either_after =
                            (key_primary == _unit_animation_key_frame_status_future || key_secondary == _unit_animation_key_frame_status_future)
                            ? true
                            : false;
                        bool both_none =
                            (key_primary == _unit_animation_key_frame_status_none && key_secondary == _unit_animation_key_frame_status_none)
                            ? true
                            : false;
                        float elapsed = (float)(game_time_globals->time - holder->m_relaxation_state_change_time) * game_time_globals->tick_length;
                        bool relaxation_still_locked = ((biped->biped.flags >> _biped_request_immediate_ragdoll_bit) & 1);
                        if (allow == 0 && !relaxation_still_locked && (either_after || (both_none && elapsed < 0.3f))) {
                            if (!biped_dead_in_airborne_state(biped_index) || elapsed <= 0.07f)
                                break;
                        }
                        float reconnect_elapsed = game_ticks_to_seconds((float)biped->object.in_water_ticks);
                        bool reconnect_expired = (reconnect_elapsed > 0.15f);
                        if (reconnect_expired)
                            break;
                        if (biped_start_relaxation(biped_index, (holder->flags >> c_biped_dead_state::_late_ragdoll_relaxation_bit) & 1)) {
                            if (biped->object.havok_component_index != -1) {
                                c_havok_component *component = havok_component_get(biped->object.havok_component_index);
                                if ((bool)((component->m_flags >> c_havok_component::_is_physics_model_havok_component_bit) & 1)) {
                                    c_character_physics_mode_dead_datum *block = biped->biped.physics.get_mode_dead();
                                    long node_time = block->m_time_of_death_node_acceleration;
                                    bool use_direction = false;
                                    long node_index;
                                    real_vector3d direction;
                                    if (node_time != -1) {
                                        long time_now = game_time_get();
                                        if (time_now - node_time <= biped_dead_seconds_to_ticks_round(0.1f)) {
                                            node_index = block->m_death_node_index;
                                            direction = block->m_death_node_acceleration;
                                            use_direction = true;
                                        }
                                    }
                                    if (use_direction) {
                                        long rigid_body = havok_object_compute_rigid_body_index_of_node(biped_index, node_index);
                                        if (allow && rigid_body != -1) {
                                            switch (biped->unit.special_death_type) {
                                            case _object_damage_aftermath_special_damage_type_headshot:
                                                biped_initialize_head_shot_death(biped_index, rigid_body, &direction);
                                                break;
                                            case _object_damage_aftermath_special_damage_type_melee:
                                            case _object_damage_aftermath_special_damage_type_collision:
                                                biped_initialize_melee_death(biped_index, rigid_body, &direction);
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                            holder->flags &= ~FLAG(c_biped_dead_state::_failed_to_create_ragdoll_bit);
                            break;
                        }
                        else {
                            long time = game_time_get();
                            holder->m_relaxation_state = _biped_relaxation_state_none;
                            holder->m_relaxation_state_change_time = time;
                        }
                    }
                    else {
                        holder->flags |= FLAG(c_biped_dead_state::_late_ragdoll_relaxation_bit);
                        break;
                    }
                }
                holder->flags |= FLAG(c_biped_dead_state::_failed_to_create_ragdoll_bit);
            }
        } while (false);
        biped->biped.flags &= ~FLAG(_biped_request_immediate_ragdoll_bit);
        break;
    }
    case _biped_relaxation_state_in_progress: {
        if (debug_objects_freeze_ragdolls == 0 && (bool)((biped->object.physics_flags >> _object_connected_to_physics_bit) & 1) && (bool)((biped->object.physics_flags >> _object_at_rest_bit) & 1)) {
            biped_relaxation_finish(biped_index);
            return true;
        }
        if ((bool)((holder->flags >> c_biped_dead_state::_is_super_collidable_ragdoll_bit) & 1) && !biped_dead_is_super_collidable_ragdoll(biped_index)) {
            havok_object_rebuild(biped_index, 0);
            holder->flags &= ~FLAG(c_biped_dead_state::_is_super_collidable_ragdoll_bit);
        }
        return true;
    }
    case _biped_relaxation_state_finished: {
        if (!(bool)((biped->object.physics_flags >> _object_at_rest_bit) & 1) && !(bool)((biped->object.physics_flags >> _object_is_early_mover_child_bit) & 1))
            biped_exit_relaxation(biped_index, true);
        break;
    }
    default:
        // match: 0x39d930: assume omits cmplwi r11,3 + bge default range check
        __assume(0);
    }
    return result;
}

// @address 0x39c450 ?biped_dead_handle_simulation_warp@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_dead_handle_simulation_warp(long biped_index, const c_motor_request *request)
{
    (void)request;
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    if (biped->object.parent_object_index == -1) {
        c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
        bool accepted = false;
        signed char state = (signed char)holder->m_relaxation_state;
        if (state == _biped_relaxation_state_in_progress) {
            accepted = true;
        } else if (state == _biped_relaxation_state_finished && game_can_create_additonal_ragdoll(_ragdoll_source_default) && biped_start_relaxation(biped_index, false)) {
            accepted = true;
        }
        if (accepted && biped->object.havok_component_index != -1) {
            c_havok_component *component = havok_component_get(biped->object.havok_component_index);
            if (component->is_physics_model_havok_component() && component->m_rigid_bodies.m_size != 0) {
                real_point3d center_of_mass;
                real_point3d fixed_position;
                component
                    ->get_rigid_body_center_of_mass(biped_dead_controlling_rigid_body_index(component), &center_of_mass);
                if (calculate_sphere_fixed_position(g_havok_constants.havok_collision_tolerance, k_biped_relaxation_key_scale,
                        (biped_dead_is_super_collidable_ragdoll(biped_index)
                            ? _havok_group_super_collidable_ragdoll_bipeds : _havok_group_ragdoll_bipeds),
                        10, biped_index, &center_of_mass, 0, -1,
                        &fixed_position, false))
                {
                    float dy = fixed_position.y - center_of_mass.y;
                    float dz = fixed_position.z - center_of_mass.z;
                    float dx = fixed_position.x - center_of_mass.x;
                    float s = dx * dx;
                    // match: 0x39c450: value range assumption guides branch lowering
                    __assume(s >= 0.0f);
                    s += dz * dz;
                    s += dy * dy;
                    if (s > 1.0000001e-06f) {
                        for (long body = 0; body < component->m_rigid_bodies.m_size; body++) {
                            real_matrix4x3 matrix;
                            component->get_rigid_body_transform(body, &matrix);
                            matrix.position.x += dx;
                            matrix.position.y += dy;
                            matrix.position.z += dz;
                            phys_transform transform;
                            phys_transform_from_matrix4x3(&transform, &matrix);
                            component->set_rigid_body_transform_internal(body, &transform);
                        }
                        biped_bring_ragdoll_inside_world(biped_index, false);
                    }
                }
            }
        }
    }
    return _motor_immediate;
}

// the physics flag bit kept in shift-extract form through the helper boundary
static __forceinline bool biped_dead_physics_bit4_set(unsigned long physics_flags)
{
    return ((physics_flags >> _object_is_early_mover_child_bit) & 1) != 0;
}

// the frozen-orientations bit, read through a fresh lookup so the test keeps
// its own datum reload and shift-extract form
static __forceinline bool biped_dead_node_orientations_frozen(long object_index)
{
    biped_datum *frozen_biped = OBJECT_GET(object_index, biped_datum, _object_mask_biped);
    return ((frozen_biped->object.flags >> _object_orientations_frozen_bit) & 1) != 0;
}

// 0x3870a0: exiting relaxation; the holder state is cleared, the object is rebuilt,
// and the biped is optionally repositioned with its velocity flattened
// @rdata 0x8202944c
static const float biped_dead_exit_velocity_threshold = 1.4f;
// @address 0x39cf40 ?biped_exit_relaxation@@YAXJ_N@Z
void biped_exit_relaxation(long biped_index, bool fixup_position)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    e_biped_relaxation_state relaxation_state = holder->get_relaxation_state();
    if (relaxation_state == _biped_relaxation_state_in_progress)
        biped_relaxation_calculate_object_relative_safe_position(biped_index);
    if (biped_dead_physics_bit4_set(biped->object.physics_flags)) {
        real_point3d center_of_mass;
        real_vector3d mover_offset;
        real_vector3d mover_axis;
        object_get_center_of_mass(biped_index, &center_of_mass);
        bool from_early_mover = object_get_early_mover_local_space_velocity(biped_index, &center_of_mass, &mover_offset, &mover_axis, false, true);
        object_detach(biped_index);
        if (from_early_mover)
            object_set_velocities(biped_index, &mover_offset, &mover_axis);
    }
    if (biped->object.parent_object_index != -1)
        object_detach(biped_index);
    if (biped_dead_node_orientations_frozen(biped_index)) {
        object_freeze_node_orientations(biped_index, false);
        object_start_interpolation(biped_index, k_standard_interpolation_time);
        motor_animation_set_mode_weapons_and_state(biped_index, _string_id_global__current, _string_id_global__current, _string_id_global__current,
            _string_id_global__airborne_dead, 0.0f, FLAG(_stop_current_animation) | FLAG(_disable_transitions), k_animation_playback_looping_flags, false);
    }
    holder->set_relaxation_state(_biped_relaxation_state_none);
    unsigned long *holder_flags_a = &holder->flags;
    *holder_flags_a &= ~FLAG(c_biped_dead_state::_failed_to_create_ragdoll_bit);
    holder->m_flags.set(c_biped_dead_state::_late_ragdoll_relaxation_bit, false);
    holder->flags &= ~FLAG(c_biped_dead_state::_ragdolls_disabled_bit);
    object_set_at_rest(biped_index, false);
    havok_object_rebuild(biped_index, 0);
    if (relaxation_state == _biped_relaxation_state_in_progress)
        biped_notify_game_ragdoll_allocation_state_change(holder, false);
    else if (relaxation_state == _biped_relaxation_state_none)
        return;
    if (fixup_position) {
        real_matrix4x3 world_matrix;
        real_vector3d linear_velocity;
        real_point3d transformed_point;
        object_get_world_matrix(biped_index, &world_matrix);
        matrix4x3_transform_point(&world_matrix, &biped->biped.physics.get_mode_dead()->m_object_relative_safe_position, &transformed_point);
        biped_fix_position(biped_index, -1, &transformed_point, 0, 0, 0.0f, 2.0f, false, true);
        object_get_velocities(biped_index, &linear_velocity, 0);
        float x = linear_velocity.i;
        float y = linear_velocity.j;
        float z = linear_velocity.k;
        if (!(z * z + (y * y + x * x) <= biped_dead_exit_velocity_threshold)) {
            real_vector3d fallback_direction = linear_velocity;
            fallback_direction.k = 0.0f;
            if (normalize3d(&fallback_direction) != 0.0f)
                object_set_position_direct(biped_index, 0, &fallback_direction, &k_real_math_identity_matrix_storage.up, 0, false);
        }
    }
}

static __forceinline c_animation_manager *biped_dead_animation_manager_get(long object_index)
{
    biped_datum *biped = OBJECT_GET(object_index, biped_datum, _object_mask_biped);
    return (c_animation_manager *)object_header_block_get(biped, &biped->object.animation);
}
static __forceinline bool biped_dead_physics_bit9_set(unsigned long physics_flags)
{
    return ((physics_flags >> _object_at_rest_bit) & 1) != 0;
}

static __forceinline bool biped_dead_animation_nodes_frozen(long object_index)
{
    return ((OBJECT_GET(object_index, biped_datum, _object_mask_biped)->object.flags >> _object_orientations_frozen_bit) & 1) != 0;
}
static __forceinline bool biped_dead_animation_delete_finished(unsigned long flags)
{
    return ((flags >> _unit_is_destroyed_after_dying_bit) & 1) != 0;
}
static __forceinline bool biped_dead_animation_is_damaged(unsigned long flags)
{
    return ((flags >> _object_dead_bit) & 1) != 0;
}
static __forceinline bool biped_dead_animation_can_resurrect(unsigned long flags)
{
    return ((flags >> _biped_dead_physics_when_stunned_bit) & 1) != 0;
}
static __forceinline bool biped_dead_animation_resurrection_pending(const biped_datum *biped)
{
    return biped->biped.stun_ticks > 0;
}
static __forceinline bool biped_dead_animation_resurrection_requested(long object_index)
{
    bool requested = false;
    biped_datum *biped = OBJECT_GET(object_index, biped_datum, _object_mask_biped);
    if (biped->object.identifier_type == _object_type_biped)
        requested = biped_dead_animation_resurrection_pending(biped);
    return requested;
}
static __forceinline void *biped_dead_animation_block_get(long object_index, const biped_dead_animation_block_reference *reference)
{
    return object_header_block_get(object_get(object_index), reference);
}

// @address 0x39e800 ?biped_dead_update_animation@@YA_NJPAUs_animation_control_data@@PAUs_character_physics_update_input_datum@@@Z
bool biped_dead_update_animation(long biped_index, s_animation_control_data *animation, s_character_physics_update_input_datum *physics_input)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    biped_definition *definition =
        TAG_GET('bipd', biped_definition, biped->object.definition_index);
    c_biped_dead_state *holder = (c_biped_dead_state *)biped_dead_animation_block_get(biped_index, &biped->unit.motor_state);
    c_animation_manager *manager = (c_animation_manager *)biped_dead_animation_block_get(biped_index, &biped->object.animation);
    s_unit_animation *mover = (s_unit_animation *)biped_dead_animation_block_get(biped_index, &biped->unit.animation_storage);
    bool result = false;
    animation->mode_desired = _string_id_global__current;
    animation->state_desired = _string_id_global__landing_dead;
    animation->state_is_urgent = 0;
    animation->crouching = 0;
    c_animation_manager *manager_state = (c_animation_manager *)manager;
    if (biped_dead_in_airborne_state(biped_index) && !biped_dead_physics_bit9_set(biped->object.physics_flags)
        && biped_dead_animation_nodes_frozen(biped_index))
    {
        object_freeze_node_orientations(biped_index, false);
        object_start_interpolation(biped_index, k_standard_interpolation_time);
        animation->mode_desired = _string_id_global__current;
        animation->state_desired = _string_id_global__airborne_dead;
        animation->animation_flags = (FLAG(_stop_current_animation) | FLAG(_disable_transitions));
        result = true;
    }
    else if (manager->valid() && manager->state_channel_finished() && !biped_dead_animation_nodes_frozen(biped_index)
        && manager_state->m_goal_settings.state != _string_id_global__airborne_dead)
    {
        if (biped_dead_animation_delete_finished(definition->unit.flags) && !simulation_query_object_is_predicted(biped_index))
        {
            object_destroy_with_information(biped_index, -1, -1, 0, 0);
        }
        else
        {
            mover->flags.set(_unit_animation_ignore_translation_bit, true);
            manager_state->m_flags |= FLAG(_animation_manager_pause_animation);
            object_freeze_node_orientations(biped_index, true);
        }
    }
    else if (holder->get_relaxation_state() != _biped_relaxation_state_none)
    {
        animation->state_desired = manager->state_channel_finished() ? _string_id_global__pause : _string_id_global__landing_dead;
        animation->mode_desired = _string_id_global__current;
        animation->state_is_urgent = 0;
        animation->crouching = 0;
        if (holder->get_relaxation_state() == _biped_relaxation_state_in_progress)
            result = true;
    }
    else
    {
        if (biped_dead_in_airborne_state(biped_index) && biped_dead_animation_manager_get(biped_index)->find_goal(_string_id_global__current, _string_id_global__current, _string_id_global__current, _string_id_global__airborne_dead, 0))
        {
            if ((manager_state->m_flags & FLAG(_animation_manager_pause_animation)) != 0)
                manager_state->m_flags &= ~FLAG(_animation_manager_pause_animation);
            if (action_executing(biped_index, _action_death_ping))
            {
                c_motor_task *task = motor_task_find_by_action(biped_index, _action_death_ping);
                if (task)
                    motor_system_interrupted(biped_index, task, true);
            }
            result = true;
            animation->state_desired = _string_id_global__airborne_dead;
        }
        else
        {
            if (manager_state->m_goal_settings.state == _string_id_global__airborne_dead)
            {
                c_character_physics_component *mode_holder = &biped->biped.physics;
                real_vector3d *up = &biped->object.up;
                real_vector3d *forward = &biped->object.forward;
                physics_input->flying.bank = 0.0f;
                switch (mode_holder->m_mode - 1)
                {
                case 0:
                    ((c_character_physics_mode_ground_datum *)mode_holder->m_character_physics_mode_datum_buffer)->snap_facing(forward, up, physics_input);
                    break;
                case 1:
                    ((c_character_physics_mode_flying_datum *)mode_holder->m_character_physics_mode_datum_buffer)->snap_facing(forward, up, physics_input);
                    break;
                case 2:
                    ((c_character_physics_mode_dead_datum *)mode_holder->m_character_physics_mode_datum_buffer)->snap_facing(forward, up, physics_input);
                    break;
                case 3:
                case 4:
                case 5:
                    break;
                default:
                    // match: 0x39e800: unreachable hint omits dead branch check
                    __assume(0);
                    break;
                }
            }
            animation->state_desired = _string_id_global__landing_dead;
        }
        if (!biped_dead_animation_is_damaged(biped->object.damage_flags) && biped_dead_animation_can_resurrect(definition->flags)
            && biped_dead_animation_resurrection_requested(biped_index))
        {
            animation->state_is_urgent = 1;
            animation->crouching = 1;
            animation->mode_desired = _string_id_global__crouch;
            animation->state_desired = _string_id_global__idle;
            result = true;
        }
        else
        {
            animation->crouching = 0;
        }
    }
    return result;
}

static __forceinline float biped_dead_velocity_magnitude_squared(const real_vector3d &velocity)
{
    return velocity.i * velocity.i + velocity.k * velocity.k + velocity.j * velocity.j;
}

static __forceinline void biped_dead_apply_relaxation_velocity(long object_index, const real_vector3d *velocity, float speed_squared)
{
    object_set_velocities_internal(object_index, velocity, 0, 0);
    havok_object_set_velocities(object_index, velocity, 0, true);
    if (!(speed_squared <= 9.999999e-09f))
    {
        object_set_at_rest(object_index, false);
        object_wake(object_index);
        object_set_requires_motion(object_index);
    }
}

#if !defined(_XBOX) || defined(__clang__)
// GAME-CHANGES F1xx (draft): a force-airborne on a relaxing biped (biped_dead_force_airborne, state 1) rebuilds
// the ragdoll, and the rebuilt bodies start from the object's linear velocity. biped_initialize_melee_death and
// biped_initialize_head_shot_death set only the ragdoll bodies' velocities, so in the tick a biped dies the object's
// velocity is stale: when the victim is updated after its attacker (objects_update runs in object-index order, and
// the queued damage acceleration is flushed after it), biped_accelerate's force-airborne rebuilds the fresh ragdoll
// and drops the 1.6 wu/s melee-death impulse (0.29 wu of travel instead of 2.8 wu). Keep the faster of the
// controlling body's and the object's velocity across the rebuild, as biped_start_relaxation does across its own.
static void biped_dead_rebuild_keeping_velocity(long object_index)
{
    biped_datum *biped = OBJECT_GET(object_index, biped_datum, _object_mask_biped);
    real_vector3d body_velocity = *global_zero_vector3d;
    if (biped->object.havok_component_index != -1) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        long rigid_body_index = biped_dead_object_position_controlling_rigid_body_index(component);
        if (rigid_body_index != -1)
            biped_dead_get_rigid_body_linear_velocity(component, rigid_body_index, &body_velocity);
    }
    havok_object_rebuild(object_index, 0);
    real_vector3d object_velocity = biped->object.translational_velocity;
    float body_speed_squared = biped_dead_velocity_magnitude_squared(body_velocity);
    if (body_speed_squared > biped_dead_velocity_magnitude_squared(object_velocity))
        biped_dead_apply_relaxation_velocity(object_index, &body_velocity, body_speed_squared);
}
#endif

// Start relaxation, select the faster velocity, and bring the ragdoll inside the world.
// @address 0x39d320 ?biped_start_relaxation@@YA_NJ_N@Z
bool biped_start_relaxation(long biped_index, bool perform_z_fixup)
{
    bool relaxed = false;
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    real_vector3d body_velocity;
    // match: 0x39d320: initialize the first component before assigning the zero vector.
    body_velocity.i = 0.0f;
    body_velocity = *global_zero_vector3d;
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    bool was_disconnected = ((biped->object.physics_flags >> _object_connected_to_physics_bit) & 1) != 0;
    biped_definition *definition =
        TAG_GET('bipd', biped_definition, biped->object.definition_index);
    float radius = ((const s_character_physics_dead_sphere *)definition->physics.dead_spheres.address)
        [biped->biped.physics.get_mode_dead()->get_dead_size()].shape.get_convex_radius();
    holder->m_flags.set(c_biped_dead_state::_is_super_collidable_ragdoll_bit, true);
    holder->ragdoll_creation_time = game_time_globals->time;
    real_point3d center_of_mass;
    object_get_center_of_mass(biped_index, &center_of_mass);
    long saved_state = (signed char)holder->m_relaxation_state;
    long time = game_time_globals->time;
    holder->m_relaxation_state = _biped_relaxation_state_in_progress;
    holder->m_relaxation_state_change_time = time;
    object_set_at_rest(biped_index, false);
    if (debug_objects_freeze_ragdolls != 0)
        biped->object.physics_flags |= FLAG(_object_at_rest_bit);
    if (was_disconnected)
        object_disconnect_from_physics(biped_index);
    if (biped->object.havok_component_index != -1) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        if (biped_dead_object_position_controlling_rigid_body_index(component) != -1)
            body_velocity = component->m_rigid_bodies[biped_dead_object_position_controlling_rigid_body_index(component)]
                .m_pre_simulation_linear_velocity;
    }
    if (perform_z_fixup) {
        biped_datum *lift_biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
        long node_count = (unsigned long)lift_biped->object.node_matrices.size / sizeof(real_matrix4x3);
        real_matrix4x3 *node_matrices = (real_matrix4x3 *)object_header_block_get(lift_biped, &lift_biped->object.node_matrices);
        biped->object.relative_position.z += 0.125f;
        for (long node_index = 0; node_index < node_count; node_index++)
            node_matrices[node_index].position.z += 0.125f;
    }
    havok_object_rebuild(biped_index, 0);
    real_vector3d object_velocity = biped->object.translational_velocity;
    float body_speed_squared = biped_dead_velocity_magnitude_squared(body_velocity);
    float object_speed_squared = biped_dead_velocity_magnitude_squared(object_velocity);
    if (!(object_speed_squared <= body_speed_squared))
        biped_dead_apply_relaxation_velocity(biped_index, &object_velocity, object_speed_squared);
    else
        biped_dead_apply_relaxation_velocity(biped_index, &body_velocity, body_speed_squared);
    if (biped->object.havok_component_index != -1) {
        c_havok_component *component = havok_component_get(biped->object.havok_component_index);
        if (component->is_physics_model_havok_component() && biped_dead_object_position_controlling_rigid_body_index(component) != -1) {
            real_point3d target;
            if (saved_state == _biped_relaxation_state_none)
                target = center_of_mass;
            else
                component
                    ->get_rigid_body_center_of_mass(
                        biped_dead_object_position_controlling_rigid_body_index(component), &target);
            component->align_constraint_positions();
            biped_bring_ragdoll_inside_world(biped_index, false, &target, radius);
            relaxed = true;
        }
    }
    if (was_disconnected)
        object_reconnect_to_physics(biped_index);
    if (relaxed) {
        if ((unsigned char)biped->biped.physics.get_mode() == c_character_physics_component::_mode_dead) {
            biped->biped.physics.get_mode_dead()->m_z_transition_start_time = perform_z_fixup ? game_time_globals->time : -1;
            biped_update_constraint_limits(biped_index);
        }
        object_freeze_node_orientations(biped_index, true);
        biped_notify_game_ragdoll_allocation_state_change(holder, true);
        biped_relaxation_pose_set(biped_index, biped_relaxation_calculate_best_relaxation_pose(biped_index));
    } else {
        holder->set_relaxation_state(_biped_relaxation_state_none);
    }
    return relaxed;
}

// @address 0x22578 biped_dead_update_pool
// @address 0x39ece8 ?biped_dead_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_dead_update(long object_index, s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    biped_datum *biped = OBJECT_GET(object_index, biped_datum, _object_mask_biped);
    c_biped_dead_state *holder = (c_biped_dead_state *)object_header_block_get(biped, &biped->unit.motor_state);
    bool result = false;
    s_character_physics_update_output_datum output;
    if (!biped_dead_physics_bit4_set(biped->object.physics_flags) && holder->m_relaxation_state == _biped_relaxation_state_in_progress)
        object_in_early_mover_physics_update(object_index);
    if (biped->object.havok_component_index != NONE) {
        long ancestor_index = biped->object.parent_object_index;
        while (ancestor_index != NONE) {
            biped_datum *ancestor = OBJECT_GET(ancestor_index, biped_datum, _object_mask_biped);
            if (!(bool)((ancestor->object.flags >> _object_created_with_parent_bit) & 1))
                break;
            ancestor_index = ancestor->object.parent_object_index;
        }
        if (ancestor_index == NONE || holder->m_relaxation_state == _biped_relaxation_state_none) {
            biped_relaxation_pose_update(object_index);
            if (game_globals->options.game_mode == _game_mode_multiplayer)
                biped_update_out_of_map_status(object_index);
            if ((biped->biped.physics.m_flags & FLAG(c_character_physics_component::_no_contact_with_ground_bit)) != 0) {
                signed char count = holder->m_airborne_ticks;
                if (count < 127)
                    holder->m_airborne_ticks = (unsigned char)(count + 1);
                short ticks = game_time_globals->tick_rate;
                if (holder->m_airborne_ticks >= (long)((float)(double)ticks * 0.18f + 0.5f))
                    holder->m_grounded_ticks = 0;
                result = true;
            } else {
                float limit;
                if (holder->m_relaxation_state == _biped_relaxation_state_in_progress)
                    limit = 0.3f;
                else
                    limit = 0.066f;
                signed char count = holder->m_grounded_ticks;
                if (count < 127)
                    holder->m_grounded_ticks = (unsigned char)(count + 1);
                short ticks = game_time_globals->tick_rate;
                if (holder->m_grounded_ticks >= (long)((float)(double)ticks * limit + 0.5f))
                    holder->m_airborne_ticks = 0;
            }
            if (biped->object.havok_component_index != NONE) {
                long saved_state = (signed char)holder->m_relaxation_state;
                s_character_physics_update_input_datum input;
                bool not_first = saved_state != _biped_relaxation_state_none;
                bool (*const update)(long, s_character_physics_update_input_datum *,
                    s_character_physics_update_output_datum *, bool, bool, float, bool, bool) = motor_system_biped_physics_preupdate_moving;
                bool moved = update(object_index, &input, &output, false, biped_dead_in_airborne_state(object_index),
                    0.0f, not_first, false);
                biped_dead_update_animation(object_index, &control, &input);
                if (moved) {
                    long child_index = biped->object.parent_object_index;
                    while (child_index != NONE) {
                        biped_datum *child = OBJECT_GET(child_index, biped_datum, _object_mask_biped);
                        if (!(bool)((child->object.flags >> _object_created_with_parent_bit) & 1))
                            break;
                        child_index = child->object.parent_object_index;
                    }
                    if (child_index == NONE) {
                        motor_system_biped_physics_postupdate_moving(object_index, &input, &output, &control.crouching);
                        result = true;
                    }
                }
                result = biped_update_relaxation(object_index) | result;
            }
        }
    }
    {
        s_state_changes_requested requested;
        s_animation_state_change_settings *settings = new (&output) s_animation_state_change_settings;
        settings->flags.clear();
        requested.goal_flags.clear();
        requested.transition_flags.clear();
        requested.state_flags.clear();
        motor_animation_build_state_change_settings_from_control_data(object_index, &control, &requested, settings);
        if (settings->goal.state == _string_id_global__landing_dead)
            settings->state.m_playback_flags.set(_animation_playback_loop_bit, false);
        c_animation_manager *channel = (c_animation_manager *)object_header_block_get(biped, &biped->object.animation);
        bool valid = channel->m_state_channel.m_initialized != 0 &&
            channel->m_state_channel.m_graph_index != NONE &&
            (unsigned short)channel->m_state_channel.m_animation_id.m_index < 0x8000;
        if (!valid || settings->goal.state != _string_id_global__landing_dead || (bool)(((unsigned long)requested.goal_flags >> _new_state) & 1))
            result = (0 != motor_task_execute_state_change_settings(object_index, _motor_task_default,
                _action_none, settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
        return result;
    }
}

// @address 0x39cd58 ?biped_dead_resurrect_finished@@YA_NJPAVc_motor_task@@@Z
bool biped_dead_resurrect_finished(long biped_index, c_motor_task *)
{
    bool result = true;
    long mode;
    long state;
    if (motor_animation_get_mode_and_state(biped_index, &mode, &state) && state != _string_id_global__resurrect_front
        && state != _string_id_global__resurrect_back)
    {
        if (ai_handle_resurrection(biped_index))
            result = true;
        else
            result = !motor_animation_set_mode_weapons_and_state(biped_index, _string_id_global__current, _string_id_global__current,
                _string_id_global__current, _string_id_global__resurrect_front, 0.1f, 0, k_animation_playback_once_flags, false);
    }
    return result;
}

static __forceinline void biped_dead_resurrect_object(long object_index)
{
    object_datum *object = object_get(object_index);
    object->damage_flags &= ~FLAG(_object_dead_bit);
    object_update_collision_culling(object_index);
    object_set_garbage(object_index, false, -1);
    object_damage_handle_resurrection(object_index);
}

static __forceinline void biped_dead_resurrect_matrix_from_point_and_vectors(real_matrix4x3 *matrix,
    const real_point3d *point, const real_vector3d *forward, const real_vector3d *up)
{
    matrix4x3_rotation_from_vectors(matrix, forward, up);
    matrix->position = *point;
}

static __forceinline bool biped_dead_resurrect_is_unarmed(long biped_index)
{
    unit_datum *unit = OBJECT_GET(biped_index, unit_datum, _object_mask_biped);
    bool unarmed = true;
    for (long weapon_index = 0; weapon_index < 2; weapon_index++)
    {
        if (unit->unit.current_weapon_indices[weapon_index] != -1)
            unarmed = false;
    }
    return unarmed;
}

// @address 0x39c868
e_motor_result biped_dead_resurrect_submit(long biped_index, const c_motor_request *request)
{
    unit_datum *biped = OBJECT_GET(biped_index, unit_datum, _object_mask_biped);
    c_biped_dead_state *holder = (c_biped_dead_state *)((byte *)biped + biped->unit.motor_state_offset);
    e_motor_result result = _motor_failed;
    if (!biped_dead_in_airborne_state(biped_index) && !(bool)((biped->object.object_flags >> _object_in_limbo_bit) & 1))
    {
        result = _motor_immediate;
        c_flags_no_init<e_unit_animation_flags, unsigned short, 9> *animation_flags =
            (c_flags_no_init<e_unit_animation_flags, unsigned short, 9> *)((byte *)biped + biped->unit.animation_storage.offset);
        bool was_relaxing = holder->get_relaxation_state() != _biped_relaxation_state_none;
        biped_dead_resurrect_object(biped_index);
        animation_flags->set(_unit_animation_ignore_translation_bit, false);
        biped_exit_relaxation(biped_index, false);
        biped_enter_default_physics(biped_index);
        if (!(bool)((biped->object.physics_flags >> _object_connected_to_physics_bit) & 1))
            object_reconnect_to_physics(biped_index);
        if (was_relaxing)
        {
            real_point3d origin;
            real_point3d fixed_position;
            object_get_origin(biped_index, &origin);
            biped_fix_position(biped_index, -1, 0, &origin, &fixed_position, 0.0f, 0.2f, false, false);
        }

        bool animate = false;
        bool resurrect_ai = false;
        bool marker_valid = false;
        long state = -1;
        long marker_name = -1;
        switch (request->m_resurrect.resurrection_type)
        {
        case _resurrect_type_infect_back:
            marker_name = _string_id_global__infection_back;
            state = _string_id_global__thrash_back;
            break;
        case _resurrect_type_infect_front:
            marker_name = _string_id_global__infection_front;
            state = _string_id_global__thrash_front;
            break;
        case _resurrect_type_back:
            state = _string_id_global__resurrect_back;
            resurrect_ai = true;
            marker_name = _string_id_global__body;
            break;
        case _resurrect_type_front:
            state = _string_id_global__resurrect_front;
            resurrect_ai = true;
            marker_name = _string_id_global__body;
            break;
        }

        real_matrix4x3 original_matrix;
        object_marker marker;
        object_get_world_matrix(biped_index, &original_matrix);
        if (state != -1)
        {
            if (biped_dead_resurrect_is_unarmed(biped_index))
                unit_animation_set_weapon(biped_index, _string_id_global__unarmed, _string_id_empty_string, true);
            c_motor_task *task = motor_task_set_mode_and_state(biped_index, _motor_task_resurrect,
                request->m_action, _string_id_global__combat, state, k_biped_relaxation_key_scale, _motor_resource_mask_all, 0, 31,
                request->force());
            if (task)
            {
                marker_valid = internal_object_get_markers_by_string_id(biped_index, marker_name, &marker, 1, false) > 0;
                animate = true;
            }
        }
        ((c_motor_program_state *)holder)->set_program(biped_index, _motor_program_biped_ground);
        if (resurrect_ai || !animate)
            ai_handle_resurrection(biped_index);
        if (animate)
        {
            result = _motor_persistent;
            if (marker_valid && biped->object.parent_object_index == -1)
            {
                real_vector3d up;
                real_vector3d forward;
                real_vector3d left;
                scale_vector3d(&marker.matrix.up, -1.0f, &forward);
                up = *global_up3d;
                cross_product3d(&up, &forward, &left);
                if (!(normalize3d(&left) > 0.0f))
                {
                    left = *global_left3d;
                }
                cross_product3d(&left, &up, &forward);
                object_set_position_direct(biped_index, 0, &forward, &up, 0, false);
                object_compute_node_matrices(biped_index);
                real_orientation *original_orientations =
                    (real_orientation *)object_header_block_get(biped, &biped->object.original_node_orientations);
                real_matrix4x3 new_matrix;
                real_quaternion rotation;
                real_point3d position;
                real_quaternion new_rotation;
                real_quaternion original_rotation;
                biped_dead_resurrect_matrix_from_point_and_vectors(&new_matrix, &original_matrix.position, &forward, &up);
                matrix4x3_transform_point(&original_matrix, &original_orientations[0].translation, &position);
                matrix4x3_inverse_transform_point(&new_matrix, &position, &position);
                matrix3x3_rotation_to_quaternion(&original_matrix.rotation, &original_rotation);
                matrix3x3_rotation_to_quaternion(&new_matrix.rotation, &new_rotation);
                new_rotation.w *= -1.0f;
                quaternions_multiply(&original_rotation, &original_orientations[0].rotation, &rotation);
                quaternions_multiply(&new_rotation, &rotation, &rotation);
                original_orientations[0].translation = position;
                original_orientations[0].rotation = rotation;
            }
        }
    }
    return result;
}
