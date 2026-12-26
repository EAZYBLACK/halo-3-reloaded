// objectslibxbox/vehicle_type_vtol.obj: from the records 0x375980 0x375b18 0x3761e0 0x3768d8 0x376a28 0x376c58 0x376da0 0x376f48 0x377030 0x377118 0x3772d0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "objects/objects.h"
#include "models/render_model_definitions.h"
#include "tag_files/tag_groups.h"
#include "objects/object_header.h"
#include "math/matrix_math.h"
#include "physics/havok_vehicle_physics.h"
#include "units/vehicle_type_vtol.h"
#include "units/vehicle_animation.h"
#include "animations/animation_manager.h"
#include "units/vehicle_datum.h"
#include "units/vehicle_definitions.h"
#include "models/model_types.h"
#include "physics/physics_constants_globals.h"
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "animations/animation_id.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "game/game_time_types.h"
#include "game/game_time_inline.h"
#include "math/real_math_trigonometry.h"
#include "cseries/cseries.h"
#include "tag_files/string_ids.h"
// @address 0x38b8a0 ?compute_throttle@c_vehicle_type_vtol@@CAXJPIATreal_vector3d@@@Z
// @address 0x38c7f8 ?interpolate_lift_angles@c_vehicle_type_vtol@@CAXJPAM0PBM_N@Z
// @address 0x38cb78 ?update_rotor_damping@c_vehicle_type_vtol@@CAXJ@Z
// @address 0x38ccc0 ?process_animation_channels@c_vehicle_type_vtol@@QAAXJP6AXJPBUrender_model_definition@@PAVc_animation_channel@@MMMPAX@Z21_N@Z
// @address 0x38ce68 ?compute_function_value@c_vehicle_type_vtol@@QAA_NJJPAMPA_N@Z
#include <math.h>
#include <float.h>
#include "animations/mixing_board/channels/animation_channel.h"
#include "math/real_math_types.h"





namespace {
struct s_vehicle_vtol_definition {
    s_vehicle_turning_control_definition turning;
    long left_lift_name, right_lift_name;
    long thrust_name;
    float full_lift_angle_up;
    float lift_dead_zone_up;
    float full_lift_angle_down;
    float lift_dead_zone_down;
    float minimum_target_elevation_lag, maximum_target_elevation_lag;
    float minimum_acceleration_k, maximum_acceleration_k;
    float maximum_turn_acceleration, turn_acceleration_gain;
    float rotor_damping;
    float maximum_left_acceleration, maximum_forward_acceleration, lift_arm_pivot_length;
    float drag_coefficient, constant_deceleration;
    float magic_angular_acceleration_exp, magic_angular_acceleration_scale, magic_angular_acceleration_k;
    float lift_angles_acceleration;
    float render_lift_angles_acceleration;
    float gear_cycle_rate_min, gear_cycle_rate_max;
};
static __forceinline bool vehicle_type_vtol_driven_by_ai(long object_index)
{
    unit_datum *unit = (unit_datum *)object_get_and_verify_type(object_index, _object_mask_unit);
    if (unit->unit.motion_control_unit_index != -1)
        unit = (unit_datum *)object_get_and_verify_type(unit->unit.motion_control_unit_index, _object_mask_unit);
    return unit->unit.actor_index != -1;
}
static __forceinline float vehicle_type_vtol_desired_acceleration(float velocity, float minimum, float maximum, float distance)
{
    float maximum_acceleration = velocity > 0.0f ? minimum : maximum;
    float sign = distance > 0.0f ? 1.0f : -1.0f;
    float desired_velocity = square_root(fabsf(2.0f * distance * maximum_acceleration)) * sign;
    return MIN(MAX((desired_velocity - velocity) / game_tick_length(), minimum), maximum);
}
}

