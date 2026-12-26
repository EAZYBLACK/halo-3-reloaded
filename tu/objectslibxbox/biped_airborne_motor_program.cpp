// objectslibxbox/biped_airborne_motor_program.obj: from the records 0x385640 0x385780 0x385bc0 0x386188 0x3864b8 0x385fa0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "math/real_math.h"
#include "game/game_globals_storage.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_datum.h"
#include "units/motor_enums.h"
#include "objects/object_header.h"
#include "units/motor_request.h"
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include "ai/actors.h"
#include "motor/motor_animation.h"
#include "motor/mover_action_state.h"
#include "objects/objects.h"
#include "items/projectiles.h"
#include "motor/motor_system_biped.h"
#include "units/bipeds.h"
#include "motor/biped_airborne_melee.h"
#include "units/unit_dialogue.h"
#include "motor/biped_leap_motor_program.h"
#include "physics/character_physics_component.h"
#include "motor/biped_airborne_motor_program.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "units/motor_task.h"
#include "units/motor_program_state.h"
#include "units/biped_types.h"
#include "cache/cache_files.h"
#include "tag_files/tag_groups.h"
#include "animations/animation_control_data.h"
#include "animations/animation_manager.h"
#include "animations/animation_state_change_settings.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "physics/character_physics_move_output.h"
#include <stddef.h>
#include <new>
#include "animations/animation_id.h"
#include "physics/physics_constants_globals.h"
#include "physics/collision_types.h"
#include "physics/collision_test_flags.h"
#include "physics/collision_test_vector.h"
#include "units/biped_definitions.h"
#include "game/game_simulation_types.h"
// @address 0x39b620 biped_airborne_deactivate

// The airborne program's state in the biped's motor program block (unit.motor_state).
struct c_biped_airborne_state : c_motor_program_state
{
    short flags;
    unsigned char falling_danger_counter;
    signed char airborne_ticks;
    float current_arc_position;                                // the falling animation's playback ratio
    float desired_arc_position;
    float desired_transit_time;
    long descending_ticks;
};
typedef char biped_airborne_motor_state_current_arc_position_offset[(sizeof(void *) != 4 || (offsetof(c_biped_airborne_state, current_arc_position) == 0xc)) ? 1 : -1];
typedef char biped_airborne_motor_state_size[(sizeof(void *) != 4 || (sizeof(c_biped_airborne_state) == 0x1c)) ? 1 : -1];

// Private: biped_falling_danger (0x386188) needs this 0x68 frame storage; collision_result is 0x60.
struct biped_airborne_collision_storage
{
    collision_result result;
    unsigned long query_scratch[2];
};
typedef char biped_airborne_collision_storage_size[(sizeof(void *) != 4 || (sizeof(biped_airborne_collision_storage) == 0x68)) ? 1 : -1];

static __forceinline biped_datum *biped_airborne_object_get(long object_index)
{
    return (biped_datum *)object_header_get(object_index)->datum;
}
static __forceinline void *biped_airborne_block_get(long object_index, const object_header_block_reference *reference)
{
    return (char *)biped_airborne_object_get(object_index) + reference->offset;
}
static __forceinline c_biped_airborne_state *biped_airborne_motor_state_get(biped_datum *biped)
{
    return (c_biped_airborne_state *)((char *)biped + biped->unit.motor_state_offset);
}
static __forceinline bool biped_airborne_task_valid(const c_motor_task *task)
{
    return task->task != -1 && task->program != -1 && task->m_valid;
}

// @address 0x39b4e0 ?biped_airborne_activate@@YA_NJ@Z
bool biped_airborne_activate(long biped_index)
{
    biped_datum *biped = biped_airborne_object_get(biped_index);
    c_biped_airborne_state *state = (c_biped_airborne_state *)biped_airborne_block_get(biped_index, &biped->unit.motor_state);
    state->flags = 0;
    state->generic_flags = 0;
    if (biped->biped.physics.m_mode != c_character_physics_component::_mode_ground)
        biped_airborne_object_get(biped_index)->biped.physics.set_mode(c_character_physics_component::_mode_ground);

    real_vector3d velocity;
    object_get_velocities(biped_index, &velocity, 0);
    float blend;
    if (!(velocity.k <= 0.0001f))
    {
        blend = 0.0f;
        state->current_arc_position = blend;
    }
    else
    {
        state->current_arc_position = 0.25f;
        blend = 0.5f;
    }
    state->desired_transit_time = blend;
    state->descending_ticks = 0;
    state->desired_arc_position = blend;

    biped = biped_airborne_object_get(biped_index);
    c_motor_task *task = (c_motor_task *)biped_airborne_block_get(biped_index, &biped->unit.motor_tasks);
    if (biped_airborne_task_valid(task) && (task->action == _action_hard_ping || task->action == _action_ai_impulse))
        motor_task_interrupt(biped_index, _motor_resource_mask_state, 0);
    return true;
}

