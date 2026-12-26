#ifndef MATH_FUNCTION_DEFINITION_TYPES_H
#define MATH_FUNCTION_DEFINITION_TYPES_H

#include "math/real_math.h"
#include "math/periodic_functions.h"
#include "math/function_definitions.h"

enum e_transition_function
{
    _transition_function_linear = 0,
    _transition_function_early,
    _transition_function_very_early,
    _transition_function_late,
    _transition_function_very_late,
    _transition_function_cosine,
    _transition_function_one,
    _transition_function_zero,
    k_transition_functions_count
};

// bits of s_function_definition_internal::m_flags
enum
{
    _function_flag_range_bit = 0
};

struct s_function_definition_internal {
  unsigned char m_function_type;
  unsigned char m_flags;
  // One byte, two readings: nonzero for the scalar path, the color count (1..4) for color functions.
  unsigned char m_color_graph_type;
  union {
    struct { float lower; float upper; };
    unsigned long m_colors[4];
  };
  float m_exclusion_min;
  float m_exclusion_max;
  long m_size_of_compact_data; // March get_editor_data adds this to get_data().
  char compact_data[1];
};

// Compact per-type function layouts (March math/function_definitions.cpp).
// Each function type interprets the tag-data blob after
// s_function_definition_internal through one of these classes.
class c_exponent_function_compact
{
public:
    float evaluate(float input) const;
private:
    float m_amplitude_min;
    float m_amplitude_max;
    float m_exponent;
};

class c_linear_key_function
{
public:
    float evaluate(float input) const;
private:
    // Control-point source data precedes the precomputed evaluation vectors.
    // March identifies k_max_control_points; its byte-swap table spans 0x50 bytes.
    unsigned char m_control_point_data[36];
    real_vector4d m_keys;
    struct { float x, y, z; } m_inverse_ranges;
    real_vector4d m_y_delta_vector;
};

class c_multi_part_function_compact
{
public:
    struct s_function_part { unsigned char type; float domain_max; };
    float evaluate(float input) const;
    __forceinline long get_size_in_bytes() const;
private:
    static __forceinline long get_size_of_part(c_function_definition::e_function_type type)
    {
        long size;
        switch (type)
        {
        case c_function_definition::_function_type_linear: size = 16; break;
        case c_function_definition::_function_type_spline: size = 24; break;
        default: size = 36; break;
        }
        return size;
    }
    static __forceinline const s_function_part *increment_function_part_pointer(const s_function_part *function_pointer)
    {
        return (const s_function_part *)((const char *)function_pointer + get_size_of_part((c_function_definition::e_function_type)function_pointer->type));
    }
    long m_function_count;
    s_function_part m_parts[1];
};

class c_multi_part_function_iterator
{
public:
    static c_multi_part_function_compact *increment_multi_part_function_pointer(c_multi_part_function_compact *function, unsigned char graph_index);
};

class c_spline_function_compact
{
public:
    __forceinline float evaluate(float input) const
    {
        real_vector4d powers;
        powers.x = input;
        powers.y = input;
        powers.z = input;
        powers.w = 1.0f;
        powers.y *= input;
        powers.x *= powers.y;
        return dot_product4d(&m_basis_elements, &powers);
    }
private:
    real_vector4d m_basis_elements;
};

class c_spline2_function_compact : public c_spline_function_compact
{
public:
    float evaluate(float input) const;
private:
    float m_left_x;
    float m_width;
    float m_bias;
};

class c_transition_function_compact
{
public:
    float evaluate(float input) const
    {
        return transition_function_evaluate(m_function_index, input) * (m_amplitude_max - m_amplitude_min) + m_amplitude_min;
    }
private:
    unsigned char m_function_index;
    float m_amplitude_min;
    float m_amplitude_max;
};

class c_linear_function_compact
{
public:
    __forceinline float evaluate(float input) const
    {
        return m_slope * input + m_offset;
    }
private:
    float m_slope;
    float m_offset;
};

#endif // MATH_FUNCTION_DEFINITION_TYPES_H