// match: 0x38b8a0: without restrict the *throttle store forces a second datum-table walk reloading vehicle instead of reusing r11
void c_vehicle_type_vtol::compute_throttle(long vehicle_index, real_vector3d *__restrict throttle)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_vtol_definition *definition = (const s_vehicle_vtol_definition *)
        TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->vtol.address;
    *throttle = vehicle->unit.throttle;
    float vertical_throttle;
    if (vehicle_type_vtol_driven_by_ai(vehicle_index)) {
        vertical_throttle = vehicle->unit.throttle.k;
    } else {
        float angle = arctangent(vehicle->unit.desired_facing_vector.k,
            square_root(vehicle->unit.desired_facing_vector.i * vehicle->unit.desired_facing_vector.i + vehicle->unit.desired_facing_vector.j * vehicle->unit.desired_facing_vector.j));
        if (angle > definition->lift_dead_zone_up) {
            if (definition->full_lift_angle_up - definition->lift_dead_zone_up > 0.001f)
                vertical_throttle = (angle - definition->lift_dead_zone_up) / (definition->full_lift_angle_up - definition->lift_dead_zone_up);
            else
                vertical_throttle = 1.0f;
        } else if (angle < definition->lift_dead_zone_down) {
            if (definition->full_lift_angle_down - definition->lift_dead_zone_down > 0.001f)
                vertical_throttle = (angle - definition->lift_dead_zone_down) / (definition->full_lift_angle_down - definition->lift_dead_zone_down);
            else
                vertical_throttle = -1.0f;
        } else {
            vertical_throttle = 0.0f;
        }
    }
    throttle->k = (vertical_throttle > -1.0f ? vertical_throttle : -1.0f) < 1.0f
        ? (vertical_throttle > -1.0f ? vertical_throttle : -1.0f) : 1.0f;
}

void c_vehicle_type_vtol::interpolate_lift_angles(long vehicle_index, float *angles, float *velocity, const float *desired_angles, bool render_angles)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, 0);
    const s_vehicle_vtol_definition *definition = (const s_vehicle_vtol_definition *)
        TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->vtol.address;
    float maximum_acceleration = render_angles ? definition->render_lift_angles_acceleration : definition->lift_angles_acceleration;
    for (unsigned long i = 0; i < 2; i++)
    {
        float acceleration = vehicle_type_vtol_desired_acceleration(velocity[i], -maximum_acceleration, maximum_acceleration, desired_angles[i] - angles[i]);
        velocity[i] += acceleration * game_tick_length();
        angles[i] += velocity[i] * game_tick_length();
    }
}


// @rdata 0x82021784
static const float k_vehicle_type_vtol_turn_max_velocity = FLT_MAX;

// @address 0x38c948 vehicle_type_vtol_calculate_lift_turn_acceleration
extern "C" float vehicle_type_vtol_calculate_lift_turn_acceleration(long vehicle_index, const s_havok_vehicle_physics_instance *instance)
{
    vehicle_datum *unit = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_vtol_definition *definition = (const s_vehicle_vtol_definition *)
        TAG_GET('vehi', vehicle_definition, unit->object.definition_index)->vtol.address;
    real_vector3d linear_velocity, angular_velocity;
    object_get_localized_velocities(vehicle_index, &linear_velocity, &angular_velocity, 0, 0);

    real_matrix3x3 basis0;
    basis0.forward = unit->unit.desired_facing_vector;
    basis0.forward.k = 0.0f;
    normalize3d_with_default(&basis0.forward, global_forward3d);
    basis0.up = *global_up3d;
    cross_product3d(&basis0.up, &basis0.forward, &basis0.left);

    real_matrix3x3 basis1;
    basis1.forward = instance->world_matrix.forward;
    basis1.forward.k = 0.0f;
    normalize3d_with_default(&basis1.forward, global_forward3d);
    basis1.up = *global_up3d;
    cross_product3d(&basis1.up, &basis1.forward, &basis1.left);

    matrix3x3_transpose(&basis1, &basis1);
    real_matrix3x3 product;
    matrix3x3_multiply(&basis0, &basis1, &product);
    real_quaternion rotation;
    matrix3x3_rotation_to_quaternion(&product, &rotation);
    float angle;
    real_vector3d axis;
    quaternion_to_angle_and_vector(&rotation, &angle, &axis);
    if (!(axis.k >= 0.0f)) {
        angle *= -1.0f;
        scale_vector3d(&axis, -1.0f, &axis);
    }
    float velocity = dot_product3d(&angular_velocity, &axis);
    float result = calculate_acceleration_magnitude_vtol(true, false, instance->mass, angle, definition->maximum_turn_acceleration, velocity,
        k_vehicle_type_vtol_turn_max_velocity, 0.0f, 0.0f, false, &angle);
    return definition->turn_acceleration_gain * result;
}

