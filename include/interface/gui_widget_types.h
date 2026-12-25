#ifndef INTERFACE_GUI_WIDGET_TYPES_H
#define INTERFACE_GUI_WIDGET_TYPES_H

#include "math/real_math_types.h"
#include "shell/shell.h"
#include "tag_files/tag_types.h"
#include <string.h>

#include "interface/gui_widget_enums.h"

class c_gui_widget;
template<typename t_type> class c_robust_pointer;
extern "C" c_robust_pointer<c_gui_widget> *robust_pointer_initialize_to_null(c_robust_pointer<c_gui_widget> *pointer, c_gui_widget *value);

// A pointer stored three times over, so that a damaged copy can be noticed and put right.
class c_robust_void_pointer {
public:
    bool internally_consistent() const;
    void *get_corrected_value();
    void set_value(void *value);
    void *m_value[3];
};

template<typename t_type>
class c_robust_pointer : public c_robust_void_pointer {
public:
    // The constructor initializes each redundant copy of the stored pointer.
    __forceinline c_robust_pointer(t_type *value = 0) { robust_pointer_initialize_to_null(this, value); }
    __forceinline t_type *get_value() { return static_cast<t_type *>(get_corrected_value()); }
};

// A reference of the given kind that points at no tag.
static __forceinline s_tag_reference gui_widget_empty_tag_reference(unsigned long group_tag)
{
    s_tag_reference reference;
    reference.group_tag = group_tag;
    reference.name = "";
    reference.name_length = 0;
    reference.index = -1;
    return reference;
}

union gui_real_rectangle2d {
    real_point2d vertex[4];

    static void transform_real_point3d(real_point3d *point, const rectangle2d *window_bounds);
    gui_real_rectangle2d *rotate_about_local_point(const real_point2d *local_point, float sine_angle, float cosine_angle);
    gui_real_rectangle2d *scale_about_local_point(const real_point2d *origin, const real_vector2d *scale);
};

struct s_gui_widget_render_data {
    long type;
    unsigned long flags;
    union {
        gui_real_rectangle2d projected_bounds;
        real_point2d corners[4];
    };
    e_controller_index local_controller_index;
};

typedef char gui_wtypes_size_robust[(sizeof(void *) != 4 || ((sizeof(c_robust_pointer<void>) == 12))) ? 1 : -1];
typedef char gui_wtypes_size_realrect[(sizeof(gui_real_rectangle2d) == 0x20) ? 1 : -1];
typedef char gui_wtypes_size_rdata[(sizeof(s_gui_widget_render_data) == 0x2c) ? 1 : -1];

#endif // INTERFACE_GUI_WIDGET_TYPES_H
