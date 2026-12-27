// blamlibxbox/wind.obj: from the records 0x2962d0
// @flags /TP /O2 /Oc

#include "scenario/wind.h"
static __forceinline float wind_interpolate_component(float p0, float p1, float p2, float p3, float start, float step, float time)
{
    float d01 = p1 - p0;
    float dd012 = p2 - p1;
    float ddd = p3 - p2;
    ddd -= dd012;
    dd012 -= d01;
    ddd -= dd012;
    return (((time - (step * 2.0f + start)) * ddd / (step * 3.0f) + dd012)
            * (time - (start + step)) / (step * 2.0f) + d01)
           * (1.0f / step) * (time - start) + p0;
}

// @address 0x2a7728 uniform_cubic_spline_vector3d
extern "C" void uniform_cubic_spline_vector3d(float *result, const float *f0, const float *f1, const float *f2, const float *f3, float start, float step, float time)
{
    result[0] = wind_interpolate_component(f0[0], f1[0], f2[0], f3[0], start, step, time);
    result[1] = wind_interpolate_component(f0[1], f1[1], f2[1], f3[1], start, step, time);
    result[2] = wind_interpolate_component(f0[2], f1[2], f2[2], f3[2], start, step, time);
}
