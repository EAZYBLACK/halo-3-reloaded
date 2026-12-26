#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// blamlibxbox/havok_vehicle_physics.obj: from the records 0xf1308 0xf2778 0x577fe8 0x578140 0x579700 0x5798c8 0x5799c0
// @flags /TP /O2 /Oc
#include "physics/physics_constants_tls.h"
#include "physics/havok_ray_test_types.h"
#include "tag_files/tag_groups.h"
#include <string.h>
#include "memory/tls_globals.h"
#include "math/matrix_math.h"
#include "game/game_globals_storage.h"
#include "objects/object_datum.h"
#include "objects/object_scheduler.h"
#include "objects/object_header.h"
#include "objects/object_placement.h"
#include "phys/phys_dynamics.h"
#include "objects/objects.h"
#include "math/periodic_functions.h"
#include "physics/havok_vehicle_physics.h"
#include "physics/havok_vehicle_physics_definitions.h"
#include "physics/physics_constants.h"
#include "game/game_time.h"
#include "objects/object_early_movers.h"
#include "physics/impact_array_types.h"
#include "game/materials.h"
#include "physics/havok_component.h"

#include "units/vehicle_datum.h"
#include "units/vehicle_definitions.h"
#include "physics/havok_component_class.h"
#include "memory/data_typed_access.h"
#include "memory/data_types.h"
#include "physics/impact_contact.h"
#include "game/player_machine.h"
#include "physics/havok_utilities.h"
#include "physics/havok_vehicle_physics_internals.h"
#include "physics/havok_sphere_test.h"
#include "physics/havok_math.h"
#include "memory/datum_index.h"
#include "physics/collision_surface_types.h"
#include "game/game_simulation_types.h"

// match: 0x102640: retain the validated-byte ternary while objects.cpp owns the shared out-of-line getter.
static __forceinline short havok_vehicle_physics_controlling_body_index(const c_havok_component *component)
{
    return VALID_INDEX(component->m_object_postion_controlling_rigid_body_index, component->get_rigid_body_count())
        ? component->m_object_postion_controlling_rigid_body_index : -1;
}

__forceinline void c_impact::update_vehicle_impact(
    long impact_datum_index, const s_contact_description *contact_description, const real_vector3d *effect_direction, float grinding_magnitude, bool breaking)
{
    if (!contact_description->vehicle_friction_point_sound_only)
    {
        m_normal = contact_description->normal;
        m_world_space_position = contact_description->world_space_position;
        m_collision_magnitude = 0.0f;
        m_grinding_magnitude = grinding_magnitude;
        this->m_effect_direction = *effect_direction;
        m_vehicle_friction_point_breaking = breaking;
    }
}
inline void c_havok_component::get_rigid_body_inertia_tensor(long rigid_body_index, real_matrix3x3 *inertia_tensor)
{
    phys_rigid_body *body = get_rigid_body(rigid_body_index);
    phys_rotation inertia;
    phys_motion *motion = body->get_rigid_motion();
    motion->get_inertia_local(inertia);
    real_vector3d_from_hkVector4(&inertia_tensor->forward, &inertia.get_column(0));
    real_vector3d_from_hkVector4(&inertia_tensor->left, &inertia.get_column(1));
    real_vector3d_from_hkVector4(&inertia_tensor->up, &inertia.get_column(2));
}
inline void c_havok_component::get_rigid_body_inverse_inertia_tensor(long rigid_body_index, real_matrix3x3 *inverse_inertia_tensor)
{
    phys_rigid_body *body = get_rigid_body(rigid_body_index);
    phys_rotation inertia;
    phys_motion *motion = body->get_rigid_motion();
    motion->get_inv_inertia_local(inertia);
    real_vector3d_from_hkVector4(&inverse_inertia_tensor->forward, &inertia.get_column(0));
    real_vector3d_from_hkVector4(&inverse_inertia_tensor->left, &inertia.get_column(1));
    real_vector3d_from_hkVector4(&inverse_inertia_tensor->up, &inertia.get_column(2));
}



static __forceinline c_havok_component *havok_vehicle_physics_component_datum_get(long index)
{
    return (c_havok_component *)(g_havok_component_data->data + (unsigned short)index * sizeof(c_havok_component));
}

static __forceinline c_havok_component *havok_vehicle_physics_contact_component_datum_get(long index)
{
    return (c_havok_component *)(g_havok_component_data->data + (index & 0xffff) * sizeof(c_havok_component));
}

static __forceinline c_impact *havok_vehicle_physics_impact_datum_get(long impact_index)
{
    return (c_impact *)(TLS_IMPACT_DATA->data + (impact_index & 0xffff) * 180);
}

// @address 0x593690 ?havok_vehicle_physics_remove_impacts_for_friction_point_index@@YAXPBUs_havok_vehicle_physics_instance@@J_N@Z
void havok_vehicle_physics_remove_impacts_for_friction_point_index(
    const s_havok_vehicle_physics_instance *havok_vehicle_physics_instance, long friction_point_index, bool sound_only_impacts)
{
    object_datum *object = object_get(havok_vehicle_physics_instance->vehicle_index);
    c_havok_component *component = havok_vehicle_physics_component_datum_get(object->havok_component_index);
    if (!sound_only_impacts) {
        for (long index = 0; index < component->get_impact_count(); ++index) {
            long impact_index = datum_get_typed<s_impact_array_datum>(TLS_IMPACT_ARRAY_DATA, component->m_impact_array_index)->impact_indexes[index];
            c_impact *impact = havok_vehicle_physics_impact_datum_get(impact_index);
            if (impact->m_reference_count > 0 && impact->m_vehicle_friction_point_index == friction_point_index)
                impact->remove_reference(impact_index, false);
        }
    }
}

