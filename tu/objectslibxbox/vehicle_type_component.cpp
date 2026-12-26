// objectslibxbox/vehicle_type_component.obj: from the records 0xdc348 0xdc5b8 0xdc638 0xf0bd0 0xf12a0 0x195998 0x195c50 0x3535b8 0x3538e0 0x353ac8 0x371320 0xf1b88
// @flags /TP /O2
#include "tag_files/string_ids.h"
#include "objects/object_types.h"
#include "models/render_model_definitions.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "objects/object_datum.h"
#include "units/vehicle_types.h"
#include "cseries/cseries.h"
// @address 0x101168 ?is_e_braking@c_vehicle_type_component@@QAA_NJ@Z
// @address 0x1a5908 ?should_override_deactivation@c_vehicle_type_component@@QAA_NJ@Z
// @address 0x3699a0 ?get_auto_turret@c_vehicle_type_component@@QAAPAVc_vehicle_auto_turret@@J@Z
// @address 0xb9328 ?vehicle_get_type@@YA?AW4e_vehicle_type@@J@Z
// @address 0x37c6e8 ?vehicle_compute_throttle1d@@YAMJ@Z
// @address 0x37c4d8 ?vehicle_scale_gravity_for_friction_point_vehicle@@YAXJPBTreal_vector3d@@PAT1@M@Z
#include "math/real_math.h"
#include "objects/objects.h"
#include "units/vehicle_type_component.h"
#include "units/vehicle_auto_control.h"
#include "units/vehicle_utilities.h"
#include "animations/animation_manager.h"
#include "units/vehicles.h"
#include "units/vehicle_datum.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "math/real_math_types.h"
#include "physics/havok_vehicle_physics.h"
#include "units/vehicle_type_component_internals.h"

namespace {
static __forceinline vehicle_datum *vehicle_type_component_get_object(long object_index)
{
    return (vehicle_datum *)object_get_and_verify_type(object_index, NONE);
}
static __forceinline float vehicle_type_component_magnitude_squared(const real_vector2d *a)
{
    return a->i * a->i + a->j * a->j;
}
static __forceinline float vehicle_type_component_velocity_squared(long object_index)
{
    vehicle_datum *object = vehicle_type_component_get_object(object_index);
    real_vector2d velocity;
    float speed = object->unit.throttle_scale;
    velocity.i = object->unit.throttle.i;
    velocity.j = object->unit.throttle.j;
    velocity.i = velocity.i * speed;
    velocity.j = velocity.j * speed;
    return vehicle_type_component_magnitude_squared(&velocity);
}
}

