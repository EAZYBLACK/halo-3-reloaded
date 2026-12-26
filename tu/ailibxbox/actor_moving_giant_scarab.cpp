// ailibxbox/actor_moving_giant_scarab.obj: from the records 0x56e2b8 0x56e488 0xc6b00
// @flags /TP /O2 /Oc

#include "ai/pathfinding_collision.h"
#include "memory/data.h"
#include "ai/actor_behavior_state.h"
#include "ai/ai_direction_mode_types.h"
#include "cseries/cseries.h"
#include "math/real_math.h"
#include "math/matrix_math.h"
#include "memory/tls_globals.h"
#include "ai/sector_ref.h"
#include "tag_files/tag_types.h"
#include <math.h>
#include "objects/objects.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/sector.h"
#include "ai/actors.h"
#include "ai/actor_moving.h"
#include "cache/cache_files.h"

#include "ai/ai_direction.h"
#include "ai/path_obstacle_types.h"
#include "ai/path_types.h"
#include "ai/actor_moving_types.h"
#include "ai/actor_datum.h"
#include "ai/pathfinding_pill_result.h"
#include "objects/object_header.h"
#include "units/unit_types.h"

#include "ai/character_scarab_properties.h"
#include "units/bipeds.h"

static __forceinline float scarab_cosine(float angle)
{
    return (float)cos((double)angle);
}
static __forceinline float scarab_sine(float angle)
{
    return (float)sin((double)angle);
}
static __forceinline void scarab_rotate_vector_about_axis(real_vector3d *vector, const real_vector3d *axis, float sine, float cosine)
{
    float scale = (axis->i * vector->i + axis->j * vector->j + axis->k * vector->k) * (1.0f - cosine);
    float cross_i = vector->j * axis->k - vector->k * axis->j;
    float cross_j = vector->k * axis->i - vector->i * axis->k;
    float cross_k = vector->i * axis->j - vector->j * axis->i;
    vector->i = axis->i * scale + vector->i * cosine - cross_i * sine;
    vector->j = axis->j * scale + vector->j * cosine - cross_j * sine;
    vector->k = axis->k * scale + vector->k * cosine - cross_k * sine;
}

// @address 0x5880b8 ?steering_control@@YAXJJMPATreal_vector2d@@PATreal_vector3d@@1@Z
void steering_control(long actor_index, long unit_index, float angle_bonus, real_vector2d *current_facing_vector, real_vector3d *desired_facing_vector, real_vector3d *output_facing_vector)
{
    (void)angle_bonus;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    unit_datum *object = (unit_datum *)object_header_get(unit_index)->datum;
    character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, object->object.definition_index);
    float angle = signed_angle_between_vectors2d(current_facing_vector, &desired_facing_vector->xy);
    if (properties->ai_oversteer_scale > 0.0f)
        angle *= properties->ai_oversteer_scale;
    float maximum = properties->ai_max_steering_trigger_angle > 0.0f ? 0.017453292f * properties->ai_max_steering_trigger_angle : 1.5707964f;
    angle = PIN(angle, -maximum, maximum);
    float delta = angle - actor->hovering_turn.last_yaw_angle;
    float delta_maximum = 6.2831855f;
    if (properties->ai_max_angle_delta > 0.0f)
        delta_maximum = 0.017453292f * properties->ai_max_angle_delta;
    delta = PIN(delta, -delta_maximum, delta_maximum);
    angle = delta + actor->hovering_turn.last_yaw_angle;
    real_vector3d direction;
    direction.i = current_facing_vector->i;
    direction.j = current_facing_vector->j;
    direction.k = 0.0f;
    float cosine = scarab_cosine(angle);
    float sine = scarab_sine(angle);
    scarab_rotate_vector_about_axis(&direction, global_up3d, sine, cosine);
    actor->hovering_turn.current_yaw_angle = angle;
    *output_facing_vector = direction;
}

// @address 0x588288 ?stationary_steering_control@@YAXJJPATreal_vector2d@@PATreal_vector3d@@@Z
void stationary_steering_control(long actor_index, long unit_index, real_vector2d *current_facing_vector, real_vector3d *output_facing_vector)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    real_vector3d direction;
    if (actor->flags & FLAG(_actor_control_moving_forced_by_aiming_bit))
    {
        direction = actor->moving_forced_aim_direction;
        direction.k = 0.0f;
        if (normalize3d(&direction) == 0.0f)
            direction = actor->facing_vector;
    }
    else if (!(actor->aim_type >= _aim_type_facing && actor->aim_direction.get(actor_index, _ai_direction_mode_alignment, NULL, &direction, NULL, NULL)))
    {
        direction = actor->facing_vector;
    }
    steering_control(actor_index, unit_index, 0.0f, current_facing_vector, &direction, output_facing_vector);
}




