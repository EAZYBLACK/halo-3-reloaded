// ailibxbox/actor_moving_vehicle_nondirectional_flying.obj: from the records 0xb8f80 0xbacc8 0xbae18
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "game/game_time_inline.h"
#include "math/real_math.h"
#include "memory/data.h"
#include <string.h>
#include <math.h>
#include "objects/object_header.h"
#include "cseries/cseries_wrapped.h"
#include "ai/actors.h"
#include "motor/motor_animation.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/ai_direction.h"
#include "ai/actor_datum.h"
#include "ai/ai_direction_mode_types.h"
#include "ai/actor_moving_flying_vehicle_obstacle_avoidance.h"
#include "ai/actor_moving_vehicle_nondirectional_flying.h"




#include "ai/actor_moving_types.h"

enum e_nondirectional_flying_movement_mode
{
    _nondirectional_flying_movement_mode_none = NONE,
    _movement_mode_stop_and_turn = 1,
    _movement_mode_move_and_turn = 2,
    _movement_mode_move_and_turn_independent = 3
};



static __forceinline bool actor_moving_vehicle_flags_test(short flags, long bit)
{
    return (flags & (1 << bit)) != 0;
}

// @address 0xcaab8 ?stationary_steering_control@@YAXJJPATreal_vector3d@@00@Z
void stationary_steering_control(long actor_index, long unit_index, real_vector3d *current_facing, real_vector3d *desired_facing, real_vector3d *output_facing)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    real_vector3d direction;
    if (actor_moving_vehicle_flags_test(actor->destination_orders.m_flags.m_storage, _destination_desired_facing_valid_bit))
    {
        memcpy(&direction, &actor->destination_orders.m_destination_facing, sizeof(direction));
    }
    else if ((actor->flags & FLAG(_actor_control_moving_forced_by_aiming_bit)) != 0)
    {
        memcpy(&direction, &actor->moving_forced_aim_direction, sizeof(direction));
    }
    else if (actor->aim_type < 3 || !actor->aim_direction.get(actor_index, _ai_direction_mode_alignment, 0, &direction, 0, 0))
    {
        if (desired_facing)
            direction = *desired_facing;
        else
            memcpy(&direction, &actor->facing_vector, sizeof(direction));
    }
    direction.k = 0.0f;
    if (normalize3d(&direction) == 0.0f)
        memcpy(&direction, &actor->facing_vector, sizeof(direction));
    steering_control(actor_index, unit_index, &direction, 1.0f, current_facing, output_facing);
}


