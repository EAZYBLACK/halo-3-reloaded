// objectslibxbox/vehicle_type_chopper.obj: from the records 0x377540 0x377618 0x377818 0x3784d0 0x378690 0x378a28 0x378af8
// @flags /TP /O2 /Oc
#include "units/vehicle_type_chopper.h"
#include "tag_files/string_ids.h"
#include "models/model_types.h"
#include "memory/tls_globals.h"
#include "models/render_model_definitions.h"
#include "memory/data_types.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "game/game_time_inline.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
// @address 0x38e5b0 ?compute_function_value@c_vehicle_type_chopper@@QAA_NJJPAMPA_N@Z
// @address 0x38e948 ?update_boost@c_vehicle_type_chopper@@CAXJPAUs_havok_vehicle_physics_instance@@@Z
// @address 0x38ea18 ?update_damping@c_vehicle_type_chopper@@AAAXJPAUs_havok_vehicle_physics_instance@@@Z
// @address 0x37cad0 ?is_braking@c_vehicle_braking_counter@@QAA_NJ@Z
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
#include <math.h>
#include "animations/animation_id.h"
#define CHOPPER_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CHOPPER_MAX(a, b) ((a) > (b) ? (a) : (b))
#define CHOPPER_PIN(a, low, high) CHOPPER_MIN(CHOPPER_MAX(a, low), high)
#include "objects/objects.h"
#include "units/units.h"
#include "physics/havok_vehicle_physics.h"
#include "units/vehicle_engine.h"
#include "units/vehicle_utilities.h"
#include "physics/physics_variables.h"
#include "math/matrix_math.h"
#include "objects/object_early_movers.h"
#include "animations/animation_manager.h"
#include "physics/havok_component.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "physics/physics_variable_types.h"






#include "units/vehicle_animation.h"
#include "units/vehicle_datum.h"
#include "units/vehicle_definitions.h"
#include "physics/havok_component_class.h"

struct s_vehicle_chopper_definition {
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    s_vehicle_engine_definition engine;
    float wheel_circumference;
    long rotation_marker_name;
    float magic_turning_scale;
    float magic_turning_acceleration;
    float magic_turning_maximum_velocity;
    float magic_turning_exponent;
    float bank_slide_ratio;
    float bank_slide_ratio_exponent;
    float bank_turn_ratio;
    float bank_turn_ratio_exponent;
    float bank_fraction;
    float bank_rate;
    float wheel_acceleration;
    float gyroscopic_damping;
};



namespace {
static __forceinline const s_vehicle_chopper_definition *vehicle_get_chopper_definition(long vehicle_definition_index)
{
    const vehicle_definition *definition = TAG_GET('vehi', const vehicle_definition, vehicle_definition_index);
    return (const s_vehicle_chopper_definition *)definition->chopper.address;
}
static __forceinline float vehicle_type_chopper_safe_divide(float numerator, float denominator)
{
    float result = 0.0f;
    if (fabsf(denominator) > 0.001f)
        result = numerator / denominator;
    return result;
}
static __forceinline float vehicle_type_chopper_gear_ratio(const s_vehicle_engine *engine, const s_vehicle_engine_definition *definition, short gear_index)
{
    float result = 0.0f;
    if (gear_index != -1) {
        if (gear_index >= 0 && gear_index < definition->gears.count) {
            const s_vehicle_gear_definition *gear_definition = &((const s_vehicle_gear_definition *)definition->gears.address)[gear_index];
            result = gear_definition->gear_ratio;
        }
    } else {
        result = 0.0f;
    }
    return result;
}
static __forceinline float vehicle_type_chopper_wheel_ground_speed(const s_vehicle_engine *engine, const s_vehicle_engine_definition *definition)
{
    float result = engine->engine_angular_velocity * vehicle_type_chopper_gear_ratio(engine, definition, engine->gear);
    return result;
}
static __forceinline c_animation_manager *vehicle_type_chopper_get_animation_manager(long object_index)
{
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, _object_mask_vehicle);
    return (c_animation_manager *)((char *)object + object->animation.offset);
}
}

