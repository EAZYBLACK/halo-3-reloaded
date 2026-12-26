// ailibxbox/actor_moving_vehicle_ground_steering.obj: from the records 0x56cfb0 0x56d068 0x56d170
// @flags /TP /O2 /Oc

#include "cseries/cseries.h"
#include "math/real_math.h"
#include "memory/data.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "tag_files/tag_types.h"
#include "ai/actors.h"
#include "units/units.h"
#include "ai/ai_reference_frame.h"
#include "ai/path_obstacles.h"
#include "ai/actor_moving_vehicle_directional_ground.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "cache/cache_files.h"
#include "ai/ai_direction.h"
#include "ai/ai_direction_mode_types.h"
#include "ai/actor_datum.h"
#include "ai/actor_moving_types.h"
#include "ai/path_obstacle_types.h"
#include "ai/special_movement_types.h"
#include "units/unit_types.h"
#include "units/vehicle_datum.h"
#include "units/unit_definitions.h"
#include "tag_files/tag_groups.h"
#include "ai/pathfinding_geometry.h"

// @rdata 0x82021d2c
static const float k_nondirectional_ground_default_acceleration = 4.02f;

static __forceinline bool actor_moving_vehicle_nondirectional_ground_turns_left(const real_vector2d *direction, const real_vector2d *right)
{
    return dot_product2d(direction, right) > 0.0f;
}

// @address 0x586db0 ?steering_control@@YAXJJMPATreal_vector3d@@00@Z
void steering_control(long actor_index, long unit_index, float angle_bonus, real_vector3d *current_facing_vector, real_vector3d *desired_facing_vector, real_vector3d *output_facing_vector)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    float angle = signed_angle_between_vectors2d(&current_facing_vector->xy, &desired_facing_vector->xy);
    if (!steering_control2d(actor_index, unit_index, current_facing_vector, angle, angle_bonus, 0.0f, actor->hovering_turn.last_yaw_angle,
        &actor->hovering_turn.current_yaw_angle, output_facing_vector))
    {
        actor->hovering_turn.current_yaw_angle = 0.0f;
        *output_facing_vector = *current_facing_vector;
    }
}

// @address 0x586e68 ?stationary_steering_control@@YAXJJPATreal_vector3d@@0@Z
void stationary_steering_control(long actor_index, long unit_index, real_vector3d *current_facing_vector, real_vector3d *output_facing_vector)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    real_vector3d direction;
    if (actor->flags & FLAG(_actor_control_moving_forced_by_aiming_bit))
    {
        direction = actor->moving_forced_aim_direction;
        direction.k = 0.0f;
        if (normalize3d(&direction) == 0.0f)
            direction = actor->facing_vector;
    }
    else if (!(actor->aim_type >= _aim_type_facing &&
        actor->aim_direction.get(actor_index, _ai_direction_mode_alignment, NULL, &direction, NULL, NULL)))
    {
        direction = actor->facing_vector;
    }
    steering_control(actor_index, unit_index, 0.0f, current_facing_vector, &direction, output_facing_vector);
}

