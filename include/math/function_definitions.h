#ifndef MATH_FUNCTION_DEFINITIONS_H
#define MATH_FUNCTION_DEFINITIONS_H

#include "tag_files/tag_types.h"

union real_rgb_color;

// Serialized scalar functions carry their compact representation in a tag-data
// descriptor. March math/function_definitions.cpp supplies these methods.
class c_function_definition
{
public:
    // values of s_function_definition_internal::m_color_graph_type
    enum e_color_graph_type
    {
        _function_color_graph_type_scalar = 0,
        _function_color_graph_type_one_color,
        _function_color_graph_type_two_color,
        _function_color_graph_type_three_color,
        _function_color_graph_type_four_color,
        k_function_color_graph_type_count
    };

    enum e_function_type
    {
        _function_type_identity = 0,
        _function_type_constant,
        _function_type_transition,
        _function_type_periodic,
        _function_type_linear,
        _function_type_linear_key,
        _function_type_multi_linear_key,
        _function_type_spline,
        _function_type_multi_spline,
        _function_type_multi_part = 8,
        _function_type_exponent,
        _function_type_spline2,
        k_function_type_count
    };

    float evaluate_scalar(float input, float range) const;
    float evaluate_legacy(float input, float range) const;
    float map_to_output_range_legacy(float normalized_output) const;
    unsigned long map_to_color_range_legacy(float normalized_output) const;
    void map_to_color_range_legacy(float normalized_output, real_rgb_color *out_color) const;

    __forceinline void evaluate_color(float input, float range, real_rgb_color *out_color) const
    {
        map_to_color_range_legacy(evaluate_legacy(input, range), out_color);
    }

    s_tag_data m_data;

private:
    float exclude_value(float input) const;
    float unexclude_value(float input) const;
};

typedef char function_definition_size[(sizeof(long) != 4 || sizeof(c_function_definition) == 0x14) ? 1 : -1];

#endif // MATH_FUNCTION_DEFINITIONS_H
