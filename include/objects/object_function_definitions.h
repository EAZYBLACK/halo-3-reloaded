#ifndef OBJECTS_OBJECT_FUNCTION_DEFINITIONS_H
#define OBJECTS_OBJECT_FUNCTION_DEFINITIONS_H

#include <stddef.h>
#include "math/function_definitions.h"
#include "math/function_definition_types.h"

struct s_object_function_definition
{
    unsigned long flags;
    long import_name;
    long export_name;
    long turn_off_with_function_name;
    float lower_bound;
    c_function_definition function_value;
    long scale_by;
};

typedef char object_function_definition_size[(sizeof(s_object_function_definition) == 0x2c) ? 1 : -1];
typedef char object_function_value_definition_function_value_offset[(offsetof(s_object_function_definition, function_value) == 0x14) ? 1 : -1];
typedef char object_function_definition_scale_offset[(offsetof(s_object_function_definition, scale_by) == 0x28) ? 1 : -1];

#endif // OBJECTS_OBJECT_FUNCTION_DEFINITIONS_H