bool c_vehicle_type_chopper::compute_function_value(long vehicle_index, long function_name, float *magnitude, bool *force_active)
{
    // match: 0x38e5b0: __restrict hoists the throttle_scale load above the *value store; without it the lfs sinks one slot below the stfs.
    vehicle_datum *__restrict vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_chopper_definition *definition = vehicle_get_chopper_definition(vehicle->object.definition_index);
    bool result = true;
    switch (function_name) {
    case _string_id_global__engine_power:
        *magnitude = vehicle_type_chopper_safe_divide(engine.engine_angular_velocity, definition->engine.engine_max_angular_velocity);
        if (vehicle->unit.throttle_scale <= 0.0f) {
            *magnitude = 0.0f;
            *force_active = false;
        } else {
            *force_active = true;
        }
        break;
    case _string_id_global__speed_absolute: {
        float maximum_ground_speed = vehicle_type_chopper_gear_ratio(
                                         &engine, &definition->engine, (short)(definition->engine.gears.count - 1)) *
            definition->engine.engine_max_angular_velocity;
        float ground_speed = vehicle_type_chopper_wheel_ground_speed(&engine, &definition->engine);
        *magnitude = vehicle_type_chopper_safe_divide(fabsf(ground_speed), fabsf(maximum_ground_speed));
        break;
    }
    case _string_id_global__engine_rpm:
        *magnitude = vehicle_type_chopper_safe_divide(engine.engine_angular_velocity, definition->engine.engine_max_angular_velocity);
        break;
    case _string_id_global__engine_cruising:
        *magnitude = CHOPPER_PIN(1.0f - engine.cruising_to_loaded_transition, 0.0f, 1.0f) *
            vehicle_type_chopper_safe_divide(engine.engine_angular_velocity, definition->engine.engine_max_angular_velocity);
        break;
    case _string_id_global__jump:
        *magnitude = m_braking_counter.is_braking(vehicle_index) || (vehicle->unit.control_flags & FLAG(_unit_control_jump_bit)) != 0 || m_control_e_brake ? 1.0f : 0.0f;
        break;
    case _string_id_global__front_left_tire_position: case _string_id_global__front_right_tire_position:
    case _string_id_global__back_left_tire_position: case _string_id_global__back_right_tire_position:
        *magnitude = vehicle_type_chopper_safe_divide(wheel, definition->wheel_circumference);
        break;
    case _string_id_global__front_left_tire_velocity: case _string_id_global__front_right_tire_velocity:
    case _string_id_global__back_left_tire_velocity: case _string_id_global__back_right_tire_velocity:
        *magnitude = vehicle_type_chopper_safe_divide(fabsf(engine.engine_angular_velocity), fabsf(definition->engine.engine_max_angular_velocity));
        break;
    default:
        result = false;
        break;
    }
    return result;
}

void c_vehicle_type_chopper::update_boost(long vehicle_index, s_havok_vehicle_physics_instance *havok_vehicle_physics_instance)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    if ((bool)((vehicle->vehicle.flags >> _vehicle_control_boost_bit) & 1)) {
        float fraction = ::unit_compute_boost_fraction(vehicle_index);
        const vehicle_definition *definition = TAG_GET('vehi', const vehicle_definition, vehicle->object.definition_index);
        float boost = fraction * definition->boost_peak_power;
        real_vector3d linear_velocity;
        real_vector3d angular_velocity;
        object_get_velocities(vehicle_index, &linear_velocity, &angular_velocity);
        float scale = TLS_GAME_TIME_GLOBALS->tick_length * boost;
        point_from_line3d(&linear_velocity, &havok_vehicle_physics_instance->world_matrix.forward, scale, &linear_velocity);
        object_set_velocities(vehicle_index, &linear_velocity, &angular_velocity);
    }
}

