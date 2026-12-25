#ifndef OBJECTS_OBJECT_SOFT_CEILING_QUERIES_H
#define OBJECTS_OBJECT_SOFT_CEILING_QUERIES_H

#include "math/real_math_types.h"

// The same memory as s_soft_ceiling_contact_point (tu/blamlibxbox/scenario_soft_ceilings.cpp), seen the way the code here uses it.
struct objects_soft_ceiling_hit {
    long structure_bsp_index;
    unsigned short triangle_index;
    unsigned short ceiling_index;
    void *triangle;
    float plane_distance;
    float distance;
    real_point3d position;
};

// The same memory as s_soft_ceiling_contact (tu/blamlibxbox/scenario_soft_ceilings.cpp), seen the way the code here uses it.
struct objects_soft_ceiling_results {
    long best_point_index;
    float best_point_distance;
    real_point3d best_point_position;
    long contact_point_count;
    objects_soft_ceiling_hit contact_points[256];
};

struct objects_soft_ceiling_indices {
    long count;
    long indices[3];
    __forceinline objects_soft_ceiling_indices() : count(0) {}
};

extern "C" void scenario_soft_ceilings_update_object(
    objects_soft_ceiling_results *, unsigned long *, long, bool, float, const real_point3d *, const real_point3d *, bool, float);
extern "C" bool soft_ceiling_contact_normal_calculate(const objects_soft_ceiling_results *, const real_point3d *,
    objects_soft_ceiling_indices *, real_vector3d *, float *, float *, bool);

#endif