// @address 0x593788 ?compute_ground_plane@@YAXPAUs_havok_vehicle_physics_instance@@PBUs_havok_sphere_test@@J@Z
void compute_ground_plane(s_havok_vehicle_physics_instance *instance, const s_havok_sphere_test *sphere, long friction_point_index)
{
    s_friction_vehicle_physics_point_datum *point = &instance->friction_points[friction_point_index];
    point->ground_plane = *global_up3d;
    point->ground_position = *global_origin3d;
    point->ground_global_material_type = k_global_material_type_default;
    point->ground_depth = 0.0f;
    if (sphere->hit)
    {
        point->ground_global_material_type = sphere->global_material_type;
        float radius = point->current_radius;
        point->ground_plane = sphere->collision_normal;
        float depth = radius - sphere->distance;
        point->ground_depth = MIN(MAX(depth, 0.001f), radius);
        point->plane_object_index = -1;
        point->moving_surface = sphere->is_moving_surface;
        point->surface_velocity = sphere->moving_surface_velocity;
        point->object_index = sphere->object_index;
        point->ground_position = sphere->collision_point;
    }
}

// @address 0x5934c8 ?havok_vehicle_physics_update_contact_description@@YAJPAUs_havok_vehicle_physics_instance@@PBUs_contact_description@c_impact@@PBTreal_vector3d@@M_N@Z
long havok_vehicle_physics_update_contact_description(s_havok_vehicle_physics_instance *havok_vehicle_physics_instance,
    const c_impact::s_contact_description *contact_description, const real_vector3d *effect_direction, float grinding_magnitude, bool breaking)
{
    object_datum *object = object_get(havok_vehicle_physics_instance->vehicle_index);
    c_havok_component *component = havok_vehicle_physics_component_datum_get(object->havok_component_index);
    long impact_index = component->find_impact_which_includes_contact(contact_description, false);
    if (impact_index == -1)
    {
        float score = c_impact::calculate_score(&contact_description->world_space_position, c_impact::_state_contact);
        havok_vehicle_physics_remove_impacts_for_friction_point_index(havok_vehicle_physics_instance,
            contact_description->vehicle_friction_point_index, contact_description->vehicle_friction_point_sound_only);
        if (component->make_space_for_new_impact(score, -1))
        {
            impact_index = impact_new(contact_description, c_impact::_state_contact);
            c_impact *impact = havok_vehicle_physics_impact_datum_get(impact_index);
            component->add_impact(impact_index);
            impact->add_reference(impact_index);
        }
    }
    if (impact_index != -1)
    {
        c_impact *impact = havok_vehicle_physics_impact_datum_get(impact_index);
        impact->update_vehicle_impact(impact_index, contact_description, effect_direction, grinding_magnitude, breaking);
    }
    return impact_index;
}