// @address 0x38e3f0 ?process_animation_channels@c_vehicle_type_chopper@@QAAXJP6AXJPBUrender_model_definition@@PAVc_animation_channel@@MMMPAX@Z21_N@Z
void c_vehicle_type_chopper::process_animation_channels(long vehicle_index,
    void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
    void *user_data, c_animation_channel *channel, bool find_animations)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const vehicle_definition *definition = TAG_GET('vehi', const vehicle_definition, vehicle->object.definition_index);
    const s_vehicle_chopper_definition *chopper = vehicle_get_chopper_definition(vehicle->object.definition_index);
    const s_model_definition *model = (const s_model_definition *)tag_get('hlmt', definition->model.index);
    const render_model_definition *render_model = TAG_GET('mode', const render_model_definition, model->render_model_index);
    c_animation_manager *animation = vehicle_type_chopper_get_animation_manager(vehicle_index);
    if (find_animations) {
        ground_speed_animation_id = animation->find_parallel_impulse_animation_id(_string_id_global__current, _string_id_global__current, _string_id_global__ground_speed);
        turn_animation_id = animation->find_parallel_impulse_animation_id(_string_id_global__current, _string_id_global__current, _string_id_global__steering);
    }
    if (ground_speed_animation_id.valid() && animation->setup_animation_channel_by_index(channel, ground_speed_animation_id, 0)) {
        float maximum_turn_angle = chopper->wheel_circumference;
        float fraction = maximum_turn_angle > 0.0f ? wheel / maximum_turn_angle : 0.0f;
        vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, channel, fraction, 0.0f, 1.0f, user_data);
    }
    if (turn_animation_id.valid() && animation->setup_animation_channel_by_index(channel, turn_animation_id, 0)) {
        vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, channel, turn, 0.0f, 1.0f, user_data);
    }
}

void c_vehicle_type_chopper::update_damping(long vehicle_index, struct s_havok_vehicle_physics_instance * havok_vehicle_physics_instance)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_chopper_definition *chopper = vehicle_get_chopper_definition(vehicle->object.definition_index);
    if (fabsf(chopper->engine.engine_max_angular_velocity) > 0.001f) {
        float factor = 1.0f -
            fabsf(this->engine.engine_angular_velocity) * (TLS_GAME_TIME_GLOBALS->tick_length / chopper->engine.engine_max_angular_velocity) *
                chopper->gyroscopic_damping;
        real_vector3d angular_velocity;
        object_get_velocities(vehicle_index, 0, &angular_velocity);
        matrix4x3_inverse_transform_vector(&havok_vehicle_physics_instance->world_matrix, &angular_velocity, &angular_velocity);
        angular_velocity.i *= factor;
        matrix4x3_transform_vector(&havok_vehicle_physics_instance->world_matrix, &angular_velocity, &angular_velocity);
        object_set_velocities(vehicle_index, 0, &angular_velocity);
    }
}

// @address 0x38d460 ?update_control@c_vehicle_type_chopper@@QAAXJ@Z
void c_vehicle_type_chopper::update_control(long vehicle_index)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_chopper_definition *definition = vehicle_get_chopper_definition(vehicle->object.definition_index);
    vehicle_update_boost(vehicle_index, false);
    vehicle_update_control_classic(vehicle_index, &vehicle->object.forward, &vehicle->object.up, vehicle_compute_throttle1d(vehicle_index), 0.0f,
        &definition->steering, &definition->turning, 0, 0, engine.gear == _vehicle_gear_reverse, false,
        &turn, 0, 0);
    m_control_e_brake = (((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle))->unit.control_flags >> _unit_control_boost_bit) & 1;
}

static __forceinline float vehicle_type_chopper_power(float base, float exponent)
{
    return (float)pow(base, exponent);
}
static __forceinline long vehicle_type_chopper_sign(float value)
{
    return value != 0.0f ? (value < 0.0f ? -1 : 1) : 0;
}

#define VEHICLE_TYPE_CHOPPER_ABS(value) ((value) >= 0.0f ? (value) : -(value))