__forceinline bool c_vehicle_type_human_tank::kills_riders_at_terminal_velocity(long vehicle_index) { return true; }
__forceinline bool c_vehicle_type_human_tank::should_override_deactivation(long vehicle_index)
{
    return (unsigned char)m_engine.gear != 255 || vehicle_type_component_velocity_squared(vehicle_index) != 0.0f;
}
__forceinline bool c_vehicle_type_human_jeep::kills_riders_at_terminal_velocity(long vehicle_index) { return true; }
__forceinline bool c_vehicle_type_human_jeep::should_override_deactivation(long vehicle_index)
{
    return (unsigned char)engine.gear != 255 || vehicle_compute_throttle1d(vehicle_index) != 0.0f;
}
__forceinline bool c_vehicle_type_human_plane::kills_riders_at_terminal_velocity(long vehicle_index) { return false; }
__forceinline bool c_vehicle_type_human_plane::should_override_deactivation(long vehicle_index)
{
    return m_speed != 0.0f || m_slide != 0.0f || m_rise != 0.0f
        || vehicle_type_component_get_object(vehicle_index)->unit.throttle_scale != 0.0f;
}
__forceinline bool c_vehicle_type_alien_scout::kills_riders_at_terminal_velocity(long vehicle_index) { return true; }
__forceinline bool c_vehicle_type_alien_scout::should_override_deactivation(long vehicle_index)
{
    return m_hover != 0.0f || vehicle_type_component_get_object(vehicle_index)->unit.throttle_scale != 0.0f;
}
__forceinline bool c_vehicle_type_alien_fighter::kills_riders_at_terminal_velocity(long vehicle_index) { return false; }
__forceinline bool c_vehicle_type_alien_fighter::should_override_deactivation(long vehicle_index)
{
    return m_speed != 0.0f || m_slide != 0.0f || vehicle_type_component_get_object(vehicle_index)->unit.throttle_scale != 0.0f;
}
__forceinline bool c_vehicle_type_mantis::compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active) { return false; }
__forceinline bool c_vehicle_type_mantis::kills_riders_at_terminal_velocity(long vehicle_index) { return true; }
__forceinline bool c_vehicle_type_mantis::should_override_deactivation(long vehicle_index)
{
    return m_speed != 0.0f || m_slide != 0.0f || m_turn_control != 0.0f
        || vehicle_type_component_get_object(vehicle_index)->unit.throttle_scale != 0.0f;
}
__forceinline bool c_vehicle_type_guardian::compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active) { return false; }
__forceinline bool c_vehicle_type_guardian::kills_riders_at_terminal_velocity(long vehicle_index) { return false; }
__forceinline bool c_vehicle_type_guardian::should_override_deactivation(long vehicle_index)
{
    return m_hover != 0.0f || vehicle_type_component_get_object(vehicle_index)->unit.throttle_scale != 0.0f;
}
__forceinline bool c_vehicle_type_vtol::kills_riders_at_terminal_velocity(long vehicle_index) { return false; }
__forceinline bool c_vehicle_type_vtol::should_override_deactivation(long vehicle_index)
{
    return vehicle_type_component_get_object(vehicle_index)->unit.throttle_scale != 0.0f;
}
__forceinline bool c_vehicle_type_chopper::kills_riders_at_terminal_velocity(long vehicle_index) { return true; }
__forceinline bool c_vehicle_type_chopper::should_override_deactivation(long vehicle_index)
{
    return (unsigned char)engine.gear != 255 || vehicle_compute_throttle1d(vehicle_index) != 0.0f;
}

// @address 0xec408 ?kills_riders_at_terminal_velocity@c_vehicle_type_component@@QAA_NJ@Z
bool c_vehicle_type_component::kills_riders_at_terminal_velocity(long vehicle_index)
{
    bool kills_riders = false;
    e_vehicle_type type = vehicle_get_type(vehicle_index);
    switch (type) {
    case _vehicle_type_human_tank:
        kills_riders = get_type_human_tank()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_human_jeep:
        kills_riders = get_type_human_jeep()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_human_plane:
        kills_riders = get_type_human_plane()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_alien_scout:
        kills_riders = get_type_alien_scout()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_alien_fighter:
        kills_riders = get_type_alien_fighter()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_turret:
        kills_riders = get_type_turret()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_mantis:
        kills_riders = get_type_mantis()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_guardian:
        kills_riders = get_type_guardian()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_vtol:
        kills_riders = get_type_vtol()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    case _vehicle_type_chopper:
        kills_riders = get_type_chopper()->kills_riders_at_terminal_velocity(vehicle_index);
        break;
    default:
        // match: 0xec408: unreachable hint omits dead branch check
        __assume(0);
    }
    return kills_riders;
}

// @address 0x101a50 ?update_physics@c_vehicle_type_component@@QAAXJPAUs_havok_vehicle_physics_instance@@@Z
void c_vehicle_type_component::update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance)
{
    e_vehicle_type type = vehicle_get_type(vehicle_index);
    switch (type) {
    case _vehicle_type_human_tank:
        get_type_human_tank()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_human_jeep:
        get_type_human_jeep()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_human_plane:
        get_type_human_plane()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_alien_scout:
        get_type_alien_scout()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_turret:
        break;
    case _vehicle_type_mantis:
        get_type_mantis()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_guardian:
        get_type_guardian()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_vtol:
        get_type_vtol()->update_physics(vehicle_index, instance);
        break;
    case _vehicle_type_chopper:
        get_type_chopper()->update_physics(vehicle_index, instance);
        break;
    default:
        // match: 0x101a50: unreachable hint omits dead branch check
        __assume(0);
    }
    vehicle_try_to_join_local_physics(vehicle_index, instance);
}


