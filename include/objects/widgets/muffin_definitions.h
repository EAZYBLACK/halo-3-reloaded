#ifndef OBJECTS_WIDGETS_MUFFIN_DEFINITIONS_H
#define OBJECTS_WIDGETS_MUFFIN_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/function_definitions.h"

// The 'mufn' tag. Field names come from its two readers: muffins.cpp (creation and transfer)
// and havok_component.cpp (muffin_datum_update, the spring that animates each piece).

// One marker the muffin may grow a piece on.
struct s_muffin_marker
{
    long marker_name;
    unsigned short muffinage_chance;
    unsigned short allowed_muffin_types;
};

struct s_muffin_type
{
    // bits of s_muffin_type::flags
    enum e_flags
    {
        _debug_disable_bit = 0,
        _jump_to_marker_on_transition_bit,
        k_flag_count
    };

    short permutation_index;
    unsigned short flags;
    float delay_min;
    float delay_max;
    float scale_min;
    float scale_max;
    c_function_definition growth_function;
    float growth_time;
    c_function_definition scale_noise_function;
    float jiggle_amount;
    float jiggle_spring_length;
    float jiggle_spring_strength;
    float jiggle_velocity_damp;
    float jiggle_max_velocity;
    float lifetime_min;
    float lifetime_max;
    float immortal_percentage;
    s_tag_reference death_effect;
};

struct s_muffin_definition
{
    s_tag_reference render_model;
    char spare_before_entries[0x20 - 0x10];
    s_tag_block muffin_markers;
    long piece_count;
    TAG_POINTER(s_muffin_type) pieces;
    TAG_POINTER(void) pieces_definition;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char muffin_definition_piece_size[(sizeof(s_muffin_type) == 0x70) ? 1 : -1];
typedef char muffin_definition_piece_curve_offset[(offsetof(s_muffin_type, growth_time) == 0x28) ? 1 : -1];
typedef char muffin_definition_piece_immortal_percentage_offset[(offsetof(s_muffin_type, immortal_percentage) == 0x5c) ? 1 : -1];
typedef char muffin_definition_muffin_markers_offset[(offsetof(s_muffin_definition, muffin_markers) == 0x20) ? 1 : -1];
#endif

#endif // OBJECTS_WIDGETS_MUFFIN_DEFINITIONS_H