// @address 0x38d538 ?chopper_calculate_acceleration_magnitude@@YAMMMMMMMPAM@Z
float chopper_calculate_acceleration_magnitude(float velocity, float acceleration,
    float velocity_towards_target, float maximum_velocity, float dead_radius,
    float hookes_law_e, float *scale)
{
    float acceleration_magnitude = acceleration * vehicle_type_chopper_power(VEHICLE_TYPE_CHOPPER_ABS(velocity), hookes_law_e);
    float acceleration_per_tick = acceleration_magnitude * game_tick_length();
    float maximum_acceleration = VEHICLE_TYPE_CHOPPER_ABS(acceleration_per_tick);
    float deceleration_per_tick = velocity_towards_target * game_tick_length();
    float speed = (float)fabs(velocity);
    float result = 0.0f;

    if (acceleration_per_tick > 0.001f)
    {
        float stopping_ticks = 1.0f + (float)fabs(velocity_towards_target) / maximum_acceleration;
        float stopping_distance = (float)fabs(0.5f * stopping_ticks * deceleration_per_tick);
        if (stopping_distance < speed)
            result = maximum_acceleration * (float)-vehicle_type_chopper_sign(velocity);
        else
            result = (float)-vehicle_type_chopper_sign(velocity) * square_root(2.0f * speed * maximum_acceleration);
    }

    *scale = VEHICLE_TYPE_CHOPPER_ABS(maximum_velocity) > 0.001f
        ? VEHICLE_TYPE_CHOPPER_ABS(velocity_towards_target / maximum_velocity) : 0.0f;
    return (result > -maximum_acceleration ? result : -maximum_acceleration) < maximum_acceleration
        ? (result > -maximum_acceleration ? result : -maximum_acceleration) : maximum_acceleration;
}



namespace {
static __forceinline c_havok_component *vehicle_type_chopper_get_component(long index)
{
    s_data_array *data = (s_data_array *)g_havok_component_data;
    return (c_havok_component *)(data->data + (index & 0xffff) * sizeof(c_havok_component));
}
static __forceinline void *chopper_friction_point_get(void *array, long index, long element_size)
{
    return (char *)array + index * element_size;
}
}

static __forceinline float vehicle_type_chopper_normalize2d(real_vector2d *vector);