bool c_vehicle_type_component::compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active)
{
    bool result = false;
    e_vehicle_type type = vehicle_get_type(vehicle_index);
    switch (type) {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_human_plane:
        result = get_type_human_plane()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_turret:
        result = get_type_turret()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_mantis:
        result = get_type_mantis()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_guardian:
        result = get_type_guardian()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_vtol:
        result = get_type_vtol()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    case _vehicle_type_chopper:
        result = get_type_chopper()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;
    default:
        // match: 0xec488: __assume(0) omits the cmplwi-9/bgt bounds check before the jump table
        __assume(0);
    }
    return result;
}

// Reports the emergency brake flag for the supported vehicle type.
bool c_vehicle_type_component::is_e_braking(long vehicle_index)
{
  if (vehicle_get_type(vehicle_index) != _vehicle_type_human_jeep)
    return false;
  vehicle_datum *object =
    (vehicle_datum *)object_get_and_verify_type(vehicle_index, NONE);
  return (object->unit.control_flags >> _unit_control_boost_bit) & 1;
}

bool c_vehicle_type_component::should_override_deactivation(long vehicle_index)
{
    bool should_override;
    e_vehicle_type type = vehicle_get_type(vehicle_index);
    switch (type) {
    case _vehicle_type_human_tank:
        should_override = get_type_human_tank()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_human_jeep:
        should_override = get_type_human_jeep()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_human_plane:
        should_override = get_type_human_plane()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_alien_scout:
        should_override = get_type_alien_scout()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_alien_fighter:
        should_override = get_type_alien_fighter()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_turret:
        should_override = get_type_turret()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_mantis:
        should_override = get_type_mantis()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_guardian:
        should_override = get_type_guardian()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_vtol:
        should_override = get_type_vtol()->should_override_deactivation(vehicle_index);
        break;
    case _vehicle_type_chopper:
        should_override = get_type_chopper()->should_override_deactivation(vehicle_index);
        break;
    default:
        // match: 0x1a5908: __assume(0) omits the cmplwi-9/bgt bounds check and the should_override stack spill
        __assume(0);
    }
    return should_override;
}

__forceinline void c_vehicle_type_human_tank::adjust_gravity(long vehicle_index, real_vector3d *gravity_acceleration)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_human_tank_definition *definition
        = (s_vehicle_human_tank_definition *)TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->human_tank.address;
    vehicle_scale_gravity_for_friction_point_vehicle(vehicle_index, &vehicle->object.up, gravity_acceleration, definition->off_axis_gravity_scale);
}
__forceinline void c_vehicle_type_human_jeep::adjust_gravity(long vehicle_index, real_vector3d *gravity_acceleration)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    const s_vehicle_human_jeep_definition *definition
        = (s_vehicle_human_jeep_definition *)TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->jeep;
    vehicle_scale_gravity_for_friction_point_vehicle(vehicle_index, &m_grounded_up_vector, gravity_acceleration, definition->off_axis_gravity_scale);
}
__forceinline void c_vehicle_type_alien_fighter::adjust_gravity(long vehicle_index, real_vector3d *gravity_acceleration)
{
    vehicle_datum *vehicle = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    scale_vector3d(gravity_acceleration, 1.0f - vehicle->unit.throttle_scale * m_speed_anti_gravity_fraction, gravity_acceleration);
}
static __forceinline void vehicle_type_component_mantis_adjust_gravity(c_vehicle_type_mantis *self, long vehicle_index, real_vector3d *gravity_acceleration)
{
    if (self->m_legs_planted_ticks > 0) {
        const s_vehicle_mantis_definition *definition = (s_vehicle_mantis_definition *)TAG_GET('vehi', vehicle_definition,
            ((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle))->object.definition_index)->mantis.address;
        real_vector3d parallel, perpendicular;
        float dot = dot_product3d(gravity_acceleration, &self->m_last_up_vector);
        scale_vector3d(&self->m_last_up_vector, dot, &parallel);
        subtract_vectors3d(gravity_acceleration, &parallel, &perpendicular);
        scale_vector3d(&perpendicular, definition->not_along_up_gravity_scale, &perpendicular);
        add_vectors3d(&perpendicular, &parallel, gravity_acceleration);
    }
}
// @address 0x1a5bc0 ?adjust_gravity@c_vehicle_type_component@@QAAXJPATreal_vector3d@@@Z
void c_vehicle_type_component::adjust_gravity(long vehicle_index, real_vector3d *gravity_acceleration)
{
    switch (vehicle_get_type(vehicle_index)) {
    case _vehicle_type_human_tank: get_type_human_tank()->adjust_gravity(vehicle_index, gravity_acceleration); break;
    case _vehicle_type_human_jeep: get_type_human_jeep()->adjust_gravity(vehicle_index, gravity_acceleration); break;
    case _vehicle_type_human_plane: case _vehicle_type_alien_scout: break;
    case _vehicle_type_alien_fighter: get_type_alien_fighter()->adjust_gravity(vehicle_index, gravity_acceleration); break;
    case _vehicle_type_turret: break;
    case _vehicle_type_mantis: vehicle_type_component_mantis_adjust_gravity(get_type_mantis(), vehicle_index, gravity_acceleration); break;
    case _vehicle_type_vtol: case _vehicle_type_chopper: case _vehicle_type_guardian: break;
    // match: 0x1a5bc0: __assume(0) omits the cmplwi-6/bgt bounds check and keeps the 10-entry jump table
    default: __assume(0);
    }
}