// @address 0x39b620 biped_airborne_deactivate
void biped_airborne_deactivate(long object_index)
{
    biped_datum *unit = (biped_datum *)object_header_get(object_index)->datum;
    unit->biped.airborne_intentional_ticks = 0;
}

static __forceinline bool biped_airborne_game_is_predicted()
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client)
        result = true;
    return result;
}

static __forceinline bool biped_airborne_physics_move(long biped_index, unsigned long *flags)
{
    s_character_physics_move_output_datum move_output;
    bool moved = motor_system_biped_move(biped_index, true, false, false, false, &move_output);
    *flags = move_output.flags;
    return moved;
}

// @address 0x39c358 ?biped_airborne_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program biped_airborne_move(long biped_index, c_motor_request *new_program_motor_request)
{
    e_motor_program result = _motor_program_none;
    biped_datum *biped = biped_airborne_object_get(biped_index);
    unsigned long move_flags;
    if (biped_airborne_physics_move(biped_index, &move_flags) && biped->biped.physics.get_mode() == c_character_physics_component::_mode_ground &&
        (move_flags & (1 << s_character_physics_move_output_datum::_landed_bit)) != 0)
    {
        float landing_velocity = biped->biped.physics.get_mode_ground()->get_landing_velocity();
        real_vector3d velocity;
        real_vector3d camera_velocity;
        biped_get_velocity_from_root_movement(biped_index, &velocity, &camera_velocity);
        new_program_motor_request->setup_land(_action_none, 0, 0, landing_velocity);
        result = _motor_program_biped_ground;
    }
    else if (!biped_airborne_game_is_predicted())
        biped_falling_damage(biped_index);
    return result;
}

static __forceinline long biped_airborne_game_seconds_to_ticks_round(float seconds)
{
    float ticks = (float)tls_game_time_globals()->tick_rate * seconds;
    return (long)(ticks + 0.5f);
}
static __forceinline float biped_airborne_game_seconds_to_ticks_real(float seconds)
{
    return seconds * (float)tls_game_time_globals()->tick_rate;
}

static __forceinline bool biped_airborne_flag_test(unsigned long flags, long bit)
{
    return (flags >> bit) & 1;
}
static __forceinline real_point3d *biped_airborne_point_subtract(const real_point3d *point, const real_vector3d *vector, real_point3d *result)
{
    result->x = point->x - vector->i;
    result->y = point->y - vector->j;
    result->z = point->z - vector->k;
    return result;
}

static __forceinline bool biped_airborne_trace_ground(
    const real_point3d *origin, const real_vector3d *vector, collision_result *collision, real_point3d *ground)
{
    bool hit = collision_test_vector(_collision_test_pathfinding_flags, false, origin, vector, -1, -1, -1, collision);
    if (hit) *ground = collision->point;
    return hit;
}

