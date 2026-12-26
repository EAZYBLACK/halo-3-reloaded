#include "memory/data.h"
// ailibxbox/actor_moving_vehicle_directional_ground.obj: from the records 0x56af20 0x56b020 0x56b5c8 0x56c178
// @flags /TP /O2 /fp:fast
#include "objects/object_header.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "math/rotate_vector2d.h"
#include "ai/actor_datum.h"
#include "units/unit_types.h"
#include "game/game_types.h"
// @address 0x584d18 ?rate_turn@@YAXJJPAUcharacter_vehicle_properties@@PAUturn_info@@MPATreal_point2d@@PATreal_vector2d@@M3@Z
#include <math.h>
#include "ai/ai_reference_frame.h"
#include "ai/path_obstacles.h"
#include "ai/actor_moving_vehicle_directional_ground.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/sector.h"
#include "game/game_allegiance.h"
#include "ai/actor_moving_types.h"

#include "ai/pathfinding_collision.h"
#include "ai/path_obstacle_types.h"
#include "ai/special_movement_types.h"
#include "memory/tls_slot_aliases.h"

struct character_vehicle_properties;

void rate_turn(long actor_index, long unit_index, character_vehicle_properties *vehicle_properties, turn_info *turn, float f1,
  real_point2d *center, real_vector2d *forward, float forward_speed, real_vector2d *desired_alignment)
{
  bool backwards = turn->angle < 0.0f;
  bool moving = forward_speed > 0.0f;
  float rating = 10.0f;
  if ((backwards || turn->rev) && moving)
  {
    float scaled_speed = forward_speed * (1.0f / 15.0f);
    rating = rating / (1.0f + 0.5f * scaled_speed);
  }
  if (backwards ^ turn->rev)
    rating = rating / (1.0f + f1 * 0.1f);
  if (turn->rev)
    rating *= 0.8f;
  rating = rating / (1.0f + (float)fabs(turn->angle) * 0.1f);
  if (desired_alignment)
  {
    rating *= 3.0f + dot_product2d(&turn->expected_facing, desired_alignment);
    rating *= 0.25f;
  }
  turn->rating = rating;
}

