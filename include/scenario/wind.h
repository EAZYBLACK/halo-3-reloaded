#ifndef SCENARIO_WIND_H
#define SCENARIO_WIND_H

// Functions defined in tu/blamlibxbox/wind.cpp that other units call.

extern "C" void uniform_cubic_spline_vector3d(float *result, const float *f0, const float *f1, const float *f2, const float *f3, float start, float step, float time);

#endif // SCENARIO_WIND_H