// @address 0x3697b8 ?deplete_function_variables@c_vehicle_type_component@@QAAXJ@Z
void c_vehicle_type_component::deplete_function_variables(long vehicle_index)
{
    e_vehicle_type vehicle_type;
    unsigned char engine_history_1;
    unsigned char engine_history_2;
    unsigned char engine_history_3;
    vehicle_type = vehicle_get_type(vehicle_index);
    switch (vehicle_type) {
    case _vehicle_type_human_tank:
        get_type_human_tank()->m_engine.gear = -1;
        vehicle_degrade_variable(&get_type_human_tank()->m_engine.engine_angular_velocity);
    case _vehicle_type_turret:
        return;
    case _vehicle_type_human_jeep:
        get_type_human_jeep()->m_control_e_brake = false;
        get_type_human_jeep()->engine.gear = -1;
        vehicle_degrade_variable(&get_type_human_jeep()->engine.engine_angular_velocity);
        vehicle_degrade_variable(&get_type_human_jeep()->turn);
        return;
    case _vehicle_type_human_plane:
        vehicle_degrade_variable(&get_type_human_plane()->m_speed);
        vehicle_degrade_variable(&get_type_human_plane()->m_slide);
        vehicle_degrade_variable(&get_type_human_plane()->m_rise);
        vehicle_degrade_variable(&get_type_human_plane()->m_turn_animation_position);
        return;
    case _vehicle_type_alien_scout:
        vehicle_degrade_variable(&get_type_alien_scout()->m_hover);
        vehicle_degrade_variable(&get_type_alien_scout()->m_throttle.j);
        vehicle_degrade_variable(&get_type_alien_scout()->m_throttle.k);
        vehicle_degrade_variable(&get_type_alien_scout()->m_turn_animation_position);
        return;
    case _vehicle_type_alien_fighter:
        vehicle_degrade_variable(&get_type_alien_fighter()->m_thrust);
        vehicle_degrade_variable(&get_type_alien_fighter()->m_speed);
        vehicle_degrade_variable(&get_type_alien_fighter()->m_turn);
        vehicle_degrade_variable(&get_type_alien_fighter()->m_slide);
        vehicle_degrade_variable(&get_type_alien_fighter()->m_speed_anti_gravity_fraction);
        return;
    case _vehicle_type_mantis:
        vehicle_degrade_variable(&get_type_mantis()->m_speed);
        vehicle_degrade_variable(&get_type_mantis()->m_slide);
        return;
    case _vehicle_type_guardian:
        vehicle_degrade_variable(&get_type_guardian()->m_hover);
        return;
    case _vehicle_type_vtol:
        engine_history_1 = get_type_vtol()->m_lift_effect_scale_left_history[1];
        engine_history_2 = get_type_vtol()->m_lift_effect_scale_left_history[2];
        engine_history_3 = get_type_vtol()->m_lift_effect_scale_left_history[3];
        get_type_vtol()->m_lift_effect_scale_left_history[0] = get_type_vtol()->m_lift_effect_scale_left_history[0] >> 1;
        get_type_vtol()->m_lift_effect_scale_left_history[1] = engine_history_1 >> 1;
        get_type_vtol()->m_lift_effect_scale_left_history[2] = engine_history_2 >> 1;
        get_type_vtol()->m_lift_effect_scale_left_history[3] = engine_history_3 >> 1;
        return;
    case _vehicle_type_chopper:
        get_type_chopper()->m_control_e_brake = false;
        get_type_chopper()->engine.gear = -1;
        vehicle_degrade_variable(&get_type_chopper()->engine.engine_angular_velocity);
        vehicle_degrade_variable(&get_type_chopper()->turn);
        return;
    // match: 0x3697b8: unreachable hint omits dead branch check
    default: __assume(0);
    }
}
c_vehicle_auto_turret *c_vehicle_type_component::get_auto_turret(long vehicle_index)
{
    c_vehicle_auto_turret *result = 0;
    switch (vehicle_get_type(vehicle_index)) {
    case _vehicle_type_turret:
        result = &get_type_turret()->m_auto_turret;
        break;
    case _vehicle_type_guardian:
        result = &get_type_guardian()->m_auto_turret;
        break;
    }
    return result;
}
// @address 0x7bdd38 k_human_plane_control_limit_fallback
// The two fallback initializers must be spelled differently: identical
// spellings merge into one symbol, and a plain literal lands in .rdata.
extern "C" {
const float k_human_plane_control_limit_fallback = 2.0f * k_pi;
}
// @address 0x100a98 ?update_control@c_vehicle_type_human_plane@@QAAXJ@Z
void c_vehicle_type_human_plane::update_control(long vehicle_index)
{
    vehicle_datum *vehicle = ((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle));
    const s_vehicle_human_plane_definition *definition
        = (const s_vehicle_human_plane_definition *)TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->human_plane.address;
    vehicle_update_boost(vehicle_index, 0);
    m_steering = vehicle_update_control_classic(vehicle_index, &vehicle->object.forward, &vehicle->object.up, vehicle->unit.throttle.i, vehicle->unit.throttle.j,
        0, 0, &definition->speed, &definition->slide, false, false, 0, &m_speed, &m_slide);
    float scale = PIN(1.0f - definition->steering_animation.interpolation_scale, 0.1f, 1.0f);
    float limit = definition->steering_animation.interpolation_max_angle - 0.0001f < 0.0f
        ? k_human_plane_control_limit_fallback : definition->steering_animation.interpolation_max_angle;
    float step = PIN(m_steering - m_turn_animation_position, -limit, limit);
    m_turn_animation_position = step * scale + m_turn_animation_position;
}
// @address 0x7bdd3c k_alien_scout_control_limit_fallback
// Spelling differs from k_human_plane_control_limit_fallback on purpose (see above).
extern "C" {
const float k_alien_scout_control_limit_fallback = k_pi * 2.0f;
}
// @address 0x387240 ?update_control@c_vehicle_type_alien_scout@@QAAXJ@Z
void c_vehicle_type_alien_scout::update_control(long vehicle_index)
{
    vehicle_datum *vehicle = ((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle));
    const s_vehicle_alien_scout_definition *control
        = (s_vehicle_alien_scout_definition *)TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->alien_scout.address;
    vehicle_update_boost(vehicle_index, 0);
    m_steering = vehicle_update_control_classic(vehicle_index, &vehicle->object.forward, &vehicle->object.up, vehicle->unit.throttle.i, vehicle->unit.throttle.j,
        &control->steering, 0, 0, 0, false, false, 0, 0, 0);
    float scale = PIN(1.0f - control->steering_animation.interpolation_scale, 0.1f, 1.0f);
    float limit = control->steering_animation.interpolation_max_angle - 0.0001f < 0.0f
        ? k_alien_scout_control_limit_fallback : control->steering_animation.interpolation_max_angle;
    float step = PIN(m_steering - this->m_turn_animation_position, -limit, limit);
    this->m_turn_animation_position = step * scale + this->m_turn_animation_position;
    vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle);
    c_animation_manager *animation = (c_animation_manager *)((char *)object + object->object.animation.offset);
    float factor = 1.0f;
    if (animation->m_goal_settings.state == _string_id_global__opening)
        factor = 1.0f - animation_channel_get_playback_ratio((c_animation_channel *)animation);
    else if (animation->m_goal_settings.state == _string_id_global__closing)
        factor = animation_channel_get_playback_ratio((c_animation_channel *)animation);
    this->m_turn_animation_position *= factor;
}
__forceinline void c_vehicle_type_guardian::update_control(long vehicle_index)
{
    const s_vehicle_steering_control_definition *steering = (s_vehicle_steering_control_definition *)TAG_GET('vehi', vehicle_definition,
        ((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle))->object.definition_index)->guardian.address;
    vehicle_datum *vehicle = ((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle));
    m_steering = vehicle_update_control_classic(vehicle_index, &vehicle->object.forward, &vehicle->object.up, vehicle->unit.throttle.i,
        vehicle->unit.throttle.j,
        steering, 0, 0, 0, false, false, 0, 0, 0);
}
__forceinline void c_vehicle_type_vtol::update_control(long vehicle_index)
{
    vehicle_datum *vehicle = ((vehicle_datum *)object_get_and_verify_type(vehicle_index, _object_mask_vehicle));
    const s_vehicle_turning_control_definition *turning
        = (s_vehicle_turning_control_definition *)TAG_GET('vehi', vehicle_definition, vehicle->object.definition_index)->vtol.address;
    real_vector3d throttle;
    compute_throttle(vehicle_index, &throttle);
    s_vehicle_steering_control_definition steering = { 0.17453292f, 1.2f };
    m_steering = vehicle_update_control_classic(vehicle_index, &vehicle->object.forward, &vehicle->object.up, throttle.i, throttle.j,
        &steering, turning, 0, 0, false, false, &m_turn, 0, 0);
}
// @address 0xec198 ?update_control@c_vehicle_type_component@@QAAXJ@Z
void c_vehicle_type_component::update_control(long vehicle_index)
{
    e_vehicle_type type = vehicle_get_type(vehicle_index);
    switch (type) {
    case _vehicle_type_human_tank:
        get_type_human_tank()->update_control(vehicle_index);
        break;
    case _vehicle_type_human_jeep:
        get_type_human_jeep()->update_control(vehicle_index);
        break;
    case _vehicle_type_human_plane:
        get_type_human_plane()->update_control(vehicle_index);
        break;
    case _vehicle_type_alien_scout:
        get_type_alien_scout()->update_control(vehicle_index);
        break;
    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->update_control(vehicle_index);
        break;
    case _vehicle_type_turret:
        get_type_turret()->update_control(vehicle_index);
        break;
    case _vehicle_type_mantis:
        get_type_mantis()->update_control(vehicle_index);
        break;
    case _vehicle_type_guardian:
        get_type_guardian()->update_control(vehicle_index);
        break;
    case _vehicle_type_vtol:
        get_type_vtol()->update_control(vehicle_index);
        break;
    case _vehicle_type_chopper:
        get_type_chopper()->update_control(vehicle_index);
        break;
    default:
        // match: 0xec198: unreachable hint omits dead branch check
        __assume(0);
    }
}