// @address 0xcac08 ?steering_control@@YAXJJPATreal_vector3d@@M00@Z
void steering_control(long actor_index, long unit_index, real_vector3d *desired_facing, float urgency, real_vector3d *current_facing, real_vector3d *output_facing)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    object_datum *object = (object_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, object->definition_index);
    real_vector3d direction = *desired_facing;
    direction.k = 0.0f;
    float direction_length = normalize3d(&direction);
    real_vector2d forward2d = { current_facing->i, current_facing->j };
    real_vector3d flat_forward = *current_facing;
    flat_forward.k = 0.0f;
    if (normalize3d(&flat_forward) == 0.0f)
        flat_forward = *current_facing;
    float yaw, pitch;
    if (direction_length > 0.0f && normalize2d(&forward2d) != 0.0f)
    {
        yaw = signed_angle_between_vectors2d(&forward2d, &direction.xy);
        if (properties->ai_oversteer_scale > 0.0f)
            yaw *= properties->ai_oversteer_scale;
        float input_pitch = angle_between_vectors3d(&direction, desired_facing);
        if (desired_facing->k < 0.0f)
            input_pitch = -input_pitch;
        float forward_pitch = angle_between_vectors3d(current_facing, &flat_forward);
        if (current_facing->k < 0.0f)
            forward_pitch = -forward_pitch;
        pitch = input_pitch - forward_pitch;
        float limit = properties->ai_max_steering_trigger_angle > 0.0f ? properties->ai_max_steering_trigger_angle * 0.017453292f : 1.5707964f;
        yaw = PIN(yaw, -limit, limit);
        pitch = PIN(pitch, -limit, limit);
        float yaw_delta = yaw - actor->flying_turn_last_yaw_angle;
        float yaw_limit = 6.2831855f;
        if (properties->ai_max_angle_delta > 0.0f)
            yaw_limit = properties->ai_max_angle_delta * 0.017453292f;
        if (actor->flying_turn_last_yaw_angle * yaw_delta < 0.0f)
            yaw_delta = PIN(yaw_delta, -yaw_limit, yaw_limit);
        else
        {
            float scaled_limit = yaw_limit * urgency;
            yaw_delta = PIN(yaw_delta, -scaled_limit, scaled_limit);
        }
        yaw = actor->flying_turn_last_yaw_angle + yaw_delta;
        float pitch_delta = pitch - actor->flying_turn_last_pitch_angle;
        float pitch_limit = 6.2831855f;
        if (properties->ai_max_angle_delta > 0.0f)
            pitch_limit = properties->ai_max_angle_delta * 0.017453292f;
        if (actor->flying_turn_last_pitch_angle * pitch_delta < 0.0f)
            pitch_delta = PIN(pitch_delta, -pitch_limit, pitch_limit);
        else
        {
            float scaled_limit = pitch_limit * urgency;
            pitch_delta = PIN(pitch_delta, -scaled_limit, scaled_limit);
        }
        pitch = actor->flying_turn_last_pitch_angle + pitch_delta;
        direction = *current_facing;
        float cosine = (float)cos(yaw);
        float sine = (float)sin(yaw);
        rotate_vector_about_axis(&direction, global_up3d, sine, cosine);
        real_vector3d axis;
        cross_product3d(&object->forward, &object->up, &axis);
        cosine = (float)cos(pitch);
        sine = (float)sin(pitch);
        rotate_vector_about_axis(&direction, &axis, sine, cosine);
    }
    else
    {
        yaw = 0.0f;
        pitch = 0.0f;
        direction = actor->facing_vector;
    }
    actor->flying_turn_current_yaw_angle = yaw;
    actor->flying_turn_current_pitch_angle = pitch;
    *output_facing = direction;
}


extern "C" {
// behavior_cover_navigate_to_cover_point
// actor_moving_nondirectional_flying_vector_avoidance
}

// @rdata 0x82022e1c
static const float k_nondirectional_flying_maximum_vertical = 0.5f;

// match: 0xc8d68: game_seconds_to_ticks_round with the product in a named local; the canonical one-expression
// form reorders the frame slots of avoidance and direction
static __forceinline long nondirectional_flying_seconds_to_ticks_round(float seconds)
{
    float ticks = seconds * (float)game_tick_rate();
    return (long)(ticks + 0.5f);
}



static __forceinline float nondirectional_flying_cosine(float angle)
{
    return (float)cos(angle);
}

