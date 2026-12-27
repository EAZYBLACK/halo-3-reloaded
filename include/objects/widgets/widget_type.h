#ifndef OBJECTS_WIDGETS_WIDGET_TYPE_H
#define OBJECTS_WIDGETS_WIDGET_TYPE_H

#include "math/matrix_math_types.h"
#include "objects/object_reference_types.h"
#include <stddef.h>

// The 0x40-byte widget dispatch table used by objects.cpp and main.cpp.
struct widget_type_definition
{
    unsigned long group_tag;
    long flags;
    void (*initialize)();
    void (*initialize_for_new_map)();
    void (*dispose_from_old_map)();
    void (*dispose)();
    long (*new_proc)(long, long, real_matrix4x3 *);
    void (*delete_proc)(long);
    void (*transfer_objects_proc)(long, long, long);
    void (*update)(float);
    void (*render_debug_proc)(long, long);
    void (*shader_render_proc)(long, long);
    bool (*get_is_transparent)(long);
    void (*transparent_render)(const void *, long);
    void (*get_location)(long, real_point3d *, s_location *, long *);
    void (*unattached_visibility_and_render)(long);
};

typedef char widget_type_size[(sizeof(void *) != 4 || sizeof(widget_type_definition) == 0x40) ? 1 : -1];
typedef char widget_type_update_offset[(sizeof(void *) != 4 || offsetof(widget_type_definition, update) == 0x24) ? 1 : -1];

extern "C" widget_type_definition widget_type_definitions[];

#endif // OBJECTS_WIDGETS_WIDGET_TYPE_H