// @rdata 0x8202496c
static const float directional_ground_normal_epsilon = 0.0001f;
static __forceinline float directional_ground_normalize(real_vector2d *vector)
{
    float length = magnitude2d(vector);
    if (!(fabs(length) < directional_ground_normal_epsilon)) {
        scale_vector2d(vector, 1.0f / length, vector);
    } else {
        length = 0.0f;
    }
    return length;
}
static __forceinline float directional_ground_arccosine(float cosine)
{
    return (float)acos((double)PIN(cosine, -1.0f, 1.0f));
}
// @address 0x584e18 ?generate_turns@@YAFJJPAUcharacter_vehicle_properties@@PATreal_point3d@@PATreal_vector2d@@22MPBTreal_vector3d@@PAUturn_info@@F@Z
short generate_turns(long actor_index, long unit_index, character_vehicle_properties *vehicle_properties,
    real_point3d *position, real_vector2d *facing, real_vector2d *left_vector, real_vector2d *desired_alignment,
    float turning_radius, const real_vector3d *desired_movement_vector, turn_info *turns, short max_turn_count)
{
    object_datum *object = (object_datum *)object_get_and_verify_type(unit_index, _object_mask_unit);
    short turn_count = 0;
    real_point2d target;
    point_from_line2d(&position->xy, &desired_movement_vector->xy, 1.0f, &target);
    real_vector2d movement_direction = { desired_movement_vector->i, desired_movement_vector->j };
    directional_ground_normalize(&movement_direction);
    BLAM_ASSUME(max_turn_count >= 8);
    real_point2d centers[2];
    point_from_line2d(&position->xy, left_vector, -turning_radius, &centers[0]);
    point_from_line2d(&position->xy, left_vector, turning_radius, &centers[1]);
    bool moving_forward = dot_product2d(facing, &movement_direction) >= 0.0f;
    float speed = dot_product2d(&object->translational_velocity.xy, facing);
    for (short side = 0; side < 2; ++side) {
        float distance = distance2d(&centers[side], &target);
        bool left = side == 1;
        if (distance < vehicle_properties->ai_inner_turning_radius) {
            turns[turn_count].angle = 1.5707963705062866f;
            if (!left)
                rotate_vector2d(facing, (float)sin(-1.5707963705062866f),
                    (float)cos(1.5707963705062866f), &turns[turn_count].expected_facing);
            else
                rotate_vector2d(facing, (float)sin(1.5707963705062866f),
                    (float)cos(1.5707963705062866f), &turns[turn_count].expected_facing);
            turns[turn_count].left = left;
            turns[turn_count].rev = false;
            turns[turn_count].rating = 1.0f;
            turns[turn_count].turn_index = turn_count;
            ++turn_count;
            turns[turn_count].angle = -1.5707963705062866f;
            if (!left)
                rotate_vector2d(facing, (float)sin(1.5707963705062866f),
                    (float)cos(-1.5707963705062866f), &turns[turn_count].expected_facing);
            else
                rotate_vector2d(facing, (float)sin(-1.5707963705062866f),
                    (float)cos(-1.5707963705062866f), &turns[turn_count].expected_facing);
            turns[turn_count].left = left;
            turns[turn_count].rev = false;
            turns[turn_count].rating = 1.0f;
            turns[turn_count].turn_index = turn_count;
            ++turn_count;
        } else {
            short tangent_count = 2;
            real_vector2d toward_target;
            vector_from_points2d(&centers[side], &target, &toward_target);
            directional_ground_normalize(&toward_target);
            float tangent_offset;
            if (turning_radius >= distance) {
                tangent_count = 1;
                tangent_offset = 0.0f;
            } else {
                tangent_offset = directional_ground_arccosine(turning_radius / distance);
            }
            float target_cosine = dot_product2d(left_vector, &toward_target);
            target_cosine = PIN(target_cosine, -1.0f, 1.0f);
            float angle = directional_ground_arccosine(target_cosine);
            if (left) {
                if (moving_forward)
                    angle = 3.1415927410125732f - angle;
                else
                    angle += 3.1415927410125732f;
            } else if (!moving_forward) {
                angle = 6.2831854820251465f - angle;
            }
            angle = PIN(angle, 0.0f, 6.2831854820251465f);
            float tangent_angle[2];
            tangent_angle[0] = angle + tangent_offset;
            if (tangent_angle[0] > 6.284185409545898f)
                tangent_angle[0] -= 6.2831854820251465f;
            tangent_angle[1] = angle - tangent_offset;
            if (tangent_angle[1] < -0.0010000000474974513f)
                tangent_angle[1] += 6.2831854820251465f;
            for (short tangent = 0; tangent < tangent_count; ++tangent) {
                if (!(tangent_angle[tangent] >= 0.0f))
                    tangent_angle[tangent] = 0.0f;
                float complement = tangent_angle[tangent] - 6.2831854820251465f;
                float rotation_angle = left ? complement : -complement;
                real_vector2d direction;
                rotate_vector2d(facing, (float)sin(rotation_angle), (float)cos(rotation_angle), &direction);
                bool points_forward = dot_product2d(&direction, &movement_direction) > 0.0f;
                turns[turn_count].angle = tangent_angle[tangent];
                turns[turn_count].left = left;
                turns[turn_count].rev = !points_forward;
                turns[turn_count].expected_facing = direction;
                turns[turn_count].turn_index = turn_count;
                rate_turn(actor_index, unit_index, vehicle_properties, &turns[turn_count], distance, &centers[side], facing, speed, desired_alignment);
                ++turn_count;
                turns[turn_count].angle = complement;
                turns[turn_count].left = left;
                turns[turn_count].rev = points_forward;
                turns[turn_count].expected_facing = direction;
                turns[turn_count].turn_index = turn_count;
                rate_turn(actor_index, unit_index, vehicle_properties, &turns[turn_count], distance, &centers[side], facing, speed, desired_alignment);
                ++turn_count;
            }
        }
    }
    return turn_count;
}

static __forceinline bool directional_ground_sector_valid(c_sector_ref sector)
{
    return sector.m_bsp_index != -1 || sector.sector_index != 0xffff;
}
static __forceinline float directional_ground_dot_product3d(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + (a->j * b->j + a->k * b->k);
}
// @rdata 0x82022728
static const float directional_ground_side_test_fraction = 0.7f;
// @rdata 0x8202979c
static const float directional_ground_quarter_turn = 0.7853982f;
// @rdata 0x820346a8
static const float directional_ground_minimum_rating_scale = 0.33f;
// @rdata 0x8202256c
static const float directional_ground_short_side_fraction = 0.8f;

