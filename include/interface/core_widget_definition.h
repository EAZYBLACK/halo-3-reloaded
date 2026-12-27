#ifndef INTERFACE_CORE_WIDGET_DEFINITION_H
#define INTERFACE_CORE_WIDGET_DEFINITION_H

#include "math/real_math_types.h"
#include "interface/gui_widget_types.h"

struct s_core_widget_definition {
    // bits of s_core_widget_definition::flags; every kind of widget adds its own after these
    enum
    {
        _day_of_infamy_bit = 0,
        _override_flags_field_bit,
        _enable_animation_debugging_bit,
        k_number_of_core_widget_definition_flags
    };

    long flags;
    long widget_identifier;
    short scaled_anchoring;
    short render_depth_bias;
    rectangle2d bounds[2];
    s_tag_reference animation_collection_reference;

    s_core_widget_definition();
};

struct s_runtime_core_widget_definition {
    long flags;
    long widget_identifier;
    long scaled_anchoring;
    long render_depth_bias;
    real_rectangle2d runtime_bounds;
    real_rectangle2d authored_bounds;
    long animation_collection_reference_index;

    __forceinline s_runtime_core_widget_definition()
        : flags(0), widget_identifier(0), scaled_anchoring(_anchor_UNUSED), render_depth_bias(0), runtime_bounds(), animation_collection_reference_index(-1) {
        runtime_bounds.y1 = 0.0f;
        runtime_bounds.y0 = 0.0f;
        runtime_bounds.x1 = 0.0f;
        runtime_bounds.x0 = 0.0f;
    }
};

typedef char core_wdef_size_tag[(sizeof(s_core_widget_definition) == 0x2c) ? 1 : -1];
typedef char core_wdef_size_runtime[(sizeof(s_runtime_core_widget_definition) == 0x34) ? 1 : -1];

#endif // INTERFACE_CORE_WIDGET_DEFINITION_H