// @address 0x586f70 ?actor_move_calculate_nondirectional_ground_movement@@YA?AW4e_movement_result@@JJPBTreal_vector3d@@PAT2@1F@Z
e_movement_result actor_move_calculate_nondirectional_ground_movement(
    long actor_index, long unit_index, const real_vector3d *desired_movement_vector, real_vector3d *desired_facing_vector, real_vector3d *desired_throttle, short iteration_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    const real_vector2d *velocity = NULL;
    vehicle_datum *object = (vehicle_datum *)object_get(unit_index);
    character_vehicle_properties *props = character_vehicle_properties_get(actor_index, object->object.definition_index);
    long flags = actor->flags & ~FLAG(_actor_control_free_facing_vector_bit);
    real_vector3d desired;
    bool desired_flag12 = false;
    actor_path *path = &actor->path;
    bool desired_flag14 = false;
    bool desired_flag13 = true;
    e_movement_result result = _movement_ongoing;
    actor->flags = flags;
    if (iteration_index == 0)
    {
        float old_speed = actor->hovering_turn.current_throttle_scale;
        actor->hovering_turn.last_yaw_angle = actor->hovering_turn.current_yaw_angle;
        actor->hovering_turn.last_throttle_scale = old_speed;
    }
    if (object->object.object_type == _object_type_vehicle && object->vehicle.airborne_ticks != 0)
    {
        desired_flag12 = true;
        actor->flags = flags & ~FLAG(_actor_control_moving_bit);
    }
    real_point3d origin;
    object_get_origin(unit_index, &origin);
    real_vector3d facing_vec = actor->facing_vector;
    facing_vec.k = 0.0f;
    if (normalize3d(&facing_vec) == 0.0f)
        facing_vec = *global_forward3d;
    if (actor->move_face_exactly != 0)
        actor->flags = actor->flags | FLAG(_actor_control_face_exactly_bit);
    real_vector3d input_dir = *desired_movement_vector;
    input_dir.k = 0.0f;
    float input_length = normalize3d(&input_dir);
    if (input_length == 0.0f)
        actor->flags = actor->flags & ~FLAG(_actor_control_moving_bit);
    real_vector3d perp;
    perp.i = -facing_vec.j;
    perp.j = facing_vec.i;
    perp.k = 0.0f;
    real_vector3d movement = *global_zero_vector3d;
    desired = facing_vec;
    real_vector3d free_result;
    real_vector3d test_dir;
    if (props == 0)
    {
        actor->hovering_turn.current_throttle_scale = 0.0f;
    }
    else
    {
        long actor_flags = actor->flags;
        if ((actor_flags & FLAG(_actor_control_moving_bit)) == 0)
        {
            actor->hovering_turn.current_throttle_scale = 0.0f;
            stationary_steering_control(actor_index, unit_index, &facing_vec, &desired);
        }
        else
        {
            real_point3d future_point;
            point_from_line3d(&origin, &object->object.translational_velocity, props->ai_skid_scale, &future_point);
            if (actor_moving_vehicle_test_destination(actor_index, unit_index, &future_point, input_length, false, &desired_flag13,
                &desired_flag14, &test_dir))
            {
                actor->hovering_turn.current_throttle_scale = 0.0f;
                stationary_steering_control(actor_index, unit_index, &facing_vec, &desired);
                result = _movement_complete;
            }
            else
            {
                union
                {
                    real_vector3d move_output;
                    real_point3d jump_point;
                };
                if (desired_flag14)
                {
                    test_dir.k = 0.0f;
                    if (normalize3d(&test_dir) == 0.0f)
                        desired_flag14 = false;
                }
                float direct_threshold = props->ai_sideslip_distance;
                unsigned char allow_direct = (unsigned char)(((unsigned long)actor_flags >> _actor_control_moving_forced_by_aiming_bit) & 1);
                if (allow_direct != 0 && ((props->flags >> _character_vehicle_snap_facing_to_forward) & 1) != 0)
                {
                    velocity = &actor->moving_forced_aim_direction.xy;
                    if (velocity->i * input_dir.i + velocity->j * input_dir.j > 0.5)
                        allow_direct = 0;
                }
                short direct;
                if (allow_direct == 0 && !(input_length < direct_threshold))
                {
                    direct = _ghost_mode_direct_to_target;
                    if (input_length == 0.0f)
                        desired = actor->facing_vector;
                    else
                        desired = input_dir;
                }
                else
                {
                    direct = _ghost_mode_move_and_turn_independent;
                    move_output = input_dir;
                    if (allow_direct != 0)
                    {
                        desired = actor->moving_forced_aim_direction;
                    }
                    else if (actor->destination_orders.test(_destination_desired_facing_valid_bit))
                    {
                        desired = actor->destination_orders.m_destination_facing;
                    }
                    else if (!(actor->aim_type >= _aim_type_facing &&
                        actor->aim_direction.get(actor_index, _ai_direction_mode_alignment, NULL, &desired, NULL, NULL)))
                    {
                        desired = facing_vec;
                    }
                    desired.k = 0.0f;
                    if (normalize3d(&desired) == 0.0f)
                        desired = actor->facing_vector;
                    if (input_length == 0.0f)
                        move_output = desired;
                    actor_move_calculate_free(actor_index, false, &move_output, &facing_vec, &free_result);
                }
                actor_datum *path_actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
                bool on_path = false;
                if (path_actor->path.valid && path_actor->path_status == _path_status_executing)
                    on_path = true;
                if (on_path)
                {
                    path_step *entry = &path->steps[path->step_index];
                    if (entry->type == _hint_type_jump)
                    {
                        ai_point_get_position(&entry->point, &jump_point);
                        actor_moving_jump(actor_index, &jump_point, true);
                    }
                }
                union
                {
                    special_movement sp;
                    turn_info turn;
                } temp;
                obstacles obs;
                obs.obstacle_count = 0;
                obs.disc_count = 0;
                obs.disc_optional_count = 0;
                obs.high_threshold_disc_count = 0;
                obs.medium_threshold_disc_count = 0;
                obstacles *obs_ptr = &obs;
                if (actor->ignore_obstacles)
                {
                    obs_ptr = 0;
                }
                else if (direct == _ghost_mode_direct_to_target)
                {
                    actor_special_movement_new(actor_index, &temp.sp);
                    obstacles_get_discs_in_sphere(actor_index, FLAG(_obstacle_ignore_bit) | FLAG(_obstacle_decelerate_bit), 2, true, &temp.sp, &obs, 0,
                        &origin, 0, 20.0f, desired_movement_vector, 0, unit_index, -1);
                    obstacles_recompute(&obs, props->ai_pathfinding_radius);
                }
                if (direct == _ghost_mode_direct_to_target)
                {
                    actor_find_pathfinding_location(actor_index);
                    if (actor->pathfinding_location_valid && actor->sector_ref.valid())
                    {
                        float angle = angle_between_vectors2d(&facing_vec.xy, &input_dir.xy);
                        temp.turn.left = actor_moving_vehicle_nondirectional_ground_turns_left(
                            &input_dir.xy, &perp.xy);
                        temp.turn.rev = false;
                        temp.turn.angle = angle;
                        temp.turn.rating = 1.0f;
                        temp.turn.valid = true;
                        test_turn(actor_index, &temp.turn, (unit_datum *)object, props, &origin, &facing_vec, &perp, props->ai_turning_radius, obs_ptr);
                        if (temp.turn.rating < 0.9f)
                        {
                            direct = _ghost_mode_move_and_turn_independent;
                            actor_move_calculate_free(actor_index, false, &input_dir, &facing_vec, &free_result);
                            actor_unit_control_boost(actor_index, false);
                        }
                    }
                }
                float turn_offset = 0.0f;
                if (desired_flag14 && direct == _ghost_mode_direct_to_target)
                {
                    turn_offset = actor_moving_vehicle_round_turn(actor_index, unit_index, desired_flag13 == false, &origin.xy,
                        &path->steps[path->step_index].point.m_point.xy, &test_dir.xy, obs_ptr);
                }
                steering_control(actor_index, unit_index, turn_offset, &facing_vec, &desired, &desired);
                if (direct == _ghost_mode_move_and_turn_independent)
                {
                    movement = free_result;
                }
                else
                {
                    movement = *global_forward3d;
                }
                real_vector2d *test_arg = desired_flag14 ? &test_dir.xy : NULL;
                float desired_speed = actor_moving_vehicle_desired_speed(actor_index, unit_index, &origin.xy, &input_dir.xy,
                    &desired.xy, &facing_vec.xy, test_arg, input_length, direct == _ghost_mode_move_and_turn_independent);
                float projected = dot_product3d(&object->object.translational_velocity, &desired);
                float max_speed = props->theoretical_max_speed;
                float accel;
                if (!(max_speed <= 0.0f))
                {
                    accel = props->throttle_error_scale;
                }
                else
                {
                    accel = k_nondirectional_ground_default_acceleration;
                    max_speed = 6.0f;
                }
                if (!(object->unit.boost_time <= 0.0f))
                {
                    max_speed = (unit_compute_boost_fraction(unit_index) *
                                        (((const unit_definition *)tag_get('unit', object->object.definition_index))->boost_peak_power -
                                            1.0f) +
                                    1.0f) *
                        max_speed;
                }
                float speed = (desired_speed - projected / max_speed) * accel + desired_speed;
                if (!(speed <= 0.0f))
                {
                    float clamp = props->ai_acceleration_scale;
                    if (!(clamp <= 0.0f))
                    {
                        float delta = speed;
                        float prev = actor->hovering_turn.last_throttle_scale;
                        delta -= prev;
                        if (!(delta < clamp))
                            delta = clamp;
                        speed = prev + delta;
                    }
                }
                actor->hovering_turn.current_throttle_scale = MAX(speed, 0.0f);
                float max_reverse = props->ai_max_throttle;
                speed = PIN(speed, -max_reverse, max_reverse);
                scale_vector3d(&movement, speed, &movement);
                movement.i = PIN(movement.i, -1.0f, 1.0f);
                movement.j = PIN(movement.j, -1.0f, 1.0f);
                movement.k = PIN(movement.k, -1.0f, 1.0f);
                actor->hovering_turn.last_mode = direct;
            }
        }
    }
    *desired_facing_vector = desired;
    *desired_throttle = movement;
    if ((actor->flags & FLAG(_actor_control_moving_bit)) == 0)
        actor_unit_control_boost(actor_index, false);
    if (desired_flag12)
    {
        actor_datum *flag_actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        flag_actor->output_control_flags = flag_actor->output_control_flags | FLAG(_unit_control_jump_bit);
    }
    return result;
}