// @address 0xc8d68 ?actor_move_calculate_nondirectional_flying_movement@@YA?AW4e_movement_result@@JJPBTreal_vector3d@@PAT2@1F@Z
e_movement_result actor_move_calculate_nondirectional_flying_movement(long actor_index, long unit_index, const real_vector3d *desired_movement_vector,
    real_vector3d *desired_facing_vector, real_vector3d *desired_throttle, short iteration_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    object_datum *object = (object_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, object->definition_index);
    bool facing_destination = true;
    short mode = _nondirectional_flying_movement_mode_none;
    bool last_step = false;
    e_movement_result result = _movement_ongoing;

    actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
    if (iteration_index == 0)
    {
        actor->flying_turn_last_yaw_angle = actor->flying_turn_current_yaw_angle;
        actor->flying_turn_last_pitch_angle = actor->flying_turn_current_pitch_angle;
        actor->flying_turn_last_throttle = actor->flying_turn_current_throttle;
    }
    if (actor->root_vehicle_index == NONE)
        actor->output_movement_type = actor_get_movement_type(actor_index);

    real_vector3d desired = actor->facing_vector;
    real_vector3d throttle = *global_zero_vector3d;
    real_vector3d avoidance = *global_zero_vector3d;
    real_point3d origin;
    object_get_origin(unit_index, &origin);
    real_vector3d direction = *desired_movement_vector;
    float distance = normalize3d(&direction);

    if (!properties)
    {
        actor->flying_turn_servo_to_target = false;
    }
    else if (!TEST_BIT(actor->flags, _actor_control_moving_bit))
    {
        real_vector3d linear_velocity;
        object_get_velocities(unit_index, &linear_velocity, NULL);
        actor->flying_turn_servo_to_target = false;
        actor->flying_turn_finished = true;
        if (magnitude_squared3d(&linear_velocity) < 0.4f * 0.4f)
        {
            float hover_throttle = 0.0f;
            float hover_urgency = 0.0f;
            real_vector3d hover_avoidance = *global_zero_vector3d;
            real_vector3d hover_direction = *global_down3d;
            actor_moving_nondirectional_flying_vector_avoidance(
                actor_index, unit_index, &hover_direction, &hover_direction, &hover_avoidance, &hover_throttle, &hover_urgency, false);

            long time = game_time_get();
            float phase_i = (float)(time % nondirectional_flying_seconds_to_ticks_round(7.0f)) / (float)nondirectional_flying_seconds_to_ticks_round(7.0f);
            float phase_j = (float)(time % nondirectional_flying_seconds_to_ticks_round(3.0f)) / (float)nondirectional_flying_seconds_to_ticks_round(3.0f);
            float clamped_urgency = PIN(hover_urgency, 0.0f, 0.9f);
            float hover_radius = (1.0f - clamped_urgency) * 2.0f;
            if (!actor->anchor_valid)
            {
                actor->anchor_valid = true;
                actor->anchor_point = origin;
            }
            real_vector3d to_hover_point;
            vector_from_points3d(&origin, &actor->anchor_point, &to_hover_point);
            float hover_distance = normalize3d(&to_hover_point);
            hover_distance = PIN(hover_distance, 0.0f, hover_radius);

            real_vector3d drift;
            drift.i = nondirectional_flying_cosine(phase_i * k_two_pi);
            drift.j = nondirectional_flying_cosine(phase_j * k_two_pi);
            drift.k = to_hover_point.k;
            normalize3d(&drift);
            scale_vector3d(&drift, 1.0f - hover_distance / hover_radius, &drift);
            scale_vector3d(&to_hover_point, hover_distance / hover_radius, &to_hover_point);
            add_vectors3d(&to_hover_point, &drift, &drift);
            normalize3d(&drift);
            actor_move_calculate_free(actor_index, true, &drift, &desired, &throttle);
            scale_vector3d(&throttle, 0.2f, &throttle);
            if (throttle.k < 0.2f)
                throttle.k = 0.0f;
        }
        stationary_steering_control(actor_index, unit_index, &actor->facing_vector, NULL, &desired);
    }
    else
    {
        actor->anchor_valid = false;
        bool next_step_valid;
        real_vector3d next_step_direction;
        if (actor_moving_vehicle_test_destination(actor_index, unit_index, &origin, distance, true, &last_step, &next_step_valid, &next_step_direction))
        {
            actor->flying_turn_servo_to_target = false;
            actor->flying_turn_finished = true;
            result = _movement_complete;
            stationary_steering_control(actor_index, unit_index, &actor->facing_vector, NULL, &desired);
        }
        else
        {
            actor_find_pathfinding_location(actor_index);

            real_point3d target;
            point_from_line3d(&origin, desired_movement_vector, 1.0f, &target);
            real_vector2d movement2d = desired_movement_vector->xy;
            float movement_length = normalize2d(&movement2d);
            real_vector2d facing2d = actor->facing_vector.xy;
            normalize2d(&facing2d);
            real_vector2d right2d = { -facing2d.j, facing2d.i };
            float half_deceleration_distance = properties->ai_decel_distance / 2.0;
            float radius = properties->ai_pathfinding_radius <= 0.0f ? object->bounding_sphere_radius : properties->ai_pathfinding_radius;
            float throttle_scale = 1.0f;
            float avoidance_urgency;

            if (actor->flying_turn_servo_to_target)
            {
                if (dot_product2d(&movement2d, &facing2d) < 0.99 ||
                    !actor->destination_orders.m_flags.test(_destination_keep_moving_bit) && movement_length < half_deceleration_distance)
                {
                    facing_destination = false;
                }
                else
                {
                    facing_destination = true;
                }
            }
            else
            {
                bool right_side = dot_product2d(&right2d, &desired_movement_vector->xy) > 0.0f;
                float turning_radius = properties->ai_turning_radius;
                real_point2d center;
                if (right_side)
                    point_from_line2d(&origin.xy, &right2d, turning_radius, &center);
                else
                    point_from_line2d(&origin.xy, &right2d, -turning_radius, &center);
                if (distance2d(&center, &target.xy) < turning_radius &&
                    (actor->flying_turn_movement_mode != _movement_mode_move_and_turn || !actor->destination_orders.m_flags.test(_destination_keep_moving_bit)))
                {
                    facing_destination = false;
                }
                else if (!actor->destination_orders.m_flags.test(_destination_keep_moving_bit) && movement_length < half_deceleration_distance)
                {
                    facing_destination = false;
                }
                else if (dot_product2d(&facing2d, &movement2d) > nondirectional_flying_cosine(properties->ai_behind_angle))
                {
                    facing_destination = true;
                }
                else
                {
                    facing_destination = false;
                }
            }

            desired = *desired_movement_vector;
            if (movement_length < properties->ai_sideslip_distance || !facing_destination ||
                actor->destination_orders.m_flags.test(_destination_desired_facing_valid_bit) || TEST_BIT(actor->flags, _actor_control_moving_forced_by_aiming_bit))
            {
                mode = _movement_mode_move_and_turn_independent;
                actor->flying_turn_finished = false;
                actor->flying_turn_servo_to_target = true;
                if (movement_length < radius)
                    desired = actor->facing_vector;
                actor_moving_nondirectional_flying_vector_avoidance(
                    actor_index, unit_index, &desired, desired_movement_vector, &avoidance, &throttle_scale, &avoidance_urgency, false);
            }
            else
            {
                bool avoided = actor_moving_nondirectional_flying_vector_avoidance(
                    actor_index, unit_index, &desired, desired_movement_vector, &avoidance, &throttle_scale, &avoidance_urgency, true);
                if (!avoided)
                {
                    mode = _movement_mode_move_and_turn_independent;
                    actor->flying_turn_finished = false;
                    actor->flying_turn_servo_to_target = true;
                }
                else
                {
                    mode = _movement_mode_move_and_turn;
                    actor->flying_turn_finished = false;
                    if (!actor->destination_orders.m_flags.test(_destination_keep_moving_bit) && movement_length < properties->ai_decel_distance)
                    {
                        desired.k *= 1.0f -
                            MIN((properties->ai_decel_distance - movement_length) /
                                    (properties->ai_decel_distance - half_deceleration_distance),
                                1.0f);
                    }
                    if (normalize3d(&desired) > 0.0f && fabs(desired.k) > k_nondirectional_flying_maximum_vertical)
                    {
                        float horizontal_scale = square_root(1.0f - k_nondirectional_flying_maximum_vertical * k_nondirectional_flying_maximum_vertical);
                        if (normalize2d(&desired.xy) > 0.0f)
                        {
                            scale_vector2d(&desired.xy, horizontal_scale, &desired.xy);
                            desired.k = PIN(desired.k, -k_nondirectional_flying_maximum_vertical, k_nondirectional_flying_maximum_vertical);
                        }
                    }
                }
                if (normalize3d(&desired) == 0.0f)
                    desired = actor->facing_vector;
            }

            float urgency = 0.0f;
            if (mode == _movement_mode_move_and_turn)
            {
                if (actor->scripted_turn_urgency != 0.0f)
                {
                    urgency = actor->scripted_turn_urgency;
                }
                else
                {
                    float movement_length_squared = movement_length * movement_length;
                    float deceleration_scale = 0.5f *
                        (((properties->ai_decel_distance / 2.0f) * (properties->ai_decel_distance / 2.0f)) /
                            MAX(movement_length_squared, 0.001f));
                    float facing_scale = 0.5f * (1.0f - MAX(dot_product2d(&movement2d, &facing2d), 0.0f));
                    urgency = 4.0f * deceleration_scale * facing_scale;
                }
                urgency = PIN(urgency, properties->min_urgency, 1.0f);
                urgency = MAX(urgency, avoidance_urgency);
            }
            else if (mode == _movement_mode_stop_and_turn)
            {
                urgency = 1.0f;
            }

            real_vector3d steering_direction = desired;
            if (mode == _movement_mode_move_and_turn_independent)
                stationary_steering_control(actor_index, unit_index, &actor->facing_vector, &desired, &desired);
            else
                steering_control(actor_index, unit_index, &desired, urgency, &actor->facing_vector, &desired);
            actor->flying_turn_urgency = urgency;

            if (mode == _movement_mode_stop_and_turn)
            {
                actor->flying_turn_servo_to_target = true;
            }
            else
            {
                float speed = properties->ai_max_throttle;
                real_vector2d steering_direction2d = steering_direction.xy;
                normalize2d(&steering_direction2d);
                speed *= actor_moving_vehicle_desired_speed(actor_index, unit_index, &origin.xy, &movement2d,
                    &steering_direction2d, &facing2d, NULL, distance, mode != _movement_mode_move_and_turn);
                actor_move_calculate_free(actor_index, true, &direction, &desired, &throttle);
                if (mode == _movement_mode_move_and_turn)
                {
                    actor->flying_turn_servo_to_target = false;
                    if (!TEST_BIT(properties->flags, _character_vehicle_throttle_to_target))
                    {
                        throttle.i = 1.0f;
                        throttle.j = 0.0f;
                        if (movement_length < properties->ai_decel_distance)
                            throttle.k *= MIN((properties->ai_decel_distance - movement_length) /
                                    (properties->ai_decel_distance - half_deceleration_distance),
                                1.0f);
                        else
                            throttle.k = 0.0f;
                    }
                }
                speed = speed > throttle_scale ? throttle_scale : speed;
                scale_vector3d(&throttle, speed, &throttle);

                if (properties->theoretical_max_speed > 0.0f)
                {
                    real_vector3d forward, left, up;
                    real_vector3d_build_axes_from_vectors(&desired, global_up3d, &forward, &left, &up);
                    real_vector3d speed_error;
                    speed_error.i = dot_product3d(&object->translational_velocity, &desired);
                    speed_error.j = dot_product3d(&object->translational_velocity, &left);
                    speed_error.k = dot_product3d(&object->translational_velocity, &up);
                    speed_error.i = throttle.i - speed_error.i / properties->theoretical_max_speed;
                    speed_error.j = throttle.j - speed_error.j / properties->theoretical_max_speed;
                    speed_error.k = throttle.k - speed_error.k / properties->theoretical_max_speed;
                    throttle.i += square_root(fabsf(speed_error.i)) * (float)(speed_error.i < 0.0f ? -1 : 1) * properties->throttle_error_scale;
                    throttle.j += square_root(fabsf(speed_error.j)) * (float)(speed_error.j < 0.0f ? -1 : 1) * properties->throttle_error_scale;
                    throttle.k += square_root(fabsf(speed_error.k)) * (float)(speed_error.k < 0.0f ? -1 : 1) * properties->throttle_error_scale;
                }

                real_vector3d previous_throttle;
                scale_vector3d(&actor->flying_turn_last_throttle, properties->throttle_blending, &previous_throttle);
                add_vectors3d(&throttle, &avoidance, &throttle);
                scale_vector3d(&throttle, 1.0f - properties->throttle_blending, &throttle);
                add_vectors3d(&throttle, &previous_throttle, &throttle);
                throttle.i = PIN(throttle.i, -1.0f, 1.0f);
                throttle.j = PIN(throttle.j, -1.0f, 1.0f);
                throttle.k = PIN(throttle.k, -1.0f, 1.0f);
            }

            if (actor->smart_boost && TEST_BIT(actor->flags, _actor_control_moving_bit) && !motor_animation_busy(unit_index) && distance > 0.0f &&
                (mode == _movement_mode_move_and_turn || mode == _movement_mode_move_and_turn_independent))
            {
                real_vector3d unit_velocity;
                object_get_velocities(actor->unit_index, &unit_velocity, NULL);
                if (normalize3d(&unit_velocity) > 0.0f && dot_product3d(&direction, &unit_velocity) > 0.85f)
                    actor_unit_control_boost(actor_index, true);
            }
            actor->flying_turn_movement_mode = mode;
        }
    }

    if (result == _movement_complete && !last_step && actor->destination_orders.m_destination_type == 3 && actor->destination_orders.m_flags.test(_destination_perch_bit))
        actor->destination_orders.m_flags.set(_destination_hit_waypoint_bit, true);
    actor->stationary_crouch = false;
    actor->moving_crouch = false;
    actor->flying_turn_current_throttle = throttle;
    *desired_facing_vector = desired;
    *desired_throttle = throttle;
    return result;
}