// @address 0x5853c0 ?test_turn@@YA_NJPAUturn_info@@PAUunit_datum@@PAUcharacter_vehicle_properties@@PATreal_point3d@@PATreal_vector3d@@4MPAUobstacles@@@Z
bool test_turn(long actor_index, turn_info *turn, unit_datum *unit, character_vehicle_properties *vehicle_properties,
    real_point3d *position, real_vector3d *facing, real_vector3d *left_vector, float turning_radius, obstacles *obstacles)
{
    bool result = true;
    // match: 0x5853c0: the raw TLS slot, not tls_actor_data(); the inline getter swaps r10/r11 here (probe 2026-11-14)
    actor_datum *actor = &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
    bool left_blocked = false;
    bool center_blocked = false;
    bool right_blocked = false;
    bool blocked = false;
    bool facing_destination = false;
    if (!actor->override_movement_direction) {
        real_point2d center;
        if (turn->left)
            point_from_line2d(&position->xy, &left_vector->xy, turning_radius, &center);
        else
        {
            float negative_radius = -turning_radius;
            point_from_line2d(&position->xy, &left_vector->xy, negative_radius, &center);
        }
        float pathfinding_radius = vehicle_properties->ai_pathfinding_radius;
        actor_find_pathfinding_location(actor_index);
        const real_point3d *point = &actor->pathfinding_point.m_point;
        real_vector3d local_right_vector;
        ai_reference_frame_inverse_transform_vector(actor->pathfinding_point.m_reference_frame, left_vector, &local_right_vector);
        const real_vector3d *local_right = &local_right_vector;
        BLAM_ASSUME_VALID_REAL(local_right_vector.j);
        real_point2d local_center;
        if (turn->left)
            point_from_line2d(&point->xy, &local_right->xy, turning_radius, &local_center);
        else
            point_from_line2d(&point->xy, &local_right->xy, -turning_radius, &local_center);
        real_vector3d local_left;
        scale_vector3d(local_right, -1.0f, &local_left);
        float destination_distance_squared;
        real_vector3d destination_direction;
        if (actor_path_find_jump(actor_index, &destination_distance_squared, &destination_direction))
            facing_destination = destination_distance_squared < vehicle_properties->ai_decel_distance * vehicle_properties->ai_decel_distance;
        c_sector_ref sector = actor->sector_ref;
        path_collision_result right_result;
        path_collision_result left_result;
        c_sector_ref right_sector;
        c_sector_ref left_sector;
        if (directional_ground_sector_valid(sector)) {
            pathfinding_test_vector(point, sector, g_sector_none, local_right, pathfinding_radius * directional_ground_side_test_fraction, NULL, &right_result);
            right_sector = right_result.sector_ref;
            pathfinding_test_vector(point, sector, g_sector_none, &local_left, pathfinding_radius * directional_ground_side_test_fraction, NULL, &left_result);
            left_sector = left_result.sector_ref;
        } else {
            return true;
        }

        real_vector2d right_offset;
        real_vector2d left_offset;
        real_vector2d center_offset;
        float right_distance;
        float left_distance;
        if (turn->left) {
            right_distance = turning_radius - right_result.t;
            left_distance = turning_radius + left_result.t;
            scale_vector2d(&local_right->xy, -right_distance, &right_offset);
            scale_vector2d(&local_right->xy, -left_distance, &left_offset);
            scale_vector2d(&local_right->xy, -turning_radius, &center_offset);
        } else {
            right_distance = turning_radius + right_result.t;
            left_distance = turning_radius - left_result.t;
            scale_vector2d(&local_right->xy, right_distance, &right_offset);
            scale_vector2d(&local_right->xy, left_distance, &left_offset);
            scale_vector2d(&local_right->xy, turning_radius, &center_offset);
        }
        real_point3d center_point = *point;
        real_point3d right_point;
        point_from_line2d(&point->xy, &local_right->xy, right_result.t, &right_point.xy);
        right_point.z = point->z;
        real_point3d left_point;
        point_from_line2d(&point->xy, &local_right->xy, -left_result.t, &left_point.xy);
        left_point.z = point->z;

        float turn_steps = ceil(fabs(turn->angle) / 0.7853982f);
        short step_count = (short)turn_steps;
        for (short step = 1; step <= step_count; step++) {
            float angle;
            if (turn->angle < 0.0f)
                angle = (float)(-step) * 0.7853982f;
            else
                angle = (float)step * 0.7853982f;
            if (step == step_count)
                angle = turn->angle;
            if (!turn->left)
                angle *= -1.0f;
            float sine = (float)sin(angle);
            float cosine = (float)cos(angle);
            union point_with_direction {
                real_point3d point;
                struct { real_vector2d direction; float z; };
            };
            point_with_direction new_right;
            point_with_direction new_center;
            point_with_direction new_left;
            if (!right_blocked) {
                rotate_vector2d(&right_offset, sine, cosine, &new_right.direction);
                point_from_line2d(&local_center, &new_right.direction, 1.0f, &new_right.point.xy);
                new_right.point.z = point->z;
            }
            rotate_vector2d(&center_offset, sine, cosine, &new_center.direction);
            point_from_line2d(&local_center, &new_center.direction, 1.0f, &new_center.point.xy);
            new_center.point.z = point->z;
            if (!left_blocked) {
                rotate_vector2d(&left_offset, sine, cosine, &new_left.direction);
                point_from_line2d(&local_center, &new_left.direction, 1.0f, &new_left.point.xy);
                new_left.point.z = point->z;
            }
            real_vector3d direction;
            vector_from_points3d(&center_point, &new_center.point, &direction);
            float center_length = normalize3d(&direction) + pathfinding_radius;
            if (facing_destination && directional_ground_dot_product3d(&direction, &destination_direction) > 0.70710677f)
                break;
            if (!right_blocked) {
                float right_travel = distance3d(&new_right.point, &right_point);
                float right_length = right_travel + pathfinding_radius;
                right_blocked = pathfinding_test_vector(&right_point, right_sector, g_sector_none, &direction, right_length, NULL, &right_result);
                if (!right_blocked) {
                    pathfinding_test_vector(&right_point, right_sector, g_sector_none, &direction, right_length - pathfinding_radius, NULL, &right_result);
                    right_sector = right_result.sector_ref;
                } else {
                    turn->rating *= (1.0f - directional_ground_minimum_rating_scale) * (float)(step - 1) / (float)step_count +
                        directional_ground_minimum_rating_scale;
                    result = false;
                    if (step == 1 && right_result.t < pathfinding_radius * directional_ground_short_side_fraction)
                        blocked = true;
                }
            }
            path_collision_result center_result;
            center_blocked = pathfinding_test_vector(&center_point, sector, g_sector_none, &direction, center_length, NULL, &center_result);
            if (!center_blocked) {
                pathfinding_test_vector(&center_point, sector, g_sector_none, &direction, center_length - pathfinding_radius, NULL, &center_result);
                sector = center_result.sector_ref;
            }
            if (!left_blocked) {
                float left_length = distance3d(&new_left.point, &left_point) + pathfinding_radius;
                left_blocked = pathfinding_test_vector(&left_point, left_sector, g_sector_none, &direction, left_length, NULL, &left_result);
                if (!left_blocked) {
                    pathfinding_test_vector(&left_point, left_sector, g_sector_none, &direction, left_length - pathfinding_radius, NULL, &left_result);
                    left_sector = left_result.sector_ref;
                } else {
                    turn->rating *= (1.0f - directional_ground_minimum_rating_scale) * (float)(step - 1) / (float)step_count +
                        directional_ground_minimum_rating_scale;
                    result = false;
                    if (step == 1 && left_result.t < pathfinding_radius * directional_ground_short_side_fraction)
                        blocked = true;
                }
            }
            if (blocked || center_blocked || (right_blocked && left_blocked)) {
                turn->angle = turn->left ? angle : -angle;
                turn->rating *= (float)(step - 1) / (float)step_count;
                result = false;
                // match: 0x5853c0: forward skip keeps one angle/rating store pair; break+recheck duplicates them, shifting frame/register colors (436w).
                goto finished;
            }
            center_point = new_center.point;
            right_point = new_right.point;
            left_point = new_left.point;
        }

        if (obstacles) {
            short best_index = NONE;
            float best_penetration = 0.0f;
            for (short obstacle_index = 0; obstacle_index < obstacles->disc_count; obstacle_index++) {
                const obstacle_disc *disc = &obstacles->discs[obstacle_index];
                object_datum *object = object_get(disc->object_index);
                if (object->object_identifier.get_type() == _object_type_biped) {
                    unit_datum *obstacle_unit = (unit_datum *)object;
                    if (obstacle_unit->unit.actor_index != NONE) {
                        actor_datum *obstacle_actor = datum_get<actor_datum>(tls_actor_data(), obstacle_unit->unit.actor_index);
                        if (game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)obstacle_actor->team_index))
                            continue;
                    }
                }
                float distance = distance2d(&disc->center, &center);
                float maximum_distance = disc->radius + turning_radius + pathfinding_radius;
                float minimum_distance = turning_radius - pathfinding_radius - disc->radius;
                if (distance < maximum_distance && distance > minimum_distance) {
                    real_vector2d obstacle_direction;
                    vector_from_points2d(&center, &disc->center, &obstacle_direction);
                    directional_ground_normalize(&obstacle_direction);
                    bool in_front = dot_product2d(&obstacle_direction, &facing->xy) >= 0.0f;
                    float obstacle_cosine = dot_product2d(&obstacle_direction, &left_vector->xy);
                    obstacle_cosine = (float)(obstacle_cosine > 1.0 ? 1.0 : (obstacle_cosine < -1.0 ? -1.0 : obstacle_cosine));
                    float obstacle_angle = directional_ground_arccosine(obstacle_cosine);
                    if (turn->left) {
                        if (in_front)
                            obstacle_angle = 3.1415927f - obstacle_angle;
                        else
                            obstacle_angle = 3.1415927f + obstacle_angle;
                    } else if (!in_front) {
                        obstacle_angle = 6.2831855f - obstacle_angle;
                    }
                    bool intersects = false;
                    if (turn->angle > 0.0)
                        intersects = turn->angle > obstacle_angle;
                    else
                        intersects = turn->angle + 6.2831855f < obstacle_angle;
                    float penetration = 0.0f;
                    if (intersects) {
                        if (distance < turning_radius)
                            penetration = distance - minimum_distance;
                        else
                            penetration = maximum_distance - distance;
                    } else {
                        real_vector2d end_offset;
                        real_point2d end_point;
                        if (turn->left)
                            rotate_vector2d(&left_vector->xy,
                                (float)sin(3.1415927f + turn->angle), (float)cos(3.1415927f + turn->angle),
                                &end_offset);
                        else
                            rotate_vector2d(&left_vector->xy, (float)sin(-turn->angle),
                                (float)cos(-turn->angle), &end_offset);
                        scale_vector2d(&end_offset, turning_radius, &end_offset);
                        point_from_line2d(&center, &end_offset, 1.0f, &end_point);
                        penetration = disc->radius + pathfinding_radius - distance2d(&disc->center, &end_point);
                        if (penetration > 0.0f)
                            intersects = true;
                    }
                    if (intersects) {
                        float penetration_fraction = penetration / pathfinding_radius;
                        if (best_index == NONE || best_penetration < penetration_fraction) {
                            best_index = obstacle_index;
                            best_penetration = penetration_fraction;
                        }
                    }
                }
            }
            if (best_index != NONE) {
                result = false;
                if (best_penetration > 1.0)
                    turn->rating = 0.0f;
                else
                    turn->rating *= 1.0f - best_penetration;
            }
        }
