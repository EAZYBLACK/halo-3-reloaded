// objectslibxbox/vehicle_type_mantis.obj: from the records 0x3743c0 0x374528 0x3749f0 0x374a88 0x374eb0
// @flags /TP /O2
#include "objects/objects.h"
#include "physics/physics_variables.h"
#include "units/vehicle_utilities.h"
#include "physics/havok_component.h"
#include "objects/object_datum.h"
// @address 0x38a910 ?calculate_throttle@c_vehicle_type_mantis@@AAAXJPATreal_vector3d@@@Z
#include <math.h>
#include "math/matrix_math.h"
#include "math/real_math_limit.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"

#include "units/vehicle_datum.h"
#include "units/vehicle_definitions.h"
#include "physics/walker_physics.h"
#include "math/real_math_trigonometry.h"
#include "physics/havok_vehicle_physics.h"
#include "physics/walker_physics_definitions.h"
#include "units/vehicle_mantis_definitions.h"

#include "units/vehicle_type_mantis.h"



#include "math/rotate_vector2d.h"
#include "physics/physics_variable_types.h"
#include "physics/havok_component_class.h"
#include "math/integer_math_templates.h"
#include "physics/walker_leg_definitions.h"

void c_vehicle_type_mantis::calculate_throttle(long vehicle_index, real_vector3d *throttle)
{
  vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
  real_vector2d planar_throttle;
  set_real_vector2d(&planar_throttle, vehicle->unit.throttle.i, vehicle->unit.throttle.j);
  rotate_vector2d(&planar_throttle, sine(m_steering), cosine(m_steering), &planar_throttle);
  set_real_vector3d(throttle, planar_throttle.i, planar_throttle.j, vehicle->unit.throttle.k);
}

