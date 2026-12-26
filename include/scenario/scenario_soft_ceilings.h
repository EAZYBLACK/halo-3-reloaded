#ifndef SCENARIO_SCENARIO_SOFT_CEILINGS_H
#define SCENARIO_SCENARIO_SOFT_CEILINGS_H

// Functions defined in tu/blamlibxbox/scenario_soft_ceilings.cpp that other units call.

#include "cache/restricted_memory_region_types.h"
#include <stddef.h>
#include "math/real_math_types.h"
#include "memory/static_arrays.h"

// bits of s_scenario_soft_ceiling::flags
enum e_scenario_soft_ceiling_flag
{
    _scenario_soft_ceiling_ignore_bipeds_bit = 0,
    _scenario_soft_ceiling_ignore_vehicles_bit,
    _scenario_soft_ceiling_ignore_camera_bit,
    _scenario_soft_ceiling_ignore_huge_vehicles_bit,
    k_scenario_soft_ceiling_flag_count
};

struct s_scenario_soft_ceiling {
  unsigned short flags;
  short runtime_flags;
  long name;
  short type;
  short : 16;
};

typedef char scenario_soft_ceiling_size[(sizeof(s_scenario_soft_ceiling) == 12) ? 1 : -1];
typedef char scenario_soft_ceiling_name_offset[(offsetof(s_scenario_soft_ceiling, name) == 4) ? 1 : -1];

s_scenario_soft_ceiling *scenario_soft_ceiling_from_name(long name);

struct collision_feature_list;
struct s_structure_soft_ceiling_triangle;

// Every soft ceiling triangle an object touches, and the nearest of them.
struct s_soft_ceiling_contact
{
    struct s_contact_point
    {
        long structure_bsp_index;
        unsigned short triangle_index;
        unsigned short ceiling_index;
        s_structure_soft_ceiling_triangle *triangle;
        float plane_distance;
        float distance;
        real_point3d position;
    };

    long best_point_index;
    float best_point_distance;
    real_point3d best_point_position;
    long contact_point_count;
    s_contact_point contact_points[256];
};

extern "C" void scenario_soft_ceilings_update_object(s_soft_ceiling_contact *soft_ceiling_contact, unsigned long *__restrict ceiling_penetrated,
    long ultimate_parent_object_type, bool ultimate_parent_is_huge_vehicle, float ultimate_parent_bounding_sphere_radius, const real_point3d *origin, const real_point3d *center, bool biped_on_ground, float ceiling_search_radius);
extern "C" bool soft_ceiling_contact_normal_calculate(const s_soft_ceiling_contact *soft_ceiling_contact, const real_point3d *position,
    c_static_stack<long, 3> *result_point_indices, real_vector3d *input_normal, float *height, float *__restrict clipping_velocity_remainder_squared, bool reverse_direction);

extern "C" bool scenario_soft_ceiling_triangle_vs_sphere_fast_test(const long *count_pointer, const s_structure_soft_ceiling_triangle *shape, const real_point3d *point,
    float tolerance, float *distance);
extern "C" bool scenario_soft_ceilings_pin_camera_position(real_point3d *position, float camera_radius, float k_ceiling_search_radius);
extern "C" void scenario_soft_ceilings_get_features(collision_feature_list *features, const real_point3d *position, float radius, float height,
    float width);

// The allocator of the per-thread soft ceiling state (restricted region 3), defined in scenario_soft_ceilings.cpp.
void __tls_set_g_scenario_soft_ceilings_allocator(void *new_address);
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scenario_soft_ceilings_allocator> g_scenario_soft_ceilings_allocator;

#endif // SCENARIO_SCENARIO_SOFT_CEILINGS_H
