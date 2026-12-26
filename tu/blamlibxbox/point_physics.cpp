// blamlibxbox/point_physics.obj: from the records 0x23cda0 0x23cdd8
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
#include "physics/collision_types.h"
#include "physics/collision_test_flags.h"
#include "math/real_math.h"
#include "objects/object_header.h"
#include "cseries/bit_operations.h"
#include "scenario/scenario.h"
#include "physics/point_physics.h"
#include "physics/physics_constants_globals.h"
#include "physics/collision_test_vector.h"
#include "physics/collision_result_types.h"

#if !defined(_XBOX) || defined(__clang__)
#include "objects/widgets/antenna.h"

// The Xbox reference at 0x7c6058 resolves to the point-physics float pool.
extern "C" {
float antenna_update_time_step = 0.0333f;
}
#endif

// @split_bss
// @sparse_bss 0x82809934..0x828099a8
// @address 0x809934 g_point_physics_water_mass_scale
static float g_point_physics_water_mass_scale;
static float global_air_mass_over_radius_cubed;

// The March release map folds these empty game-system callbacks into the shared blr at 0x5bec98.
// @address 0x233de8 ?point_physics_initialize@@YAXXZ
void point_physics_initialize()
{
}

// @address 0x233de8 ?point_physics_dispose@@YAXXZ
void point_physics_dispose()
{
}

void point_physics_initialize_for_new_map()
{
    // match: 0x24d950: keeps water_density in a register across the air_mass_scale store (without it c2 reloads it)
    const s_physics_constants *__restrict constants = global_physics_constants_get();
    global_air_mass_over_radius_cubed = constants->air_density * 118613.34f;
    g_point_physics_water_mass_scale = constants->water_density * 118613.34f;
}

// @address 0x233de8 ?point_physics_dispose_from_old_map@@YAXXZ
void point_physics_dispose_from_old_map()
{
}

enum
{
    _point_physics_in_air_bit = 0,
    _point_physics_in_water_bit,
    _point_physics_collided_with_structure_bit,
    _point_physics_collided_with_water_bit
};

// @address 0x24d988
unsigned long point_physics_update(long, const point_physics_definition *definition, s_location *location, short, real_point3d *out_point,
    real_vector3d *translational_velocity, const real_vector3d *, real_vector3d *, c_global_material_type *, float, float scale)
{
    unsigned long result = 0;
    float damping;
    float factor;
    short bounce;
    float mass_factor;
    float density;
    float mass;
    float divisor;
    s_collision_test_flags test_flags;
    real_vector3d perpendicular;
    s_location new_location;
    real_vector3d scaled_vector;
    real_vector3d parallel;

    scale = 0.0333f;
    mass = definition->runtime_mass_over_radius_cubed;
    density = definition->density;
    test_flags = k_collision_test_none;
    SET_BIT(result, _point_physics_in_air_bit, true);
    BLAM_ASSUME(result == 1);
    mass_factor = definition->air_friction;
    mass_factor *= 0.0004f;
    mass = global_air_mass_over_radius_cubed + mass;
    damping = density * 2.0f / (global_physics_constants_get()->air_density + density);
    damping = 1.0f - damping;
    if (TEST_BIT(definition->flags, _point_physics_no_gravity_bit))
        damping = 0.0f;
    divisor = mass * 7.999999e-06f;
    if (divisor != 0.0f)
    {
        factor = scale / divisor;
        factor *= mass_factor;
        factor = PIN(factor, 0.0f, 1.0f);
    }
    else
        factor = mass_factor != 0.0f ? 1.0f : 0.0f;
    translational_velocity->k += damping * global_gravity_get() * scale;
    const real_vector3d zero_current = {0.0f, 0.0f, 0.0f};
    translational_velocity->j += factor * (zero_current.j - translational_velocity->j);
    translational_velocity->i = translational_velocity->i + factor * (zero_current.i - translational_velocity->i);
    translational_velocity->k += factor * (zero_current.k - translational_velocity->k);
    if (TEST_BIT(definition->flags, _point_physics_structure_collisions_bit))
    {
        test_flags.collision_flags |= (FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit));
    }
    if (TEST_BIT(definition->flags, _point_physics_water_collisions_bit))
    {
        test_flags.collision_flags |= (FLAG(_collision_test_media_bit) | FLAG(_collision_test_front_facing_surfaces_bit));
    }
    if (test_flags.collision_flags ? test_flags.collision_flags : test_flags.object_flags)
    {
        s_collision_test_flags template_copy = test_flags;
        bounce = 0;
        do
        {
            if (bounce >= 3)
                break;
            collision_result collision;
            scale_vector3d(translational_velocity, scale, &scaled_vector);
            if (!collision_test_vector(template_copy, false, out_point, &scaled_vector, -1, -1, -1, &collision))
            {
                if (collision.location.cluster_reference.bsp_index != -1)
                    *location = collision.location;
                *out_point = collision.point;
                break;
            }
            if (collision.type == _collision_result_media)
                SET_BIT(result, _point_physics_collided_with_water_bit, true);
            else if (collision.type == _collision_result_structure)
                SET_BIT(result, _point_physics_collided_with_structure_bit, true);
            component_vectors_from_normal3d(translational_velocity, &collision.plane.normal, &parallel, &perpendicular);
            translational_velocity->i = (1.0f - definition->contact_friction) * perpendicular.i - definition->elasticity * parallel.i;
            translational_velocity->j = (1.0f - definition->contact_friction) * perpendicular.j - definition->elasticity * parallel.j;
            translational_velocity->k = (1.0f - definition->contact_friction) * perpendicular.k - definition->elasticity * parallel.k;
            if (collision.location.cluster_reference.bsp_index != -1)
                *location = collision.location;
            scale = scale - collision.fraction * scale;
            bounce++;
            out_point->x = collision.plane.normal.i * 0.005f + collision.point.x;
            out_point->y = collision.plane.normal.j * 0.005f + collision.point.y;
            out_point->z = collision.plane.normal.k * 0.005f + collision.point.z;
        } while (scale != 0.0f);
    }
    else
    {
        point_from_line3d(out_point, translational_velocity, scale, out_point);
        scenario_location_from_point(&new_location, out_point);
        if (((const s_cluster_reference *)&new_location)->bsp_index != -1)
            *location = new_location;
    }
    return result;
}
