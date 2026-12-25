#ifndef MATH_PERIODIC_FUNCTIONS_H
#define MATH_PERIODIC_FUNCTIONS_H

// Functions defined in tu/blamlibxbox/periodic_functions.cpp that other units call.

float transition_function_evaluate(short function_type, float value);
float periodic_function_evaluate(short function_type, float time);

extern "C" {
extern unsigned char transition_function_tables[][1024];
extern unsigned char periodic_function_tables[][1024];
}

#endif // MATH_PERIODIC_FUNCTIONS_H
