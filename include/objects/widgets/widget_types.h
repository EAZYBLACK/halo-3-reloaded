#ifndef OBJECTS_WIDGETS_WIDGET_TYPES_H
#define OBJECTS_WIDGETS_WIDGET_TYPES_H

#include <stddef.h>
#include "objects/widgets/widget_type.h"
#include "objects/object_reference_types.h"

// bits of widget_type_definition::flags
enum
{
    _widget_uses_shader_rendering_bit = 0,
    _widget_all_are_transparent_bit,
    _widget_can_be_unnattached_from_object_bit
};

// March widget_get_type_data sign-extends the type at +2.
struct widget_datum
{
    short identifier;
    short type;
    long type_datum_index;
    long next_widget_index;
};

extern "C" { extern widget_type_definition widget_type_definitions[]; }

static __forceinline widget_type_definition *widget_type_table() { return widget_type_definitions; }

typedef char widget_datum_size[(sizeof(widget_datum) == 0xc) ? 1 : -1];
typedef char widget_type_transfer_objects_proc_offset[(sizeof(void *) != 4 || offsetof(widget_type_definition, transfer_objects_proc) == 0x20) ? 1 : -1];
typedef char widget_type_unattached_visibility_and_render_offset[(sizeof(void *) != 4 || offsetof(widget_type_definition, unattached_visibility_and_render) == 0x3c) ? 1 : -1];

#endif // OBJECTS_WIDGETS_WIDGET_TYPES_H
