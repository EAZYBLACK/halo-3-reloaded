#ifndef MATH_PERIODIC_FUNCTIONS_H
#define MATH_PERIODIC_FUNCTIONS_H

enum e_periodic_function
{
    _periodic_function_one = 0,
    _periodic_function_zero,
    _periodic_function_cosine,
    _periodic_function_cosine_with_random_period,
    _periodic_function_diagonal_wave,
    _periodic_function_diagonal_wave_with_random_period,
    _periodic_function_slide,
    _periodic_function_slide_with_random_period,
    _periodic_function_noise,
    _periodic_function_jitter,
    _periodic_function_wander,
    _periodic_function_spark
};

// Functions defined in tu/blamlibxbox/periodic_functions.cpp that other units call.

float transition_function_evaluate(short function_type, float value);
float periodic_function_evaluate(short function_type, float time);

extern "C" {
extern unsigned char transition_function_tables[][1024];
extern unsigned char periodic_function_tables[][1024];
}

#endif // MATH_PERIODIC_FUNCTIONS_H