void c_vehicle_type_vtol::update_rotor_damping(long vehicle_index)
{
    vehicle_datum *unit = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_vtol_definition *definition = (const s_vehicle_vtol_definition *)
        TAG_GET('vehi', vehicle_definition, unit->object.definition_index)->vtol.address;
    if (unit->object.parent_object_index == -1) {
        real_vector3d linear, angular, linear_parent, angular_parent;
        object_get_localized_velocities(vehicle_index, &linear, &angular, &linear_parent, &angular_parent);
        const real_vector3d up = {0.0f, 0.0f, 1.0f};
        real_vector3d vertical, horizontal;
        scale_vector3d(&up, dot_product3d(&up, &angular), &vertical);
        subtract_vectors3d(&angular, &vertical, &horizontal);
        float damping = 1.0f - MIN(MAX(unit->unit.throttle_scale * definition->rotor_damping * game_tick_length(), 0.0f), 1.0f);
        scale_vector3d(&horizontal, damping, &horizontal);
        add_vectors3d(&vertical, &horizontal, &angular);
        add_vectors3d(&angular, &angular_parent, &angular);
        ::object_set_velocities(vehicle_index, &linear, &angular);
    }
}

void c_vehicle_type_vtol::process_animation_channels(long vehicle_index,
    void (*callback)(long, const render_model_definition *, c_animation_channel *, float, float, float, void *),
    void *user, c_animation_channel *channel, bool find_animations)
{
    object_datum *object = (object_datum *)object_get_and_verify_type(vehicle_index, NONE);
    vehicle_definition *definition = TAG_GET('vehi', vehicle_definition, object->definition_index);
    s_model_definition *model = TAG_GET('hlmt', s_model_definition, definition->model.index);
    render_model_definition *render_model = TAG_GET('mode', render_model_definition, model->render_model_index);
    c_animation_manager *manager = (c_animation_manager *)((char *)object + object->animation.offset);
    if (find_animations) {
        animation_ids[0] = manager->find_parallel_impulse_animation_id(_string_id_global__current, _string_id_global__current, _string_id_global__l_lift_aim);
        animation_ids[1] = manager->find_parallel_impulse_animation_id(_string_id_global__current, _string_id_global__current, _string_id_global__r_lift_aim);
    }
    if (animation_ids[0].valid() && manager->setup_animation_channel_by_index(channel, animation_ids[0], 0))
        vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, channel, -lift_i, -lift_j, 1.0f, user);
    if (animation_ids[1].valid() && manager->setup_animation_channel_by_index(channel, animation_ids[1], 0))
        vehicle_impulse_channel_node_preprocess_callback(vehicle_index, render_model, channel, -lower_i, -lower_j, 1.0f, user);
}


