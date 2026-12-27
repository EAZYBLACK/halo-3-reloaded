#ifndef HS_HS_FUNCTION_DEFINITION_H
#define HS_HS_FUNCTION_DEFINITION_H

typedef void (*hs_evaluate_function_definition)(short function_index, long thread_index, bool initialize);

// The formal parameter count and types follow the evaluate and parse callbacks.
// bits of hs_function_definition::flags
enum
{
    _hs_function_flag_command_script_atom = 0,
    _hs_function_flag_internal,
    _hs_function_flag_debug,
    NUMBER_OF_HS_FUNCTION_FLAGS
};

struct hs_function_definition
{
    short return_type;
    unsigned char flags;
    unsigned char pad;
    hs_evaluate_function_definition evaluate;
    void *parse;
    short formal_parameter_count;
    short formal_parameters[1];
};

#endif // HS_HS_FUNCTION_DEFINITION_H
