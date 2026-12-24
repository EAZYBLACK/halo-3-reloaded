#ifndef OBJECTS_OBJECT_SCRIPTING_STATE_TYPES_H
#define OBJECTS_OBJECT_SCRIPTING_STATE_TYPES_H

#include <stddef.h>

struct s_object_scripting_function_variable
{
    long function_variable_string;
    float old_value;
    float new_value;
    long new_value_set_time;
    long interpolation_time;
};
struct s_object_scripting_state {
    s_object_scripting_function_variable function_variables[32];
    long variable_owner_indexes[32];
    bool map_initialized;
};

typedef char object_scripting_variable_size[(sizeof(s_object_scripting_function_variable) == 20) ? 1 : -1];
typedef char object_scripting_indices_offset[(offsetof(s_object_scripting_state, variable_owner_indexes) == 0x280) ? 1 : -1];

#endif