__forceinline s_vehicle_mantis_definition *c_vehicle_type_mantis::get_type_definition(long vehicle_index)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    return (s_vehicle_mantis_definition *)((const vehicle_definition *)tag_get(0, vehicle->object.definition_index))->mantis.address;
}
static __forceinline float mantis_tick_length()
{ return tls_game_time_globals()->tick_length; }
static __forceinline long mantis_sign(float value)
{
    return value == 0.0f ? 0 : (value < 0.0f ? -1 : 1);
}
// @address 0x38a2e0 ?update_control@c_vehicle_type_mantis@@QAAXJ@Z
void c_vehicle_type_mantis::update_control(long vehicle_index)
{
    s_vehicle_mantis_definition *definition = get_type_definition(vehicle_index);
    real_matrix4x3 matrix;
    if (!c_walker_physics::calculate_foot_group_center_matrix(&definition->walker_physics_definition, vehicle_index, m_planted_leg_group, &matrix))
        object_get_world_matrix(vehicle_index, &matrix);
    real_vector3d throttle;
    calculate_throttle(vehicle_index, &throttle);
    m_steering = vehicle_update_control_classic(vehicle_index, &matrix.forward, &matrix.up, throttle.i, throttle.j,
        &definition->steering, NULL, &definition->speed, &definition->slide,
        false, false, NULL, &m_speed, &m_slide);
    if (definition->walker_physics_definition.maximum_turn > 0.001f)
    {
        float facing_angle = m_steering;
        long direction = mantis_sign(facing_angle);
        facing_angle -= (float)fmod(fabs(facing_angle), definition->walker_physics_definition.maximum_turn) * direction;
        physics_variable_position_update_seek(&m_turn_control, &definition->turning.turn, false,
            facing_angle, definition->turning.turn_rate, mantis_tick_length());
    }
}
// @address 0x38add0 ?update_movement_leg_turn_and_displacment@c_vehicle_type_mantis@@AAAXJPAMPATreal_vector3d@@@Z
void c_vehicle_type_mantis::update_movement_leg_turn_and_displacment(long vehicle_index,
    // match: 0x38add0: pointer __restrict qualifier prevents alias reload
    float *__restrict final_turn, real_vector3d *__restrict final_leg_displacement)
{
    float zero = 0.0f;
    s_vehicle_mantis_definition *definition = get_type_definition(vehicle_index);
    float tick_length = mantis_tick_length();
    unsigned char forward_overtravel = (!(m_forward_position < zero) ? m_forward_position : -m_forward_position) > definition->walker_physics_definition.walk_cycle_overshoot_fraction + 1.0f;
    unsigned char lateral_overtravel = (!(m_lateral_position < zero) ? m_lateral_position : -m_lateral_position) > definition->walker_physics_definition.walk_cycle_overshoot_fraction + 1.0f;
    unsigned char turn_overtravel = (!(m_turn_control < zero) ? m_turn_control : -m_turn_control) >
        (definition->walker_physics_definition.walk_cycle_overshoot_fraction + 1.0f) * definition->walker_physics_definition.maximum_turn;
    if (forward_overtravel || lateral_overtravel || turn_overtravel)
    {
        m_planted_leg_group = m_planted_leg_group != s_walker_physics_leg::_leg_group_secondary;
        m_forward_position = PIN(m_forward_position, -1.0f, 1.0f) * -1.0f;
        m_lateral_position = PIN(m_lateral_position, -1.0f, 1.0f) * -1.0f;
        m_turn_control = PIN(m_turn_control, -definition->walker_physics_definition.maximum_turn, definition->walker_physics_definition.maximum_turn) * -1.0f;
    }
    real_vector3d throttle;
    calculate_throttle(vehicle_index, &throttle);
    if ((!(throttle.i < 0.0f) ? throttle.i : -throttle.i) < 0.25f)
        m_forward_position *= 0.9f;
    if ((!(throttle.j < 0.0f) ? throttle.j : -throttle.j) < 0.25f)
        m_lateral_position *= 0.9f;
    if (m_speed > 0.0f && definition->speed.maximum_forward_speed > 0.001f)
    { m_forward_position += m_speed * tick_length / (definition->walker_physics_definition.forward_stride * 0.5f); }
    else if (m_speed < 0.0f && definition->speed.maximum_reverse_speed > 0.001f)
    { m_forward_position += m_speed * tick_length / (definition->walker_physics_definition.forward_stride * 0.5f); }
    if (m_slide > 0.0f && definition->slide.maximum_forward_speed > 0.001f)
    { m_lateral_position += m_slide * tick_length / (definition->walker_physics_definition.lateral_stride * 0.5f); }
    else if (m_slide < 0.0f && definition->slide.maximum_reverse_speed > 0.001f)
    { m_lateral_position += m_slide * tick_length / (definition->walker_physics_definition.lateral_stride * 0.5f); }
    float turn = PIN(m_turn_control, -definition->walker_physics_definition.maximum_turn, definition->walker_physics_definition.maximum_turn);
    float normalized_turn = definition->walker_physics_definition.maximum_turn > 0.001f ? turn / definition->walker_physics_definition.maximum_turn : 0.0f;
    real_vector2d leg_displacement;
    set_real_vector2d(&leg_displacement, PIN(m_forward_position, -1.0f, 1.0f), PIN(m_lateral_position, -1.0f, 1.0f));
    *final_turn = turn;
    final_leg_displacement->i = leg_displacement.i * definition->walker_physics_definition.forward_stride;
    final_leg_displacement->j = leg_displacement.j * definition->walker_physics_definition.lateral_stride;
    float phase;
    if ((!(leg_displacement.i < 0.0f) ? leg_displacement.i : -leg_displacement.i)
        >= (!(leg_displacement.j < 0.0f) ? leg_displacement.j : -leg_displacement.j) &&
        (!(leg_displacement.i < 0.0f) ? leg_displacement.i : -leg_displacement.i) >= (!(normalized_turn < 0.0f) ? normalized_turn : -normalized_turn))
        phase = leg_displacement.i * 0.5f;
    else if ((!(leg_displacement.j < 0.0f) ? leg_displacement.j : -leg_displacement.j) >= (!(normalized_turn < 0.0f) ? normalized_turn : -normalized_turn))
        phase = leg_displacement.j * 0.5f;
    else
        phase = normalized_turn * 0.5f;
    float cycle = (float)fmod(PIN(phase, -0.5f, 0.5f) + 0.5f, 1.0f);
    float cosine_value = cosine(cycle * k_two_pi);
    float lift_fraction = cosine_value * -0.5f + 0.5f;
    final_leg_displacement->k = lift_fraction * definition->walker_physics_definition.leg_lift;
}
static __forceinline long mantis_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)tls_game_time_globals()->tick_rate + 0.5f);
}
static __forceinline long mantis_game_time_get()
{
    return tls_game_time_globals()->time;
}
// @address 0x38a9a8 ?update_leg_turn_and_displacment@c_vehicle_type_mantis@@AAAXJPAMPATreal_vector3d@@1PA_N@Z
void c_vehicle_type_mantis::update_leg_turn_and_displacment(long vehicle_index, float * final_turn,
    // match: 0x38a9a8: pointer __restrict qualifier prevents alias reload
    real_vector3d * final_leg_displacement, real_vector3d *__restrict displacement_delta, bool *__restrict same_displacement)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    s_vehicle_mantis_definition *definition = get_type_definition(vehicle_index);
    bool jump_requested = ((vehicle->unit.control_flags & FLAG(_unit_control_crouch_modifier_bit)) != 0) || vehicle->unit.seat_power[0] == 0.0f;
    const long crouch_ticks = mantis_seconds_to_ticks_round(definition->jump_set_time);
    const long crouch_interpolate_ticks = mantis_seconds_to_ticks_round(definition->jump_set_time * definition->jump_set_interpolation_fraction);
    const long leap_ticks = mantis_seconds_to_ticks_round(definition->jump_leap_time);
    const long recovery_ticks = mantis_seconds_to_ticks_round(definition->jump_recovery_time);
    const long recovery_interpolate_ticks = mantis_seconds_to_ticks_round(definition->jump_recovery_time * definition->jump_recovery_interpolation_fraction);
    bool override_displacement = false;
    *same_displacement = override_displacement;
    bool success = override_displacement;
    update_movement_leg_turn_and_displacment(vehicle_index, final_turn, final_leg_displacement);
    *displacement_delta = *global_zero_vector3d;
    if (jump_requested && (m_jump_time == -1 || mantis_game_time_get() - m_jump_time >= crouch_ticks))
    {
        if (m_jump_time != -1 && mantis_game_time_get() - m_jump_time == crouch_ticks)
            ++m_jump_time;
        else if (m_jump_time == -1 || mantis_game_time_get() - m_jump_time > crouch_ticks + leap_ticks + recovery_ticks)
            m_jump_time = mantis_game_time_get();
    }
    real_vector3d offset;
    if (m_jump_time != -1)
    {
        float frame = (float)(mantis_game_time_get() - m_jump_time);
        if (frame >= 0.0f && frame <= (float)crouch_ticks)
        {
            if (frame >= 0.0f && frame <= (float)crouch_interpolate_ticks)
            {
                success = true;
                offset = *global_zero_vector3d;
            }
            else
            {
                success = true;
                float fraction = (frame - (float)crouch_interpolate_ticks) / (float)(crouch_ticks - crouch_interpolate_ticks);
                point_from_line3d(global_zero_vector3d, global_up3d, fraction * definition->jump_set_leg_distance, &offset);
            }
        }
        else if (frame >= (float)crouch_ticks && frame <= (float)(crouch_ticks + leap_ticks - 1))
        {
            success = true;
            float fraction = (frame - (float)crouch_ticks) / (float)leap_ticks;
            scale_vector3d(global_up3d, definition->jump_set_leg_distance, &offset);
            point_from_line3d(&offset, global_down3d, fraction * (definition->jump_set_leg_distance + definition->jump_leg_distance), &offset);
        }
        else if (frame >= (float)(crouch_ticks + leap_ticks) && frame <= (float)(crouch_ticks + leap_ticks + recovery_ticks - 1))
        {
            if (frame >= (float)(crouch_ticks + leap_ticks) && frame <= (float)(crouch_ticks + leap_ticks + (recovery_ticks - recovery_interpolate_ticks) - 1))
            {
                success = true;
                float fraction = (frame - (float)(crouch_ticks + leap_ticks)) / (float)(recovery_ticks - recovery_interpolate_ticks);
                point_from_line3d(global_zero_vector3d, global_down3d, (1.0f - fraction) * definition->jump_leg_distance, &offset);
            }
            else
            {
                success = true;
                offset = *global_zero_vector3d;
            }
        }
    }
    if (success)
        *displacement_delta = offset;
}