bool c_vehicle_type_vtol::compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active)
{
    bool result = true;
    float left, right;
    switch (function) {
    case _string_id_global__engine_power_left:
        this->compute_engine_scales((float *)(&left), (float *)(&right));
        *magnitude = left;
        break;
    case _string_id_global__engine_power_right:
        this->compute_engine_scales((float *)(&left), (float *)(&right));
        *magnitude = right;
        break;
    case _string_id_global__engine_power:
        this->compute_engine_scales((float *)(&left), (float *)(&right));
        *magnitude = 0.5f * (left + right);
        break;
    case _string_id_global__engine_rpm:
        this->compute_engine_scales((float *)(&left), (float *)(&right));
        *magnitude = left > right ? left : right;
        break;
    case _string_id_global__gear_position:
        *magnitude = m_gear_position;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

// @address 0x38cf50 ?compute_engine_scales@c_vehicle_type_vtol@@ABAXPAM0@Z
void c_vehicle_type_vtol::compute_engine_scales(float * scale_a, float * scale_b) const
{
    float a = 0.0f;
    float b = 0.0f;
    for (unsigned long i = 0; i < 4; i++)
    {
        a += (float)this->m_lift_effect_scale_left_history[i];
        b += (float)this->m_lift_effect_scale_right_history[i];
    }
    *scale_a = 0.0009803922f * a;
    *scale_b = 0.0009803922f * b;
}

#define VEHICLE_TYPE_VTOL_SIGN(x) ((x) != 0.0f ? ((x) < 0.0f ? -1 : 1) : 0)
const float k_real_max = FLT_MAX;
const float k_real_min = -FLT_MAX;

// @address 0x38d038 calculate_desired_acceleration
extern "C" float calculate_desired_acceleration(float velocity, float gravity, float minimum_acceleration, float maximum_acceleration, float distance)
{
    float tick_length = game_tick_length();
    float desired_velocity = -(tick_length * gravity - distance / game_tick_length());
    float braking_acceleration;
    if (velocity > 0.0f)
        braking_acceleration = gravity;
    else
        braking_acceleration = gravity + maximum_acceleration;
    braking_acceleration = fabsf(braking_acceleration);
    float stopping_ticks;
    if (fabsf(braking_acceleration) < 0.0001f)
        stopping_ticks = 1000.0f;
    else
        stopping_ticks = fabsf(velocity / braking_acceleration) / game_tick_length();
    float stopping_distance = fabsf(game_tick_length() * stopping_ticks * velocity * 0.5f);
    if (fabsf(stopping_distance) - 0.1f >= fabsf(distance))
    {
        desired_velocity = square_root(fabsf(braking_acceleration * distance / (tick_length * 0.5f))) * (float)VEHICLE_TYPE_VTOL_SIGN(distance)
            - game_tick_length() * gravity;
    }
    float limit = square_root(fabsf(braking_acceleration) * fabsf(distance) * 2.0f);
    float upper_limit = limit < 0.0f ? k_real_max : limit;
    float lower_limit = limit < 0.0f ? limit : k_real_min;
    desired_velocity = MIN(MAX(desired_velocity, lower_limit), upper_limit);
    return MIN(MAX((desired_velocity - velocity) / game_tick_length(), minimum_acceleration), maximum_acceleration);
}
// @address 0x38d1f0 calculate_acceleration_magnitude_vtol
extern "C" float calculate_acceleration_magnitude_vtol(bool govern_velocity, bool acceleration_as_force, float mass, float target,
    float acceleration, float velocity_towards_target, float maximum_velocity, float dead_radius, float hookes_law_e, bool disable_damping, float *scale)
{
    float target_magnitude = (float)fabs(target);
    float acceleration_tick = game_tick_length() * acceleration;
    float acceleration_magnitude = acceleration_tick >= 0.0f ? acceleration_tick : -acceleration_tick;
    float velocity_tick = game_tick_length() * velocity_towards_target;
    float result;
    target -= VEHICLE_TYPE_VTOL_SIGN(target) * 0.0f;
    if (acceleration_tick > 0.001f)
    {
        float power = target_magnitude * 5.0f;
        float ticks = (float)fabs(velocity_towards_target) / acceleration_magnitude + 1.0f;
        float stopping_distance = (float)fabs(ticks * velocity_tick * 0.5f);
        power = MIN(MAX(power, 0.0f), 1.0f);
        power = (float)pow((double)power, 0.5);
        if (stopping_distance < target_magnitude)
            result = (float)VEHICLE_TYPE_VTOL_SIGN(target) * power * acceleration_magnitude + velocity_towards_target;
        else
            result = square_root(acceleration_magnitude * target_magnitude * 2.0f) * (float)-VEHICLE_TYPE_VTOL_SIGN(velocity_towards_target);
        result = MIN(MAX(result, k_real_min), k_real_max);
    }
    else
    {
        result = MIN(MAX(acceleration_tick + velocity_towards_target, k_real_min), k_real_max);
    }
    float scale_value = velocity_towards_target * 2.938736e-39f;
    if (scale_value < 0.0f)
        scale_value = -scale_value;
    *scale = scale_value;
    return MIN(MAX(result - velocity_towards_target, -acceleration_magnitude), acceleration_magnitude);
}


// @rdata 0x8202496c
static const float k_vehicle_type_vtol_normalization_epsilon = 0.0001f;
// match: 0x38c100: the lift-direction normalize is expanded in place; the shared normalize3d_with_default stays a call there
static __forceinline float vehicle_type_vtol_normalize3d_with_default(real_vector3d *vector, const real_vector3d *fallback)
{
    float length = sqrtf(vector->i * vector->i + vector->j * vector->j + vector->k * vector->k);
    if (!(fabsf(length) < k_vehicle_type_vtol_normalization_epsilon)) {
        scale_vector3d(vector, 1.0f / length, vector);
        return length;
    } else {
        *vector = *fallback;
        return 0.0f;
    }
}

// @address 0x38c100 ?update_lift_vector@c_vehicle_type_vtol@@AAAXJPBUs_havok_vehicle_physics_instance@@PBTreal_vector3d@@MJPAT3@PATreal_point3d@@PATreal_euler_angles2d@@4PATreal_vector2d@@5PAM@Z
void c_vehicle_type_vtol::update_lift_vector(long vehicle_index, const s_havok_vehicle_physics_instance *instance,
    const real_vector3d *throttle, float desired_acceleration_k, long marker_name, real_vector3d *lift_vector, real_point3d *lift_origin,
    real_euler_angles2d *angles, real_euler_angles2d *render_angles, real_vector2d *velocity, real_vector2d *render_velocity, float *effect_scale)
{
    vehicle_datum *unit = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_vtol_definition *definition = (const s_vehicle_vtol_definition *)
        TAG_GET('vehi', vehicle_definition, unit->object.definition_index)->vtol.address;
    *lift_origin = instance->world_center_of_mass;
    *lift_vector = *global_zero_vector3d;
    object_marker marker;
    if (internal_object_get_markers_by_string_id(vehicle_index, marker_name, &marker, 1, false) != 1)
        return;

    float weights[4];
    weights[0] = desired_acceleration_k;
    weights[1] = -(definition->maximum_forward_acceleration * throttle->i);
    weights[2] = -(throttle->j * definition->maximum_left_acceleration);
    weights[3] = vehicle_type_vtol_calculate_lift_turn_acceleration(vehicle_index, instance);

    real_vector3d forward = unit->unit.aiming_vector;
    forward.k = 0.0f;
    normalize3d_with_default(&forward, global_forward3d);
    real_matrix4x3 basis;
    matrix4x3_from_point_and_vectors(&basis, &instance->world_center_of_mass, &forward, global_up3d);
    real_vector3d rows[4];
    rows[0] = *global_down3d;
    rows[1] = basis.forward;
    rows[2] = basis.left;
    real_vector3d to_marker;
    vector_from_points3d(&basis.position, &marker.matrix.position, &to_marker);
    normalize3d_with_default(&to_marker, global_left3d);
    cross_product3d(&to_marker, global_up3d, &rows[3]);
    normalize3d_with_default(&rows[3], global_down3d);

    for (long i = 0; i < 4; i++) {
        float weight = weights[i];
        lift_vector->i += rows[i].i * weight;
        lift_vector->j += rows[i].j * weight;
        lift_vector->k += rows[i].k * weight;
    }
    real_vector3d local_direction = *lift_vector;
    local_direction.k -= 0.3f;
    real_matrix3x3 inverse;
    inverse.up = instance->world_matrix.matrix3x3.forward;
    scale_vector3d(&instance->world_matrix.matrix3x3.up, -1.0f, &inverse.forward);
    inverse.left = instance->world_matrix.matrix3x3.left;
    normalize3d_with_default(&local_direction, global_down3d);
    matrix3x3_inverse_transform_vector(&inverse, &local_direction, &local_direction);
    real_euler_angles2d desired;
    euler_angles2d_from_vector3d(&desired, &local_direction);
    desired.pitch = unit->unit.throttle_scale * desired.pitch;
    desired.yaw = unit->unit.throttle_scale * desired.yaw;
    interpolate_lift_angles(vehicle_index, &angles->yaw, &velocity->i, &desired.yaw, false);
    interpolate_lift_angles(vehicle_index, &render_angles->yaw, &render_velocity->i, &angles->yaw, true);

    float lift_weights[4];
    for (long i = 0; i < 4; i++) {
        if (i != 3) {
            float weight = weights[i];
            long sign;
            if (weight != 0.0f)
                sign = weight < 0.0f ? -1 : 1;
            else
                sign = 0;
            double sign_value = (double)sign;
            float sign_scale = (float)sign_value;
            const real_vector3d *row = &rows[i];
            lift_weights[i] = dot_product3d(lift_vector, row) * sign_scale;
            lift_weights[i] = MIN(MAX(lift_weights[i], 0.0f), 1.0f);
        } else {
            lift_weights[3] = 1.0f;
        }
    }

    *lift_vector = *global_zero_vector3d;
    for (long i = 0; i < 4; i++)
        point_from_line3d(lift_vector, &rows[i], lift_weights[i] * weights[i], lift_vector);
    float damping = unit->unit.throttle_scale;
    scale_vector3d(lift_vector, damping, lift_vector);

    float bounded = MAX(definition->maximum_turn_acceleration, MAX(definition->maximum_forward_acceleration, definition->maximum_left_acceleration));
    if (bounded > 0.001f) {
        *effect_scale = sqrtf(lift_vector->j * lift_vector->j + (lift_vector->i * lift_vector->i + lift_vector->k * lift_vector->k)) / bounded;
        *effect_scale = MIN(MAX(*effect_scale, 0.0f), 1.0f);
    }

    real_vector3d direction = *lift_vector;
    vehicle_type_vtol_normalize3d_with_default(&direction, global_down3d);
    real_point3d offset_position;
    point_from_line3d(&marker.matrix.position, &instance->world_matrix.matrix3x3.up, -definition->lift_arm_pivot_length, &offset_position);
    point_from_line3d(&offset_position, &direction, -definition->lift_arm_pivot_length, lift_origin);
}

static __forceinline void vehicle_type_vtol_apply_thrust(
    const s_havok_vehicle_physics_instance *instance,
    const real_vector3d *lift, const real_point3d *position, float magnitude,
    real_vector3d *force, real_vector3d *torque)
{
    real_vector3d offset, thrust, moment;
    vector_from_points3d(&instance->world_center_of_mass, position, &offset);
    scale_vector3d(lift, -magnitude, &thrust);
    cross_product3d(&offset, &thrust, &moment);
    add_vectors3d(force, &thrust, force);
    add_vectors3d(torque, &moment, torque);
}


static __forceinline void vehicle_type_vtol_apply_upright_torque(
    const s_vehicle_vtol_definition *definition, const vehicle_datum *unit,
    const s_havok_vehicle_physics_instance *instance, float angle,
    const real_vector3d *axis, real_vector3d *torque)
{
    float magnitude = definition->magic_angular_acceleration_k * unit->unit.throttle_scale *
        (float)pow(definition->magic_angular_acceleration_scale * angle, definition->magic_angular_acceleration_exp) * instance->mass;
    point_from_line3d(torque,
        axis, magnitude, torque);
}

// @address 0x38ba38 ?update_physics@c_vehicle_type_vtol@@QAAXJPAUs_havok_vehicle_physics_instance@@@Z
void c_vehicle_type_vtol::update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance)
{
    vehicle_datum *unit = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_vtol_definition *definition = (const s_vehicle_vtol_definition *)
        TAG_GET('vehi', vehicle_definition, unit->object.definition_index)->vtol.address;
    real_vector3d torque = *global_zero_vector3d;
    real_vector3d force = *global_zero_vector3d;
    float left_scale = 0.0f;
    float right_scale = 0.0f;
    real_vector3d throttle;
    compute_throttle(vehicle_index, &throttle);

    if (!(fabs(throttle.k) < k_vehicle_type_vtol_normalization_epsilon)) {
        m_target_elevation = instance->world_center_of_mass.z + throttle.k * definition->maximum_target_elevation_lag;
        m_target_elevation = MIN(MAX(m_target_elevation,
            instance->world_center_of_mass.z - definition->maximum_target_elevation_lag),
            instance->world_center_of_mass.z + definition->maximum_target_elevation_lag);
    } else {
        m_target_elevation = MIN(MAX(m_target_elevation,
            instance->world_center_of_mass.z - definition->minimum_target_elevation_lag),
            instance->world_center_of_mass.z + definition->minimum_target_elevation_lag);
    }

    float altitude_delta = m_target_elevation - instance->world_center_of_mass.z;
    real_vector3d linear_velocity, angular_velocity;
    object_get_velocities(vehicle_index, &linear_velocity, &angular_velocity);
    float vertical_velocity = linear_velocity.k;
    float drag_scale = 0.0f;
    // match: 0x38ba38: value range assumption guides branch lowering
    __assume(vertical_velocity == vertical_velocity &&
        linear_velocity.i == linear_velocity.i &&
        linear_velocity.j == linear_velocity.j);
    // match: 0x38ba38: value range assumption guides branch lowering
    __assume(instance != 0);
    float acceleration = calculate_desired_acceleration(vertical_velocity, -global_gravity_get(),
        definition->minimum_acceleration_k, definition->maximum_acceleration_k, altitude_delta);
    real_vector3d left_lift, right_lift;
    real_point3d left_position, right_position;
    update_lift_vector(vehicle_index, instance, &throttle, acceleration, definition->left_lift_name,
        &left_lift, &left_position, &m_left_lift_angles, &m_left_render_lift_angles, &m_left_lift_velocity, &m_left_render_lift_velocity, &left_scale);
    update_lift_vector(vehicle_index, instance, &throttle, acceleration, definition->right_lift_name,
        &right_lift, &right_position, &m_right_lift_angles, &m_right_render_lift_angles, &m_right_lift_velocity, &m_right_render_lift_velocity, &right_scale);

    vehicle_type_vtol_apply_thrust(instance, &left_lift, &left_position,
        unit->unit.throttle_scale * 0.5f * instance->mass, &force, &torque);
    vehicle_type_vtol_apply_thrust(instance, &right_lift, &right_position,
        unit->unit.throttle_scale * 0.5f * instance->mass, &force, &torque);
    const float *drag_coefficient = &definition->drag_coefficient;
    for (long i = 0; i < instance->physics->anti_gravity_points.count; i++)
        instance->anti_gravity_points[i].antigrav_fraction = unit->unit.throttle_scale;

    if (definition->drag_coefficient > 0.0f || definition->constant_deceleration > 0.0f) {
        real_vector3d direction = linear_velocity;
        float speed = normalize3d(&direction);
        float drag = *drag_coefficient * speed;
        drag *= drag;
        if (speed != 0.0f) {
            float constant_drag = tls_game_time_globals()->tick_rate * speed;
            float maximum_drag = definition->constant_deceleration - drag;
            if (constant_drag > maximum_drag)
                constant_drag = maximum_drag;
            constant_drag = MAX(constant_drag, 0.0f);
            real_vector3d drag_acceleration;
            drag_scale = -(constant_drag + drag);
            scale_vector3d(&linear_velocity, drag_scale, &drag_acceleration);
            point_from_line3d(&force,
                &drag_acceleration, instance->mass, &force);
        }
    }

    float angle = fabsf(angle_between_vectors3d(global_up3d, &instance->world_matrix.matrix3x3.up));
    real_vector3d upright_axis;
    cross_product3d(&instance->world_matrix.matrix3x3.up, global_up3d, &upright_axis);
    if (normalize3d(&upright_axis) != 0.0f) {
        vehicle_type_vtol_apply_upright_torque(definition, unit, instance, angle, &upright_axis, &torque);
    }
    havok_vehicle_physics_update(vehicle_index, instance, 0.0f, false, &force, &torque, 0);

    long history_index = tls_game_time_globals()->time & 3;
    long left_history = (long)(left_scale * 255.0f);
    long right_history = (long)(right_scale * 255.0f);
    m_lift_effect_scale_left_history[history_index] = (unsigned char)MIN(MAX(left_history, 0), 255);
    m_lift_effect_scale_right_history[history_index] = (unsigned char)MIN(MAX(right_history, 0), 255);
    update_rotor_damping(vehicle_index);

    float function_value;
    bool active;
    if (!object_get_function_value(vehicle_index, _string_id_global__gear_speed, unit->object.definition_index, &function_value, &active))
        function_value = 0.0f;
    float lift_speed = definition->gear_cycle_rate_min +
        fabsf(function_value) * (definition->gear_cycle_rate_max - definition->gear_cycle_rate_min);
    float rotor_scale = 1.0f;
    if (object_get_function_value(vehicle_index, _string_id_global__gear_power, unit->object.definition_index, &rotor_scale, &active)) {
        float value = rotor_scale;
        float scale = MIN(MAX(value, 0.0f), 1.0f);
        if (!(fabsf(scale - 1.0f) < k_vehicle_type_vtol_normalization_epsilon)) {
            float minimum = definition->gear_cycle_rate_min * scale;
            lift_speed = (lift_speed - minimum) * scale + minimum;
        }
    }
    m_gear_position += game_tick_length() * lift_speed;
    m_gear_position = (float)fmod((double)m_gear_position, 1.0);
}