// @address 0x38d738 ?update_physics@c_vehicle_type_chopper@@QAAXJPAUs_havok_vehicle_physics_instance@@@Z
void c_vehicle_type_chopper::update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance)
{
    float half_angle = turn * 0.5f;
    float tick_length = game_tick_length();
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_chopper_definition *chopper_definition = vehicle_get_chopper_definition(vehicle->object.definition_index);
    float cos_half_angle = (float)cos((double)half_angle);
    float sin_half_angle = (float)sin((double)half_angle);
    float throttle = vehicle_compute_throttle1d(vehicle_index);
    float lateral_speed = 0.0f;
    float forward_speed = 0.0f;
    real_vector3d force = *global_zero_vector3d;
    real_vector3d torque = *global_zero_vector3d;
    float absolute_throttle = throttle < 0.0f ? -throttle : throttle;
    m_braking_counter.update(vehicle_index);
    bool braking = m_braking_counter.is_braking(vehicle_index);
    const s_vehicle_engine_definition *engine_definition = &chopper_definition->engine;
    short desired_gear = vehicle_engine_get_desired_gear(&engine, engine_definition, throttle, braking, vehicle->unit.motion_control_unit_index != -1, false);
    vehicle_engine_update(vehicle_index, &engine, engine_definition, absolute_throttle, desired_gear, braking);
    float ground_speed;
    if (braking)
        ground_speed = 0.0f;
    else
        ground_speed = vehicle_type_chopper_wheel_ground_speed(&engine, engine_definition);
    for (long point_index = 0; point_index < instance->physics->friction_points.count; point_index++) {
            s_friction_point_definition *point_name = 
                &((s_friction_point_definition *)instance->physics->friction_points.address)[point_index];
            unsigned long point_flags = point_name->flags;
            bool turns_forward = ((point_flags >> _friction_point_front_turning_bit) & 1) != 0;
            bool turns_reverse = ((point_flags >> _friction_point_rear_turning_bit) & 1) != 0;
            real_quaternion rotation;
            instance->friction_points[point_index].ground_friction_velocity = ground_speed;
            if (braking)
                instance->friction_points[point_index].braking = 1;
            if (turns_forward) {
                rotation.v.i = 0.0f;
                rotation.v.j = 0.0f;
                rotation.v.k = sin_half_angle;
                rotation.w = cos_half_angle;
                matrix3x3_rotation_from_quaternion(&instance->friction_points[point_index].rotation_matrix.matrix3x3, &rotation);
                instance->friction_points[point_index].rotation_matrix.position.x = 0.0f;
                instance->friction_points[point_index].rotation_matrix.position.y = 0.0f;
                instance->friction_points[point_index].rotation_matrix.position.z = 0.0f;
                instance->friction_points[point_index].rotation_matrix.scale = 1.0f;
                matrix4x3_multiply(&instance->world_matrix, &instance->friction_points[point_index].rotation_matrix,
                    &instance->friction_points[point_index].rotation_matrix);
            }
            else if (turns_reverse) {
                rotation.v.i = 0.0f;
                rotation.v.j = 0.0f;
                rotation.v.k = -sin_half_angle;
                rotation.w = cos_half_angle;
                matrix3x3_rotation_from_quaternion(&instance->friction_points[point_index].rotation_matrix.matrix3x3, &rotation);
                instance->friction_points[point_index].rotation_matrix.position.x = 0.0f;
                instance->friction_points[point_index].rotation_matrix.position.y = 0.0f;
                instance->friction_points[point_index].rotation_matrix.position.z = 0.0f;
                instance->friction_points[point_index].rotation_matrix.scale = 1.0f;
                matrix4x3_multiply(&instance->world_matrix, &instance->friction_points[point_index].rotation_matrix,
                    &instance->friction_points[point_index].rotation_matrix);
            }
            else {
                instance->friction_points[point_index].rotation_matrix.matrix3x3 = instance->world_matrix.matrix3x3;
            }
        }
    for (long wheel_index = 0; wheel_index < instance->physics->anti_gravity_points.count; wheel_index++)
        instance->anti_gravity_points[wheel_index].antigrav_fraction = vehicle->unit.throttle_scale;
    object_marker marker;
    if (internal_object_get_markers_by_string_id(vehicle_index, chopper_definition->rotation_marker_name, &marker, 1, false) != 0) {
        long havok_index = vehicle->object.havok_component_index;
        if (havok_index != -1) {
            if (vehicle_type_chopper_get_component(havok_index)->get_object_postion_controlling_rigid_body_index() != -1) {
                c_havok_component *havok_component = vehicle_type_chopper_get_component(havok_index);
                real_vector3d rigid_velocity = *global_zero_vector3d;
                real_vector3d early_offset;
                real_vector3d early_axis;
                if (instance->physics->friction_points.count > 0) {
                    float inverse_count = 1.0f / (float)instance->physics->friction_points.count;
                    real_point3d average_point = *global_origin3d;
                    for (long point_index = 0; point_index < instance->physics->friction_points.count; point_index++) {
                        average_point.x += instance->friction_points[point_index].position.x;
                        average_point.y += instance->friction_points[point_index].position.y;
                        average_point.z += instance->friction_points[point_index].position.z;
                    }
                    average_point.x *= inverse_count;
                    average_point.y *= inverse_count;
                    average_point.z *= inverse_count;
                    havok_component->get_rigid_body_linear_velocity_at_point(
                        havok_component->get_object_postion_controlling_rigid_body_index(), &rigid_velocity, &average_point);
                    if (object_get_early_mover_local_space_velocity(vehicle_index, &average_point, &early_offset, &early_axis, true, false))
                        subtract_vectors3d(&rigid_velocity, &early_offset, &rigid_velocity);
                }
                real_vector2d heading = { vehicle->unit.desired_aiming_vector.i, vehicle->unit.desired_aiming_vector.j };
                real_vector2d forward = { instance->world_matrix.matrix3x3.forward.i, instance->world_matrix.matrix3x3.forward.j };
                if (vehicle_type_chopper_normalize2d(&heading) != 0.0f && vehicle_type_chopper_normalize2d(&forward) != 0.0f) {
                                float first_angle = (float)atan2((double)heading.j, (double)heading.i);
                                float second_angle = (float)atan2((double)forward.j, (double)forward.i);
                                float angle_difference = second_angle - first_angle;
                                if (!(fabsf(angle_difference) <= 3.1415927f)) {
                                    do {
                                        float wrap;
                                        if (!(angle_difference <= 0.0f))
                                            wrap = -k_two_pi;
                                        else
                                            wrap = k_two_pi;
                                        angle_difference = wrap + angle_difference;
                                    } while ((float)fabsf(angle_difference) > 3.1415927f);
                                }
                }
                real_vector3d linear_velocity;
                real_point3d center_of_mass;
                object_get_velocities(vehicle_index, 0, &linear_velocity);
                object_get_center_of_mass(vehicle_index, &center_of_mass);
                if (object_get_early_mover_local_space_velocity(vehicle_index, &center_of_mass, &early_offset, &early_axis, true, false)) {
                    subtract_vectors3d(&linear_velocity, &early_axis, &linear_velocity);
                }
                forward_speed = dot_product3d(&marker.matrix.matrix3x3.up, &linear_velocity);
                real_quaternion relative_rotation;
                relative_rotation.v.i = 0.0f;
                relative_rotation.v.j = 0.0f;
                relative_rotation.v.k = sin_half_angle;
                relative_rotation.w = cos_half_angle;
                real_matrix4x3 relative_matrix;
                matrix3x3_rotation_from_quaternion(&relative_matrix.matrix3x3, &relative_rotation);
                relative_matrix.position.x = 0.0f;
                relative_matrix.position.y = 0.0f;
                relative_matrix.position.z = 0.0f;
                relative_matrix.scale = 1.0f;
                matrix4x3_multiply(&instance->world_matrix, &relative_matrix, &relative_matrix);
                real_vector3d point_velocity;
                havok_component->get_rigid_body_linear_velocity_at_point(
                    havok_component->get_object_postion_controlling_rigid_body_index(), &point_velocity, &marker.matrix.position);
                if (object_get_early_mover_local_space_velocity(vehicle_index, &marker.matrix.position, &early_offset, &early_axis, true, false)) {
                    subtract_vectors3d(&point_velocity, &early_offset, &point_velocity);
                }
                lateral_speed = -dot_product3d(&rigid_velocity, &relative_matrix.matrix3x3.left);
                float point_lateral_speed = dot_product3d(&point_velocity, &instance->world_matrix.matrix3x3.left);
                float clamped_lateral = point_lateral_speed <= -20.0f ? -20.0f : (point_lateral_speed >= 20.0f ? 20.0f : point_lateral_speed);
                float acceleration_scale;
                float acceleration = chopper_calculate_acceleration_magnitude(clamped_lateral, chopper_definition->magic_turning_acceleration,
                    clamped_lateral, chopper_definition->magic_turning_maximum_velocity, 0.0f,
                    chopper_definition->magic_turning_exponent, &acceleration_scale);
                real_vector3d to_marker;
                vector_from_points3d(&instance->world_center_of_mass, &marker.matrix.position, &to_marker);
                float push_scale = chopper_definition->magic_turning_scale * instance->mass * acceleration;
                real_vector3d push;
                real_vector3d twist;
                scale_vector3d(&marker.matrix.matrix3x3.left, push_scale, &push);
                cross_product3d(&to_marker, &push, &twist);
                const float &twist_scale = dot_product3d(&instance->world_matrix.matrix3x3.up, &twist);
                scale_vector3d(&instance->world_matrix.matrix3x3.up, twist_scale, &twist);
                add_vectors3d(&force, &push, &force);
                add_vectors3d(&torque, &twist, &torque);
            }
        }
    }
    float turn_absolute = VEHICLE_TYPE_CHOPPER_ABS(chopper_definition->bank_slide_ratio);
    physics_variable_position seek_bounds;
    seek_bounds.maximum_position = 1.0f;
    seek_bounds.minimum_position = -1.0f;
    float turn_ratio = VEHICLE_TYPE_CHOPPER_ABS(chopper_definition->bank_turn_ratio) > 0.001f
        ? CHOPPER_PIN((ground_speed < 0.0f ? -1.0f : 1.0f) * forward_speed,
            -chopper_definition->bank_turn_ratio, chopper_definition->bank_turn_ratio) / chopper_definition->bank_turn_ratio : 0.0f;
    turn_ratio = (float)vehicle_type_chopper_sign(turn_ratio) * fabsf(vehicle_type_chopper_power(fabsf(turn_ratio), chopper_definition->bank_turn_ratio_exponent));
    float steer_ratio = VEHICLE_TYPE_CHOPPER_ABS(chopper_definition->bank_slide_ratio) > 0.001f
        ? CHOPPER_PIN(lateral_speed / chopper_definition->bank_slide_ratio, -turn_absolute, turn_absolute) : 0.0f;
    steer_ratio = (float)vehicle_type_chopper_sign(steer_ratio) *
        fabsf(vehicle_type_chopper_power(fabsf(steer_ratio), chopper_definition->bank_slide_ratio_exponent));
    float steering_target = VEHICLE_TYPE_CHOPPER_ABS(turn_ratio) > VEHICLE_TYPE_CHOPPER_ABS(steer_ratio)
        ? turn_ratio : steer_ratio;
    physics_variable_position_update_seek(&bank, &seek_bounds, false, steering_target, chopper_definition->bank_rate, tick_length);
    for (long point_index = 0; point_index < instance->physics->friction_points.count; point_index++) {
        {
            s_friction_point_definition *point_name = (s_friction_point_definition *)chopper_friction_point_get(
                instance->physics->friction_points.address, point_index, 76);
            s_friction_vehicle_physics_point_datum *point = &instance->friction_points[point_index];
            internal_object_get_markers_by_string_id(vehicle_index, point_name->marker_name, &marker, 1, false);
            long marker_negative = marker.node_matrix.position.y < 0.0f ? 1 : 0;
            long value_negative = bank < 0.0f ? 1 : 0;
            if (marker_negative == value_negative) {
                float grip = fabsf(bank);
                grip = CHOPPER_PIN(grip, 0.0f, 1.0f);
                point->current_radius = point->current_radius - (1.0f - chopper_definition->bank_fraction) * (grip * grip) * point->current_radius;
            }
        }
    }
    instance->antigravity_disabled = instance->world_matrix.matrix3x3.up.k < 0.0f;
    float stop_fraction = m_stop_counter.calculate_fraction(vehicle_index);
    havok_vehicle_physics_update(vehicle_index, instance, stop_fraction, true, &force, &torque, 0);
    engine.torque_from_wheels = instance->wheel_total_frictional_torque;
    bool any_active = false;
    {
        for (long point_index = 0; point_index < instance->physics->friction_points.count; point_index++) {
            if (instance->friction_points[point_index].on_ground != 0) {
                any_active = true;
                break;
            }
        }
    }
    if (!any_active)
        engine.ticks_above_shift_threshold = 0;
    m_stop_counter.update(vehicle_index, absolute_throttle, braking);
    float current_speed = wheel_speed;
    float speed_error = ground_speed - current_speed;
    float max_step = chopper_definition->wheel_acceleration * tick_length;
    if (speed_error > max_step)
        wheel_speed = current_speed + max_step;
    else if (speed_error < -max_step)
        wheel_speed = current_speed - max_step;
    else
        wheel_speed = ground_speed;
    wheel = wheel + wheel_speed * tick_length;
    float maximum_turn_angle = chopper_definition->wheel_circumference;
    float wrapped_angle;
    if (!(maximum_turn_angle <= 0.001f))
        wrapped_angle = (float)fmod((double)wheel, (double)maximum_turn_angle);
    else
        wrapped_angle = 0.0f;
    wheel = wrapped_angle;
    if (!(wrapped_angle >= 0.0f))
        wheel = wrapped_angle + chopper_definition->wheel_circumference;
    update_boost(vehicle_index, instance);
    update_damping(vehicle_index, instance);
}

static __forceinline float vehicle_type_chopper_normalize2d(real_vector2d *vector)
{
    float magnitude = sqrtf(vector->i * vector->i + vector->j * vector->j);
    if (fabsf(magnitude) < 0.0001f)
        return 0.0f;
    float scale = 1.0f / magnitude;
    vector->i *= scale;
    vector->j *= scale;
    return magnitude;
}