// @rdata 0x8203b290..0x8203b2a0
static const float vehicle_type_component_argb_white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
// @rdata-end
const real_argb_color *objects_get_default_argb_white()
{
    return (const real_argb_color *)vehicle_type_component_argb_white;
}
// @rdata 0x82022578
static const float k_vehicle_type_component_zero = 0.0f;
static __forceinline const float &vehicle_type_component_reset_zero() { return k_vehicle_type_component_zero; }
// @address 0x369490 ?reset@c_vehicle_type_component@@QAAXJ@Z
void c_vehicle_type_component::reset(long vehicle_index)
{
    m_initialization_type = (signed char)vehicle_get_type(vehicle_index);
    memset(m_vehicle_type_buffer, 0, sizeof(m_vehicle_type_buffer));
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
    {
        c_vehicle_type_human_tank *w = get_type_human_tank();
        memset(&w->m_engine, 0, sizeof(w->m_engine));
        w->m_engine.gear = -1;
        w->m_engine.desired_gear = _vehicle_gear_none;
        w->m_ground_speed_animation_id.clear();
        w->m_stop_counter.m_stop_ticks = 254;
        return;
    }
    case _vehicle_type_human_jeep:
    {
        c_vehicle_type_human_jeep *w = get_type_human_jeep();
        memset(&w->engine, 0, sizeof(w->engine));
        w->engine.gear = -1;
        w->engine.desired_gear = _vehicle_gear_none;
        w->ground_speed_animation_id.clear();
        w->ground_rear_animation_id.clear();
        w->turn_animation_id.clear();
        w->m_stop_counter.m_stop_ticks = 254;
        w->m_braking_counter.m_braking_ticks = 0;
        w->m_grounded_up_vector = *global_up3d;
        return;
    }
    case _vehicle_type_human_plane:
    {
        float zero = vehicle_type_component_reset_zero();
        get_type_human_plane()->m_steering = zero;
        get_type_human_plane()->m_turn_animation_position = zero;
        get_type_human_plane()->m_turn_animation_id.clear();
        return;
    }
    case _vehicle_type_alien_scout:
    {
        float zero = vehicle_type_component_reset_zero();
        get_type_alien_scout()->m_turn_animation_id.clear();
        get_type_alien_scout()->m_gear_position = zero;
        get_type_alien_scout()->m_steering = zero;
        get_type_alien_scout()->m_turn_animation_position = zero;
        return;
    }
    case _vehicle_type_alien_fighter:
    {
        float zero = vehicle_type_component_reset_zero();
        get_type_alien_fighter()->m_speed_anti_gravity_fraction = zero;
        get_type_alien_fighter()->m_turn_animation_id.clear();
        get_type_alien_fighter()->m_trick_type = _vehicle_trick_type_none;
        get_type_alien_fighter()->m_trick_tick = 255;
        return;
    }
    case _vehicle_type_turret:
    {
        float zero = vehicle_type_component_reset_zero();
        c_vehicle_auto_turret *d = &get_type_turret()->m_auto_turret;
        d->m_damage_owner_valid = 0;
        const s_damage_owner *owner = damage_owner_unknown();
        d->m_damage_owner = *owner;
        d->m_volume_index = -1;
        d->m_min_range = zero;
        d->m_alt_range = zero;
        d->m_alt_time = zero;
        d->m_target_index = -1;
        d->m_target_time = -1;
        d->m_range_time = -1;
        d->m_lost_time = -1;
        return;
    }
    case _vehicle_type_mantis:
        get_type_mantis()->m_jump_time = -1;
        get_type_mantis()->m_planted_leg_group = false;
        get_type_mantis()->m_last_up_vector = *global_up3d;
        return;
    case _vehicle_type_guardian:
    {
        float zero = vehicle_type_component_reset_zero();
        c_vehicle_auto_turret *d = &get_type_guardian()->m_auto_turret;
        get_type_guardian()->m_steering = zero;
        d->m_damage_owner_valid = 0;
        const s_damage_owner *owner = damage_owner_unknown();
        d->m_damage_owner = *owner;
        d->m_volume_index = -1;
        d->m_min_range = zero;
        d->m_alt_range = zero;
        d->m_alt_time = zero;
        d->m_target_index = -1;
        d->m_target_time = -1;
        d->m_range_time = -1;
        d->m_lost_time = -1;
        return;
    }
    case _vehicle_type_vtol:
    {
        float zero = vehicle_type_component_reset_zero();
        get_type_vtol()->animation_ids[0].clear();
        get_type_vtol()->animation_ids[1].clear();
        get_type_vtol()->m_gear_position = zero;
        return;
    }
    case _vehicle_type_chopper:
    {
        c_vehicle_type_chopper *w = get_type_chopper();
        memset(&w->engine, 0, sizeof(w->engine));
        w->engine.gear = -1;
        w->engine.desired_gear = _vehicle_gear_none;
        w->ground_speed_animation_id.clear();
        w->turn_animation_id.clear();
        w->m_stop_counter.m_stop_ticks = 254;
        w->m_braking_counter.m_braking_ticks = 0;
        return;
    }
    default:
        // match: 0x369490: unreachable hint omits dead branch check
        __assume(0);
    }
}