// @address 0x39be40 ?biped_airborne_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_airborne_update(long biped_index, s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    bool result = false;
    biped_datum *datum = (biped_datum *)object_header_get(biped_index)->datum;
    c_biped_airborne_state *motor = biped_airborne_motor_state_get(datum);
    if (datum->object.havok_component_index != -1)
    {
        long parent_index = datum->object.parent_object_index;
        while (parent_index != -1)
        {
            biped_datum *parent = (biped_datum *)object_header_get(parent_index)->datum;
            if (!(bool)((parent->object.flags >> _object_created_with_parent_bit) & 1))
                break;
            parent_index = parent->object.parent_object_index;
        }
        if (parent_index == -1)
        {
            s_character_physics_update_input_datum input;
            s_character_physics_update_output_datum output;
            biped_falling_danger(biped_index);
            if (motor->airborne_ticks < 127)
                motor->airborne_ticks++;
            biped_leap_update_turning(biped_index, &control);
            biped_update_melee_turning(biped_index, (long)(ptrdiff_t)&control);
            if (::motor_system_biped_physics_preupdate_moving(biped_index, &input,
                    &output, false, true, 0.0f, false, false))
            {
                biped_airborne_update_moving(biped_index, &control, &input, &output);
                motor_system_biped_physics_postupdate_moving(biped_index, &input, &output, &control.crouching);
            }
            result = true;
        }
    }
    {
        s_animation_state_change_settings settings;
        s_state_changes_requested requested;
        ::motor_animation_build_state_change_settings_from_control_data(biped_index, &control,
            &requested, &settings);
        if (requested.goal_flags.test(_new_state) && (control.state_desired == _string_id_global__airborne || control.state_desired == _string_id_global__airborne_arc))
            settings.interpolation_time = 0.13333334f;
        if (control.state_desired == _string_id_global__airborne_arc)
            settings.state.m_playback_ratio = motor->current_arc_position;
        result = (0 != motor_task_execute_state_change_settings(biped_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
    }
    return result;
}

// @address 0x39c028 ?biped_falling_danger@@YAXJ@Z
void biped_falling_danger(long biped_index)
{
    real_vector3d vector;
    bool falling = false;
    biped_datum *biped = (biped_datum *)object_header_get(biped_index)->datum;
    c_biped_airborne_state *mover = biped_airborne_motor_state_get(biped);
    if (biped->biped.airborne_intentional_ticks != 0)
        biped->biped.airborne_intentional_ticks--;
    if (!biped_airborne_flag_test(biped->biped.flags, _biped_effected_by_phantom_this_tick_bit) &&
        biped->biped.physics.m_mode == c_character_physics_component::_mode_ground &&
        biped->biped.airborne_intentional_ticks == 0 &&
        !biped_airborne_flag_test(biped->unit.unit_flags, _unit_no_falling_damage_bit) &&
        !biped_airborne_flag_test(TAG_GET('bipd', const biped_definition, biped->object.definition_index)->flags, _biped_immune_to_falling_damage_bit) &&
        biped->unit.actor_index != -1 &&
        ((c_animation_manager *)((char *)biped + biped->object.animation.offset))->get_state_name() != _string_id_global__ai_impulse &&
        mover->airborne_ticks > biped_airborne_game_seconds_to_ticks_round(0.5f))
    {
        falling = true;
        biped_airborne_collision_storage collision_storage;
        collision_result &collision = collision_storage.result;
        real_point3d origin;
        object_get_origin(biped_index, &origin);
        real_vector3d offset;
        offset.i = 0.0f;
        offset.j = 0.0f;
        offset.k = -0.4f;
        biped_airborne_point_subtract(&origin, &offset, &origin);
        vector.i = 0.0f;
        vector.j = 0.0f;
        vector.k = -6.0f;
        real_point3d ground_point;
        if (biped_airborne_trace_ground(&origin, &vector, &collision, &ground_point))
        {
            real_point3d current_origin;
            object_get_origin(biped_index, &current_origin);
            real_vector3d velocity;
            object_get_velocities(biped_index, &velocity, 0);
            if (velocity.k > 0.0f)
            {
                falling = false;
            }
            else
            {
                float maximum_velocity = actor_get_maximum_damage_velocity(biped->unit.actor_index) * 1.5f;
                if (global_gravity_get() * (current_origin.z - ground_point.z) * 2.0f + velocity.k * velocity.k < maximum_velocity * maximum_velocity)
                    falling = false;
            }
        }
    }

    long ticks;
    if (falling)
    {
        ticks = mover->falling_danger_counter + 1;
        if (ticks >= 254)
            ticks = 254;
    }
    else
    {
        ticks = 0;
    }
    mover->falling_danger_counter = (unsigned char)ticks;
    if (mover->falling_danger_counter >= biped_airborne_game_seconds_to_ticks_round(1.0f))
    {
        if (biped->biped.last_falling_communication_time == -1 ||
            (float)biped->biped.last_falling_communication_time + biped_airborne_game_seconds_to_ticks_real(5.0f) < (float)tls_game_time_globals()->time)
        {
            biped->biped.last_falling_communication_time = tls_game_time_globals()->time;
            ::unit_scream(biped_index, _vocalization_scream_fall, -1, _dialogue_priority_scream, 0, 0);
        }
    }
}

// March debug: g_airborne_arc_enabled (biped_airborne_motor_program.obj), passed on to the arc collision estimate.
bool g_airborne_arc_enabled;

static const float k_airborne_descent_test_duration = 1.0f;
static const long k_airborne_descent_test_count = 4;
// @address 0x39ba60 ?biped_airborne_update_moving@@YAXJPAUs_animation_control_data@@PAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@@Z
void biped_airborne_update_moving(long biped_index, s_animation_control_data *animation_control_data,
    s_character_physics_update_input_datum *physics_input, s_character_physics_update_output_datum *physics_output)
{
    biped_datum *unit = (biped_datum *)object_header_get(biped_index)->datum;
    bool airborne = biped_airborne_flag_test(unit->unit.unit_flags, _unit_crouching_bit);
    c_animation_manager *manager = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
    if (airborne)
        animation_control_data->mode_desired = _string_id_global__crouch;
    else
        animation_control_data->mode_desired = unit->unit.desired_animation_seat;
    if (animation_control_data->mode_desired != _string_id_global__combat)
    {
        c_animation_manager *weapon_data = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
        long weapon_class = weapon_data->get_weapon_class_name();
        long weapon_type = weapon_data->get_weapon_type_name();
        bool tested = false;
        if (airborne)
        {
            if (motor_animation_test_mode(biped_index, animation_control_data->mode_desired, weapon_class, weapon_type))
                tested = true;
            else
                animation_control_data->mode_desired = unit->unit.desired_animation_seat;
        }
        if (!tested && animation_control_data->mode_desired != _string_id_global__combat && !motor_animation_test_mode(biped_index, animation_control_data->mode_desired, weapon_class, weapon_type))
            animation_control_data->mode_desired = _string_id_global__combat;
    }
    if (manager->get_mode_name() == _string_id_global__climb)
    {
        animation_control_data->mode_desired = _string_id_global__combat;
        animation_control_data->state_desired = _string_id_global__airborne;
        animation_control_data->state_is_urgent = true;
    }
    if (manager->get_state_name() == _string_id_global__leap_start || manager->get_state_name() == _string_id_global__leap_airborne)
        animation_control_data->state_desired = _string_id_global__leap_airborne;
    else
        animation_control_data->state_desired = _string_id_global__airborne;
    if ((physics_output->flags & FLAG(s_character_physics_update_output_datum::_mode_failed_bit)) != 0 && unit->biped.physics.m_mode == c_character_physics_component::_mode_melee)
    {
        bool enter = true;
        s_action_state *action_state = (s_action_state *)((char *)unit + unit->unit.action_offset);
        if (action_state->player_melee_state != -1 && action_state->player_melee_tick <= action_state->player_melee_attack_tick)
            enter = false;
        else
        {
            bool running = false;
            biped_datum *current = (biped_datum *)object_header_get(biped_index)->datum;
            if (current->biped.physics.m_mode == c_character_physics_component::_mode_melee &&
                current->biped.physics.get_mode_melee()->is_running_invisible_crouched_uber_melee())
                running = true;
            if (running)
                biped_exit_invisible_crouched_uber_melee(biped_index);
        }
        if (enter)
            biped_enter_default_physics(biped_index);
    }
    if (animation_control_data->state_desired != _string_id_global__airborne)
        return;
    c_animation_id animation_id = manager->find_state_animation_id(_string_id_global__current, _string_id_global__current, _string_id_global__airborne_arc);
    if (!animation_id.valid())
        return;
    c_biped_airborne_state *motor = biped_airborne_motor_state_get(unit);
    real_vector3d velocity;
    object_get_velocities(biped_index, &velocity, 0);
    float gravity = global_gravity_get();
    if (fabsf(gravity) >= k_real_epsilon)
    {
        if (velocity.k > k_real_epsilon)
        {
            float blend_time = velocity.k / gravity;
            motor->desired_arc_position = 0.5f;
            if (blend_time < 0.0f)
                blend_time = 0.0f;
            motor->desired_transit_time = blend_time;
        }
        else if (velocity.k < k_real_epsilon)
        {
            if ((motor->descending_ticks & 3) == 0)
            {
                motor->desired_arc_position = 1.0f;
                float distance = 0.0f;
                if (projectile_estimate_collision_along_arc(biped_index, k_airborne_descent_test_duration, k_airborne_descent_test_count,
                        _collision_test_for_vehicles_flags, g_airborne_arc_enabled, 0, &distance))
                    motor->desired_transit_time = distance;
                else
                    motor->desired_transit_time = 100.0f;
            }
            motor->descending_ticks++;
        }
        else
        {
            motor->desired_transit_time = 0.0f;
            motor->descending_ticks = 0;
            motor->desired_arc_position = 0.5f;
        }
    }
    else
    {
        motor->desired_transit_time = 1.0f;
        motor->descending_ticks = 0;
        motor->desired_arc_position = 0.5f;
    }
    float duration = motor->desired_transit_time;
    float current = motor->current_arc_position;
    float delta = motor->desired_arc_position - current;
    float t = 1.0f;
    if (fabsf(duration) >= k_real_epsilon)
    {
        float tick = tls_game_time_globals()->tick_length;
        t = tick / duration;
        t = PIN(t, 0.0f, 1.0f);
        motor->desired_transit_time = MAX(duration - tick, 0.0f);
    }
    motor->current_arc_position = t * delta + current;
    animation_control_data->blend_weight[0] = 0.0f;
    animation_control_data->blend_weight[1] = 0.0f;
    animation_control_data->blend_state[0] = -1;
    animation_control_data->state_desired = _string_id_global__airborne_arc;
    animation_control_data->blend_state[1] = -1;
    animation_control_data->playback_flags = FLAG(_animation_playback_force_subframe_interpolation);
}