finished:
        return result;
    }
    return true;
}

static __forceinline void directional_ground_obstacles_new(obstacles *list)
{
    list->obstacle_count = 0;
    list->disc_count = 0;
    list->disc_optional_count = 0;
    list->high_threshold_disc_count = 0;
    list->medium_threshold_disc_count = 0;
}

// @rdata 0x82039de0
static const float directional_ground_default_maximum_speed = 6.0f;
// @rdata 0x82021d2c
static const float directional_ground_default_error_scale = 4.02f;
// @rdata 0x82022894
static const float directional_ground_minimum_steering_scale = 0.05f;
// @rdata 0x82022e1c
static const float directional_ground_half = 0.5f;
// @rdata 0x82024334
static const float directional_ground_two = 2.0f;


// @address 0x585f70
e_movement_result actor_move_calculate_directional_ground_movement(long actor_index, long unit_index,
    const real_vector3d *desired_movement_vector, real_vector3d *desired_facing_vector, real_vector3d *desired_throttle, short iteration_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    unit_datum *unit = (unit_datum *)object_get(unit_index);
    character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, unit->object.definition_index);
    obstacles *obstacle_list = 0;
    bool next_step_valid = false;
    bool update_turn = false;
    bool movement_valid = true;
    bool last_step = false;
    e_movement_result result = _movement_ongoing;
    const real_vector2d *turn_direction = 0;
    float throttle_delta = 0.0f;
    if (iteration_index == 0)
    {
        actor->turn.last_throttle = actor->turn.current_throttle;
        actor->turn.last_yaw_angle = actor->turn.current_yaw_angle;
    }
    actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
    real_vector3d forward = actor->facing_vector;
    forward.k = 0.0f;
    normalize3d(&forward);
    float facing_angle = signed_angle_between_vectors2d(global_forward2d, &forward.xy);
    // match: 0x585f70: zero-bit rotate preserves 32-bit GPR value
    if (!TEST_BIT((long)_rotl((unsigned long)actor->flags, 0), _actor_control_moving_bit) || !properties)
    {
        actor->turn.current_throttle = 0.0f;
        actor->turn.valid = false;
    }
    else
    {
        real_point3d position;
        object_get_origin(unit_index, &position);
        actor_path *path = &actor->path;
        real_vector3d direction = *desired_movement_vector;
        direction.k = 0.0f;
        float distance = normalize3d(&direction);
        float radius = properties->ai_turning_radius;
        actor_find_pathfinding_location(actor_index);
        real_point3d destination;
        point_from_line3d(&position, &unit->object.translational_velocity, properties->ai_skid_scale, &destination);
        real_vector3d next_direction;
        if (actor_moving_vehicle_test_destination(actor_index, unit_index, &destination, distance, false, &last_step, &next_step_valid, &next_direction))
        {
            result = _movement_complete;
        }
        else
        {
            if (next_step_valid)
            {
                next_direction.k = 0.0f;
                if (normalize3d(&next_direction) == 0.0f)
                    next_step_valid = false;
            }
            real_vector3d right;
            right.i = -forward.j;
            right.j = forward.i;
            right.k = 0.0f;
            obstacles obstacle_storage;
            obstacle_list = &obstacle_storage;
            if (actor->ignore_obstacles)
                obstacle_list = 0;
            else
            {
                special_movement special;
                actor_special_movement_new(actor_index, &special);
                directional_ground_obstacles_new(&obstacle_storage);
                obstacles_get_discs_in_sphere(actor_index, FLAG(_obstacle_ignore_bit) | FLAG(_obstacle_decelerate_bit), 2, true, &special, &obstacle_storage, 0, &position, 0,
                    radius * 3.0f, &direction, 0, unit_index, NONE);
                obstacles_recompute(&obstacle_storage, properties->ai_pathfinding_radius);
            }
            turn_info *state = &actor->turn;
            if (actor->pathfinding_timeslice)
                update_turn = true;
            else if (!state->valid)
                update_turn = true;
            else
            {
                float alignment = dot_product2d(&state->expected_facing, &forward.xy);
                if (alignment > 0.0f)
                {
                    if (alignment > 0.93f)
                        update_turn = true;
                    else
                    {
                        turn_direction = &state->expected_facing;
                        bool left = dot_product2d(turn_direction, &right.xy) > 0.0f;
                        update_turn = (state->left && ((state->angle > 0.0f && !left) || (state->angle < 0.0f && left))) ||
                            (!state->left && ((state->angle > 0.0f && left) || (state->angle < 0.0f && !left)));
                    }
                }
            }
            if (update_turn)
            {
                turn_info turns[8];
                short turn_count = generate_turns(actor_index, unit_index, properties, &position,
                    &forward.xy, &right.xy, next_step_valid ? &next_direction.xy : 0,
                    radius, desired_movement_vector, turns, 8);
                if (fabs(state->angle) > 0.1f)
                    turns[state->turn_index].rating *= 1.1f;
                short tested = 0;
                short best_turn;
                short first_turn = NONE;
                movement_valid = false;
                while (!movement_valid)
                {
                    float best_rating = 0.0f;
                    best_turn = NONE;
                    for (short turn_index = 0; turn_index < turn_count; ++turn_index)
                    {
                        if (turns[turn_index].rating > best_rating)
                        {
                            best_rating = turns[turn_index].rating;
                            best_turn = turn_index;
                        }
                    }
                    if (best_turn == NONE)
                        break;
                    if (first_turn == NONE)
                        first_turn = best_turn;
                    if (TEST_BIT(tested, best_turn))
                    {
                        if (turns[best_turn].rating <= 0.0f)
                            break;
                        movement_valid = true;
                    }
                    const unsigned long &turn_clear = test_turn(
                        actor_index, &turns[best_turn], unit, properties, &position, &forward, &right, radius, obstacle_list);
                    if (turn_clear)
                        movement_valid = true;
                    else
                        tested |= FLAG(best_turn);
                }
                if (!movement_valid)
                    best_turn = first_turn;
                if (best_turn != NONE)
                {
                    state->left = turns[best_turn].left;
                    state->rev = turns[best_turn].rev;
                    state->angle = turns[best_turn].angle;
                    state->rating = turns[best_turn].rating;
                    state->expected_facing = turns[best_turn].expected_facing;
                    state->turn_index = turns[best_turn].turn_index;
                    state->valid = true;
                }
            }
            else
            {
                float angle_delta = facing_angle - actor->turn.world_orientation;
                if (state->left)
                    state->angle -= angle_delta;
                else
                    state->angle += angle_delta;
            }
            if (movement_valid)
            {
                float round_angle = 0.0f;
                if (next_step_valid && state->angle > 0.0f && !state->rev)
                    round_angle = actor_moving_vehicle_round_turn(actor_index, unit_index, !last_step,
                        &position.xy, &path->steps[path->step_index].point.m_point.xy,
                        &next_direction.xy, obstacle_list);
                float angle = state->left ? state->angle : -state->angle;
                float scale = 0.0f;
                if (actor->combat_status > _actor_combat_status_active)
                    scale = 1.0f;
                else
                {
                    float stopping_scale = properties->ai_decel_distance / (MAX(distance, 0.001f) * directional_ground_two) * directional_ground_half;
                    float turn_scale = (1.0f - MAX(dot_product2d(&state->expected_facing, &forward.xy), 0.0f)) * directional_ground_half;
                    scale = MAX(stopping_scale, turn_scale);
                    scale *= directional_ground_two;
                    scale = properties->min_urgency + (1.0f - properties->min_urgency) * scale;
                    scale = PIN(scale, directional_ground_minimum_steering_scale, 1.0f);
                }
                actor->turn.last_urgency = scale;
                steering_control2d(actor_index, unit_index, &forward, angle, round_angle, scale,
                    actor->turn.last_yaw_angle, &actor->turn.current_yaw_angle, desired_facing_vector);
                float speed = 1.0f;
                if (state->angle >= 0.0f)
                    speed = actor_moving_vehicle_desired_speed(actor_index, unit_index, &position.xy,
                        &direction.xy, &desired_facing_vector->xy, &forward.xy,
                        next_step_valid ? &next_direction.xy : 0, distance, false);
                else
                    speed *= -1.0f;
                float forward_speed = directional_ground_dot_product3d(&unit->object.translational_velocity, &forward);
                float maximum_speed;
                float error_scale;
                if (properties->theoretical_max_speed > 0.0f)
                {
                    error_scale = properties->throttle_error_scale;
                    maximum_speed = properties->theoretical_max_speed;
                }
                else
                {
                    error_scale = directional_ground_default_error_scale;
                    maximum_speed = directional_ground_default_maximum_speed;
                }
                float throttle = speed + (speed - (forward_speed / maximum_speed > 1.0f ? 1.0f : forward_speed / maximum_speed)) * error_scale;
                if (throttle > 0.0f)
                {
                    if (properties->ai_acceleration_scale > 0.0f)
                    {
                        throttle_delta = throttle - actor->turn.last_throttle;
                        throttle_delta = MIN(throttle_delta, properties->ai_acceleration_scale);
                        throttle = actor->turn.last_throttle + throttle_delta;
                    }
                }
                actor->turn.current_throttle = MAX(throttle, 0.0f);
                float throttle_maximum = properties->ai_max_throttle;
                if (actor->throttle_vehicle_speed &&
                    actor->throttle_vehicle_desired != 0.0f)
                    throttle_maximum = actor->throttle_vehicle_desired;
                desired_throttle->i = throttle;
                if (throttle > throttle_maximum)
                    throttle = throttle_maximum;
                else if (throttle < -throttle_maximum)
                    throttle = -throttle_maximum;
                desired_throttle->i = throttle;
                if (throttle > 1.0f)
                    throttle = 1.0f;
                else if (throttle < -1.0f)
                    throttle = -1.0f;
                desired_throttle->i = throttle;
            }
            else
            {
                actor->flags &= ~FLAG(_actor_control_moving_bit);
                actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
                result = _movement_failed;
            }
        }
    }
    actor->turn.world_orientation = facing_angle;
    return result;
}