static __forceinline bool havok_vehicle_physics_is_distributed(long simulation_type)
{
    bool result = false;
    if (simulation_type >= _game_simulation_distributed_client && simulation_type <= _game_simulation_distributed_server)
        result = true;
    return result;
}
static __forceinline bool havok_vehicle_physics_is_locally_controlled(unsigned long object_index, const object_header_datum *headers)
{
    const unit_datum *unit = (const unit_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
    bool result = false;
    if (havok_vehicle_physics_is_distributed(game_globals->options.game_simulation) && ((1 << unit->object.type) & _object_mask_unit) != 0)
    {
        long player_index = unit->unit.player_index;
        if (player_index == -1)
        {
            long primary_player_index = -1;
            if (unit->unit.motion_control_unit_index != -1)
            {
                const unit_datum *primary = (const unit_datum *)headers[datum_index_to_absolute_index(unit->unit.motion_control_unit_index)].datum;
                primary_player_index = primary->unit.player_index;
            }
            player_index = primary_player_index;
        }
        if (player_index != -1)
            result = player_is_on_local_machine(player_index);
    }
    return result;
}
static __forceinline unsigned char havok_vehicle_physics_should_use_default(
    bool use_default, const unit_datum *unit, const object_header_datum *headers)
{
    long has_actor;
    if (unit->unit.motion_control_unit_index == -1 ||
        ((const unit_datum *)headers[datum_index_to_absolute_index(unit->unit.motion_control_unit_index)].datum)->unit.actor_index != -1)
        has_actor = true;
    else
        has_actor = false;
    return use_default | has_actor;
}
// Returns the region records and their permutation arrays.
static __forceinline void havok_vehicle_physics_object_get_region_information(
    long object_index, long *region_count, char **permutations, char **unknown, object_region_information **regions)
{
    object_datum *object = object_get(object_index);
    long size = object->region_information.size;
    char *base = (char *)object_header_block_get(object, &object->region_information);
    *region_count = size;
    if ((object->flags >> _object_render_model_has_instances_bit) & 1)
        *region_count = size - 16;
    *region_count = *region_count / 10;
    if (regions)
        *regions = (object_region_information *)base;
    if (permutations)
        *permutations = base + *region_count * 8;
    if (unknown)
        *unknown = base + *region_count * 9;
}
// @address 0x591db0 vehicle_update_frequency_seconds_get
extern "C" float vehicle_update_frequency_seconds_get(unsigned long vehicle_index)
{
    long simulation_type = game_globals->options.game_simulation;
    const object_header_datum *headers = (const object_header_datum *)object_header_data->data;
    const unit_datum *unit = (const unit_datum *)headers[datum_index_to_absolute_index(vehicle_index)].datum;
    const vehicle_definition *definition =
        (const vehicle_definition *)global_tag_instances[datum_index_to_absolute_index(unit->object.definition_index)].definition;
    bool use_default;
    if (havok_vehicle_physics_is_distributed(simulation_type))
        use_default = !havok_vehicle_physics_is_locally_controlled(vehicle_index, headers);
    else
        use_default = !object_is_or_contains_player(vehicle_index);
    if (havok_vehicle_physics_should_use_default(use_default, unit, headers))
        return definition->physics.maximum_remote_update_period;
    return definition->physics.maximum_update_period;
}
// @address 0x1011d0 ?havok_vehicle_physics_instance_new@@YA_NPAUs_havok_vehicle_physics_instance@@J_N1@Z
bool havok_vehicle_physics_instance_new(s_havok_vehicle_physics_instance *instance, long vehicle_index, bool is_e_braking, bool update_aabb_phantom)
{
    union real_rectangle3d aabb;
    game_time_globals_definition *time_globals = TLS_GAME_TIME_GLOBALS;
    vehicle_datum *object = OBJECT_GET(vehicle_index, vehicle_datum, _object_mask_vehicle);
    vehicle_definition *vehicle = (vehicle_definition *)tag_get('vehi', object->object.definition_index);
    s_havok_vehicle_physics_definition *definition = &vehicle->physics;
    // match: 0x1011d0: pre-existing definition hint; removal changes the address-operand tie.
    BLAM_ASSUME(definition != NULL);
    // match: 0x1011d0: pre-existing object hint; removal changes the address-operand tie.
    BLAM_ASSUME(object != NULL);
    long update_period = (long)(vehicle_update_frequency_seconds_get(vehicle_index) * (float)time_globals->tick_rate + 0.5f);
    bool result = false;
    long update_offset = object_scheduler_update_phase_index(vehicle_index, update_period, (float)definition->friction_points.count);
    bool update = object->vehicle.last_physics_cache_update_time == -1 || time_globals->time - object->vehicle.last_physics_cache_update_time >= update_period;
    instance->cache_invalid = update;
    long staggered;
    if (update_offset != -1 && (time_globals->time + update_offset) % update_period == 0)
        staggered = true;
    else
        staggered = false;
    instance->cache_invalid = update | staggered;
    if (object->object.havok_component_index != -1)
    {
        c_havok_component *component = havok_vehicle_physics_component_datum_get(object->object.havok_component_index);
        if ((definition->flags & FLAG(_havok_vehicle_physics_definition_invalid_bit)) == 0 && component->get_rigid_body_count() > 0)
        {
            if (!component->get_rigid_body_has_infinite_inertia_tensor(0))
            {
                component->get_rigid_body_inertia_tensor(0, &instance->inertia_tensor);
                component->get_rigid_body_center_of_mass(0, &instance->world_center_of_mass);
                instance->vehicle_index = vehicle_index;
                instance->physics = definition;
                instance->mass = component->get_rigid_body_mass(0);
                instance->wheel_total_frictional_torque = 0.0f;
                instance->is_e_braking = is_e_braking;
                instance->antigravity_disabled = false;
                instance->anti_gravity_points_on_slip_surface_count = 0;
                instance->friction_points_on_slip_surface_count = 0;
                object_get_world_matrix(vehicle_index, &instance->world_matrix);
                instance->steering = 0.0f;
                instance->throttle = object->unit.throttle;
                memset(instance->anti_gravity_points, 0,
                    definition->anti_gravity_points.count * sizeof(s_anti_gravity_vehicle_physics_point_datum));
                memset(instance->friction_points, 0, definition->friction_points.count * sizeof(s_friction_vehicle_physics_point_datum));
                long region_count;
                object_region_information *regions;
                havok_vehicle_physics_object_get_region_information(vehicle_index, &region_count, NULL, NULL, &regions);
                for (long index = 0; index < definition->anti_gravity_points.count; index++)
                {
                    object_marker markers[1];
                    s_anti_gravity_point_definition *point_definition =
                        (s_anti_gravity_point_definition *)tag_block_get_element_with_size(
                            &definition->anti_gravity_points, index, sizeof(s_anti_gravity_point_definition));
                    internal_object_get_markers_by_string_id(vehicle_index, point_definition->marker_name, markers, 1, false);
                    instance->anti_gravity_points[index].object_index = -1;
                    memcpy(&instance->anti_gravity_points[index], &instance->world_matrix, sizeof(real_matrix4x3));
                    instance->anti_gravity_points[index].position = markers[0].matrix.position;
                    instance->anti_gravity_points[index].local_offset = markers[0].node_matrix.position;
                    instance->anti_gravity_points[index].valid = !markers[0].node_index;
                }
                for (long index = 0; index < definition->friction_points.count; index++)
                {
                    object_marker markers[1];
                    s_friction_point_definition *point_definition =
                        (s_friction_point_definition *)tag_block_get_element_with_size(
                            &definition->friction_points, index, sizeof(s_friction_point_definition));
                    internal_object_get_markers_by_string_id(vehicle_index, point_definition->marker_name, markers, 1, false);
                    instance->friction_points[index].object_index = -1;
                    memcpy(&instance->friction_points[index], &instance->world_matrix, sizeof(real_matrix4x3));
                    instance->friction_points[index].position = markers[0].matrix.position;
                    instance->friction_points[index].emergency_braking = point_definition->m_flags.test(_friciton_point_attached_to_e_brake_bit) && instance->is_e_braking;
                    instance->friction_points[index].current_radius = point_definition->radius;
                    if (point_definition->m_flags.test(_friction_point_can_be_destroyed_bit)
                        && point_definition->destroyed_runtime_region_index != -1
                        && regions[point_definition->destroyed_runtime_region_index].region_state >= point_definition->model_state_friction_point_destroyed)
                        instance->friction_points[index].disabled = true;
                    }
                if (component->m_simple_shape_phantom)
                {
                    phys_transform transform;
                    phys_transform_from_matrix4x3(&transform, &instance->world_matrix);
                    component->m_simple_shape_phantom->set_transform(transform);
                }
                if (havok_vehicle_physics_get_phantom_aabb(definition, &aabb))
                    component->move_aabb_phantom(&instance->world_matrix, &aabb);
                result = true;
            }
        }
    }
    return result;
}

#define HAVOK_VEHICLE_PHYSICS_ABSOLUTE(value) ((value) >= 0.0f ? (value) : -(value))

static __forceinline float havok_vehicle_physics_absolute(float value)
{
    float magnitude = value;
    float absolute_value = value >= 0.0f ? magnitude : -magnitude;
    return absolute_value;
}

static float havok_vehicle_physics_pin_fraction(float value, float minimum, float maximum)
{
    float fraction = havok_vehicle_physics_absolute(maximum - minimum);
    if (fraction < 0.001f
        || (fraction = havok_vehicle_physics_absolute(minimum - maximum)) < 0.001f)
    {
        fraction = value <= minimum ? 0.0f : 1.0f;
    }
    else if (minimum < maximum)
    {
        if (value <= minimum)
            fraction = 0.0f;
        else if (value >= maximum)
            fraction = 1.0f;
        else
            fraction = (value - minimum) / (maximum - minimum);
    }
    else
    {
        if (value <= maximum)
            fraction = 1.0f;
        else if (value >= minimum)
            fraction = 0.0f;
        else
            fraction = (minimum - value) / (minimum - maximum);
    }
    return fraction;
}

static const float k_havok_vehicle_physics_maximum_mass_scale = 16.0f;
static float havok_vehicle_physics_maximum_mass_scale()
{
    return k_havok_vehicle_physics_maximum_mass_scale;
}

static __forceinline float havok_vehicle_physics_contact_dot_product3d(const real_vector3d *velocity, const real_vector3d *normal)
{
    float x_product = velocity->i * normal->i;
    float z_product = velocity->k * normal->k;
    float y_product = velocity->j * normal->j;
    return y_product + (z_product + x_product);
}

static __forceinline void havok_vehicle_physics_add_friction_rpm(float *rpm, float magnitude)
{
    *rpm += magnitude;
}

static __forceinline float havok_vehicle_physics_friction_magnitude_squared(const real_vector3d *vector)
{
    return vector->k * vector->k + vector->j * vector->j + vector->i * vector->i;
}

static __forceinline void havok_vehicle_physics_accumulate_anti_gravity_force(real_vector3d *force, const real_vector3d *addition,
    float *vertical_force)
{
    force->i += addition->i;
    force->j += addition->j;
    *vertical_force += addition->k;
}

// match: 0x591f08: tuned against the old cross_product3d (one more local, i); 6 words differ without it
static __forceinline real_vector3d *havok_vehicle_physics_cross_product3d(const real_vector3d *a, const real_vector3d *b,
    real_vector3d *result)
{
    float i = a->j * b->k - a->k * b->j;
    float k = a->i * b->j - a->j * b->i;
    float j = a->k * b->i - a->i * b->k;
    result->i = i;
    result->j = j;
    result->k = k;
    return result;
}

// @address 0x591f08
bool havok_vehicle_physics_compute(s_havok_vehicle_physics_instance *instance, bool affected_by_slip_surfaces, real_vector3d *total_force,
    real_vector3d *total_torque, const real_point3d *anti_gravity_point_force_position)
{
    BLAM_ASSUME(total_force != 0);
    vehicle_datum *object = (vehicle_datum *)object_get_and_verify_type(instance->vehicle_index, -1);
    c_havok_component *component = havok_vehicle_physics_component_datum_get(object->object.havok_component_index);
    s_havok_vehicle_physics_definition *physics = instance->physics;
    s_vehicle_physics_cache *cache = (s_vehicle_physics_cache *)object_header_block_get(&object->object, &object->vehicle.vehicle_physics_cache);
    real_vector3d linear_velocity;
    real_vector3d angular_velocity;
    real_vector3d early_mover_linear_velocity;
    real_vector3d early_mover_angular_velocity;
    object_get_velocities(instance->vehicle_index, &linear_velocity, &angular_velocity);
    if (object_get_early_mover_local_space_velocity(instance->vehicle_index, &instance->world_matrix.position, &early_mover_linear_velocity,
            &early_mover_angular_velocity, true, false))
    {
        subtract_vectors3d(&linear_velocity, &early_mover_linear_velocity, &linear_velocity);
        subtract_vectors3d(&angular_velocity, &early_mover_angular_velocity, &angular_velocity);
    }
    *total_force = *global_zero_vector3d;
    *total_torque = *global_zero_vector3d;
    if (!instance->antigravity_disabled)
    {
        for (long index = 0; index < physics->anti_gravity_points.count; index++)
        {
            s_anti_gravity_vehicle_physics_point_datum *point = &instance->anti_gravity_points[index];
            const float &throttle = instance->throttle.j;
            s_anti_gravity_point_definition *definition =
                (s_anti_gravity_point_definition *)tag_block_get_element_with_size(
                    &physics->anti_gravity_points, index, sizeof(s_anti_gravity_point_definition));
            vector_from_points3d(&instance->world_center_of_mass, anti_gravity_point_force_position ? anti_gravity_point_force_position : &point->position,
                &point->radius);
            havok_vehicle_physics_cross_product3d(&angular_velocity, &point->radius, &point->velocity);
            add_vectors3d(&point->velocity, &linear_velocity, &point->velocity);
            float offset = definition->radius;
            float height = definition->antigrav_height;
            float node_height = point->local_offset.y;
            const float &steering_scale = physics->steering_bank_reaction_scale;
            float steering = PIN(steering_scale * instance->steering / k_pi, -1.0f, 1.0f) * (instance->throttle.i >= 0.0f ? -1.0f : 1.0f);
            float throttle_force = -throttle * node_height;
            float steering_force = (steering != 0.0f ? steering < 0.0f ? -1 : 1 : 0) * (steering * steering) * node_height;
            bool use_throttle = HAVOK_VEHICLE_PHYSICS_ABSOLUTE(throttle_force) > HAVOK_VEHICLE_PHYSICS_ABSOLUTE(steering_force);
            float dead_zone = 0.1f;
            float modulation = use_throttle ? throttle_force : steering_force;
            modulation = modulation > 0.0f ? PIN(modulation - dead_zone, 0.0f, 1.0f) : PIN(modulation + dead_zone, -1.0f, 0.0f);
            offset *= 1.0f + modulation * physics->anti_gravity_bank_lift;
            height *= 1.0f + modulation * physics->anti_gravity_bank_lift;
            s_havok_ray_test ray_test;
            scale_vector3d(global_down3d, offset + height, &ray_test.vector);
            ray_test.start_point = point->position;
            if (point->valid && havok_ray_cast_in_aabb_phantom(object->object.havok_component_index, &ray_test))
            {
                float distance = (offset + height) * ray_test.t - offset;
                float slope_fraction = havok_vehicle_physics_pin_fraction(point->rotation_matrix.up.k, definition->antigrav_normal_k0,
                    definition->antigrav_normal_k1);
                float compression = distance > 0.0f ? 1.0f - distance / height : 1.0f;
                float normal_velocity = havok_vehicle_physics_contact_dot_product3d(&point->velocity, &ray_test.collision_normal);
                float spring_force = point->antigrav_fraction * definition->antigrav_strength * slope_fraction * instance->mass *
                    (g_physics_constants->gravity * compression * compression - definition->antigrav_damp_fraction * normal_velocity);
                if (TEST_BIT(ray_test.surface_flags, _collision_surface_slip_bit) && ray_test.collision_normal.k < global_slip_surface_maximum_k_get())
                    instance->anti_gravity_points_on_slip_surface_count++;
                if (point->antigrav_error > 0.0f)
                {
                    float frequency = 0.9f + (float)((index + 1) / physics->anti_gravity_points.count) * (1.0f - 0.9f);
                    float phase = (float)index * 42.0f + frequency * 0.3f * (float)TLS_GAME_TIME_GLOBALS->time * TLS_GAME_TIME_GLOBALS->tick_length;
                    float oscillation = point->antigrav_error * (0.45f + (1.0f - 0.45f) * periodic_function_evaluate(_periodic_function_noise, phase));
                    spring_force *= 1.0f - oscillation;
                }
                point_from_line3d(&point->powered_force, &ray_test.collision_normal, spring_force, &point->powered_force);
                point->object_index = ray_test.object_index;
                point->anti_gravitating = true;
                point->antigrav_height_fraction = compression;
            }
            add_vectors3d(&point->force, &point->powered_force, &point->force);
            cross_product3d(&point->radius, &point->force, &point->torque);
            havok_vehicle_physics_accumulate_anti_gravity_force(total_force, &point->force, &total_force->k);
            // match: 0x591f08: keep the vertical torque address as an inline parameter after unifying gravity.
            havok_vehicle_physics_accumulate_anti_gravity_force(total_torque, &point->torque, &total_torque->k);
        }
    }
    long grounded_count = 0;
    long active_count = 0;
    long sound_impact_indexes_count = 0;
    long sound_impact_indexes[32];
    bool on_moving_object = false;
    s_havok_sphere_test tests[16];
    float maximum_friction_force = physics->maximum_normal_force_friction_contribution * instance->mass;
    if (physics->friction_points.count > 0)
    {
        havok_calculate_features_in_simple_shape_phantom(object->object.havok_component_index, physics->ground_plane_minimum_k1,
            (const s_havok_sphere_query *)instance->friction_points, tests,
            physics->friction_points.count, cache, !instance->cache_invalid);
        if (instance->cache_invalid)
            object->vehicle.last_physics_cache_update_time = TLS_GAME_TIME_GLOBALS->time;
    }
    for (long index = 0; index < physics->friction_points.count; index++)
    {
        s_friction_vehicle_physics_point_datum *point = &instance->friction_points[index];
        if (!point->disabled)
        {
            s_friction_point_definition *definition = (s_friction_point_definition *)tag_block_get_element_with_size(
                &physics->friction_points, index, sizeof(s_friction_point_definition));
            bool powered = definition->m_flags.test(_friction_point_powered_bit);
            real_vector3d friction_force = *global_zero_vector3d;
            s_havok_sphere_test *test = &tests[index];
            active_count++;
            vector_from_points3d(&instance->world_center_of_mass, &point->position, &point->radius);
            cross_product3d(&angular_velocity, &point->radius, &point->velocity);
            add_vectors3d(&point->velocity, &linear_velocity, &point->velocity);
            compute_ground_plane(instance, test, index);
            if (point->moving_surface)
            {
                subtract_vectors3d(&point->velocity, &point->surface_velocity, &point->velocity);
                on_moving_object = true;
            }
            if (point->ground_depth > k_real_epsilon && definition->radius > k_real_epsilon)
            {
                real_vector3d effect_direction = *global_up3d;
                bool slip_surface = false;
                float spring_constant = physics->ground_depth * point->current_radius / definition->radius;
                float damping = physics->ground_damp_fraction;
                float normal_velocity = dot_product3d(&point->velocity, &point->ground_plane);
                if (fabsf(spring_constant) >= k_real_epsilon)
                    point->normal_force_magnitude = instance->mass * (g_physics_constants->gravity * point->ground_depth / spring_constant - damping * normal_velocity);
                scale_vector3d(&point->ground_plane, point->normal_force_magnitude, &point->normal_force);
                if (test->object_index != -1 && point->normal_force_magnitude > 0.0f)
                {
                    object_datum *contact_object = (object_datum *)object_get_and_verify_type(test->object_index, -1);
                    if (contact_object->havok_component_index != -1)
                    {
                        c_havok_component *contact_component = havok_vehicle_physics_contact_component_datum_get(contact_object->havok_component_index);
                        long body_index = test->rigid_body_index;
                        if (body_index >= 0 && body_index < contact_component->get_rigid_body_count()
                            && !contact_component->get_rigid_body_is_fixed(body_index)
                            && !contact_component->get_rigid_body_is_keyframed(body_index))
                        {
                            float maximum_acceleration = normal_velocity * (float)TLS_GAME_TIME_GLOBALS->tick_rate;
                            float body_mass = contact_component->get_rigid_body_mass(body_index);
                            float minimum_mass = instance->mass / havok_vehicle_physics_maximum_mass_scale();
                            float maximum_mass = instance->mass * havok_vehicle_physics_maximum_mass_scale();
                            float mass = PIN(body_mass, minimum_mass, maximum_mass);
                            float normal_scale = (point->ground_plane.k + 1.0f) / 2.0f;
                            float acceleration = normal_scale * point->normal_force_magnitude / mass;
                            acceleration *= acceleration;
                            acceleration = MIN(acceleration, MAX(maximum_acceleration, 8.0f));
                            real_vector3d contact_acceleration;
                            scale_vector3d(&point->ground_plane, -1.0f * acceleration * TLS_GAME_TIME_GLOBALS->tick_length,
                                &contact_acceleration);
                            contact_component->rigid_body_apply_acceleration(body_index, &contact_acceleration);
                        }
                    }
                }
                slip_surface = TEST_BIT(test->surface_flags, _collision_surface_slip_bit) && test->collision_normal.k < global_slip_surface_maximum_k_get();
                instance->friction_points_on_slip_surface_count += slip_surface != false;
                if (!affected_by_slip_surfaces || !slip_surface)
                {
                    real_vector3d normal_component;
                    real_vector3d forward;
                    scale_vector3d(&point->ground_plane, dot_product3d(&point->rotation_matrix.forward, &point->ground_plane), &normal_component);
                    subtract_vectors3d(&point->rotation_matrix.forward, &normal_component, &forward);
                    float forward_magnitude = normalize3d(&forward);
                    if (forward_magnitude != 0.0f)
                    {
                        real_vector3d tangent_velocity = point->velocity;
                        real_vector3d normal_velocity_vector = point->ground_plane;
                        float friction_scale = 0.9f;
                        scale_vector3d(&normal_velocity_vector, dot_product3d(&point->velocity, &point->ground_plane), &normal_velocity_vector);
                        subtract_vectors3d(&point->velocity, &normal_velocity_vector, &tangent_velocity);
                        real_vector3d sideways_velocity;
                        if (powered)
                        {
                            real_vector3d forward_velocity;
                            scale_vector3d(&forward, -point->ground_friction_velocity, &forward_velocity);
                            add_vectors3d(&tangent_velocity, &forward_velocity, &sideways_velocity);
                        }
                        else
                        {
                            float forward_speed = dot_product3d(&tangent_velocity, &forward);
                            real_vector3d forward_velocity;
                            scale_vector3d(&forward, forward_speed, &forward_velocity);
                            subtract_vectors3d(&tangent_velocity, &forward_velocity, &sideways_velocity);
                            point->ground_friction_velocity = sqrtf(magnitude_squared3d(&forward_velocity)) *
                                (dot_product3d(&forward_velocity, &forward) > 0.0f ? 1.0f : -1.0f);
                        }
                        point->ground_tire_relative_velocity = sqrtf(magnitude_squared3d(&sideways_velocity));
                        bool all_axes;
                        if (point->emergency_braking || point->braking)
                            all_axes = true;
                        else
                            all_axes = false;
                        float dynamic_friction = point->emergency_braking ? definition->emergency_brake_moving_friction : physics->ground_moving_friction;
                        float threshold = point->emergency_braking ? definition->emergency_braking_moving_friction_velocity_difference : definition->moving_friction_velocity_difference;
                        float static_friction = point->emergency_braking ? definition->emergency_brake_friction : physics->ground_friction;
                        float speed = all_axes ? sqrtf(magnitude_squared3d(&tangent_velocity)) : point->ground_tire_relative_velocity;
                        const real_vector3d *velocity = all_axes ? &tangent_velocity : &sideways_velocity;
                        float slope_fraction = 1.0f - PIN((physics->ground_plane_minimum_k0 - point->ground_plane.k) / (physics->ground_plane_minimum_k0 - physics->ground_plane_minimum_k1), 0.0f, 1.0f);
                        if (speed > threshold)
                        {
                            float dynamic_friction_scale = sqrtf(dynamic_friction * friction_scale);
                            real_vector3d direction = *velocity;
                            normalize3d(&direction);
                            const float &normal_force = point->normal_force_magnitude;
                            scale_vector3d(&direction,
                                -dynamic_friction_scale * definition->fraction_of_total_vehicle_mass * normal_force * slope_fraction,
                                    &friction_force);
                            point->sliding = true;
                        }
                        else
                        {
                            float normal_force = PIN(point->normal_force_magnitude, -maximum_friction_force, maximum_friction_force);
                            grounded_count++;
                            float static_friction_scale = sqrtf(static_friction * friction_scale);
                            scale_vector3d(velocity,
                                -static_friction_scale * TLS_GAME_TIME_GLOBALS->tick_length * definition->fraction_of_total_vehicle_mass *
                                    normal_force * slope_fraction,
                                &friction_force);
                        }
                        effect_direction = sideways_velocity;
                    }
                }
                point->on_ground = true;
                if (point->current_radius > k_real_epsilon && point->ground_plane.k > physics->ground_plane_minimum_k1)
                {
                    float volume = MAX(point->ground_tire_relative_velocity - definition->moving_friction_velocity_difference, 0.0f);
                    c_impact::s_contact_description description;
                    if (normalize3d(&effect_direction) == 0.0f)
                        effect_direction = *global_up3d;
                    real_point3d contact_position;
                    point_from_line3d(&point->position, &point->ground_plane,
                        -(point->current_radius - point->ground_depth - k_real_epsilon), &contact_position);
                    impact_initialize_contact_description(&description, c_impact::_type_friction, false, instance->vehicle_index, 0,
                        definition->collision_global_material_type, -1,
                        -1, global_material_resolve_underwater_material_proxy(point->ground_global_material_type, &contact_position), &contact_position,
                        &point->ground_plane, index, 0);
                    havok_vehicle_physics_update_contact_description(instance, &description, &effect_direction, volume,
                        point->emergency_braking || point->braking);
                    description.vehicle_friction_point_sound_only = true;
                    long impact_index = havok_vehicle_physics_update_contact_description(
                        instance, &description, &effect_direction, volume, point->emergency_braking || point->braking);
                    if (impact_index != -1)
                    {
                        bool found = false;
                        for (long sound_index = 0; sound_index < sound_impact_indexes_count; sound_index++)
                        {
                            if (sound_impact_indexes[sound_index] == impact_index)
                            {
                                found = true;
                                break;
                            }
                        }
                        if (!found && (unsigned long)sound_impact_indexes_count < NUMBEROF(sound_impact_indexes))
                            sound_impact_indexes[sound_impact_indexes_count++] = impact_index;
                    }
                }
            }
            else
            {
                havok_vehicle_physics_remove_impacts_for_friction_point_index(instance, index, false);
                havok_vehicle_physics_remove_impacts_for_friction_point_index(instance, index, true);
            }
            add_vectors3d(&point->force, &point->normal_force, &point->force);
            add_vectors3d(&point->force, &friction_force, &point->force);
            cross_product3d(&point->radius, &point->force, &point->torque);
            add_vectors3d(total_force, &point->force, total_force);
            add_vectors3d(&point->torque, total_torque, total_torque);
            if (powered && point->on_ground)
            {
                real_vector3d parallel;
                real_vector3d perpendicular;
                component_vectors_from_normal3d(&friction_force, &point->rotation_matrix.forward, &parallel, &perpendicular);
                float magnitude = (float)sqrt((double)havok_vehicle_physics_friction_magnitude_squared(&parallel));
                if (dot_product3d(&friction_force, &point->rotation_matrix.forward) > 0.0f)
                    instance->wheel_total_frictional_torque -= magnitude;
                else
                    havok_vehicle_physics_add_friction_rpm(&instance->wheel_total_frictional_torque, magnitude);
            }
        }
        else
        {
            havok_vehicle_physics_remove_impacts_for_friction_point_index(instance, index, false);
            havok_vehicle_physics_remove_impacts_for_friction_point_index(instance, index, true);
        }
    }
    for (long index = 0; index < component->get_impact_count(); index++)
    {
        long impact_index = datum_get_typed<s_impact_array_datum>(TLS_IMPACT_ARRAY_DATA, component->m_impact_array_index)->impact_indexes[index];
        c_impact *impact = havok_vehicle_physics_impact_datum_get(impact_index);
        if (impact->m_vehicle_friction_point_sound_only)
        {
            bool keep = false;
            for (long sound_index = 0; sound_index < sound_impact_indexes_count; sound_index++)
            {
                if (sound_impact_indexes[sound_index] == impact_index)
                {
                    for (long other_index = 0; other_index < component->get_impact_count(); other_index++)
                    {
                        long other_impact_index = datum_get_typed<s_impact_array_datum>(
                            TLS_IMPACT_ARRAY_DATA, component->m_impact_array_index)->impact_indexes[other_index];
                        c_impact *other_impact = havok_vehicle_physics_impact_datum_get(other_impact_index);
                        if (other_impact->m_vehicle_friction_point_index != -1 && !other_impact->m_vehicle_friction_point_sound_only
                            && other_impact->get_global_material_index_a() == impact->get_global_material_index_a()
                            && other_impact->get_global_material_index_b() == impact->get_global_material_index_b())
                        {
                            keep = true;
                            break;
                        }
                    }
                }
            }
            if (keep)
                impact->update_vehicle_impact_sound_only(impact_index);
            else
            {
                while (impact->m_reference_count > 0)
                    impact->remove_reference(impact_index, false);
            }
        }
    }
    return !on_moving_object && physics->friction_points.count && grounded_count > (active_count >> 1) && instance->world_matrix.up.k > physics->ground_plane_minimum_k1;
}

static const float k_havok_vehicle_physics_linear_damping = 270.0f;
static const float k_havok_vehicle_physics_angular_damping = 18.0f;

static __forceinline float havok_vehicle_physics_damping_scale(float damping, float tick_length)
{
    return -damping / tick_length;
}

static __forceinline void havok_vehicle_physics_subtract_mover_velocity(real_vector3d *velocity, const real_vector3d *mover_velocity)
{
    float velocity_j = velocity->j;
    float mover_k = mover_velocity->k;
    float mover_j = mover_velocity->j;
    velocity->i -= mover_velocity->i;
    velocity->j = velocity_j - mover_j;
    velocity->k -= mover_k;
}

static __forceinline bool havok_vehicle_physics_limit3d(real_vector3d *vector, float limit)
{
    float magnitude_squared = magnitude_squared3d(vector);
    if (magnitude_squared > limit * limit)
    {
        scale_vector3d(vector, limit / sqrtf(magnitude_squared), vector);
        return true;
    }
    return false;
}

static __forceinline void apply_rigid_body_linear_velocity(c_havok_component *component, long index, const real_vector3d *velocity)
{
    phys_rigid_body *body = component->get_rigid_body(index);
    if (!body->body_is_fixed())
    {
        phys_vec4 havok_velocity;
        havok_velocity.set(velocity->i, velocity->j, velocity->k, 0.0f);
        body->activate();
        body->get_motion()->set_linear_velocity(havok_velocity);
    }
}

// @address 0x102640
void havok_vehicle_physics_update(long vehicle_index, s_havok_vehicle_physics_instance *instance, float stopping_force_fraction, bool affected_by_slip_surfaces,
    const real_vector3d *magic_force, const real_vector3d *magic_torque, const real_point3d *anti_gravity_point_force_position)
{
    float tick_length = TLS_GAME_TIME_GLOBALS->tick_length;
    vehicle_datum *object = OBJECT_GET(vehicle_index, vehicle_datum, _object_mask_vehicle);
    vehicle_definition *vehicle = (vehicle_definition *)tag_get('vehi', object->object.definition_index);
    s_havok_vehicle_physics_definition *physics = &vehicle->physics;
    c_havok_component *component = havok_vehicle_physics_component_datum_get(object->object.havok_component_index);
    long rigid_body_index = havok_vehicle_physics_controlling_body_index(component);
    long grounded_friction_points = 0;
    long active_anti_gravity_points = 0;
    bool lost_contact = false;
    real_vector3d force, torque;
    if (!havok_vehicle_physics_compute(instance, affected_by_slip_surfaces, &force, &torque, anti_gravity_point_force_position))
        stopping_force_fraction = 0.0f;
    for (long index = 0; index < physics->friction_points.count; index++)
        grounded_friction_points += instance->friction_points[index].on_ground != 0;
    for (long index = 0; index < physics->anti_gravity_points.count; index++)
        active_anti_gravity_points += instance->anti_gravity_points[index].antigrav_fraction != 0.0f;
    lost_contact |= instance->friction_points_on_slip_surface_count != 0 && instance->friction_points_on_slip_surface_count >= grounded_friction_points;
    lost_contact |= instance->anti_gravity_points_on_slip_surface_count != 0 && instance->anti_gravity_points_on_slip_surface_count >= active_anti_gravity_points;
#if !defined(_XBOX) || defined(__clang__)
    PD_EVENT(PD_DRIVE, vehicle_index & 0xffff, grounded_friction_points, active_anti_gravity_points,
             (lost_contact ? 1 : 0) | (affected_by_slip_surfaces ? 2 : 0));
#endif
    if (magic_force && (!lost_contact || !affected_by_slip_surfaces))
        add_vectors3d(&force, magic_force, &force);
    if (magic_torque && (!lost_contact || !affected_by_slip_surfaces))
        add_vectors3d(&torque, magic_torque, &torque);
    real_vector3d linear_velocity, angular_velocity;
    real_vector3d early_mover_linear_velocity, early_mover_angular_velocity;
    object_get_velocities(vehicle_index, &linear_velocity, &angular_velocity);
    bool on_early_mover = object_get_early_mover_local_space_velocity(
        vehicle_index, &instance->world_matrix.position, &early_mover_linear_velocity, &early_mover_angular_velocity, true, false);
    if (on_early_mover)
    {
        havok_vehicle_physics_subtract_mover_velocity(&linear_velocity, &early_mover_linear_velocity);
        subtract_vectors3d(&angular_velocity, &early_mover_angular_velocity, &angular_velocity);
    }
    real_vector3d linear_acceleration, angular_acceleration;
    scale_vector3d(&force, 1.0f / instance->mass, &linear_acceleration);
    real_matrix3x3 inverse_inertia_tensor;
    component->get_rigid_body_inverse_inertia_tensor(0, &inverse_inertia_tensor);
    real_matrix3x3 rotation = instance->world_matrix.matrix3x3;
    matrix3x3_multiply(&rotation, &inverse_inertia_tensor, &inverse_inertia_tensor);
    matrix3x3_multiply(&inverse_inertia_tensor, matrix3x3_transpose(&rotation, &rotation), &inverse_inertia_tensor);
    matrix3x3_transform_vector(&inverse_inertia_tensor, &torque, &angular_acceleration);
    point_from_line3d(&linear_velocity, &linear_acceleration, tick_length, &linear_velocity);
    point_from_line3d(&angular_velocity, &angular_acceleration, tick_length, &angular_velocity);
    if (stopping_force_fraction > 0.0f)
    {
        real_vector3d linear_damping, angular_damping;
        scale_vector3d(&linear_velocity, havok_vehicle_physics_damping_scale(stopping_force_fraction, tick_length), &linear_damping);
        linear_damping.k = 0.0f;
        havok_vehicle_physics_limit3d(&linear_damping, k_havok_vehicle_physics_linear_damping);
        linear_damping.k = 0.0f;
        scale_vector3d(&angular_velocity, havok_vehicle_physics_damping_scale(stopping_force_fraction, tick_length), &angular_damping);
        havok_vehicle_physics_limit3d(&angular_damping, k_havok_vehicle_physics_angular_damping);
        angular_damping.i = 0.0f;
        angular_damping.j = 0.0f;
        point_from_line3d(&linear_velocity, &linear_damping, tick_length, &linear_velocity);
        point_from_line3d(&angular_velocity, &angular_damping, tick_length, &angular_velocity);
    }
    if (on_early_mover)
    {
        add_vectors3d(&linear_velocity, &early_mover_linear_velocity, &linear_velocity);
        add_vectors3d(&angular_velocity, &early_mover_angular_velocity, &angular_velocity);
    }
    if (rigid_body_index != -1)
    {
        apply_rigid_body_linear_velocity(component, rigid_body_index, &linear_velocity);
        component->set_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);
    }
    object->vehicle.slipping_wheels_bit_vector = 0;
    for (long index = 0; index < instance->physics->friction_points.count && index < 0x10000; index++)
    {
        s_friction_vehicle_physics_point_datum *point = &instance->friction_points[index];
        if (!point->sliding && point->on_ground)
            object->vehicle.slipping_wheels_bit_vector &= ~(1 << index);
        else
            object->vehicle.slipping_wheels_bit_vector |= 1 << index;
    }
}
