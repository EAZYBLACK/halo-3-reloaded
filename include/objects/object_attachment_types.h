#ifndef OBJECTS_OBJECT_ATTACHMENT_TYPES_H
#define OBJECTS_OBJECT_ATTACHMENT_TYPES_H

#include <stddef.h>

// values of object_attachment::attachment_type, s_objects_attached_light::type
enum
{
    _object_attachment_type_light = 0,
    _object_attachment_type_looping_sound,
    _object_attachment_type_effect,
    _object_attachment_type_render_simple,
    k_object_attachment_types_count
};

// object_datum::attachments is an array of type/datum pairs (objects.cpp).
struct object_attachment
{
    signed char attachment_type;
    char alignment[3];
    long attachment_index;
};

typedef char object_datum_attachment_size[(sizeof(object_attachment) == 8) ? 1 : -1];
typedef char object_datum_attachment_index_offset[(offsetof(object_attachment, attachment_index) == 4) ? 1 : -1];

#endif