static __forceinline bool actor_moving_giant_scarab_unit_pathfinding_is_attached(long unit_index)
{
    return (((unit_datum *)object_header_get(unit_index)->datum)->unit.ai_flags & FLAG(_unit_ai_pathfinding_attached_bit)) != 0;
}

// @address 0xd6920 ?actor_move_calculate_giant_scarab_movement@@YA?AW4e_movement_result@@JJPATreal_vector3d@@00F@Z
e_movement_result actor_move_calculate_giant_scarab_movement(
    long actor_index, long unit_index, real_vector3d *desired_movement_vector, real_vector3d *desired_facing_vector, real_vector3d *desired_throttle, short iteration_index)
{
    actor_datum *actor = &((actor_datum *)((s_data_array *)actor_data)->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
    unit_datum *object = (unit_datum *)object_header_get(unit_index)->datum;
    character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, object->object.definition_index);
    character_scarab_properties *scarab_properties = NULL;
    for (long tag_index = actor->character_definition_index; tag_index != -1; )
    {
        character_definition *definition = (character_definition *)tag_get('char', tag_index);
        if (definition->scarab.count > 0)
        {
            scarab_properties = (character_scarab_properties *)definition->scarab.address;
            break;
        }
        tag_index = definition->parent_reference.index;
    }
    e_movement_result movement_result = _movement_ongoing;
    float threshold = 0.0f;
    short turn = -1;
    actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
    if (iteration_index == 0)
        actor->hovering_turn.last_yaw_angle = actor->hovering_turn.current_yaw_angle;
    real_point3d origin;
    object_get_origin(unit_index, &origin);
    real_vector3d facing = actor->facing_vector;
    facing.k = 0.0f;
    if (normalize3d(&facing) == 0.0f)
        facing = *global_forward3d;
    if (actor->move_face_exactly)
        actor->flags |= FLAG(_actor_control_face_exactly_bit);
    real_vector3d move = *desired_movement_vector;
    move.k = 0.0f;
    float dist = normalize3d(&move);
    if (dist == 0.0f)
        actor->flags &= ~FLAG(_actor_control_moving_bit);
    real_vector3d left;
    left.i = -facing.j;
    left.j = facing.i;
    left.k = 0.0f;
    normalize3d(&left);
    real_vector3d throttle = *global_zero_vector3d;
    real_vector3d desired_facing = facing;
    if (properties != NULL && scarab_properties != NULL)
    {
        if ((actor->flags & FLAG(_actor_control_moving_bit)) == 0)
        {
            stationary_steering_control(actor_index, unit_index, &facing.xy, &desired_facing);
        }
        else if (dist < properties->ai_destination_radius)
        {
            stationary_steering_control(actor_index, unit_index, &facing.xy, &desired_facing);
            movement_result = _movement_complete;
        }
        else
        {
            real_vector3d free_movement;
            bool hit = false;
            float radius = 8.0f;
            if (properties != NULL)
                radius = properties->ai_pathfinding_radius;
            actor_find_pathfinding_location(actor_index);
            pathfinding_test_pill2d_result pill_result;
            hit = pathfinding_test_pill2d(false, NULL, -1, 2, true, &actor->position.body_position, actor->sector_ref, g_sector_none, &move,
                radius, dist, false, false, false, NULL, &pill_result);
            if (!hit && (pill_result.left_collision ^ pill_result.right_collision))
            {
                real_vector3d perpendicular;
                if (pill_result.left_collision)
                {
                    perpendicular.i = -move.j;
                    perpendicular.j = move.i;
                    perpendicular.k = 0.0f;
                }
                else
                {
                    perpendicular.i = move.j;
                    perpendicular.j = -move.i;
                    perpendicular.k = 0.0f;
                }
                real_point3d point;
                point_from_line3d(&actor->position.body_position, &move, dist, &point);
                path_collision_result collision;
                pathfinding_test_vector(&point, pill_result.sector_ref, g_sector_none, &perpendicular, radius, NULL, &collision);
                if (collision.collision)
                {
                    point_from_line3d(&point, &perpendicular, -(radius - collision.t), &point);
                    vector_from_points3d(&actor->position.body_position, &point, &move);
                    *desired_movement_vector = move;
                    dist = normalize3d(&move);
                }
            }
            threshold = properties->ai_sideslip_distance;
            bool slowing = (actor->flags & FLAG(_actor_control_moving_forced_by_aiming_bit)) != 0;
            if (slowing && dist > properties->ai_pathfinding_radius)
            {
                float limit = actor->hovering_turn.last_mode == _ghost_mode_move_and_turn_independent ? scarab_properties->snap_forward_angle_max : scarab_properties->snap_forward_angle;
                limit = PIN(limit, 0.0f, 1.0f);
                float dot = dot_product2d(&desired_movement_vector->xy, &actor->moving_forced_aim_direction.xy);
                dot /= dist;
                if (dot > limit)
                    slowing = false;
            }
            if (!actor_moving_giant_scarab_unit_pathfinding_is_attached(actor->unit_index) &&
                (slowing || (dist < threshold && actor->destination_orders.m_flags.test(_destination_desired_facing_valid_bit))))
            {
                real_vector3d movement_direction = *desired_movement_vector;
                turn = _ghost_mode_move_and_turn_independent;
                if (slowing)
                {
                    desired_facing = actor->moving_forced_aim_direction;
                    float far_distance = scarab_properties->max_anticipated_aim_radius;
                    float near_distance = scarab_properties->min_anticipated_aim_radius;
                    if (dist < far_distance && actor_path_executing(actor_index) && actor->path.valid)
                    {
                        actor_path *path = &actor->path;
                        real_point3d estimated;
                        actor_estimate_position(actor->unit_index, _unit_estimate_head_standing, &path->steps[path->step_index].point.m_point, NULL, NULL, NULL, &estimated);
                        real_vector3d direction;
                        if (actor->aim_direction.get(actor_index, _ai_direction_mode_alignment, &estimated, &direction, NULL, NULL))
                        {
                            float blend = 0.0f;
                            if (dist < near_distance)
                                blend = 1.0f;
                            else
                                blend = 1.0f - (dist - near_distance) / (far_distance - near_distance);
                            desired_facing.k = 0.0f;
                            direction.k = 0.0f;
                            normalize3d(&desired_facing);
                            normalize3d(&direction);
                            scale_vector3d(&direction, blend, &direction);
                            scale_vector3d(&desired_facing, 1.0f - blend, &desired_facing);
                            add_vectors3d(&desired_facing, &direction, &desired_facing);
                        }
                    }
                }
                else if (actor->destination_orders.m_flags.test(_destination_desired_facing_valid_bit))
                {
                    desired_facing = actor->destination_orders.m_destination_facing;
                }
                movement_direction.k = 0.0f;
                desired_facing.k = 0.0f;
                if (normalize3d(&desired_facing) == 0.0f)
                    desired_facing = actor->facing_vector;
                if (normalize3d(&movement_direction) == 0.0f)
                    movement_direction = desired_facing;
                actor_move_calculate_free(actor_index, false, &movement_direction, &facing, &free_movement);
            }
            else
            {
                desired_facing = *desired_movement_vector;
                desired_facing.k = 0.0f;
                if (normalize3d(&desired_facing) == 0.0f)
                    desired_facing = actor->facing_vector;
                turn = _ghost_mode_direct_to_target;
            }
            bool aligned = true;
            if (actor->unit_index != -1 && actor_moving_giant_scarab_unit_pathfinding_is_attached(actor->unit_index) &&
                facing.i * move.i + facing.j * move.j < 0.95f)
            {
                aligned = false;
                actor->flags |= FLAG(_actor_control_face_exactly_bit);
            }
            if (aligned)
            {
                float speed = 1.0f;
                if (turn == _ghost_mode_move_and_turn_independent)
                {
                    throttle = free_movement;
                    scale_vector3d(&throttle, 1.0f / MAX(fabs(throttle.i), MAX(fabs(throttle.j), fabs(throttle.k))), &throttle);
                }
                else
                {
                    throttle = *global_forward3d;
                }
                speed = actor_moving_vehicle_desired_speed(actor_index, unit_index, &origin.xy,
                    &move.xy, &desired_facing.xy, &facing.xy, NULL, dist,
                    turn != _ghost_mode_direct_to_target);
                if (properties->ai_max_throttle > 0.0f)
                    speed = PIN(speed, -properties->ai_max_throttle, properties->ai_max_throttle);
                scale_vector3d(&throttle, speed, &throttle);
                throttle.i = PIN(throttle.i, -1.0f, 1.0f);
                throttle.j = PIN(throttle.j, -1.0f, 1.0f);
                throttle.k = PIN(throttle.k, -1.0f, 1.0f);
            }
            actor->hovering_turn.last_mode = turn;
        }
    }
    *desired_facing_vector = desired_facing;
    *desired_throttle = throttle;
    return movement_result;
}
