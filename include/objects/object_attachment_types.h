#ifndef OBJECTS_OBJECT_ATTACHMENT_TYPES_H
#define OBJECTS_OBJECT_ATTACHMENT_TYPES_H

#include <stddef.h>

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
