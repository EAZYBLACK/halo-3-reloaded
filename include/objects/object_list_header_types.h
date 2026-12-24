#ifndef OBJECTS_OBJECT_LIST_HEADER_TYPES_H
#define OBJECTS_OBJECT_LIST_HEADER_TYPES_H

#include "memory/data_types.h"

// count and reference_count from object_lists.cpp: object_list_gc deletes lists whose count is 0,
// object_list_add and object_list_remove step reference_count.
struct object_list_header_datum {
    short identifier;
    short padding;
    unsigned short reference_count;
    short count;
    long first_reference_index;
};

typedef char object_list_header_size[(sizeof(object_list_header_datum) == 12) ? 1 : -1];

#endif // OBJECTS_OBJECT_LIST_HEADER_TYPES_H