static __forceinline float mantis_absolute(float value)
{
    return value < 0.0f ? -value : value;
}
static __forceinline long mantis_game_seconds_to_ticks_round(float seconds)
{ return (long)(seconds * (float)tls_game_time_globals()->tick_rate + 0.5f); }
// @address 0x38a448 ?update_physics@c_vehicle_type_mantis@@QAAXJPAUs_havok_vehicle_physics_instance@@@Z
void c_vehicle_type_mantis::update_physics(long vehicle_index, s_havok_vehicle_physics_instance *)
{
    s_vehicle_mantis_definition *definition = get_type_definition(vehicle_index);
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    c_havok_component *havok = &((c_havok_component *)g_havok_component_data->data)[(unsigned short)vehicle->object.havok_component_index];
    long controlling_body = havok->m_object_postion_controlling_rigid_body_index;
    long rigid_body_index = (short)((controlling_body >= 0 && controlling_body < havok->get_rigid_body_count()) ? controlling_body : -1);
    if (vehicle->unit.seat_power[0] != 0.0f)
        object_set_at_rest(vehicle_index, false);
    float turn;
    real_vector3d displacement;
    real_vector3d jump_displacement;
    bool jumping;
    update_leg_turn_and_displacment(vehicle_index, &turn, &displacement, &jump_displacement, &jumping);
    real_matrix4x3 foot_matrix;
    if (!c_walker_physics::calculate_foot_group_center_matrix(&definition->walker_physics_definition, vehicle_index, m_planted_leg_group, &foot_matrix))
        return;
    long support_group = m_planted_leg_group == s_walker_physics_leg::_leg_group_primary;
    m_last_up_vector = foot_matrix.up;
    float support_turn = turn * 0.5f;
    float stepping_turn = turn * -0.5f;
    real_vector3d support_displacement;
    scale_vector3d(&displacement, 0.5f, &support_displacement);
    real_vector3d stepping_displacement;
    scale_vector3d(&displacement, jumping ? 0.5f : -0.5f, &stepping_displacement);
    if (!jumping)
        stepping_displacement.k = 0.0f;
    long support_stuck_legs = c_walker_physics::change_leg_group_stuck_state(&definition->walker_physics_definition, vehicle_index, support_group, false);
    long stepping_stuck_legs = c_walker_physics::change_leg_group_stuck_state(&definition->walker_physics_definition, vehicle_index, m_planted_leg_group, true);
    add_vectors3d(&support_displacement, &jump_displacement, &support_displacement);
    add_vectors3d(&stepping_displacement, &jump_displacement, &stepping_displacement);
    c_walker_physics::keyframe_leg_group(&definition->walker_physics_definition, &foot_matrix.matrix3x3, vehicle_index, support_group, m_planted_leg_group,
        &support_stuck_legs, &support_displacement, support_turn);
    c_walker_physics::keyframe_leg_group(&definition->walker_physics_definition, &foot_matrix.matrix3x3, vehicle_index, m_planted_leg_group, m_planted_leg_group,
        &stepping_stuck_legs, &stepping_displacement, stepping_turn);
    signed char stabilization_ticks = (signed char)mantis_game_seconds_to_ticks_round(definition->time_with_out_plant_buffer);
    m_legs_planted_ticks = count_bits<unsigned long>(stepping_stuck_legs) >= definition->stable_planted_legs_count
        ? stabilization_ticks
        : MAX(m_legs_planted_ticks - 1, 0);
    if (rigid_body_index == -1 || m_legs_planted_ticks <= 0)
        return;
    float tick_length = mantis_tick_length();
    c_havok_component *havok_component = (c_havok_component *)havok;
    real_vector3d linear_velocity;
    havok_component->get_rigid_body_linear_velocity(rigid_body_index, &linear_velocity);
    real_vector3d angular_velocity;
    havok_component->get_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);
    real_vector3d local_linear_velocity;
    matrix4x3_inverse_transform_vector(&foot_matrix, &linear_velocity, &local_linear_velocity);
    real_vector3d local_angular_velocity;
    matrix4x3_inverse_transform_vector(&foot_matrix, &angular_velocity, &local_angular_velocity);
    real_vector3d desired_linear_velocity;
    set_real_vector3d(&desired_linear_velocity, m_speed * definition->speed_velocity_match_scale,
        m_slide * definition->slide_velocity_match_scale, 0.0f);
    real_vector3d desired_angular_velocity;
    scale_vector3d(global_up3d, m_steering, &desired_angular_velocity);
    real_vector3d linear_correction;
    subtract_vectors3d(&desired_linear_velocity, &local_linear_velocity, &linear_correction);
    scale_vector3d(&linear_correction, 1.0f / tick_length, &linear_correction);
    real_vector3d angular_correction;
    subtract_vectors3d(&desired_angular_velocity, &local_angular_velocity, &angular_correction);
    scale_vector3d(&angular_correction, 1.0f / tick_length, &angular_correction);
    linear_correction.i = PIN(linear_correction.i, -definition->speed_acceleration_limit, definition->speed_acceleration_limit);
    linear_correction.j = PIN(linear_correction.j, -definition->slide_acceleration_limit, definition->slide_acceleration_limit);
    linear_correction.k = 0.0f;
    scale_vector3d(&angular_correction, definition->turn_velocity_match_scale, &angular_correction);
    limit3d(&angular_correction, definition->turn_acceleration_limit);
    matrix4x3_transform_vector(&foot_matrix, &linear_correction, &linear_correction);
    matrix4x3_transform_vector(&foot_matrix, &angular_correction, &angular_correction);
    point_from_line3d(&linear_velocity, &linear_correction, tick_length, &linear_velocity);
    point_from_line3d(&angular_velocity, &angular_correction, tick_length, &angular_velocity);
    havok_component->set_rigid_body_linear_velocity(rigid_body_index, &linear_velocity);
    havok_component->set_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);
}
